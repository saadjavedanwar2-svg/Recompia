// SPDX-License-Identifier: GPL-3.0-or-later
// Bigger bag: [pkp] infinite_bag (switch), bag_max_stack, bag_all_slots.
//
// Two of the game's getters answer for every bag rule, so the mod is two entry hooks and no write to the save:
//  * layout::kMaxStack () -> u16, the one max stack of every item. The game's merge on pick-up, its sort (0x71005b3420), the storage
//    box moves and our own box tabs and item editor all ask it. The hook answers max(the game's own, bag_max_stack).
//  * layout::kBagCapacity () -> u8, the bag slots unlocked. The hook answers layout::kBagSlots (120) with bag_all_slots. The saved
//    upgrade level is not touched: switching the mod off gives the game's own capacity back.
//
// Why not past 255 (and why the guard):
//  * A bag slot's count is a u8 at +0xc (pkp_items.h, measured on 2.0.1a and the same on 3.0.0; items::kCountMask), the whole-bag copies
//    move that byte, the held item keeps a u16 but writes it back into the u8, and the co-op world protocol's BagSlot::count is a u8. A
//    stack past 255 cannot be stored, so bag_max_stack's range ends at kCountMax and the hook never answers more.
//  * Nothing is answered until the guard has passed, on the game thread once a save is loaded: the offline bag is kBagSlots slots that
//    all hold the slot vtable (the layout this file relies on), the game's own max stack is 1..kCountMax and its capacity is
//    1..kBagSlots. The game's own values are read by calling the getters while the hooks still pass through. A guard that fails is
//    logged with its reason and the hooks stay pass-through for the session.
//  * Link Play: the host's request checks read the visitor's bag mirror with the host's own rules (layout::kBagMirror), so both hooks
//    pass through while a session is open (kIsOnline, sampled once a frame on the game thread) and the game's own values apply.
//
// Not verified statically (a re-lift and an in-game run settle them; the checklist is in the PR): that every max stack check goes
// through 0x2d1e0c (an inlined 99 elsewhere only stops a merge early, it cannot overfill), that the add and merge paths compute
// count + n in a 32-bit register before the store (a byte add would wrap past 255), and that the bag screen sizes its pages by
// 0x317ac8. The log lines below name each value so a tester log answers them.
#include "ui/pkp_inf_bag.h"

#include <algorithm>
#include <atomic>
#include <cinttypes>
#include <cstdio>

#include "core/pkp_guest.h"
#include "core/pkp_items.h"
#include "core/pkp_layout.h"
#include "core/pkp_settings.h"
#include "nxrt/log.h"

namespace nxrt::games::pkp {
namespace {

constexpr const char* kTag = "pkp";

using guest::call;
using guest::ok;
using guest::rd;

// The largest count a bag slot holds: the width of its count field.
constexpr uint32_t kCountMax = static_cast<uint32_t>(items::kCountMask >> 32);
static_assert(kCountMax == 0xff, "a bag slot's count is a u8 (pkp_items.h): bag_max_stack's range and the guard rely on it");
static_assert(layout::kBagSlots <= 0xff, "the capacity getter answers a u8");

constexpr int kGuardEvery = 30;   // frames between guard attempts while no save is loaded (cheap: 120 qword reads)

struct State {
    uint64_t base = 0;
    bool on = false;
    uint32_t want_stack = 0;    // bag_max_stack (0: the game's own)
    bool all_slots = false;     // bag_all_slots
    // Set on the game thread by the guard; read by the hooks on any guest thread.
    std::atomic<bool> armed{false};
    std::atomic<bool> online{false};
    std::atomic<uint32_t> stack_answer{0};   // what kMaxStack answers once armed
    bool given_up = false;
    int wait = 0;
    uint32_t native_stack = 0, native_capacity = 0;
    const char* last_refusal = nullptr;
    std::atomic<uint64_t> stack_calls{0}, capacity_calls{0};
    bool was_online = false;
} g;

int hook_max_stack(::Ctx* c, uint64_t, void*) {
    if (!g.armed.load(std::memory_order_acquire) || g.online.load(std::memory_order_relaxed)) return 0;   // the game's own
    c->x[0] = g.stack_answer.load(std::memory_order_relaxed);
    g.stack_calls.fetch_add(1, std::memory_order_relaxed);
    return 1;   // handled: a leaf getter with no arguments, x0 is its whole result
}

int hook_capacity(::Ctx* c, uint64_t, void*) {
    if (!g.armed.load(std::memory_order_acquire) || g.online.load(std::memory_order_relaxed)) return 0;
    c->x[0] = layout::kBagSlots;
    g.capacity_calls.fetch_add(1, std::memory_order_relaxed);
    return 1;
}

// The offline bag's slots when they hold the layout this file relies on, else 0 and the reason.
uint64_t bag_checked(const char** why) {
    const uint64_t save = rd<uint64_t>(g.base + layout::kSaveRoot);
    const uint64_t arr = save ? save + layout::kSaveCommon + layout::kBagOffline : 0;
    if (!arr || !ok(arr, layout::kBagSlots * items::kSlotSize)) return *why = "no save loaded", 0;
    for (uint32_t i = 0; i < layout::kBagSlots; ++i)
        if (rd<uint64_t>(arr + i * items::kSlotSize) != g.base + layout::kItemSlotVtable) return *why = "a bag slot without the slot vtable", 0;
    return arr;
}

void refuse(const char* why, bool final) {
    if (why != g.last_refusal) NXLOG_I(kTag, "bigger bag: waiting: %s", why);
    g.last_refusal = why;
    if (!final) return;
    g.given_up = true;
    NXLOG_W(kTag, "bigger bag: off for this session (%s); the game's own max stack and bag slots apply", why);
}

// The game thread, once a frame: samples Link Play and runs the guard until it has passed or failed.
void game_frame(::Ctx* c) {
    if (!g.on) return;
    const bool online = call(c, g.base + layout::kIsOnline, 0) & 1;
    g.online.store(online, std::memory_order_relaxed);
    if (online != g.was_online) {
        NXLOG_I(kTag, "bigger bag: Link Play %s: %s", online ? "opened" : "closed",
                online ? "the game's own max stack and bag slots" : "bigger bag again");
        g.was_online = online;
    }
    if (g.armed.load(std::memory_order_relaxed) || g.given_up || online) return;
    if (g.wait > 0) {
        --g.wait;
        return;
    }
    g.wait = kGuardEvery;
    const char* why = nullptr;
    const uint64_t arr = bag_checked(&why);
    if (!arr) return refuse(why, false);
    // Not armed: both hooks pass through, so these are the game's own answers.
    g.native_stack = static_cast<uint32_t>(call(c, g.base + layout::kMaxStack, 0) & 0xffff);
    g.native_capacity = static_cast<uint32_t>(call(c, g.base + layout::kBagCapacity, 0) & 0xff);
    if (g.native_stack == 0 || g.native_stack > kCountMax) return refuse("the game's max stack is outside 1..255 (another build?)", true);
    if (g.native_capacity == 0 || g.native_capacity > layout::kBagSlots) return refuse("the game's bag capacity is outside 1..120", true);
    // The largest stack already in the bag: never below it, so no stack the player holds is ever over the answer.
    uint32_t largest = 0;
    for (uint32_t i = 0; i < layout::kBagSlots; ++i) {
        const uint64_t p = rd<uint64_t>(arr + i * items::kSlotSize + items::kSlotPayload);
        if (items::id_of(p)) largest = std::max(largest, items::count_of(p));
    }
    const uint32_t answer = std::clamp(std::max({g.want_stack, g.native_stack, largest}), uint32_t{1}, kCountMax);
    g.stack_answer.store(answer, std::memory_order_relaxed);
    g.armed.store(true, std::memory_order_release);
    NXLOG_I(kTag,
            "bigger bag: on: max stack %u (game %u, bag_max_stack %u, largest stack in the bag %u), bag slots %u (game %u, bag_all_slots %d)",
            answer, g.native_stack, g.want_stack, largest, g.all_slots ? layout::kBagSlots : g.native_capacity, g.native_capacity,
            g.all_slots ? 1 : 0);
}

void install(const FeatureInstall& in) {
    g.base = in.base;
    g.on = settings::get_bool(settings::Key::InfiniteBag);
    if (!g.on) return;
    g.want_stack = static_cast<uint32_t>(std::clamp<int64_t>(settings::get_int(settings::Key::BagMaxStack), 0, kCountMax));
    g.all_slots = settings::get_bool(settings::Key::BagAllSlots);
    in.hooks.add_entry(in.base + layout::kMaxStack, &hook_max_stack);
    if (g.all_slots) in.hooks.add_entry(in.base + layout::kBagCapacity, &hook_capacity);
    NXLOG_I(kTag, "bigger bag: installed (bag_max_stack %u, bag_all_slots %d); armed once a save is loaded", g.want_stack, g.all_slots ? 1 : 0);
}

void remove() {   // the registry has removed both hooks
    g.armed.store(false);
    g.online.store(false);
    g.stack_answer.store(0);
    g.given_up = false;
    g.was_online = false;
    g.wait = 0;
    g.last_refusal = nullptr;
    g.on = false;
}

void status_text(char* buf, size_t n) {
    if (!g.on) return;
    std::snprintf(buf, n, "bag %s stack %u/%u cap %u calls %" PRIu64 "/%" PRIu64, g.armed.load() ? (g.online.load() ? "online" : "on") : "wait",
                  g.stack_answer.load(), g.native_stack, g.native_capacity, g.stack_calls.load(), g.capacity_calls.load());
}

}  // namespace

const Feature kInfBagFeature = {.name = "inf_bag", .install = &install, .remove = &remove, .game_frame = &game_frame, .status_text = &status_text};

}  // namespace nxrt::games::pkp
