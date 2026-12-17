// SPDX-License-Identifier: GPL-3.0-or-later
// Game layer: the table of [pkp] keys (pkp_settings.h). A header of constexpr data, so the feature registry (pkp_game.cpp) can check
// at compile time that every gameplay mod switch belongs to a feature and every mod feature names its switches. spec() and the doc rows
// are in pkp_settings_table.cpp (nxrt_game_pkp_data, which the docs generator reads without the runtime), the getters in
// pkp_settings.cpp. Defaults and ranges are the ones each module used before the table.
#pragma once
#include <cstddef>
#include <cstdint>

#include "core/pkp_settings.h"

namespace nxrt::games::pkp::settings {

namespace table {

using enum Key;
using enum Type;
using enum Applies;
using enum Scope;

constexpr Spec b(Key k, const char* name, bool def, const char* doc) { return {k, name, Bool, def ? 1.0 : 0.0, "", 0, 0, "", AtStart, doc}; }
constexpr Spec i(Key k, const char* name, int64_t def, int64_t lo, int64_t hi, const char* doc) {
    return {k, name, Int, static_cast<double>(def), "", static_cast<double>(lo), static_cast<double>(hi), "", AtStart, doc};
}
constexpr Spec d(Key k, const char* name, double def, double lo, double hi, const char* doc) { return {k, name, Double, def, "", lo, hi, "", AtStart, doc}; }
constexpr Spec s(Key k, const char* name, const char* def, const char* choices, const char* doc) { return {k, name, String, 0, def, 0, 0, choices, AtStart, doc}; }
// A setting read again while the game runs: a change takes effect at once (Applies::Live).
constexpr Spec live(Spec sp) {
    sp.applies = Live;
    return sp;
}
// Unset leaves another value in force (the getter's default is then never used): see Spec::optional.
constexpr Spec unset_by_default(Spec sp) {
    sp.optional = true;
    return sp;
}
// The player's key (Spec::scope): in the active player's own file when there is one. Unmarked keys are the PC's.
constexpr Spec player(Spec sp) {
    sp.scope = Player;
    return sp;
}
// A gameplay mod's switch (Spec::gameplay): a bool, on by default, the player opts out. The launcher shows it in Settings > Gameplay.
// A mod is the player's choice, so its switch and settings are player keys (a new player starts with every extra at its default, 6.1).
constexpr Spec gameplay(Spec sp) {
    sp.gameplay = true;
    sp.scope = Player;
    return sp;
}
// With gameplay(): a mod the repo owner made optional, off by default (the player opts in).
constexpr Spec opt_in(Spec sp) {
    sp.opt_in = true;
    return sp;
}
// With gameplay(): no launcher row (the ini still takes it).
constexpr Spec hidden(Spec sp) {
    sp.hidden = true;
    return sp;
}
// A setting of the mod switched by `parent`: in the gameplay group, shown under that switch in the launcher.
constexpr Spec under(Key parent, Spec sp) {
    sp.gameplay = true;
    sp.parent = parent;
    sp.scope = Player;
    return sp;
}

// touch_mode's default: auto on Android (the screen is the phone's main input), off on a desktop PC (a PC install with no saved
// touch_mode keeps the mouse as before). The docs are generated on a desktop PC, so they show off.
#if defined(__ANDROID__)
inline constexpr const char* kTouchModeDefault = "auto";
#else
inline constexpr const char* kTouchModeDefault = "off";
#endif

// In Key order (checked below). Every key is read once, when its feature installs.
inline constexpr Spec kSpecs[] = {
    b(TallerFov, "taller_fov", true, "Screens taller than 16:9: the taller view through the camera's FOV and aspect (off: 16:9 with bars)."),
    b(RenderOverride, "render_override", true, "Render the scene at the chosen internal size instead of the game's 1920x1080 layout."),
    s(TargetFix, "target_fix", "screen", "off screen all", "Render targets made at a literal 1920x1080 follow the render size: screen-relative ones, all, or none."),
    b(SceneViewportFix, "scene_viewport_fix", true, "Keep the 3D scene's viewport whole when it renders below its targets' size."),
    b(FrameTimeFix, "frame_time_fix", true, "Above 60 fps, the game's 60 Hz steps run at the right speed."),
    b(EventHold, "event_hold", true, "With frame_time_fix: use 60 Hz steps at startup and during scripted scenes."),
    i(EventHoldMs, "event_hold_ms", 1500, 0, 10000, "How long the event hold stays after free play resumes, in ms."),
    player(b(MouseCamera, "mouse_camera", true, "Turn the follow camera with the raw mouse.")),
    b(GameFrameLimit, "game_frame_limit", false, "Keep the game's own 60 Hz frame wait."),
    b(CameraEveryFrame, "camera_every_frame", true, "Place the camera every rendered frame instead of on the game's 120 Hz tick."),
    i(CameraGraceMs, "camera_grace_ms", 250, 0, 5000, "How long after the camera's turn branch last ran the mouse still turns the camera, in ms."),
    player(live(d(CameraShoulderSide, "camera_shoulder_side", 0.0, -2.0, 2.0,
                  "Over-the-shoulder camera: how far the view is moved to the side of the character, in blocks (positive: to the right, 0: the game's own camera)."))),
    player(live(d(CameraShoulderHeight, "camera_shoulder_height", 0.0, -1.0, 2.0,
                  "Over-the-shoulder camera: how far the view is moved up, in blocks (positive: up, 0: the game's own camera)."))),
    player(b(MenuMouse, "menu_mouse", true, "The mouse pointer in the game's menus.")),
    i(MenuLog, "menu_log", 1, 0, 0, "Menu logging: 0 off, 1 what the pointer does (and the sort's and search's lists), 2 more detail, 3 the layout chain once a second."),
    player(b(MenuInGame, "menu_in_game", true, "Hovering directly selects mapped entries in menus opened during play; clicking activates them.")),
    s(MenuInGameIgnore, "menu_in_game_ignore", "", "", "Layouts (id/sub ...) never treated as an in-game menu."),
    s(MenuKeyGuides, "menu_key_guides", "881468973=btn_minus", "", "Key guide layouts a click sends a button for (id=action ...)."),   // gitleaks:allow (a layout id)
    player(b(KbmIcons, "kbm_icons", true, "Keyboard and mouse icons in the game's button prompts.")),
    // PC scope on purpose: the Android app writes these keys straight into pkp.ini; a player-scope key would be shadowed by a player file.
    live(s(TouchMode, "touch_mode", kTouchModeDefault, "auto hybrid full off",
           "Touch screen: auto (touch for menus and buttons while a controller or the on-screen pad is in use, full touch without one), hybrid, full or off (force that mode). Unset: auto on Android, off on a desktop PC.")),
    live(i(TouchCameraSpeed, "touch_camera_speed", 200, 10, 300, "Touch screen: how fast a drag on the world turns the camera, in percent.")),
    live(b(TouchCameraInvertX, "touch_camera_invert_x", false, "Touch screen: a drag to the left turns the camera right.")),
    live(b(TouchCameraInvertY, "touch_camera_invert_y", false, "Touch screen: a drag up tilts the camera down.")),
    live(i(TouchPromptSize, "touch_prompt_size", 150, 100, 200, "Touch screen: how large the button prompts are drawn, in percent.")),
    unset_by_default(s(QualityPreset, "quality_preset", "switch2", "switch2 high ultra steamdeck legion_go_s laptop desktop",
                       "When set, the graphics preset (wins over the F1 page's).")),
    d(FogStrength, "fog_strength", 1.0, 0.0, 1.5, "Multiplier on the height fog's amount."),
    b(ExposureScaled, "exposure_scaled", true, "The exposure histogram measures the scene at the size it is rendered (off: the full 1080p layout, slower, same brightness)."),
    live(i(SceneUpscaler, "scene_upscaler", 0, 0, 2, "On a phone, the upscaler of the 3D picture: 0 off, 1 SGSR, 2 bicubic (with [gfx] ui_native the menus stay sharp).")),
    d(LodDistance, "lod_distance", 1.0, 0.25, 8.0, "When set, multiplier on the distance where placed objects switch to their low-detail model."),
    b(QualityProbe, "quality_probe", false, "Log what the quality hooks see (diagnostics)."),
    i(GameTaa, "game_taa", 0, 0, 2, "Experimental: 1 turns on the engine's camera TAA jitter, 2 also its TemporalAA3 pass switch (0: the game's)."),
    player(b(LinkInteractEverywhere, "link_interact_everywhere", false, "Experimental: Link Play visitors can interact outside Palette Town.")),
    b(UuidRepair, "uuid_repair", true, "At start, give a save with the player UUID earlier builds shared a UUID of its own."),
    gameplay(b(JumpMomentum, "jump_momentum", true, "A running jump keeps the running speed in the air.")),
    player(d(JumpMomentumStrength, "jump_momentum_strength", 1.0, 0.0, 1.0, "With jump_momentum: how much of the extra running speed is kept.")),
    gameplay(b(CameraAim, "camera_aim", true, "Abilities and tools aim where the camera looks instead of where the character faces.")),
    under(CameraAim, i(CameraAimReach, "camera_aim_reach", 0, 0, 4, "With camera_aim: extra cells of reach (0: the game's own range).")),
    live(b(CameraAimDebug, "camera_aim_debug", false, "Draw camera aim's ray, the cells it tested and the cell it picked (debugging).")),
    gameplay(b(InventorySort, "inventory_sort", true, "A click on Hold to Sort in the bag and the container screens sorts at once (the game's own sort, as holding X).")),
    under(InventorySort, b(InventoryAutosort, "inventory_autosort", false, "Sort the bag each time the bag or a container screen opens.")),
    opt_in(gameplay(b(BoxTabs, "box_tabs", false, "Extra pages for standard storage boxes and extra tabs for big storage boxes. L and R switch pages. Each standard page uses one of 271 standard box spots (20 slots each). Each big box tab uses one of 256 big box spots (60 slots each). About the first 22 standard boxes and 42 big boxes placed get every extra. Later boxes get fewer or none. Off during Link Play. Items stay saved."))),
    under(BoxTabs, i(BoxTabPages, "box_tab_pages", 4, 2, 12, "With box_tabs: pages per standard storage box, including its first page (a page past this that holds items still shows).")),
    under(BoxTabs, i(BigBoxTabs, "big_box_tabs", 4, 1, 6, "Tabs per big storage box, including the box itself. At 1, only the box's 3 pages (60 slots) are enabled. At 6, up to 18 pages (360 slots) are enabled. L and R move between tabs at page boundaries. Each tab uses one of the island's 256 big box spots (60 slots each), so about the first 42 big boxes placed get every tab and later boxes get fewer or none. A tab with items stays available if you lower this. Extra tabs are off during Link Play. Items stay saved.")),
    opt_in(gameplay(b(CraftSearch, "craft_search", false, "A Search button in the crafting screen's key guide."))),
    opt_in(gameplay(b(ItemEditor, "item_editor", false, "Experimental: an Items tab in the game's Settings screen that changes the count of a stack in the bag."))),
    gameplay(b(InfiniteBag, "infinite_bag", true, "Bigger bag: stacks in the bag hold up to bag_max_stack and, with bag_all_slots, all 120 bag slots are open. Off during Link Play (the game's own rules). Nothing extra is written to the save: switched off, the game's own max stack and bag size apply again (stacks already bigger keep their count).")),
    under(InfiniteBag, i(BagMaxStack, "bag_max_stack", 255, 0, 255, "With infinite_bag: the most items of one kind a stack holds, up to 255 (a slot's count is one byte). Never below the game's own max stack or the largest stack already in the bag; 0 is the game's own.")),
    under(InfiniteBag, b(BagAllSlots, "bag_all_slots", true, "With infinite_bag: all 120 bag slots are open without the bag upgrades (the upgrades you bought stay saved).")),
    hidden(gameplay(b(TitleQuit, "title_quit", true, "A Quit Game key guide on the title screen."))),
    b(OptionsMenu, "options_menu", true, "The PC settings as tabs and rows of the game's own Settings screen."),
    s(EventsFile, "events_file", "pokopia_events.tsv", "", "The Events tab's list: one event per line, start date, end date and name, separated by tabs. No file: the built-in list of the game's events."),
    gameplay(b(SaveNow, "save_now", true, "The pause menu's Save prompt and the quick-save key write the save and keep the player in the world.")),
    // Not read by the runtime: the launcher reads it while the game runs, so the Online tab of the game's Settings and the launcher share it.
    player(live(b(OnlinePresence, "online_presence", false, "Launcher only (online.rs): while the game runs, tell the Recompia online server that this player is online, with the launcher's online name, version, Windows or Linux and the creatures-at-home count. Sends data off the PC, so off by default."))),
    // Read by the network services at start (game::Info::report_online, pkp_game.cpp). On by default so events that need a connection
    // start on their date; online services other than the clock and nifm answers still fail.
    player(b(OnlineEvents, "online_events", true, "The game is told it has an internet connection, so events that need one the first time (Apples to Applin) can start. Nothing is sent: online services still fail.")),
    live(i(Resolution, "resolution", 0, 0, 100, "On a phone, the 3D picture's resolution in percent of the screen per side, 15 to 100 (0: worked out once from [display] render_scale and [upscale] scene_scale, the keys before it).")),
    live(s(DynamicResolutionMode, "dynamic_resolution_mode", "gpu", "gpu thermal", "On a phone with Dynamic Resolution: gpu follows the GPU's time per frame; thermal also caps the resolution by the phone's thermal headroom (dynamic_resolution_headroom, same section), so the GPU can run at lower clocks before the phone throttles.")),
    live(d(DynamicResolutionHeadroom, "dynamic_resolution_headroom", 0.85, 0.5, 0.95, "With dynamic_resolution_mode = thermal: the thermal headroom to hold (1.0 = the severe throttling status; about 0.033 per degree C); the device's light-throttling threshold minus 0.03 when lower.")),
    live(s(DynamicResolutionState, "dynamic_resolution_state", "", "", "Written by a phone's Dynamic Resolution: what it learned (the settled percent, its floor, the thermal cap) for one screen, mode, Resolution, upscaler and frame cap, so the next start begins there. Cleared by deleting it.")),
    // World server: how one launch plays, like coop above: written by the launcher (NXRT_PKP_WORLD_MODE, ...) or the command line
    // (pkp --world-server, --connect <address>), never by a Settings row (it cannot change while the game runs). Not a gameplay mod.
    s(WorldMode, "world_mode", "off", "off server client", "Launch mode: off plays the game alone, server runs this game as the world server (with [boot] gfx = null: no window), client joins the server at world_connect."),
    i(WorldPort, "world_port", 47620, 1, 65535, "With world_mode = server: the UDP port the world server listens on (clients use it when world_connect names no port)."),
    s(WorldConnect, "world_connect", "", "", "With world_mode = client: the world server's address, host or IPv4 with an optional :port."),
    s(WorldPassword, "world_password", "", "", "With world_mode: the server's password (server: empty lets anyone join; client: the one sent at join)."),
    i(WorldMaxPlayers, "world_max_players", 4, 1, 4, "With world_mode = server: how many players may be connected at once."),
    i(WorldAutosaveMinutes, "world_autosave_minutes", 10, 0, 1440, "With world_mode = server: minutes between automatic world saves (0: off)."),
    i(WorldBackupEvery, "world_backup_every", 6, 0, 1000, "With world_mode = server: keep a backup of the world folder every N autosaves (0: manual backup only)."),
    i(WorldBackupsKept, "world_backups_kept", 10, 1, 1000, "With world_mode = server: how many world backups to keep under world-server/backups (oldest deleted first)."),
    s(WorldRelay, "world_relay", "", "", "With world_mode: optional UDP relay address (host[:port], default port 47621) for NAT traversal."),
    s(WorldServerId, "world_server_id", "", "", "With world_relay: server id on the relay (1..32 ASCII letters, digits, '-' or '_')."),
    s(WorldImportUuid, "world_import_uuid", "", "", "With world_mode = server: 32-hex player UUID that receives the imported single-player save's bag, money and friendships on first boot (empty: read from the save)."),
    b(WorldPauseWhenEmpty, "world_pause_when_empty", false, "With world_mode = server: freeze the world clock, creature AI, and real-time catch-up while zero players are connected. The world date then lags real time permanently by the total time spent paused.")
};
static_assert(sizeof(kSpecs) / sizeof(kSpecs[0]) == static_cast<size_t>(Count), "one Spec per Key");

// Keys of older builds, read and ignored without a warning (an old pkp.ini keeps loading); the launcher never writes them.
inline constexpr const char* kRetired[] = {
    "link_story_coop",   // Story co-op (every player's own story), retired
    "coop",              // Co-op v2, replaced by World Server
    "coop_role",         // Co-op v2, replaced by World Server
    "coop_group",        // Co-op v2, replaced by World Server
    "coop_member",       // Co-op v2, replaced by World Server
    "coop_members",      // Co-op v2 launch roster, retired
    "native_touch",      // native touch on / off, replaced by touch_mode; never shipped
    "pokemon_cap_50",    // More creatures in town, retired: game update 3.0.0 raises the town limit itself
    "pokemon_cap_limit", // its number of creatures, retired with it
};

constexpr bool in_key_order() {
    for (size_t n = 0; n < static_cast<size_t>(Count); ++n)
        if (static_cast<size_t>(kSpecs[n].key) != n) return false;
    return true;
}
static_assert(in_key_order(), "kSpecs in Key order");

constexpr const Spec& at(Key k) { return kSpecs[static_cast<size_t>(k)]; }

// A mod's switch: a gameplay row that is not the setting of another switch.
constexpr bool is_switch(Key k) { return k < Count && at(k).gameplay && at(k).parent == Count; }

// The mod markers fit together: a switch is a bool whose default matches opt_in; opt_in and hidden only on a switch; a mod setting's
// parent is a switch (never itself a setting, never hidden: the launcher shows the setting under it).
constexpr bool mods_ok() {
    for (const Spec& sp : kSpecs) {
        if (!sp.gameplay) {
            if (sp.opt_in || sp.hidden || sp.parent != Count) return false;
        } else if (sp.parent == Count) {
            if (sp.type != Bool || (sp.opt_in && sp.def != 0)) return false;
        } else {
            if (sp.opt_in || sp.hidden || !is_switch(sp.parent) || at(sp.parent).hidden) return false;
        }
    }
    return true;
}
static_assert(mods_ok(), "[pkp] gameplay markers: a switch is a bool (opt_in: default off), a setting's parent is a shown switch");

// Every gameplay row is a player key: a mod switch left in the shared game ini would become every player's default (an extra switched off
// included), and a new player must start with every extra at its table default.
constexpr bool mods_are_players() {
    for (const Spec& sp : kSpecs)
        if (sp.gameplay && sp.scope != Player) return false;
    return true;
}
static_assert(mods_are_players(), "[pkp] a gameplay row is a player key (scope Player)");

// Release check (PKP_GAMEPLAY_DEFAULTS_CHECK, pkp_settings_table.cpp): every switch the repo owner did not make opt_in defaults on.
constexpr bool switches_default_on() {
    for (const Spec& sp : kSpecs)
        if (sp.gameplay && sp.parent == Count && !sp.opt_in && sp.def == 0) return false;
    return true;
}

}  // namespace table

}  // namespace nxrt::games::pkp::settings
