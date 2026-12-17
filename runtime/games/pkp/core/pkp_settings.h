// SPDX-License-Identifier: GPL-3.0-or-later
// Game layer: the [pkp] section of the ini (pkp_settings.cpp). Every key is declared once here, with its type, default, range and
// a one-line description; the feature modules read typed values through it instead of naming the key and its default at each read.
// runtime/docs/CONFIG.md's [pkp] table is generated from the table (doc_rows below); the long notes on each key sit under it there.
// NXRT_PKP_<KEY> environment variables win over the ini (nxrt/config.h).
//
// The table is also what a row of the game's own Settings screen is built from (key_row, ui/pkp_options_internal.h): the type and range
// pick the row kind (Off/On or a slider) and `applies` whether the row carries the restart marker. The gameplay mods' keys have rows in its
// Gameplay tab (ui/pkp_options_rows.cpp), saved through the setters below.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "nxrt/setting_doc.h"

namespace nxrt::games::pkp::settings {

inline constexpr const char* kSection = "pkp";   // the game-ini section of every key

enum class Key : uint8_t {
    // play mode (pkp_play.cpp, pkp_render_size.cpp, pkp_render_targets.cpp)
    TallerFov,
    RenderOverride,
    TargetFix,
    SceneViewportFix,
    FrameTimeFix,
    EventHold,
    EventHoldMs,
    MouseCamera,
    GameFrameLimit,
    CameraEveryFrame,
    CameraGraceMs,
    // the over-the-shoulder camera (pkp_shoulder_camera.cpp)
    CameraShoulderSide,
    CameraShoulderHeight,
    // the menu pointer (pkp_menu.cpp) and the prompt icons (pkp_kbm.cpp)
    MenuMouse,
    MenuLog,
    MenuInGame,
    MenuInGameIgnore,
    MenuKeyGuides,
    KbmIcons,
    // touch input (input/pkp_touch.cpp, input/pkp_touch_mode.cpp)
    TouchMode,
    TouchCameraSpeed,
    TouchCameraInvertX,
    TouchCameraInvertY,
    TouchPromptSize,
    // graphics (pkp_quality.cpp, pkp_taa.cpp)
    QualityPreset,
    FogStrength,
    ExposureScaled,
    SceneUpscaler,
    LodDistance,
    QualityProbe,
    GameTaa,
    // gameplay and menus
    LinkInteractEverywhere,
    UuidRepair,
    JumpMomentum,
    JumpMomentumStrength,
    CameraAim,
    CameraAimReach,
    CameraAimDebug,
    InventorySort,
    InventoryAutosort,
    BoxTabs,
    BoxTabPages,
    BigBoxTabs,
    CraftSearch,
    ItemEditor,
    InfiniteBag,
    BagMaxStack,
    BagAllSlots,
    TitleQuit,
    OptionsMenu,
    EventsFile,
    SaveNow,
    OnlinePresence,
    OnlineEvents,
    // a phone's resolution (pkp_render_size.cpp): last, so no other key's number moves
    Resolution,
    DynamicResolutionMode,
    DynamicResolutionHeadroom,
    DynamicResolutionState,
    // the world server (world/pkp_world.cpp): how this launch plays, set by the launcher or the command line, no row in the game's Settings
    WorldMode,
    WorldPort,
    WorldConnect,
    WorldPassword,
    WorldMaxPlayers,
    WorldAutosaveMinutes,
    WorldBackupEvery,
    WorldBackupsKept,
    WorldRelay,
    WorldServerId,
    WorldImportUuid,
    WorldPauseWhenEmpty,
    Count
};

enum class Type : uint8_t { Bool, Int, Double, String };

enum class Applies : uint8_t {
    AtStart,   // read when its feature installs: a change takes effect at the next start
    Live,      // read again while the game runs
};

// Whose value a key is. A player's keys live in the active player's own file when the launcher names one ([play] player_ini, layered
// over the game ini: nxrt/config.h config_load_layer); every other key, and every key when there is none, lives in the game ini.
enum class Scope : uint8_t {
    Pc,       // the PC's: render, performance, diagnostics, launcher-only start switches
    Player,   // the person's: camera, mouse, prompts, gameplay mods, online
};

struct Spec {
    Key key;
    const char* name;             // the ini key ([pkp] <name>)
    Type type;
    double def;                   // Bool (0/1), Int and Double
    const char* def_str;          // String
    double lo, hi;                // Int and Double: values are clamped into [lo, hi]; lo == hi: no range
    const char* choices;          // String: the values it takes, space-separated ("" = free text)
    Applies applies;
    const char* doc;              // one line, for a log or a Settings row's description
    bool optional = false;        // unset means "leave another value in force" (is_set), not the default: documented as unset
    // A gameplay mod: a new way of playing. Its doc row is in the "gameplay" group, from which the launcher's Gameplay settings are built
    // (every row of the group is a launcher row unless `hidden`). A mod's switch is a bool, on by default (the player opts out) unless
    // the repo owner made it `opt_in` (off by default); a release build refuses a switch whose default is not that
    // (PKP_GAMEPLAY_DEFAULTS_CHECK, pkp_settings_table.h). Every switch belongs to one feature of the registry (pkp_game.cpp).
    bool gameplay = false;
    bool opt_in = false;          // a mod switch that is off by default on purpose
    bool hidden = false;          // a mod switch with no launcher row (the ini still takes it)
    Key parent = Key::Count;      // a setting of the mod whose switch this is: the launcher shows it under that switch
    Scope scope = Scope::Pc;      // player(...) in the table; every gameplay row is the player's (gameplay(), under())
};

// The table (pkp_settings_table.cpp, in the pure-data library nxrt_game_pkp_data).
const Spec& spec(Key k);
// Every key as a doc row (nxrt/setting_doc.h): game::Info::settings_doc, from which runtime/docs/CONFIG.md's [pkp] table and
// runtime/docs/pkp_ini_schema.json are generated (runtime/scripts/gen_settings_doc.ps1).
std::vector<setting_doc::Row> doc_rows();
// Whether `[section] key` of the game ini is a Scope::Player row (names in any case): game::Info::player_key. With a player's file
// loaded such a key is read from that file alone (nxrt/config.h config_set_layer_owner).
bool player_key(const char* section, const char* key);

// The value in force: env, then the player's file (a Scope::Player key with one loaded reads nothing from the ini), then the ini, then
// the default; Int and Double clamped to the range. A read through the wrong getter for the
// key's type is a programming error (logged once, the default returned).
bool get_bool(Key k);
int64_t get_int(Key k);
double get_double(Key k);
std::string get_str(Key k);
// Set by the env or the ini (a key whose absence means "leave the game's / another page's value": quality_preset, lod_distance).
bool is_set(Key k);

// Saving a value (the game's own Settings screen, pkp_options.cpp): a Scope::Player key goes to the player's file when one is loaded
// (config_layer_store); any other key, and every key without one, to the [pkp] line of the game ini (game::Info::game_ini, in the game
// folder), changed in place (nxrt/ini_edit.h). The value is in force for the getters at once (the layer, or config_set), so an
// Applies::Live key takes effect without a restart. Int and Double are clamped to the key's range; a String with choices takes only one of them. An
// NXRT_PKP_<KEY> environment variable still wins on read. False when the setter does not match the key's type, the string is not one
// of the choices, or the file could not be written (the value is then in force until the game closes; the reason is logged).
bool set_bool(Key k, bool v);
bool set_int(Key k, int64_t v);
bool set_double(Key k, double v);
bool set_str(Key k, const std::string& v);
// Any thread: moves at every set_* that put a value in force (saved or not; one relaxed load, so a reader of a Live key notices a
// change without reading the key every frame).
uint32_t generation();

}  // namespace nxrt::games::pkp::settings
