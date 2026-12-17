// SPDX-License-Identifier: GPL-3.0-or-later
// Game layer, play mode: frame rates above 60 at the right game speed (pkp_play.h; split out of pkp_play.cpp). Offsets in `main` of the
// 2.0.1 update.
//
// Frame rate. The main loop's frame step (0xbfc404) turns the measured frame time into a frame multiplier in 60 Hz units that 90 functions
// read (the float at 0x34c03f0): 1.0 within 1.5 ms of 1/60 s, else dt * 60 clamped to [1, 3]. Faster than 60 fps the multiplier stays 1
// and the game runs fast. The mid hook at the join point (0xbfc4fc: s0 the multiplier, s8 the frame time) lets frames shorter than 1/60 s
// count as dt * 60 (down to 1/8). At 60 fps and below nothing changes. The general value tween (0xe51624: the area-transition
// iris and others) steps its counter by (u32)(multiplier + 0.5), which is 0 above 120 fps; mid hooks at its four step sites
// (0xe51688, 0xe516f0, 0xe5173c, 0xe51788; they change the lifted code) replace the step with whole 60 Hz frames, carrying the
// fraction in an accumulator per tween (hook_tween_step).
// Event hold (#297): the game's scripted events were built for a step of exactly 1.0. Above 60 fps DJ Rotom's mood 100 event never got past
// "YOOOOOO!" and at a 60 fps limit it finishes; the consumer that breaks on fractional steps has not been found among the multiplier's readers.
// Keep retail timing at startup and for scripted scenes, plus [pkp] event_hold_ms after. A locked camera alone also occurs in
// interiors, menus, travel and ordinary interactions, which can keep the player's frame limit and fractional multiplier.
// Where the frame cap snaps to the refresh rate (a Steam Deck with vsync) the limiter lowers that 60 to the next divisor of it (45 on a
// 90 Hz panel: [latency] snap_ceiling); the retail rule covers it, a step above 1.0 being what the console does on a slow frame.
// The 60 fps cap is the game's own: the main loop's frame step (0x89def8, profiler zone "Sync") waits, sleeping in 200 us task-graph waits,
// until tick frequency / 60 ticks (60 = 60 / 0x13fc00(), a constant 1.0) have passed since the previous frame began. The mid hook right
// after that division (0x89e27c, x22 = the period in ticks) sets the period to 0, so the runtime's frame limiter at the frame boundary
// ([display] fps_limit) alone paces the game ([pkp] game_frame_limit = 1 keeps the game's 60 Hz wait). In the frame step's fixed-step mode
// (byte +0xb4 of the main-loop object, copied to sp+0xc) the frame time is 1 / 60 whatever the real time; the mid hook before that division
// (0x89e398, s0 = 60.0, x28 now, x25 the previous frame's tick, d8 the tick frequency) puts the measured rate in s0 for frames shorter
// than 1/60 s, the same rule as the multiplier. In the follow camera's placement (0x78440), the target-follow factor (0x7b024), airborne Y
// catch-up step (0x7b6ac in 0x7b190) and dead-zone clamp (0x7bca0) also assume a 60 Hz step (#741, #743); their hooks below keep 1:1 follow
// and unlerped dead-zone boundaries above 60 fps while leaving 60 fps and below untouched.
#include "input/pkp_play_internal.h"
#include "core/pkp_layout.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <mutex>

#include "nxrt/extras.h"
#include "nxrt/frame_limiter.h"
#include "nxrt/log.h"
#include "nxrt/motion_trace.h"
#include "nxrt/lowlat.h"
#include "nxrt/play.h"

namespace nxrt::games::pkp::play_detail {

// ---- frame rate ----
uint64_t mono_ns();

// Same two event runners and scene range as pkp_journal_events. A plain interaction has no scene (0x80000000).
static bool scripted_scene(const State& s) {
    const uint64_t runners = guest::deref(s.base + layout::kEventRunners);
    if (!guest::ok(runners, 2 * layout::kRunnerSize)) return false;
    for (unsigned slot = 0; slot < 2; ++slot) {
        const uint64_t run = runners + slot * layout::kRunnerSize;
        if (rd<uint32_t>(run + layout::kRunnerNow) >= 9 && rd<uint32_t>(run + layout::kRunnerNext) >= 9) continue;
        const uint32_t scene = rd<uint32_t>(run + layout::kRunnerScene);
        if (scene >= 1 && scene <= 0xbb7) return true;
    }
    return false;
}

bool event_hold(State& s) {
    if (!s.hold_on.load(std::memory_order_relaxed)) return false;
    const uint64_t now = mono_ns();
    const uint64_t turn = s.turn_ns.load(std::memory_order_relaxed);
    if (turn == 0 || scripted_scene(s)) s.seq_ns.store(now, std::memory_order_relaxed);
    const uint64_t last = s.seq_ns.load(std::memory_order_relaxed);
    const bool want = last != 0 && now - last < s.hold_ns;
    if (want != s.holding) {
        s.holding = want;
        if (FrameLimiter* lim = play::limiter()) {
            lim->set_max_fps(want ? kGameMaxFps : 0.0);
            extras::lowlat_note_cap(lim->effective_fps());
        }
        if (want) {
            s.hold_start_ns = now;
            ++s.holds;
            if (s.holds <= 20) {
                FrameLimiter* lim = play::limiter();
                NXLOG_I(kTag, "event hold %llu: game held at 60 fps (paced at %.2f)", static_cast<unsigned long long>(s.holds), lim ? lim->effective_fps() : 0.0);
            }
        } else if (s.holds <= 20) {
            NXLOG_I(kTag, "event hold %llu: released after %llu ms", static_cast<unsigned long long>(s.holds),
                    static_cast<unsigned long long>((now - s.hold_start_ns) / 1000000ull));
        }
    }
    return want;
}

// Sample at the frame boundary as well as on movement. Stationary and skipped steps then remain visible.
static void trace_tick(const State& s, const ::Ctx* c) {
    if (!motion::active()) return;
    const uint64_t manager = guest::deref(s.base + layout::kPlayerManager);
    const uint64_t player = guest::deref(manager + layout::kManagerPlayer);
    float pos[3];
    if (guest::read(player + layout::kPosition, pos))
        motion::record(motion::latest_sim(), "tick ms=%.5f mult=%.6f above60=%d hold=%d pos=%.5f,%.5f,%.5f",
                       1000.0 * c->v[8].f32[0], c->v[0].f32[0], int(s.above60.load()), s.holding, pos[0], pos[1], pos[2]);
}

int hook_frame_multiplier(::Ctx* c, uint64_t, void*) {
    State& s = st();   // the registry's game-frame tick ran just before, at the same site (pkp_game.cpp)
    if (!s.fps_fix.load(std::memory_order_relaxed)) {
        trace_tick(s, c);
        return 0;
    }
    if (event_hold(s)) {   // the retail rule while an event plays
        s.last_mult.store(c->v[0].f32[0], std::memory_order_relaxed);
        trace_tick(s, c);
        return 0;
    }
    const float dt = c->v[8].f32[0];
    // #275: only while the game really runs above 60 fps. At 60 fps or less (a 60 Hz display with vsync, a cap of 60 or lower) every frame
    // stays on screen a whole refresh or more, and a frame that ran short (the one after a late frame, or one let through early by the
    // present's back pressure) moved the world by less than the time it is shown: walking and camera turns lurched about once a second at
    // a steady 60 fps, and constantly with the limit off and vsync on. The retail rule is right there. Hysteresis: on above 64, off below 62.
    // A single loading hitch must not switch several fast frames back to whole 60 Hz steps.
    // Bound only the rate detector. The simulation still sees the measured frame time.
    if (dt > 0.f) s.avg_dt += (std::min(dt, 1.f / 30.f) - s.avg_dt) * 0.0625f;
    const bool above = s.avg_dt < (s.above60.load(std::memory_order_relaxed) ? 1.f / 62.f : 1.f / 64.f);
    s.above60.store(above, std::memory_order_relaxed);
    // Once above 60, keep the step continuous across 66 fps. Snapping a 15.2 ms
    // frame to 1.0 but a 15.1 ms frame to 0.906 made motion jump as GPU load changed.
    if (above && dt > 0.f && dt < 1.f / 60.f) {
        const float m = std::max(dt * 60.f, 0.125f);
        c->v[0].f32[0] = m;
        s.last_mult.store(m, std::memory_order_relaxed);
        s.fps_calls.fetch_add(1, std::memory_order_relaxed);
    } else {
        s.last_mult.store(c->v[0].f32[0], std::memory_order_relaxed);
    }
    trace_tick(s, c);
    return 0;
}

// 0x2667a0 (2.0.1a 0x249780) accumulates frame time at +0x9646c (2.0.1a +0x92d2c). The movement and collision tick 0x266980
// (2.0.1a 0x249960) consumes the entire sum only when it exceeds 1/120 s. Around 120 fps a slightly early frame repeats the player transform, then the next
// applies two steps together. Lower only the comparison threshold before fmov s0, w8. The tick still receives
// the measured interval in s8, clears its own accumulator and skips paused frames (dt == 0).
int hook_movement_threshold(::Ctx* c, uint64_t, void*) {
    const State& s = st();
    if (!s.fps_fix.load(std::memory_order_relaxed) || !s.above60.load(std::memory_order_relaxed) || s.holding) return 0;
    c->x[8] = 0;
    return 0;
}

// General value tween f_7100e51624 (the area-transition iris and others): the counter steps by (u32)(multiplier + 0.5) per frame, which is 0
// for the fractional multiplier above 120 fps. Counts whole 60 Hz frames instead, carrying the fraction per tween (keyed by the tween object),
// so the tween keeps its 60 fps timing. n <= 3: acc < 1 and the multiplier <= 3. The counter can count down, so a restart is detected by
// the counter not being last +- step (the game started or replaced the tween), which drops the carried fraction.
int hook_tween_step(::Ctx* c, uint64_t, void*) {
    State& s = st();
    if (!s.fps_fix.load(std::memory_order_relaxed)) return 0;
    const uint64_t obj = c->x[19];
    const uint32_t cnt = static_cast<uint32_t>(c->x[10]);
    float n;
    {
        std::lock_guard<std::mutex> lk(s.tween_mu);
        State::TweenAcc* e = nullptr;
        for (State::TweenAcc& t : s.tween) {
            if (t.obj == obj) { e = &t; break; }
        }
        if (!e) {
            e = &s.tween[s.tween_next++ % 64];
            *e = State::TweenAcc{};
            e->obj = obj;
        } else if (cnt != e->last + e->step && cnt != e->last - e->step) {
            e->acc = 0.f;
        }
        e->acc += c->v[0].f32[0];
        n = std::floor(e->acc);
        e->acc -= n;
        e->last = cnt;
        e->step = static_cast<uint32_t>(n);
    }
    c->v[0].f32[0] = n;
    c->v[1].f32[0] = 0.f;   // the game's fadd + fcvtzu give exactly n
    return 0;
}

// the game's own 60 Hz frame wait: off unless [pkp] game_frame_limit (the runtime's limiter paces to [display] fps_limit)
int hook_sync_period(::Ctx* c, uint64_t, void*) {
    State& s = st();
    s.sync_calls.fetch_add(1, std::memory_order_relaxed);
    if (!s.game_limit.load(std::memory_order_relaxed)) c->x[22] = 0;
    return 0;
}

// fixed-step frame time 1 / 60: frames shorter than 1/60 s get their measured rate, while the game runs above 60 fps
int hook_fixed_step_rate(::Ctx* c, uint64_t, void*) {
    State& s = st();
    s.fixed_calls.fetch_add(1, std::memory_order_relaxed);
    if (!s.fps_fix.load(std::memory_order_relaxed) || !s.above60.load(std::memory_order_relaxed) || s.holding) return 0;   // #275: see hook_frame_multiplier
    const uint64_t now = c->x[28], prev = c->x[25];
    const double freq = c->v[8].f64[0];
    if (now <= prev || freq <= 0) return 0;
    const double rate = freq / static_cast<double>(now - prev);
    if (rate > 60.0) c->v[0].f32[0] = static_cast<float>(std::min(rate, 480.0));
    return 0;
}

// Follow-camera target tracking above 60 fps (#741, #743):
// 1) 0x7b024 blends the follow camera's 60 Hz follow rates (+0xe4, +0xe8; both 1.0 in the game's tuning) into `rate`, then linearizes the
//    step as clamp(dt * 60 * rate, 0, 1). Above 60 fps that turns instantaneous 1:1 follow (rate = 1.0) into fractional lag (60 / fps).
// 2) 0x7bca0 tests the vertical dead zone on the already-lerped step |out.y - prev.y| < v_dz and snaps to the unlerped boundary
//    target.y -/+ v_dz on exit, jumping by v_dz * (1/alpha - 1) on one frame while gliding or sinking underwater, and caps slow horizontal
//    drift (w5 & 1) to 0.2 units per call rather than per 60 Hz frame.
// 3) 0x7b190's airborne Y catch-up (0x7b608..0x7b6cc) steps by a per-frame fraction s3 with no dt factor ([sp] holds caller 0x78440's d8 = dt).
constexpr float kShortFrameMax = 1.f / 60.f;   // same boundary as hook_frame_multiplier

int hook_cam_follow_rate(::Ctx* c, uint64_t, void*) {
    State& s = st();
    if (!s.fps_fix.load(std::memory_order_relaxed) || !s.above60.load(std::memory_order_relaxed) || s.holding) return 0;
    const float dt = c->v[1].f32[0];
    if (!(dt > 0.f && dt < kShortFrameMax)) return 0;
    const uint64_t cam = c->x[1];
    if (!cam || !guest::ok(cam, 0x149) || rd<uint8_t>(cam + 0x148) != 0) return 0;
    const float k = c->v[0].f32[0];
    const float r0 = rd<float>(cam + 0xe4), r1 = rd<float>(cam + 0xe8);
    const float rate = (k <= 0.f) ? ((r0 - 1.f) * (k + 1.f) + 1.f) : ((r1 - r0) * k + r0);
    float alpha = 0.f;
    if (rate >= 1.f) alpha = 1.f;
    else if (rate > 0.f) alpha = 1.f - std::pow(1.f - rate, dt * 60.f);
    c->v[0] = {};
    c->v[0].f32[0] = alpha;
    return 1;
}

void hook_cam_air_step(::Ctx* c, uint64_t, void*) {
    State& s = st();
    if (!s.fps_fix.load(std::memory_order_relaxed) || !s.above60.load(std::memory_order_relaxed) || s.holding) return;
    if (!guest::ok(c->x[31], sizeof(float))) return;
    const float dt = rd<float>(c->x[31]);
    if (!(dt > 0.f && dt < kShortFrameMax)) return;
    const float r = c->v[3].f32[0];
    if (r > 0.f && r < 1.f) c->v[3].f32[0] = 1.f - std::pow(1.f - r, dt * 60.f);
    if (motion::active()) motion::record(motion::latest_sim(), "aircam ms=%.5f raw=%.6f adjusted=%.6f", dt * 1000.0, r, c->v[3].f32[0]);
}

int hook_cam_deadzone(::Ctx* c, uint64_t, void*) {
    State& s = st();
    if (!s.fps_fix.load(std::memory_order_relaxed) || !s.above60.load(std::memory_order_relaxed) || s.holding) return 0;
    const float dt = c->v[8].f32[0];
    if (!(dt > 0.f && dt < kShortFrameMax)) return 0;
    const float h_dz = c->v[0].f32[0], v_dz = c->v[1].f32[0], alpha = c->v[2].f32[0];
    if (!(h_dz > 0.f) && !(v_dz > 0.f)) return 1;
    const uint64_t out_p = c->x[1], prev_p = c->x[2], des_p = c->x[3];
    if (!guest::ok(out_p, 16) || !guest::ok(prev_p, 16) || !guest::ok(des_p, 16)) return 0;

    const float prev_x = rd<float>(prev_p + 0), prev_y = rd<float>(prev_p + 4), prev_z = rd<float>(prev_p + 8), prev_w = rd<float>(prev_p + 12);
    const float des_x = rd<float>(des_p + 0), des_y = rd<float>(des_p + 4), des_z = rd<float>(des_p + 8), des_w = rd<float>(des_p + 12);
    const float out_y = rd<float>(out_p + 4);

    const float dx = prev_x - des_x, dz = prev_z - des_z;
    constexpr float kEps = 1.1920929e-5f;   // 0x37480000 in 0x7bca0
    float dir_x = dx, dir_z = dz;
    if (!(dx >= -kEps && dx <= kEps && dz >= -kEps && dz <= kEps)) {
        const float inv = 1.f / std::sqrt(dx * dx + dz * dz);
        dir_x = dx * inv;
        dir_z = dz * inv;
    }
    const float dist_xz = std::sqrt(dx * dx + dz * dz);
    const float bound_xz = std::sqrt((h_dz * dir_x) * (h_dz * dir_x) + (h_dz * dir_z) * (h_dz * dir_z));
    float res_x = prev_x, res_z = prev_z, res_w = prev_w;
    if (dist_xz > bound_xz) {
        float excess = dist_xz - bound_xz;
        if (c->x[5] & 1) excess = std::min(excess, 0.2f * (dt * 60.f));
        const float k = (excess / dist_xz) * alpha;
        res_x = prev_x + k * (des_x - prev_x);
        res_z = prev_z + k * (des_z - prev_z);
        res_w = des_w;
    }

    float res_y = out_y;
    if ((c->x[4] & 1) && v_dz > 0.f) {
        const float dy = (alpha > 0.f && out_y != prev_y) ? (des_y - prev_y) : (out_y - prev_y);
        if (std::fabs(dy) < v_dz) {
            res_y = prev_y;
        } else {
            const float bound_y = dy > 0.f ? (des_y - v_dz) : (des_y + v_dz);
            res_y = prev_y + alpha * (bound_y - prev_y);
        }
    }

    if (motion::active())
        motion::record(motion::latest_sim(), "follow prev_y=%.5f target_y=%.5f input_y=%.5f out_y=%.5f zone=%.5f alpha=%.6f",
                       prev_y, des_y, out_y, res_y, v_dz, alpha);
    wr<float>(out_p + 0, res_x);
    wr<float>(out_p + 4, res_y);
    wr<float>(out_p + 8, res_z);
    wr<float>(out_p + 12, res_w);
    return 1;
}

}  // namespace nxrt::games::pkp::play_detail
