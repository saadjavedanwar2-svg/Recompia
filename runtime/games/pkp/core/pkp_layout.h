// SPDX-License-Identifier: GPL-3.0-or-later
// Game layer (main 2.0.1a): game globals, struct offsets and functions that more than one hook file uses. Main-image values are
// offsets from main's base; struct values are offsets into the object named in the group. A value one file alone uses stays in that file.
#pragma once
#include <cstddef>
#include <cstdint>

#include "core/pkp_game_version.h"

namespace nxrt::games::pkp::layout {

// ---- globals in main (qword pointers) ----
constexpr uint64_t kPlayerManager = M(0x36e3e70);   // the player manager (26344 bytes, made in 0x71000ae380)
constexpr uint64_t kManagerPlayer = V300(0x38ull, 0x30ull);   // player manager: the local player's character (+8 the second one)
constexpr uint64_t kManagerPlayers = 4;          // player manager + kManagerPlayer + 8 * i: the session's player characters
constexpr uint64_t kPlayerMemberIndex = V300(0x6868ull, 0x5a38ull);  // player character + : u8 its member index (its session slot)
constexpr uint64_t kSaveRoot = M(0x36e3e78);        // the save data (the save/options block)
constexpr uint64_t kSaveStory = V300(0x4aeba0ull, 0x4a26a0ull);       // save root: m_story, the story quest history (the story quest history)
constexpr uint8_t kQuestDone = 4;                // m_story: a quest's state byte once it is completed
// save root: the areas' progress (coop-v2 ENVIRONMENT-RE 3, AREA-GATE-RE; m_lastGate and m_playSkitInGateNum are likely, from
// save_fields.tsv). The getter 0x58042c(stage) reads the mirror on a visitor (0x376c4) and the Cloud Island byte for its stage; the
// setter is 0x5804ec(stage, level). Gates: setter 0x5c059c(id) sets bit 0 of history+id, but writes nothing while a session is open
// (0x207b0); getter 0x5c0504(id) reads the visitor mirror on a visitor, else the history.
constexpr uint64_t kSaveAreaLevel = V300(0x75f34cull, 0x741494ull);         // u8[32] m_developmentLevel by stage (this save's own)
constexpr uint64_t kSaveAreaLevelMax = V300(0x75f36cull, 0x7414b4ull);      // u8[32] m_maxDevelopmentLevel by stage
constexpr uint64_t kSaveAreaLevelMirror = V300(0x16f4cc4ull, 0x1718490ull);  // u8[32] the host's levels as a visitor sees them
constexpr uint64_t kSaveCloudLevel = V300(0x1003970ull, 0xfd84a7ull);        // u8 Cloud Island's level
constexpr uint8_t kCloudStage = 0x11;
constexpr size_t kAreaStages = 32;
constexpr uint64_t kLevelOf = M(0x5e75c0);             // (stage) -> u8 the Environment Level the game reads here
// GM + this: the stage-change record (u32 phase, 0xffffffff idle; a filer files only from phase 5 up). Active while the phase is below 5.
constexpr uint64_t kStageRecord = V300(0x43c3e0ull, 0x3bb600ull);
constexpr uint32_t kStageRecordReady = 5;
// The PC's object (class vtable main + this): +0x4c a press waits to open, +0x4e its menu is open. Slot 48, 0x7d5b04(obj), is its cancel.
constexpr uint64_t kPcClass = M(0x33d85e8), kPcCancel = M(0x865610);
constexpr uint64_t kPcPending = 0x4c, kPcMenuOpen = 0x4e;
constexpr size_t kGateHistoryBytes = 32;
constexpr uint64_t kSaveLastGate = V300(0x1400f21ull, 0x13d3a59ull);         // u8 STGDAT m_lastGate (the current stage's)
constexpr uint64_t kSaveSkitInGate = V300(0x75f7b9ull, 0x7416d1ull);        // u8 m_playSkitInGateNum
constexpr uint64_t kSaveTrainerLevel = V300(0x4b0d04ull, 0x4a4400ull);      // u8 m_trainerLevel (the rank a gate asks for; own save, a co-op group record field)
constexpr uint64_t kSaveCleanCount = V300(0x4b0d05ull, 0x4a4401ull);        // u8 the sludge cleanings counted (1..99; unique request type 0x2c reads it)
constexpr uint64_t kSaveStoryFlags = V300(0x4aebccull, 0x4a26c8ull);      // u8[4] m_storyCtrlFlag: flag n (1..20) is bit n & 7 of byte n >> 3
constexpr size_t kStoryFlagBytes = 4;
constexpr uint32_t kStoryFlagMax = 20;
// The home record per character index (0x20 bytes: +8 u8 its kind 1..3, +0xc u8 its stage); a visitor reads the copy of the host's.
constexpr uint64_t kSaveHome = 0x8b860, kSaveHomeMirror = V300(0x151e738ull, 0x154e468ull), kHomeSize = 0x20, kHomeKind = 8, kHomeStage = 0xc;
constexpr uint32_t kHomeCount = 0x41a;
// A creature's friend record, through its component (a resident's part + 0x2ca0; a talk target with none has the stand-in).
constexpr uint64_t kNoComponent = M(0x36ead48);     // main + : the stand-in component
constexpr uint64_t kHasParents = M(0x2ac364);       // (comp) -> bit 0: its record (as this process selects it) has a parents user id
constexpr uint64_t kCloudIsland = M(0x80a390);      // () -> bit 0: the stage is Cloud Island
constexpr uint64_t kGameState = M(0x36e3c50);     // the game state (stage, session)
constexpr uint64_t kStateStage = V300(0x30ull, 0x18ull);           // game state: u8, the stage the player is in
constexpr uint64_t kStateSession = V300(0xb0ull, 0x90ull);       // game state: u8 Link Play session bits (kSession*); 0 offline
constexpr uint64_t kStateOwnBag = 0x11;          // game state: u8, bit 0 set: the bag selectors 0x2ecc04 / 0x2e70e0 take the offline bag
                                                 // even in a visit (coop-v2 P0-RE 0x2e70e0)
constexpr uint8_t kSessionOnline = 0x01, kSessionHost = 0x02, kSessionVisitor = 0x04;
constexpr uint64_t kInputMgr = M(0x36e3c58);        // the input manager
constexpr uint64_t kTables = M(0x36e3e38);          // the data-table manager (the sprite sheet lookups read it too)
constexpr uint64_t kUiMgr = M(0x3732808);           // the UI manager (UI resource manager: holds the loaded sprite sheets and the layout pools)
constexpr uint64_t kLanguage = M(0x3852570);        // -> u32 language 0..8
constexpr uint64_t kWorld = M(0x3671fd8);         // the world ([GOT 0x3483b10] points here)
// world: -> the chunk map, u16[64*64], the chunk slot of each 32 x 32 column at (x >> 5) + (z >> 5) * 64 (256 or more: none), and
// -> the cells, kChunkBytes per slot, 3 bytes per cell at (y << 10) | ((z & 31) << 5) | (x & 31), block id = u16 & 0x7ff
constexpr uint64_t kWorldChunkMap = 0x6000030, kWorldCells = 0x6000018;
constexpr uint64_t kChunkBytes = 0x60000;
constexpr uint32_t kChunkSlots = 256, kChunkColumns = 64 * 64;
constexpr uint64_t kWorldRequests = V300(0x923db98ull, 0x9218378ull);   // world: Link Play's request queue, u16 q[0..4] (visitor: q[0] sent, q[1] answers taken,
                                                 // q[4] the strict kind in flight, 0xffff none)

// ---- KTGL layouts and their panes ----
// A layout's panes are a list: u16 count, the first node (node +8 the next one, +16 its pane), and the node that ends it (layout + 64).
constexpr size_t kLayPaneCount = 146, kLayFirstNode = 32, kLaySentinel = 64;
constexpr size_t kPaneName = 176, kPaneParent = 208, kPaneWorld = 224, kPaneNameLen = 272;
// kPaneWorld and kPaneLocal point to the pane's two 4x4 float matrices (X axis at [0], Y axis at [4], position at [12]); the update
// before the draw builds them from the animation every frame, world = local x the parent's world.
constexpr size_t kPaneLocal = 232;
constexpr size_t kPaneLayout = 216;   // the layout instance the pane belongs to (a key guide part is one instance per entry)
constexpr size_t kPaneSize = 240, kPaneAnchor = 268;   // u16 width, u16 height; u8 anchor (high nibble x: left / centre / right, low y)
// A picture pane's texture record: the four corner UVs of its sprite (8 floats: u, v of top left, top right, bottom left, bottom right),
// not animated. The record is the pane's own: setting a sprite (0xa7c05c) copies the sprite's UVs into it.
constexpr size_t kPaneTexture = 0x1b0, kTextureUv = 8;
// u8, the pane's kind: 2 a text box; 1 and 3 the kinds 0xa7bba0 sets a sprite on (the tab cells' icons are 1).
constexpr size_t kPaneKind = 0x112;
constexpr uint8_t kTextPane = 2;
// A text pane's text box settings (pane + 0x1c0, copied out by 0x1f77930 at each of its draws: 0x1f7b10c in the draw body 0x1f7b090):
// f32 font size x and y (+0x20, +0x24; 0.5625 on the key guide labels at 1280 x 720) and the character spacing (+0x34; -5 there). The
// glyphs are drawn at the font size whatever the pane's matrix scale (desk run).
constexpr size_t kTextFontW = 0x1e0, kTextFontH = 0x1e4, kTextSpacingField = 0x1f4;

// ---- the quad builder (0x7101f98aa4): one quad of a pane into the vertex buffer, in the pane's own units ----
// mid: just before the vertices are written: s0 and s1 are the quad's half width and half height, s2 and s3 its centre. Every frame,
// for every quad that is drawn. Where it returns to says which pane class builds; its callers' registers are saved on its stack.
constexpr uint64_t kQuadGeometry = M(0x20dee38);
constexpr size_t kQuadReturn = 8;                  // x29-relative: the return address
constexpr uint64_t kPictureQuadReturn = M(0x20bd58c);   // the return into a picture pane's build
constexpr size_t kQuadPictureDraw = 0x58;          // SP-relative: that build's draw object (its x21)
constexpr size_t kDrawPane = 8;                    // draw object: the pane
// The quad builder called from a window pane's build (nine-slice): the return address, and the SP-relative draw object of the part that
// is built (that build's x20; kDrawPane of it is the part). A window pane holds its nine parts itself, within kWindowPaneSize of it.
constexpr uint64_t kWindowQuadReturn = M(0x20c79cc);
constexpr size_t kQuadWindowDraw = 0x60, kWindowPaneSize = 0xcb0;
// Its nine parts (a 3 x 3 grid, column-major: left column first, top row first in each), kWindowPartStride apart from kWindowParts. The
// quad of each is about its own origin, the box's edge or centre of its column and row (pkp_prompt_scale.cpp; desk probe).
constexpr size_t kWindowParts = 0x260, kWindowPartStride = 0x120;

// ---- the pane draws: each KTGL pane class's draw (vtable slot +0x2b0) ORs 0x20 into the pane's flags at its start; mid hooks on that
// store see the pane in x<reg> before the draw reads its world matrix (ui/pkp_menu_draw.cpp) ----
struct DrawSite { uint64_t off; int reg; };
constexpr DrawSite kDrawSites[] = {
    {M(0x20a0f0c), 0}, {M(0x20a150c), 0}, {M(0x20a9334), 0}, {M(0x20aa548), 0}, {M(0x20b02c8), 0}, {M(0x20b0b64), 0},
    {M(0x20bc408), 0}, {M(0x20bc854), 0}, {M(0x20be2d0), 21}, {M(0x20be3c4), 0}, {M(0x20c0ccc), 0}, {M(0x20c60e8), 0},
};

// ---- the data-table manager: table i at +0x10 + its offset (pkp_tables.h looks a row up) ----
// u32: how many tables it holds (8-byte slots from +0x10; a table at off is there while this is above off / 8, pkp_tables.h).
constexpr uint64_t kTableCount = V300(0x2e50ull, 0x2b70ull);
constexpr uint64_t kItemTable = V300(0x6f8ull, 0x638ull);
constexpr uint64_t kItemNameId = 0x22;           // item record: u16 name id (1..kNameIdMax, for kNameOf)
constexpr uint16_t kNameIdMax = 3000;

// ---- the input manager ----
// Its vector at +0xcd8 (end at +0xce0) maps an action to its button (u32 per action, low byte: 0..3 the d-pad, 4 Y, 5 A, 6 X, 7 B, 8 (-),
// 9 (+), 0xa L, 0xb R, 0xc ZL, 0xd ZR, 0xe / 0xf the stick clicks; 0x7101126e18 reads it for the key guide icons).
constexpr uint64_t kActionButtons = V300(0xd38ull, 0xcd8ull);
// main+0x1126e18: u8 (mgr, u16 action, bool remap, bool): the button code of an action, with the game's own L/R swap applied.
constexpr uint64_t kActionButton = M(0x126cc78);

// ---- character (a player's) ----
constexpr uint64_t kPosition = V300(0x2200ull, 0x20c0ull);           // world position (vec4; 3 floats, Y up; vtable slot 2 0x71002e40d8 returns it)
constexpr uint64_t kHeading = V300(0x25acull, 0x2404ull);          // heading (radians, atan2(x, z)), a copy of the movement controller's (vtable slot 3 0x71002e4478)
// The local player's class (vtable main+0x322fda8) overrides both getters (0x71002e4084, 0x71002e4420): while its mode word at +0x5a34 is 0
// and the byte at +0x5a39 is 0 (vtable slots 504/512), the position and heading come from the save data instead (+0x7419f0, +0x741a10).
constexpr uint64_t kPlayerMode = V300(0x6864ull, 0x5a34ull), kPlayerModeByte = V300(0x6869ull, 0x5a39ull);
// The local class's "who am I" virtuals (lifted bodies, #1267): kIsLocalPlayer vt+0x200 (0x2e3d9c) = 1 if u32 +kPlayerMode (the PM slot
// 0x28bcb4 stored) is 0, (u8 +kPlayerModeByte == 1) if it is 1, else 0: offline only PM slot 0's body is "this process's own player".
// kIsLocalPad vt+0x1f8 (0x2e3d5c)(actor, w1 pad) = (+kPlayerModeByte == pad) && vt+0x200: the position / heading getters ask it with
// pad 0 and read the save copy (root+0x7419f0 / +0x741a10) when it is 1. vt+0x210 0x667188 returns +kPlayerMode, vt+0x218 0x667194
// returns +kPlayerModeByte (the local pad index; the bag drop 0x2ebe0c picks the bag and the bar cursor R+0x13e0990 / +0x13e0992 by it).
constexpr uint64_t kIsLocalPlayer = M(0x3126e0), kIsLocalPad = M(0x3126a0);
constexpr uint64_t kMouseModeOn = V300(0xb911ull, 0xaa81ull);        // the game's Joy-Con 2 mouse mode is on (u8)
constexpr uint64_t kMouseHitValid = V300(0xb912ull, 0xaa82ull);      // the pointer's hit is valid (u8)
constexpr uint64_t kMouseSwingPos = V300(0xb8e0ull, 0xaa50ull), kMouseSwingValid = V300(0xb914ull, 0xaa84ull);   // the swing tools' position under the pointer (vec4), its flag
constexpr uint64_t kAction = V300(0x19d8ull, 0x18b8ull);             // the action component (pointer)
constexpr uint64_t kInputLock = V300(0xb83cull, 0xa9ecull);        // u8 flags; bit kInputLockBit set: the character takes no input (verified at runtime)
constexpr uint8_t kInputLockBit = 0x20;

// ---- action component ([character + kAction]) ----
// u16: the action running now. StartAction stores the started id at 0x710027e5d8 (its only non-zero writer); every end path writes 0.
constexpr uint64_t kActionId = 0x984;

// ---- actor animation state (world/shared/pkp_world_anim; modding-docs play-as/PLAY-AS-RE.md 1, 4, 5; lift 0x271360 / 0x71b590 / 0x277acc) ----
// A player's form = a character number (1 human, 70 Ditto, ...): u16 +kPlayerForm now, +kPlayerWantedForm asked for (verified runtime). The
// game's own change: kSetWantedForm(player, w1 form), then kFormRequestWrite(player + kFormRequest, w1 form, w2 1, w3 0, w4 0, w5
// kFormChangeMotion) (verified runtime).
constexpr uint64_t kPlayerForm = V300(0x6874ull, 0x5a44ull), kPlayerWantedForm = V300(0x6876ull, 0x5a46ull), kFormRequest = V300(0x3998ull, 0x3778ull);
constexpr uint64_t kSetWantedForm = M(0x6e33ac), kFormRequestWrite = M(0x320350);
constexpr uint16_t kFormChangeMotion = 0x3b2, kFormMax = 1000;
constexpr uint64_t kActorCharaNumber = 0x1d0;   // actor vt+: () -> u16 character number (a player's: its form)
constexpr uint64_t kActorStartAction = V300(0x350ull, 0x338ull);   // actor vt+: StartAction(actor, id, params, 0, 1, 0, 0, 0)
// kMovementIndex(actor) -> u16 its movement component index (0xffff: none). *(main + kMovementManager) + kMovementComponents + idx * 8 = the
// component (idx < kMovementCount); component + kMoveMotion -> the motion it plays (first u32: its index in the set) (verified runtime).
constexpr uint64_t kMovementIndex = M(0x25c00c), kMovementManager = M(0x36ee2a8), kMovementComponents = 0x58;
constexpr uint32_t kMovementCount = V300(143u, 75u);
constexpr uint64_t kMoveMotion = 0x228, kMoveMotionSet = 0x260;
// The game's remote-pose apply (Link Play's record apply 0x271360 calls it): kPlayMotionById(x0 &u16 actor id, w1 form, w2 motion index,
// w3 -1, w4 flag, s0): refused unless the actor's character number is w1 and it has a movement component (verified static).
constexpr uint64_t kPlayMotionById = M(0x79fd80);
// kStartBaseLocomotion(actor): StartAction of 100 (ground) or 101 / 103 by movement-component flags: what the creature AI's behaviours call
// (cut with the AI tick on a logic-off client) (verified static).
constexpr uint64_t kStartBaseLocomotion = M(0x29e40c);
constexpr uint16_t kActionGround = 100, kActionBase101 = 101, kActionBase103 = 103, kActionTurn = 884;
// Motion packs: *(main + kMotionPackMgr) + kMotionPacks; + kPackOfChara + number * 2 = u16 pack id (0 none); kPackRequest(packs, id),
// kPackRelease(packs, id, flush), kPackLoaded(packs, id) bit 0 (verified runtime). A form whose pack is not loaded draws as nothing.
constexpr uint64_t kMotionPackMgr = M(0x36e3c78), kMotionPacks = V300(0x8e040ull, 0x8c830ull), kPackOfChara = V300(0x6458ull, 0x4e08ull);
constexpr uint64_t kPackRequest = M(0x98d4a0), kPackRelease = M(0x98d820), kPackLoaded = M(0x98c530);

// ---- save data ----
constexpr uint64_t kSavePosition = V300(0x75fb10ull, 0x7419f0ull);     // the local player's position while kPlayerMode and kPlayerModeByte are 0
constexpr uint64_t kSaveHeading = V300(0x75fb30ull, 0x741a10ull);      // the local player's heading while kPlayerMode and kPlayerModeByte are 0
constexpr uint64_t kSavePlayTime = V300(0x4b1d38ull, 0x4a5418ull);   // double: the save's play time in seconds (0x71011358e0 reads it for "PlayHour")
// The items (pkp_items.h has a slot's fields and how they were measured).
constexpr uint64_t kSaveCommon = V300(0x1401df0ull, 0x13d4920ull);    // the common block
constexpr uint64_t kBagOffline = 0x830;          // common block: the bag's slots while offline (m_useItemInventoryOffline)
constexpr uint32_t kBagSlots = 120;
constexpr uint64_t kBagOnline = 0x10;           // common block: the bag's slots in a Link Play visit and on Cloud Island (R+0x13d4930)
constexpr uint32_t kBagWholeSlots = 130;        // a whole bag: the 120 slots, then inventory kind 4's 10 (bag + 0x780); 0x820 bytes, as
                                                // the game copies one (its per-user table, the host's visitor mirror)
constexpr uint64_t kCommonFlags = 0xc074;       // common block: u8; bit 1 set while a second local player (GameShare) has the online bag
constexpr uint8_t kCommonFlagShare = 2;
// The host's working copy of each visitor's bag (save root +, kMemberCount whole bags by member table index; its getter 0x5bc840 has
// none for the index at kOwnMirrorIndex): the host's request checks read and change it.
constexpr uint64_t kBagMirror = V300(0x16f1c58ull, 0x17154a8ull);
constexpr uint64_t kOwnMirrorIndex = V300(0xb6638ull, 0xb3380ull);   // u8 of **(main + kOwnMemberIndexRef): the member index 0x5bc840 has no mirror for
constexpr uint64_t kMirrorOf = M(0x626200);      // (member index) -> that member's mirror; 0 for the own index, >= 4 or offline
constexpr uint64_t kShopEntryItem = M(0xb794bc); // (&{u16 shop entry, u8 flag}, out slot): the entry's item into slot +8 (id only) / +0xc
constexpr uint64_t kStageContainerStore = V300(0x1417e78ull, 0x13ea9a8ull); // save root: stage item slots (pkp_items.h)
constexpr uint64_t kCabinetRecords = V300(0xa310e8ull, 0xa0ee28ull);   // save root: stage cabinet records (m_gimmickSaveData)
constexpr uint32_t kCabinetRecordCount = 0x610;
constexpr uint64_t kCabinetRecordSize = 0x10;
constexpr uint64_t kCabinetCellX = 8, kCabinetCellY = 0xa, kCabinetCellZ = 0xc;  // u16 each
constexpr uint64_t kCabinetFlags = 0xe, kCabinetType = 0xf;  // u8 each
constexpr uint8_t kCabinetOccupied = 1;
constexpr uint64_t kCabinetCounts = M(0x2953240), kCabinetBases = M(0x2953288);  // main: u16 per container type
constexpr uint64_t kContainerSlotCounts = M(0x29531b0), kContainerSlotBases = M(0x29531f8);  // main: u16 per container type

// ---- items in main ----
constexpr uint64_t kItemSlotVtable = M(0x33961f8);  // the vtable every item slot holds
constexpr uint64_t kItemTempFlag = M(0x38439d8);  // u8 per player: the bag / container screen works on a temp copy (an item is held)
constexpr uint64_t kHeldItem = M(0x380bd10);      // per player (stride 0x18): the item held in the bag / container screen: +8 packed u32, +0xc u8
                                                 // count at pick-up, +0x10 / +0x16 u16 slot / u8 panel kind it goes back to, +0x12 / +0x17 the
                                                 // last cell it came from, +0x14 u16 count held
constexpr uint64_t kHeldItemSize = 0x18;
constexpr uint64_t kStagedBag = M(0x380bd40);     // per player (stride 0x838): the bag's temp copy while an item is held {data, len, cap, slots}
constexpr uint64_t kStagedBagSize = 0x838;
constexpr uint64_t kBagScreenVtable = M(0x34b2138); // the vtable pointer the bag / container screen object (UI class 0x8d) holds
constexpr uint64_t kItemBarRefresh = M(0xb72344); // (local player slot, 0, 0): the HUD's item bar reads the bag again
constexpr uint64_t kResourceWaitEnd = M(0x4bb18c);// (): clears the two wait bytes of the object at main+0x35650f8 that a request kind 0xb
                                                 // reply releases on either answer

// ---- movement component ----
constexpr uint64_t kController = V300(0xbd0ull, 0xbc0ull);          // the movement controller (embedded)

// ---- the autosave (ui/pkp_save_now.cpp): the game's own Save and Quit saves through it ----
constexpr uint64_t kStateAutosaveObj = V300(0x43a370ull, 0x3b9590ull);  // game state + this: the autosave machine
constexpr uint64_t kAutosaveNow = M(0x4a5624);     // (autosave, now, backup): asks it to save; does nothing unless it is on and idle
constexpr uint64_t kStateAutosave = V300(0x43c3c0ull, 0x3bb5e0ull);     // game state: u32, the autosave's step: 0 idle, 1 snapshot, 2 writing, 3..5 finishing
constexpr uint64_t kStateAutosaveFlags = V300(0x43c3c8ull, 0x3bb5e8ull);   // game state: u32, bit 0 the autosave is on, bit 2 a save was asked for now
constexpr uint64_t kWorldDirty = M(0x36daf04);     // main + : u8, "the world changed since the last save"; the autosave's step 1 stops
                                                  // without writing while it is 0 (0x5adc94); saves clear it (pkp_coop_savenow.cpp)
constexpr uint64_t kSaveManager = M(0x36e3f18);    // main + : the save manager (its job queue; the autosave's step 2 waits on it)
// The autosave's start gate kAutosaveGate() (no arguments; bit 0 = may start, coop/SAVE-BAG-RE.md; lift f_71005ae060). In order it
// refuses when: with a save manager, the object *(main + kSaveSystem)'s vt+0x30 says not ready or the manager's u32
// + kSaveManagerState is not 1 (0x5ae080..0x5ae0b8); a local player's byte + kPlayerSaveBlock is 13 (0x5ae2a8, players of *(main + 0x3561928) +0x30 / +0x38); the scene
// object *(GM + kStateSceneObj) has u32 + kSceneState in 12..21 or a pointer at + kSceneHold (an event or menu holds the scene,
// 0x5ae2f8); GM + kStateSaveReady is 0 (set by the stage ready 0xb56e0); then 0xb345c() and the tail 0xbba74.
constexpr uint64_t kAutosaveGate = M(0x616a00), kPlayerSaveBlock = V300(0x1ff2ull, 0x1ec2ull), kStateSaveReady = 0x12, kStateSceneObj = V300(0xe0ull, 0xc0ull);
constexpr uint64_t kSceneState = 0x10820, kSceneHold = 0x10f48, kSaveSystem = M(0x3852ce0), kSaveManagerState = 0x28;
// Also in the gate: kWorldBusy() true refuses (0x5ae228; GM+0xd0 obj +0x6ea), the island phase u32 *(*(main + kIslandRoot)) +
// kIslandPhase in 3..14 refuses (0x5ae334), then kMaskBit30() and kMaskBit28() must be true (coop-story/MASK-RE.md rows 28 / 30).
// Before those, per local player i: u32 *(main + kLocalPlayerStates) + kLocalPlayerState + 4i must be non-zero and not 4 or 0xc, and
// none of the player's event queue records (kEventQueue below) may hold a scene (u16 + kQueueRecScene in 1..2999; 0x5ae104..).
// *(main + kLocalPlayerStates) is the mode stack (ctor 0x42ff7c, made at every stage load by 0xae10c): per slot a 0xa0 record (u32
// count +0, entries +4.., default + kModeStackDefault); push 0x4308f8, pop 0x430c80; its tick 0x4307c0 writes the first entry (or the
// default when empty) into the mode word + kLocalPlayerState + 4 * slot. Made fresh, that word is 0 until the tick runs.
constexpr uint64_t kLocalPlayerStates = M(0x36e7fe8), kLocalPlayerState = 0x140, kModeStackDefault = 0x90;
constexpr uint64_t kWorldBusy = M(0x127630), kIslandRoot = M(0x35fa5d0), kIslandPhase = V300(0x342fc4ull, 0x327d44ull), kMaskBit30 = M(0xbccdc), kMaskBit28 = M(0xc5cec);
constexpr uint64_t kSaveMgrJob = 0xb8, kSaveJobResult = 0x608;   // manager + : the last job; job + : u32 its result, 0 written
                                                  // (the autosave's step 2 / 3, 0x5add04 / 0x5add68: null job or 0 = written)
constexpr uint64_t kStateEvent = V300(0xf0ull, 0xd0ull), kEventBusy = 0x6ea;   // game state: the event bus, its busy byte

// ---- the event queue Q = *(main + kEventQueue) (coop-v2 QUEUE-ENQUEUE-RE.md, HELD-EVENTS-RE.md) and runners R = *(main + kEventRunners) ----
// Per player slot (0, 1) at Q + slot * kQueueSlot: kQueueRecords records of kQueueRecSize (free when u16 id - 1 >= 0x18ff and u32 kind > 0xd0),
// then kQueueRecords nodes of kQueueNodeSize at +kQueueNodes (+8 its record, +0x10 u32 child count, +0x128 u8 started; free when record and
// started are both 0), +kQueueChain the node new offers join as children, +kQueuePending u32 count and u64 nodes[0x30] the roots the
// dispatcher 0x479380 walks. Runner = R + slot * kRunnerSize: u32 +8 the state it runs, +0xc the state asked for (both >= 9 idle), u16 +0x10 its event.
constexpr uint64_t kEventQueue = M(0x36e8000), kQueueSlot = 0x20fa0, kQueueRecSize = 0x708, kQueueNodes = 0x1c200, kQueueNodeSize = 0x130;
constexpr uint64_t kQueueChain = 0x20e00, kQueuePending = 0x20e08, kQueuePendingList = 0x20e10;
constexpr uint64_t kQueueRecId = 0, kQueueRecKind = 0x664, kQueueRecFlags = 0x704;
constexpr uint64_t kQueueNodeRec = 8, kQueueNodeChildren = 0x10, kQueueNodeStarted = 0x128;
constexpr uint32_t kQueueRecords = 0x40, kQueuePendingMax = 0x30;
constexpr uint64_t kEventRunners = M(0x36e7ff8), kRunnerSize = V300(0x2030ull, 0x2010ull), kRunnerNow = 8, kRunnerNext = 0xc, kRunnerEvent = 0x10;
// Runner + kRunnerScene u32: the scene its event plays (kNoScene: none; the journal's runner lines). A queue record's u16 + kQueueRecScene
// is the same scene id; the autosave gate 0x5ae060 refuses while any record of a local player has one in 1..2999 (0x5ae104..0x5ae1b4).
constexpr uint64_t kRunnerScene = 0x1468, kQueueRecScene = 0x30;
constexpr uint32_t kRunnerIdleFrom = 9, kNoScene = 0x80000000u, kSceneIdMax = 2999;   // runner states >= kRunnerIdleFrom are idle
// The vote prompt of the game's polls (coop-v2 wave-1127 SHOP-POLL-DOWSING-RE.md): 0xa891f8 queues this event on a participant that is
// not the requester, with flag bit 15 (the ready test waits while 0xa89480 says the screen is busy).
constexpr uint16_t kVotePromptEvent = 4220;

// ---- the main loop ----
// mid: the frame step (0xbfc404) where its frame multiplier is joined (s0 the multiplier, s8 the frame time): the game thread, once a
// frame. The feature registry's game-frame tick (pkp_game.cpp) and the frame-rate hook (pkp_frame_rate.cpp) sit here, in that order.
constexpr uint64_t kFrameStep = M(0xcf0a7c);
// entry: the main loop's frame boundary that pumps window events and samples input for play mode.
constexpr uint64_t kFrameUpdate = M(0x2123084);

// ---- game functions ----
constexpr uint64_t kOnline = M(0x39f44);     // () -> bit 0: Link Play session
constexpr uint64_t kIsOnline = M(0x20f10);        // () -> bit 0: a Link Play session is open, host and visitor alike (kOnline is the visitor's bit only)
constexpr uint64_t kMaxStack = M(0x2d1e0c);       // () -> the max stack (u16), one value for every item
constexpr uint64_t kBagCapacity = M(0x317ac8);    // () -> u8: the bag slots unlocked (1..kBagSlots; the saved bag upgrades)
constexpr uint64_t kNameOf = M(0xb14f9c);         // (name id, form) -> UTF-8 name in the game's language
constexpr uint64_t kLayoutOf = M(0x9d5abc);       // (source) -> layout
constexpr uint64_t kChildOf = M(0xb51f6c);        // (children (screen + 0x48), element id, u16* class) -> child widget
constexpr uint64_t kTextString = M(0x10349c0);     // (widget, text slot, text id, const char*): a text id with a string argument
constexpr uint32_t kStringText = 0xa8;           // text id "<string;0(lstr1)>"
// The role getters as co-op's role answers name them (pkp_coop_role.cpp; kOnline above is IsVisitor under its older name).
constexpr uint64_t kIsVisitor = M(0x39f44);       // () -> GM+0x90 bit 2: a Link Play visitor (0 with no game state)
constexpr uint64_t kIsHost = M(0xaca5c);          // () -> GM+0x90 bit 1: the Link Play host (0 with no game state)
// The key guide widget's functions, offsets and tables are in pkp_key_guide.cpp, its one user.

// ---- story and characters (read by co-op and its test probe) ----
constexpr uint64_t kQuestWords = V300(0x4afc06ull, 0x4a3702ull);     // save root: u16 per quest id 1..1000 (index id - 1; 0x4a3700 + id * 2), low byte the state,
                                                 // 0x100 the flag (a flag set on quest 2 in state 3 turned 0x4a3704 0x3 -> 0x103 -> 0x4)
constexpr uint32_t kQuestWordCount = 1000;
// Ids 801..1000 (the DLC quests) are not in that run: the state reader 0x5d85c0 and setter 0x5d865c send them through 0x11e884
// (id - 0x20, low byte: id - 800) to m_story + 0x1860 + (id - 800) * 2, save root 0x4a3f00 + (id - 800) * 2.
constexpr uint32_t kQuestBaseCount = 800;
constexpr uint64_t kQuestDlcWords = V300(0x4b0406ull, 0x4a3f02ull);    // save root: u16 per quest id 801..1000 (index id - 801)
constexpr uint64_t kQuestWordsEnd = kQuestDlcWords + (kQuestWordCount - kQuestBaseCount) * 2;
// Save root + this: the state word of quest id 1..1000, where the game keeps it.
constexpr uint64_t quest_word(uint32_t id) {
    return id <= kQuestBaseCount ? kQuestWords + (id - 1) * 2 : kQuestDlcWords + (id - kQuestBaseCount - 1) * 2;
}
constexpr uint64_t kSaveAbilities = V300(0x4aebacull, 0x4a26a8ull);    // save root: the ability bits, id 1..0xf9 at byte id >> 3, bit id & 7
constexpr size_t kAbilityBytes = 0x20;
// m_story[b] (CMNDAT): story line b 1..0xfe at save root + kSaveStoryLines + b * kStoryLineSize; its data is +8 u16 m_StoryId (the
// line id, the low byte read), +0xa s16 m_StoryCounter (its step, >= 0 valid), +0xc u16 m_StoryConditionFlags; +0..+7 are not data.
constexpr uint64_t kSaveStoryLines = V300(0x4b0d30ull, 0x4a4410ull);
constexpr uint64_t kStoryLineSize = 0x10, kStoryLineData = 8, kStoryLineDataEnd = 0xe;
constexpr uint32_t kStoryLineMax = 0xfe;
constexpr size_t kStoryLinesBytes = 0x100 * kStoryLineSize;
constexpr uint64_t kSaveUniqueRequests = V300(0x7188b1ull, 0x6fabd9ull);   // save root + id * 4: the record of unique request id 1..200 (+0 its state)
constexpr uint32_t kUniqueRequestCount = 200;
constexpr uint64_t kSaveRecipes = V300(0x6ed4ccull, 0x6cfdecull);      // save root + id * kRecipeSize: m_recipeHistory, the record of recipe id 1..0x5db
constexpr uint64_t kRecipeSize = 6;              // record: +2 u16 the learn order, +4 u8 flags (kRecipeKnown: learned)
constexpr uint64_t kRecipeFlags = 4;
constexpr uint8_t kRecipeKnown = 0x02;
constexpr uint32_t kRecipeMax = 0x5db;          // the learn 0x2e7240 takes id < 0x5dc; its callers test id - 1 <= 0x5da
// ---- m_itemHistory: save root + item id, one byte per item (0..0x11f7; modding-docs coop-v2/HAIRSTYLES-RE.md) ----
// Bit 0 obtained (0x2e51d8 on a pickup, 0x2f6700 / 0x2f5f20 for a learned hairstyle / look); bit 1 the first obtain's mark and bit 6
// (0x2e51d8), bit 4 tested with bit 0 (`& 0x11`) by the known tests 0x2f6580 / 0x2f5da0. A learned hairstyle is bit 0 of its hidden
// hair item (item kind 20, items kHairItemFirst..+kHairItemCount-1), a learned look (outfit) of its look item (kind 19).
constexpr uint64_t kSaveItemHistory = V300(0x6f3859ull, 0x6d6179ull);
constexpr uint32_t kHairItemFirst = 2460, kHairItemCount = 13;
constexpr uint32_t kLookItemFirst = 2400, kLookItemCount = 25;
// ---- area gates (modding-docs coop-v2/AREA-GATE-RE.md) ----
// Save root + id: m_gateHistory, bit 0 per gate id 0..kGateCount-1 (opened; the door's second press enters). Setter 0x5c059c refuses
// whenever a Link Play session is open; getter 0x5c0504 reads kSaveGateMirror + id on a visitor (0x376c4), which no game code fills.
constexpr uint64_t kSaveGateHistory = V300(0x758e82ull, 0x73b1aaull);
constexpr uint64_t kSaveGateMirror = V300(0x16f4ca4ull, 0x1718470ull);
constexpr uint32_t kGateCount = 0x20;
// ---- the player's move power-ups (m_PokemonSkill, CMNDAT; the journal's player watcher) ----
// kSkillCount records of kSkillSize from save root + kSaveSkills. The first record's fields are the generated field table's
// (pkp_coop_schema.inc, offsets back to back); the record stride is the save file's (field_paths.tsv: 4 x 0x3d4), likely in memory
// too. Each field has a "ForNotMyWorld" twin, the value the game keeps while the player is in another player's world. Which one a
// food item writes, and which one a Link Play visitor reads, is not read yet.
constexpr uint64_t kSaveSkills = V300(0x25d158ull, 0x250c58ull);
constexpr uint64_t kSkillSize = 0x3d4;
constexpr uint32_t kSkillCount = 4;
constexpr uint32_t kSkillMoves = 0x3d;           // entries per array, likely one per move (0xf4 / 0x7a / 0x3d bytes = 61 x 4 / 2 / 1)
constexpr uint64_t kSkillPP = 0x0, kSkillPPOther = 0x2;                  // u16 m_PowerPointValue (+ForNotMyWorld)
constexpr uint64_t kSkillUses = 0x4, kSkillUsesOther = 0xf8;             // 0xf4 bytes m_EnhancedNum (u32 per move, likely)
constexpr uint64_t kSkillUsesMax = 0x1ec, kSkillUsesMaxOther = 0x266;    // 0x7a bytes m_EnhancedNumMax_v2 (u16 per move, likely)
constexpr uint64_t kSkillOn = 0x2e0, kSkillOnOther = 0x31d;              // u8[0x3d] m_IsEnhanced
constexpr uint64_t kSkillSuper = 0x35a, kSkillSuperOther = 0x397;        // u8[0x3d] m_isSuperEnhanced
// ---- Life Coins and challenges (town goals; modding-docs coop-v2/MONEY-RE.md) ----
constexpr uint64_t kSaveMoney = V300(0x75f794ull, 0x7416acull);        // save root: u32 Life Coins (CMNDAT; getter 0x645ee8, setter 0x645ebc caps it)
constexpr uint32_t kMoneyMax = 999999;
constexpr uint64_t kChallengeManager = M(0x36e8070);   // *(main + this): CM, the challenge manager (a visitor's mirror: CM + id * 0x12)
constexpr uint64_t kSaveChallenges = V300(0x718d86ull, 0x6fb0aeull);   // save root + id * kChallengeSize: u8 the state of challenge id 1..kChallengeMax,
                                                 // the player's own (m_challengeStateHistory, CMNDAT; stage 0x11 has its own set)
constexpr uint64_t kChallengeSize = 0xd8;
constexpr uint32_t kChallengeMax = 0x4b0;
constexpr uint8_t kChallengeClaimed = 4;         // 1..2 open, 3 done (to claim), 4 claimed: the coins were paid
constexpr uint8_t kStageCloudIsland = 0x11;      // kStateStage: Cloud Island (0x77ecb0), whose challenges are its own
// the per-player claims (pkp_coop_money.cpp): CM + id * kChallengeMirrorSize is a visitor's mirror of challenge id
constexpr uint8_t kChallengeDone = 3;
constexpr uint64_t kChallengeMirrorSize = 0x12;
constexpr uint64_t kMirrorState = 0xc;           // u8 this player's view (the PC's list 0x645f20 offers a claim at 3)
constexpr uint64_t kMirrorHostState = 0xd;       // u8 the host's own state, as its goal update 0x6355c0 last sent it (@0x635964)
// CM + kChallengeAreas + area * kChallengeAreaSize, area 0..31: the per-area entry the refresh 0x62f62c clears (0x140 bytes) and
// 0x62f7e0 then fills, on the host only (it returns at once on a visitor). +0 / +4 s16 pairs (first, count) into the area's challenge
// lists, +8 u8 the area is open (the host's current area, or its visited bit; all of 1..31 on Cloud Island), which the area gate
// 0x630fb0 reads for area 1..kChallengeAreaMax on the host (shop and challenge UI). modding-docs coop-v2/SHOP-CATALOG-RE.md
constexpr uint64_t kChallengeAreas = V300(0x17e42ull, 0x17dd6ull), kChallengeAreaSize = 10, kChallengeAreaOpen = 8;
constexpr uint32_t kChallengeAreaMax = 31;
constexpr uint64_t kChallengeList = V300(0x18184ull, 0x18114ull);     // CM +: u16 ids of the listed challenges (the PC's; the kind 7 raise needs the id here)
constexpr uint64_t kChallengeListCount = V300(0x18670ull, 0x18600ull);   // CM +: s16 how many
constexpr int16_t kChallengeListMax = 0x276;
constexpr uint64_t kCharaStatusRoot = M(0x35fa568); // **(main + this): the stage data holding the CharacterStatus records
constexpr uint64_t kCharaStatus = V300(0x855ce0ull, 0x835af0ull);      // + chara * kCharaStatusStride: m_position (vec4, w 1.0) at +0x10, m_id (u16, data id) at +0x24
constexpr uint64_t kCharaStatusStride = 0x30;
constexpr uint32_t kCharaCount = 1050;           // chara 0..1049 (the save's character arrays)
// AIState (STGDAT), one record per chara (< kCharaCount): **(main + kCharaStatusRoot) + kAiState + chara * kAiStateSize. The NPC
// command sink 0x29205c writes +0x40 the order kind and +0x78 its priority (a lower one is refused), 0x336214 the order's fields
// +0x50..+0x74; this process's memory only, no message. The AI state tick 0x31bc10 (-> 0x31d05c, likely the one that carries the
// order out) reads it and returns at once on a visitor (0x376c4) and, online, for an actor that is not IsMine (vt+0x478).
// modding-docs coop-v2/ESCORT-WALK-RE.md
constexpr uint64_t kAiState = V300(0x7d28d8ull, 0x7b26e8ull), kAiStateSize = 0x1e0, kAiStateOrder = 0x40, kAiStatePriority = 0x78;
// u8 +0xb of the same record, from the save root (STGDAT m_saveStage): the roster flag 0x2c0998, "the chara is in this world"; the
// population candidates need it before m_Home (modding-docs coop/HOME-RE.md 19, 51; meaning likely)
constexpr uint64_t kAiStateRoster = 0xb;

// ---- m_CraftRefine: a character's item-making job, per chara (< kCharaCount), kCraftWorkSize bytes (VISITOR-SERVICES-RE) ----
// Save root +: the own records (a host, offline), or a visitor's copy of the host's. Every reader selects on the visitor bit (and on
// Cloud Island, a third set at +0xab3db8). A job is recipe 1..kRecipeMax.
constexpr uint64_t kCraftWorkOwn = 0x62820, kCraftWorkHostCopy = V300(0x14f56f8ull, 0x1525428ull), kCraftWorkSize = 0x40;
constexpr uint64_t kCraftWorkTimer = 0x18;       // f32, seconds left (only the host ticks it, 0x3b38f0)
constexpr uint64_t kCraftWorkRecipe = 0x1c;      // u16
constexpr uint64_t kCraftWorkCount = 0x1e;       // u8, items asked for
constexpr uint64_t kCraftWorkMade = 0x1f;        // u8, made so far
constexpr uint64_t kCraftWorkTaken = 0x20;       // u8, taken so far
constexpr uint64_t kCraftWorkDummyEnd = 0x21;    // u8, dummy end approach
constexpr uint64_t kCraftWorkEnd = 0x22;         // u8, finished
constexpr uint64_t kCraftWorkUser = 0x23;        // 16 bytes, the user id the job is for
// ---- user ids (save root +): this process's own, and the session's member table (kMemberCount entries) ----
constexpr uint64_t kOwnUserId = V300(0x1400f59ull, 0x13d3a89ull), kMemberTable = V300(0x1492d18ull, 0x14c2a48ull), kMemberSize = 0xb8, kMemberUserId = 0x11;
constexpr uint32_t kMemberCount = 4;
// This player's index in the member table: u8 at kOwnMemberIndex of **(main + kOwnMemberIndexRef) (0x2cfc88 / 0x31d3a0 use the own id
// when it equals the player's index).
constexpr uint64_t kOwnMemberIndexRef = M(0x35fb838), kOwnMemberIndex = V300(0xb6639ull, 0xb3381ull);
constexpr size_t kUserIdSize = 16;

// ---- the story records (pkp_coop_records.cpp; modding-docs coop-v2/role-census/followup/STORY-RECORDS.md) ----
// Save root +: m_effectCommandSaveData (STGDAT, m_saveStage R+0x7419b0 + 0x2311f0 = R+0x972ba0, serializer 0x5f82ec): its fields
// m_flags +0x8 .. m_sRealTimer +0x1c4..+0x1eb; +0x0..+0x7 is the field object's vtable pointer, not data.
constexpr uint64_t kSaveEffectRecord = V300(0x994e60ull, 0x972ba0ull);    // W, the object (its getters and setters take W)
constexpr uint64_t kSaveEffectCommands = V300(0x994e68ull, 0x972ba8ull);  // W + 8: the record's data
constexpr size_t kEffectCommandsBytes = 0x1e4;
static_assert(kSaveEffectCommands == kSaveEffectRecord + 8);
// W + this: u16 the waiting tip's id (0 none). Contents action 0x836 (0x12b94c; id [cmd+4] 1..500, mode [cmd+8] 1..2, anything else
// returns with nothing done): mode 1 closes the stored tip, shows the new one with no time (0xa8cc30(0, id, 0, 1)) and stores it
// (0x5fa240); mode 2 closes the stored tip and clears it (tail call 0x5fa260(W)); getter 0x5fa258. pkp_coop_tutorials.cpp owns it in
// a session; story record 1 leaves it out of the copy.
constexpr uint64_t kEffectTipId = 0x18e;
// CMNDAT m_story (R+0x4a26a0) +0x12c m_charaTownFlag and +0xc40 m_targetStageForEnableMoveStage (u8 per chara index, raw 0x400 each),
// +0x2c m_storyStageUniqueFlag (8 bytes per stage 0..31); the hint-group flags (128 group bits).
constexpr uint64_t kSaveTownFlags = V300(0x4aecd0ull, 0x4a27ccull), kSaveTownTargets = V300(0x4af7e4ull, 0x4a32e0ull);
constexpr size_t kTownRecordBytes = 0x400;
constexpr uint64_t kSaveStageFlags = V300(0x4aebd0ull, 0x4a26ccull);
constexpr size_t kStageFlagsBytes = 0x100;
// m_story +0x52c m_storyStageState (8 bytes per stage 0..31). Bit 0 of byte stage * 8: the stage's story building stands in state 1,
// set (state 1) or cleared (state 2) with the building's own state vt+0x2b0 by contents action 0x122a (0x12e1d0) and event command
// 0x9f (0x44a724), read live by 0x114c1c from the PC object (0x7d4174, 0x7d4bfc). Quest effect 0x22 (0x122a8c, stage 2 only) sets
// bit 1 of byte 0x10. No other writer in the lift; the co-op group record carries these bits (field 11).
constexpr uint64_t kSaveStoryStageState = V300(0x4af0d0ull, 0x4a2bccull);
constexpr size_t kStoryStageStateBytes = 0x100, kStoryStageStride = 8, kStoryStageEffectByte = 0x10;
constexpr uint8_t kStoryStageBuilt = 0x01, kStoryStageEffect22 = 0x02;
// m_stageHistoryVer2 (0x34 bytes per stage 0..31), its byte +1: bit 2 "a home is registered in this stage" (getter 0xabe940, stages
// 1..31; set for the current stage only by the registered point gimmick 0x7df8b0 / 0x7e02e8, never on a visitor), bit 4 "visited"
// (pkp_coop_unlocks.cpp). Bit 2 is read only by the map / Return Home page (0xfbbb6c, 0xfc6c38, 0xfc7170, 0xfc74e0); the co-op
// group record carries it (field 12, the home areas).
constexpr uint64_t kSaveStageHistory = V300(0x6f53cdull, 0x6d7775ull);
constexpr size_t kStageHistoryStride = 0x34, kStageHistoryStages = 32;
constexpr uint8_t kStageHistoryHome = 0x04;
// m_storyQuestUIState (u8 per mission row 1..200, written by 0x1188c0), the co-op group record's (pkp_coop_group.cpp).
constexpr uint64_t kSaveMissionUi = V300(0x4b0a04ull, 0x4a4100ull);
constexpr size_t kMissionUiBytes = 0x100;
// The co-op history census's watched rows (pkp_coop_census.cpp; modding-docs coop-v2/HISTORY-CENSUS-RE.md): m_cropHistory (only
// writer 0x1f21b8), m_honeyItemHistory {u16 species, u16 option[4]} (a visitor's mirror R+0x17184b2, likely; zeroed by 0x9a8fc8 ->
// 0x5bf3cc) and the once-only m_RelicCompleteEventWatchedFlag (no writer found).
constexpr uint64_t kSaveCropHistory = V300(0x6f4fccull, 0x6d7374ull);
constexpr size_t kCropHistoryBytes = 0x400;
constexpr uint64_t kSaveHoneyGift = V300(0x758ea2ull, 0x73b1caull), kSaveHoneyGiftMirror = V300(0x16f4ce6ull, 0x17184b2ull);
constexpr size_t kHoneyGiftBytes = 0xa;
constexpr uint64_t kSaveRelicWatched = V300(0x75f7c6ull, 0x7416deull);
constexpr uint64_t kSaveHintGroups = V300(0x75f7a4ull, 0x7416bcull);
constexpr size_t kHintGroupsBytes = 0x10;
// ---- co-op friendship (pkp_coop_friendship.cpp): a creature's 0x180-byte record, per chara (< kFriendCount), save root + ----
// The own records (a host, offline), a visitor's copy of the host's, Cloud Island's own set; every reader selects on the visitor bit
// and on Cloud Island (0x3b7708, 0x3b7e48). The once-gates: a gain's caller skips it while its byte is set and sets it after.
constexpr uint64_t kFriendOwn = 0x120, kFriendHostCopy = V300(0x1492ff8ull, 0x14c2d28ull), kFriendCloud = V300(0xa70628ull, 0xa516b8ull), kFriendSize = 0x180;
constexpr uint32_t kFriendCount = 0x41a;
constexpr uint64_t kFriendPoints = 0x2c;     // u16, the friendship points (0x31fb00 reads, 0x3bb660 writes)
constexpr uint64_t kFriendMeter = 0x2e;      // u16, filled at a friendship level-up (0x3bc034), emptied by the reward list
constexpr uint64_t kFriendGift = 0x175;      // u8 once-gate of a gift's friendship (0x46e308; m_bDailyPresent)
constexpr uint64_t kFriendEatGate = 0x176;   // u8 once-gate of the eat step's meter add (0x333be0 reads it, sets it after the add;
                                             // m_bDailyAddThankPointByPresent): the eat's reaction 0x333fa0 runs either way
constexpr uint64_t kFriendDaily = 0x177;     // u8 once-gate of the talk / play friendship (0x4aae54 slot 174 and five more callers)
constexpr uint64_t kFriendAcquainted = 0x178;   // u8 "ours" with no parents (0x28538c reads; 0x296770 on Cloud Island, 0x3b83c4 set)
constexpr uint64_t kFriendFlag17a = 0x17a;   // u8 set by script callback slot 175 (0x4ab268)
constexpr uint64_t kFriendOnce17d = 0x17d;   // u8 once-gate of 0x3a83a0's friendship (0x3a8954 reads, 0x3a8d44 sets)
// ---- gimmick ownership (pkp_coop_owner.cpp; modding-docs coop-v2/role-census/build/owner.md) ----
constexpr uint64_t kOwnIndexOf = M(0x27a9a8);          // () -> u8 this process's member index (NM+0xb3381), the owner byte's value
constexpr uint64_t kGimmickOwnerApply = M(0x59d700);   // (&kind, x, y, z, &idx, take, quiet, slot): an ownership take or release
constexpr uint64_t kGimmickOwnerMsg = M(0x7d79e8);     // (msg): builds a SyncGimmickOwnership message
constexpr uint64_t kSendToHostForced = M(0x33c25c);    // (msg): sends a message to the host, past the NM+0xb3348 send gate
constexpr uint64_t kSendGate = M(0x27ede4);           // () -> u8 NM+0xb3348, the gate 0x2cb584 drops a message at
// ---- a building's completion (pkp_coop_builddone.cpp; modding-docs coop-v2/sync-overhaul/RE-Q3-Q4-Q6-scenes.md Q3) ----
constexpr uint64_t kBuildDoneNotice = M(0x148988);   // (SC, s8 type >= 1): contents notice kind 23 "building completed" on list kBuildListDone
constexpr uint64_t kBuildTypeSlot = V300(0x5c0ull, 0x5a8ull);          // building vt+: (obj) -> s8 its building type (id 1..0x7f)
constexpr uint64_t kBuildState = V300(0x55ull, 0x51ull), kBuildSlot = V300(0x5dull, 0x59ull);   // building +: s8 its build state (0xc done), u8 its build record (0xff none)
constexpr uint64_t kBuildStep = V300(0x5bull, 0x57ull);   // building +: u8 its scaffold step, advanced only past the tick 0x86adb0's gates (BUILD-KIT-TIMER-RE.md)
// The stage data's 16 build records, **(main + kCharaStatusRoot) + kBuildRecords + i * kBuildRecordSize: +0 the object's 6-byte key
// (0x7716c0 takes a pointer to it), +6 bit 0 active, +0x18 s8 the state SetBuildState mirrors (0x129b40, BUILDING-RE 2).
constexpr uint64_t kBuildRecords = V300(0xa54370ull, 0xa316b0ull), kBuildRecordSize = 0x30, kBuildRecordActive = 6, kBuildRecordState = 0x18;
constexpr uint32_t kBuildRecordCount = 16;
constexpr uint64_t kPlacedObjectByKey = M(0x7fbce0);   // (&6-byte key) -> the placed object, or 0 (a tree lookup)
// Building vt+0x6b8, the completer (obj): state 9 -> 0xc. Host arm: SetBuildState(obj, 0xc, 0xff, 0), kBuildDoneNotice, +0x61 = 1;
// visitor arm: 0xb here, 0xc sent. Does not check +0x51 == 9 (its caller does); reads no cutscene or runner state.
constexpr uint64_t kBuildConfirm = M(0x91dda8);
// Building vt+0x4b8 (obj), one slot, two bodies (lift c_049; caller not settled statically: no 1-argument vt+0x4b8 call found).
// kBuildComplete, class 0x327d8d8: type vt+0x5a8 < 1 returns; row +0x40 == 7 calls vt+0x6c0; then the same two arms as kBuildConfirm
// (host: SetBuildState(obj, 0xc, 0xff, 0), kBuildDoneNotice, +0x61 = 1; visitor: +0x51 = 0xb, tail vt+0x4f8(obj, 0xc)). No state test.
// 0x8739f8, classes 0x327cf68 / 0x327e248: if vt+0x890(obj), host SetBuildState(obj, 0xa, 0xff, 0), visitor vt+0x4f8(obj, 0xa).
constexpr uint64_t kBuildComplete = M(0x918c48);
constexpr uint64_t kBuildVtComplete = V300(0x4d0ull, 0x4b8ull);        // building vt+: the slot both bodies above fill
constexpr uint64_t kQuestStage = M(0x12a768);        // (quest id) -> u8 the quest's stage (its row +0xad)
// ---- the contents scheduler SC = *(*(main + kGameState) + kContentsScheduler) (RE-Q5-Q11-Q14-scheduler.md 14.1) ----
constexpr uint64_t kContentsScheduler = V300(0xf8ull, 0xd8ull);
constexpr uint64_t kContentsSchedulerTick = M(0xbea00);   // (sched, 0, dt)
constexpr uint64_t kGmStoryGateOff = V300(0xf0ull, 0xd0ull), kGmStoryPumpOff = V300(0x43a108ull, 0x3b9328ull);
constexpr uint64_t kStoryPumpTick = M(0xc4660);           // (gm + kGmStoryPumpOff, dt)
constexpr uint64_t kContentsLists = V300(0x79338ull, 0x786b8ull), kContentsListSize = 0x4208;   // SC +: 39 trigger lists; 0..2 the polled ones
constexpr uint64_t kContentsPolled = kContentsLists;   // SC +: the first polled records' list (trigger mask 0, script ids < 6000)
constexpr uint64_t kBuildListDone = kContentsLists + 24 * kContentsListSize;   // = 0xdb778: list 24, the one 0x136308 posts kind 23 on
// The lists the member's notices evaluate (a notice evaluates its own list only, 14.3.1), with the condition leaf each one's
// records test (RE-Q5-Q11-Q14-scheduler.md, the leaves): talked to 0x1355ec, the three "event ended" notifiers, "object used" 0x135cf4 / 0x135d80.
constexpr uint64_t kContentsTalkedList = kContentsLists + 4 * kContentsListSize;    // = 0x88ed8
constexpr uint64_t kContentsEndedList = kContentsLists + 5 * kContentsListSize;     // = 0x8d0e0
constexpr uint64_t kContentsUsedModeList = kContentsLists + 14 * kContentsListSize; // = 0xb2328
constexpr uint64_t kContentsUsedList = kContentsLists + 15 * kContentsListSize;     // = 0xb6530
// Leaves: [kind, negate, args...]: 0x3f2 u16 +8 the data id; 0x3fc u16 +8 the scene; 0x406 u16 +8 the id; 0x51e u16 +8 the object,
// u16 +12 the use; 0x514 the same and u32 +16 the mode (1: any).
constexpr uint32_t kCondTalked = 0x3f2, kCondSceneEnded = 0x3fc, kCondIdEnded = 0x406, kCondUsed = 0x51e, kCondUsedMode = 0x514;
static_assert(kContentsTalkedList == V300(0x89b58ull, 0x88ed8ull) && kContentsEndedList == V300(0x8dd60ull, 0x8d0e0ull) &&
              kContentsUsedModeList == V300(0xb2fa8ull, 0xb2328ull) && kContentsUsedList == V300(0xb71b0ull, 0xb6530ull),
              "the notices' lists");
// A trigger list: +0x10 its first node, u32 +0x24 its record count; a node: +0 the record, +0x10 the next node; a record: u32 +0
// its content entry index, u32 +4 its record id; entry i < 0x2d at SC + 0x180 + i * 0x25c8: u16 +4 its content id, u32 +8 its
// status (alive below 3).
constexpr uint64_t kContentsListFirst = 0x10, kContentsListCount = 0x24, kContentsNodeNext = 0x10;
constexpr uint64_t kContentsRecEntry = 0, kContentsRecId = 4;
constexpr uint64_t kContentsEntries = 0x180, kContentsEntrySize = 0x25c8, kContentsEntryId = 4, kContentsEntryStatus = 8;
constexpr uint32_t kContentsEntryCount = 0x2d, kContentsEntryAlive = 3;
// A record's state (RE-Q5-Q11-Q14-scheduler.md 14.1): u8 +0xc (bits 0..1: disabled), u32 +0x10 its mode (1: edge), u16 +0x2c (bit 0
// an edge record is done, bit 1 queued to run), u64 +0x38 its condition words ([kind, negate, args...]; 0x1869e AND / 0x1869f OR
// nodes have u32 +0xc their body's size in words, children from +0x10).
constexpr uint64_t kContentsRecOff = 0xc, kContentsRecMode = 0x10, kContentsRecState = 0x2c, kContentsRecCond = 0x38;
constexpr uint32_t kContentsCondAnd = 0x1869e, kContentsCondOr = 0x1869f;
// The active entries the tick 0xb50a0 walks: u32 SC + 0 their count, then u64 pointers at SC + 8 + i * 8 (its free pass reads
// entry 0's at SC + 0x170); an entry whose status is below kContentsEntryLoaded is still loading (the tick returns there).
constexpr uint64_t kContentsActive = 0, kContentsActiveList = 8, kContentsActiveFirst = 0x170;
constexpr uint32_t kContentsEntryLoaded = 2;
// The gate 0x1353a0 and the tick open with (RE-Q5-Q11-Q14-scheduler.md 5.1): GM + kStateStoryOn bit 0 set, kContentsHold() bit 0
// clear, kContentsPlayerHold(GM) bit 0 clear. Closed, the notifier returns 0 and queues nothing (the notice is lost).
constexpr uint64_t kStateStoryOn = V300(0xacull, 0x8cull);
constexpr uint64_t kContentsHold = M(0x59cf20), kContentsPlayerHold = M(0xbec6c);
// ---- the pool of every loaded content's records, and the content files (RE-Q17-Q22.md Q17; self-checked by pkp_coop_reconcile.cpp) ----
// SC + kContentsPoolCount u32 the pool's records (< kContentsPoolMax), record i at SC + kContentsPool + i * kContentsPoolRecSize; the pool
// is never compacted, a spent record stays in it. A record: u32 +0 its entry index, +4 its id, +0x10 its mode, u64 +0x40 its action
// list (in the content file), +0x48 its progress (the save's record: u8 +0xc the state, 2 = a mode-0 record that ran its last action).
// Each active entry holds its records: u32 entry + kContentsEntryRecCount their count, u64 pointers from entry + kContentsEntryRecs.
// A content's file: SC + kContentsFiles + content * 8 -> a descriptor (u8 +kContentsFileLoaded set), u64 +kContentsFilePtr the file:
// u32 [0] the record count, [1 + i] the byte offset of header i; a header's words: [0] id, [3] mode, [9] the action list's offset,
// [10] its action count (actions.md section 0).
constexpr uint64_t kContentsPoolCount = V300(0x6d7b0ull, 0x6cb30ull), kContentsPool = V300(0x6d7b8ull, 0x6cb38ull), kContentsPoolRecSize = 0x50;
constexpr uint32_t kContentsPoolMax = 600;
constexpr uint64_t kContentsRecActions = 0x40, kContentsRecProgress = 0x48, kContentsProgId = 8, kContentsProgState = 0xc;
constexpr uint8_t kContentsProgSpent = 2;
// Progress u8 +0xe flags: bit 0 an edge record is done; bit 1 the record was queued to run, set only by the queue paths 0x133020 (the
// poller's fill) and 0x132a40 (the resume) beside the record's queued bit and progress state 1, and read by the condition 0x1266a0
// (leaf kCondRecordRan, "record N ran"). A record's +0x2c bit 0 (kContentsRecState) is its edge done bit.
constexpr uint64_t kContentsProgFlags = 0xe;
constexpr uint8_t kContentsProgRanBit = 0x2;
constexpr uint16_t kContentsRecDoneBit = 0x1;
constexpr uint64_t kContentsRecRuns = 0x22;   // u16: the record's finished runs since its content's load
constexpr uint64_t kContentsEntryRecCount = 0x12e8, kContentsEntryRecs = 0x12f0;
constexpr uint64_t kContentsFiles = 0x6a5a8, kContentsFileLoaded = 0x28, kContentsFilePtr = 0x30;
constexpr uint32_t kContentsFileMax = (kContentsPoolCount - kContentsFiles) / 8;   // the table ends at the pool's count
// The notices a record waits on again: "scene ended" 0x1356b8(SC, scene) on kContentsEndedList, "building completed" kBuildDoneNotice
// on kBuildListDone; the first live creature of a data id 0x28cc60(player manager, id); a walk to a block point 0x11a544.
constexpr uint64_t kSceneEndedNotice = M(0x147d38), kFirstResidentOf = M(0x2b5840), kWalkToPoint = M(0x129fe4);
constexpr uint32_t kCondRecordRan = 0x1, kCondBuildDone = 0x5eb, kCondCharInBox = 0xd52;
constexpr uint32_t kActPlayScene = 0x7d0, kActWalk = 0xdc3;
// ---- a content's own saved state (pkp_contents_state.h) ----
// Each content entry keeps a 0x540-byte block in the save, found from the entry's u32 +0 (its save slot): slots 0..4 at
// R + kContentSaveCommon + slot * kContentSaveBlock (CMNDAT), 5..44 at R + kContentSaveStage + (slot - 5) * kContentSaveBlock
// (STGDAT), 45 and up at R + kContentSaveCommon. Inside: +0x330 s32 counters[32], +0x3b0 flag bits[32] (bit f & 7 of byte f >> 3),
// +0x3fc timers[16] x 0x14 (+0 float seconds, +4 u32 running). Six actions write it, and nothing else: each handler is
// (words, entry index), checks the entry (alive, status <= 2) and its argument range, then stores; no call but 0x12be94's setter
// 0x12bf24, no role test (REA / capstone of 0x12be94, 0x12bfb8, 0x12c074, 0x12c12c, 0x12c1e4, 0x12c2a4 and their cases in 0x12f690):
//   [0x1, flag 0..31, 1 set | 2 clear]   0x12be94   flag      [0xa, timer 0..15]   0x12bfb8   timer running = 1
//   [0x14, counter 0..31, n]             0x12c1e4   counter += n   [0xb, timer]   0x12c074   timer running = 0
//   [0x15, counter 0..31, n]             0x12c2a4   counter = n    [0xc, timer]   0x12c12c   timer seconds = 0
// Leaf [0xa, negate, flag, 1 set | 2 clear]: 0x1267b4 reads the bit through 0x126868(entry, flag).
constexpr uint32_t kActContentFlag = 0x1, kActContentTimerOn = 0xa, kActContentTimerOff = 0xb, kActContentTimerZero = 0xc;
constexpr uint32_t kActContentAdd = 0x14, kActContentSet = 0x15;
constexpr uint64_t kContentFlagAction = M(0x13e164), kContentTimerOnAction = M(0x13e288), kContentTimerOffAction = M(0x13e344);
constexpr uint64_t kContentTimerZeroAction = M(0x13e3fc), kContentAddAction = M(0x13e4b4), kContentSetAction = M(0x13e574);
constexpr uint32_t kCondContentFlag = 0xa, kContentFlagCount = 32, kContentCounterCount = 32, kContentTimerCount = 16;
constexpr uint32_t kContentFlagSet = 1, kContentFlagClear = 2;
constexpr uint64_t kContentSaveCommon = V300(0x6b1e10ull, 0x6a54f0ull), kContentSaveStage = V300(0x987c60ull, 0x9659a0ull), kContentSaveBlock = 0x540;
constexpr uint64_t kContentCounters = 0x330, kContentFlags = 0x3b0, kContentTimers = 0x3fc, kContentTimerSize = 0x14;
constexpr uint64_t kContentTimerRunning = 4;
constexpr uint32_t kContentSaveStageSlot = 5, kContentSaveSlotEnd = 45;
// ---- a content's "play scene" command 2000 (pkp_coop_contents.cpp) ----
// kPlayScene(cmd) queues the scene, u16 at cmd + kPlaySceneCmdScene (valid 1..kPlaySceneMax), with 0x2e6ce0. Its only caller is
// the content interpreter's case 0x12fa1c, so a call that returns to kPlaySceneFromRecord is a record's run.
constexpr uint64_t kPlayScene = M(0x13d808), kPlaySceneCmdScene = 4, kPlaySceneFromRecord = M(0x142020);
constexpr uint32_t kPlaySceneMax = 2999;   // scene ids 1..2999 (0x3ad540's bound 0xbb7 too)
// ---- an event chain that ends faded out (pkp_coop_fadeout.cpp; RE in its header) ----
// The fades: kFadeIn(s0 seconds, w0 layer, w1, w2, w3) as the runner's cleanup calls it (1.0, slot, 0, 0, 0); kFadeIsOut(layer) is
// true while that layer's fade stands out (black); kFadeBusy(layer) while a fade runs. The cleanup's tail gates (0x480124..0x4801dc):
// runner +kRunnerFlags bit 1 clear, byte FM + kFieldFadeHold == 0 (FM = *(main + kFieldMgr)), no stage-change request,
// kMinigameHalves(X) >= 2 and X + kMinigameMode >= 2 (X = *(main + kMinigame)), slot == 0xbde18() (always 0).
constexpr uint64_t kFadeIn = M(0xb84034), kFadeIsOut = M(0xb847c8), kFadeBusy = M(0xb8454c);
constexpr uint64_t kRunnerFlags = V300(0x201cull, 0x2006ull), kRunnerSlot = 0x2000;   // runner (kEventRunners above) +: u16 flags, u8 slot
constexpr uint64_t kFieldMgr = M(0x36e3e48), kFieldFadeHold = V300(0x343199ull, 0x327f19ull);
constexpr uint64_t kMinigame = M(0x36e3c28), kMinigameHalves = M(0xe2118), kMinigameMode = 0x510;
// ---- rooms: a house / the Center entered through its door (#1220; RE in pkp_coop_fadeout.h) ----
// The room manager *(main + kRoomMgr) holds one room sequence per local player p at + kRoomSeq + p * kRoomSeqSize (p 0 or 1). Sequence
// +: u32 state (0..9 entering 0x95a608, 10..19 leaving 0x95b258, kRoomSeqIdle and up (-1) idle), u32 the host's answer (-1 asked,
// 1 granted, set by 0x95d120 from AccessRoom_Response), u32 room key (the door's), f32 the game's own timer of states 2..6.
constexpr uint64_t kRoomMgr = M(0x36fb930), kRoomSeq = 0x4810, kRoomSeqSize = 0x80;
constexpr uint64_t kRoomSeqState = 0x60, kRoomSeqAnswer = 0x64, kRoomSeqKey = 0x44, kRoomSeqTimer = 0x6c;
constexpr uint32_t kRoomSeqIdle = 0x14;
// State 4 of room enter (0xa249c8 in 3.0.0 / 0x95a608 in 2.0.1a; #1297) waits on chunk ready in **(main + kGotChunkMesh) and four
// load-gate bytes in *(main + kMotionPackMgr) (bytes 0..2 outside 1..32, byte 3 > 4).
constexpr uint64_t kChunkTableOff = 0x6000030, kChunkReadyOff = 0x600d070, kChunkSlotStride = 0xc040;
constexpr uint64_t kRoomWaitByte0 = 0x769, kRoomWaitByte1 = 0x76a, kRoomWaitByte2 = 0x76b, kRoomWaitByte3 = 0x76c;
// The room entry 0x7b25a0(mgr, w1 player, x2 record: +8 u32 room id, +0xc u32, +0x10 u8 kind, +0x12 u8), the room exit
// 0x7b3ca0(mgr, w1 player, w2 room index + 1, ...); the host's AccessRoom_Request handler 0x54dde4(msg: +0x34 u8 member,
// +0x38 u32 room, +0x40 u8 kind 0 enter / 1 leave / 2) and a member's AccessRoom_Response apply 0x54e0ac(msg: +0x34 u32 room,
// +0x38 u8 result, +0x39 u8, +0x3a u8 granted); the answer setter 0x95d120(seq, w1, w2).
constexpr uint64_t kRoomEnter = M(0x83fa80), kRoomLeave = M(0x841180), kRoomAskHost = M(0x5b2844), kRoomAnswer = M(0x5b2b0c), kRoomAnswerSet = M(0xa274e0);
// What else the cleanup releases for its slot (RE: CAMERA-HOLD-RE). The slot hold table T = *(main + kSlotHolds), row = T + slot * kSlotHoldRow:
// kSlotHoldCount entries of {u8 flag at row + kSlotHoldFlag + 8 i, u32 kind at row + kSlotHoldKind + 8 i}, u8 row + kSlotHoldTop the entry
// 0x10a2c4 picked as the top one. A script command sets one (0x43b0e0 -> 0xc8b68, kind 6); kSlotHoldRelease(slot, s0 -1.0) clears the
// entries of kind kSlotHoldScript and re-picks the top (the cleanup 0x480100 and the script's release command are its only callers).
// Also in the cleanup: character +kCharState bit kCharEventBit cleared (0x47f3b0), the object at runner +kRunnerObject let go (0x47fa28).
constexpr uint64_t kSlotHolds = M(0x36e3e28), kSlotHoldRow = 0x40, kSlotHoldFlag = 0x18, kSlotHoldKind = 0x1c, kSlotHoldTop = 0x48;
constexpr uint64_t kSlotHoldRelease = M(0xd47a8);
constexpr uint32_t kSlotHoldScript = 6, kSlotHoldCount = 6;
constexpr uint64_t kCharState = V300(0x25ceull, 0x2426ull), kRunnerObject = 0x1f50, kInputLockBytes = V300(0xb83aull, 0xa9eaull);   // kInputLockBytes: 3 bytes, lock bit id i = bit i
constexpr uint8_t kCharEventBit = 0x08;
constexpr uint64_t kTimeZonePhase = V300(0x4b0d06ull, 0x4a4402ull);   // save root +: m_eTimeZoneDirectionPhase (1: the clock tick 0x1f9e68 still fades in)
// ---- id bounds, one definition each (census A-251; pkp_coop_schema.h checks the ones the generated field table counts) ----
constexpr uint32_t kCreatureMax = 0x3ff;   // creature data ids 1..0x3ff
constexpr uint32_t kDexMax = 999, kHabitatMax = 500, kTipMax = 0x1f3;   // dex no. 1..999, habitat 1..500, tip / tutorial id 1..0x1f3
// ---- the session's doors and the start (pkp_coop_doors.cpp, pkp_coop_title.cpp) ----
// The PC's Link Play screen: u32 +kLinkMenuState its state; kLinkMenuEnter(screen, state) enters one (it calls the entry 0xf282a8).
constexpr uint64_t kLinkMenuEnter = M(0x1023a4c), kLinkMenuState = 0xa4;
// The pause menu (UI class 0xba): u32 +kPauseMenuState its state, u8 +kPauseMenuMember the member a choice names (0xff: none);
// kPauseMenuEnter(menu, state, 1) enters one (it calls the entry 0xfb9ea0).
constexpr uint64_t kPauseMenuEnter = M(0x10d13f8), kPauseMenuState = 0xa4, kPauseMenuMember = 0x108;
// The UI objects: *(main+kUiOwner) +kUiList the list (8-byte entries), +kUiCount their number; the title is entry kTitleClass. The
// title object: u32 +kTitleState, u32 +kTitleResult (-1 until answered; 1 continue), u8 +kTitleInput (input on).
constexpr uint64_t kUiOwner = M(0x36e3ca8), kUiList = 0x18, kUiCount = 0x20, kTitleClass = 0x65;
constexpr uint64_t kTitleState = 0xa4, kTitleResult = 0xa8, kTitleInput = 0xb8;
constexpr uint64_t kTitleNameMissing = M(0x10848b0); // () -> bit 0: the player's name needs the name entry before the save continues
// Save root + kSaveFlags (the CMNDAT header copy): bit kSaveUncleanExit = the last save was written online ("did not disconnect").
constexpr uint64_t kSaveFlags = 0xa0;
constexpr uint8_t kSaveUncleanExit = 0x2;
constexpr uint8_t kSaveFlagStory = 0x1;   // bit 0: story-line step action 9 sets it (L); a co-op group record field
// ---- the open screens (ui/pkp_screens.cpp) ----
// A player's open-screen stack: [[main+kUiOwner] + kUiStacks + 8 * player] -> {screen** data, u64 count}, the last entry on top (0
// entries in the world: the world HUD is not on it; the title screen, class kClassTitle, is on it before the save loads). A screen or
// widget object: +kUiId -> {u16 class, u32 instance}, +kUiChildren its children (kChildOf), +kUiSelectors -> {.., +kSelList selector**
// data, +kSelListCount u64 count}. A selector: +kSelModel -> {entries, +8 i32 entry count}, +kSelColumns i32, +kSelIndex i32 the
// selected index (row * columns + column).
constexpr uint64_t kUiStacks = 0x10f8, kUiId = 0x38, kUiChildren = 0x48, kUiSelectors = 0x80, kSelList = 0x8, kSelListCount = 0x10;
constexpr uint64_t kSelModel = 0x8, kSelModelCount = 0x8, kSelColumns = 0x78, kSelIndex = 0x98;
// UI classes of the screens the touch code tells apart (the id record's u16 class).
constexpr uint16_t kClassBag = 0x8d, kClassMainMenu = 0xba, kClassTalk = 0xa9, kClassRequests = 0xcb, kClassDlc = 0x16d, kClassTips = 0xdd;
constexpr uint16_t kClassTitle = 0x65, kClassDex = 0xc3;
constexpr uint16_t kClassPcTop = 0x10a;   // the PC's top page (its entry buttons)
constexpr uint16_t kClassPhoto = 0xa2;         // photo mode: its own stack screen, no selector (a probe run)
// ---- direct selection (ui/pkp_select.cpp) ----
// A selector (above): +kSelCallback the changed callback fn(owner, arg) -> bool (true: play the move sound), +kSelOwner / +kSelArg its
// arguments, u16 +kSelSound the move sound id, u8 +kSelNoInput nonzero while it takes no input. kSelSet(selector, index, as a move)
// stores index and previous and scrolls to it (an index outside the model is not stored); it does not call the callback.
constexpr uint64_t kSelCallback = 0x18, kSelOwner = 0x20, kSelArg = 0x28, kSelSound = 0x70, kSelNoInput = 0xa5;
constexpr uint64_t kSelSet = M(0xf8efe0);
constexpr uint64_t kPlaySound = M(0x957ac);        // (player index, sound id), as the selector's input step plays the move sound
// The bag screen: i32 +kBagState (1 browsing, 3 an item carried, 5 the page slide, 6 a dialog); u8 +kBagContainer the open
// container's panel kind, 0 the bag alone (a storage box opens the same screen with its panel; ui/pkp_box_tabs.cpp reads it so).
constexpr uint64_t kBagState = 0x160, kBagContainer = 0x168;
constexpr int32_t kBagBrowsing = 1, kBagCarrying = 3, kBagPageSlide = 5;   // kBagState values
// i32 +kBagGridFirst / +kBagGridLast and +kBagHandyFirst / +kBagHandyLast: selector 0's first and last index of the bag grid (the
// shown page's slots: up to 30, fewer on a smaller bag or a short last page) and of the handy bag row (0..29 and 30..39 offline with
// no container and a 40-slot bag). With no handy bag the build (main+0xfeea6c) stores -1 into both handy fields. Selector 1 is the
// bag's L / R page selector, its index the page shown.
constexpr uint64_t kBagGridFirst = 0x180, kBagGridLast = 0x184, kBagHandyFirst = 0x188, kBagHandyLast = 0x18c;
constexpr int kBagPageSlots = 30, kHandySlots = 10;   // the grid's slots per page; the handy bag row's slots (the bag and the HUD pouch)
// The main menu screen: i32 +kMenuInput 1 while it takes input; a node graph, 0x28 bytes a node {u32 id, node* up, down, left,
// right}: +kMenuNodes -> the nodes, u64 +kMenuNodeCount, +kMenuCurrent / +kMenuPrevious the node pair its d-pad handlers write.
// kMenuMoved(screen, direction) redraws cursor, highlight and title for the current node (direction matters on a page change only).
constexpr uint64_t kMenuInput = 0xa4, kMenuNodes = 0xd8, kMenuNodeCount = 0xe0, kMenuCurrent = 0xf0, kMenuPrevious = 0xf8;
constexpr uint64_t kMenuNodeSize = 0x28, kMenuMoved = M(0x10e06a8);
// The talk window screen (choice boxes): kTalkChoices(screen) -> its choice list widget (child 0x4eb, class 0x27), selector 0 the
// choices, i32 +kWidgetShown its state (kWidgetShowing, kWidgetStateShown while shown; the prompt list's states below). Its layout has
// kChoiceParts parts (kLayChoices), one window per count 2..6 (6 the most a box holds): parts 0..4 are the bottom five rows,
// bottom-aligned (count c shows parts 5 - c..4), part 5 is drawn one row above part 0 and only a 6-row box shows it (a phone log
// 2026-12-01: part 5 at y 254..362 over part 0 at 345, a 91 px pitch). Proven for counts 2, 4, 5 and 6, inferred for 3.
constexpr uint64_t kTalkChoices = M(0x10f8b54), kWidgetShown = 0x90;
constexpr int32_t kWidgetShowing = 1, kWidgetStateShown = 2;
constexpr int kChoiceParts = 6;
// The Pokedex / Habitat Dex screen (kClassDex): selector 0 the category tabs (three). Its Pokedex list is the
// child kDexList of class kClassDexList: the screen's tab change (main+0xf99920) and its other list code ask
// kChildOf(screen + 0x48, 0x560) and check the class 0xbd (static RE; 0x55f is a second 0xbd child the screen refreshes with it, the
// Habitat Dex lists are 0x561 / 0x565, class 0xb9). The list's selector 0 is the grid cursor (8 columns, set up by the list's init
// main+0xf964c0); its changed callback main+0xf9669c redraws the cells (main+0xf973a0): cell k (0..55, element 0x335 + k, the pane
// numbered k) shows entry (first row + shift) * columns + k, i32 +kSelFirstRow the first row shown, the shift (rows) by the selector's
// i32 scroll state +kSelScroll: i32 kDexRowShift[state] for states below 12 but 3, -3 for 3 and 12, else 0 (states seen at rest: 9
// after the open, run 2026-11-30).
constexpr uint32_t kDexList = 0x560;
constexpr uint16_t kClassDexList = 0xbd;
constexpr uint64_t kSelScroll = 0x90, kSelFirstRow = 0xa0, kDexRowShift = M(0x29879b4);
// i32 +kSelRows: a list selector's visible rows (Pokedex 4, Habitat Dex 3, Tips 6, Settings 3; probe run 2026-11-30).
constexpr uint64_t kSelRows = 0x7c;
// The other child lists the touch map reads (kChildOf(screen + kUiChildren, id) and its class; probe run 2026-11-30, each one's
// selector 0 the cursor and its d-pad moving it): the Habitat Dex grid (on kClassDex, 4 columns, 3 rows; 0x564 is a second 0xb9 that
// takes no input), a Pokedex entry page's tabs (three: R moved it), the Tips topic list (on kClassTips, 6
// rows), the Settings rows (on kClassSettings, 3 rows and a fourth half under the description strip).
constexpr uint32_t kHabitatList = 0x565, kDexPage = 0x561, kTipsList = 0x2cd, kSettingsList = 0x159;
constexpr uint16_t kClassHabitatList = 0xb9, kClassDexPage = 0xc4, kClassTipsList = 0xdb, kClassSettingsList = 0x5c;
constexpr uint16_t kClassSettings = 0x62;      // Settings opened from the main menu (0x61 is the title's, not mapped)
// The Habitat Dex details page (a habitat card opened, on kClassDex): child kHabitatDetails, class kClassHabitatDetails, selector 0 the
// habitat's Pokemon (count up to 6, 2 columns, 3 rows; the Habitat grid 0x565 reads not shown meanwhile). Each is a round button
// part kLayRoundButton (kHeadRoundButton, numbered 1 when selected, else 0; 216 px) in two columns, x 142 (left) and 1474 (right),
// rows from y 204 at a 218 px pitch; index = row * 2 + column (a phone probe 2026-12-01, and a phone run's taps on them).
constexpr uint32_t kHabitatDetails = 0x566, kLayRoundButton = 749005939u;
constexpr uint16_t kClassHabitatDetails = 0xc6;
constexpr float kRoundTop = 204.f, kRoundPitch = 218.f;
// Daily challenges (kClassChallenges, pushed by the PC's top-left button): the cards are child kChallengeCards, class
// kClassChallengeList (static RE 2026-11-30: the screen's code at main+0xf021ac.. asks kChildOf(screen + 0x48, 0x332) and checks 0x115).
constexpr uint16_t kClassChallenges = 0x110, kClassChallengeList = 0x115;
constexpr uint32_t kChallengeCards = 0x332;
// The PC's Shop (pushed by its top-right button; the same screen layout as kClassChallenges): its item cards are child kShopList, class
// kClassShopList (a phone probe 2026-12-01, kChildOf ids 0..0x7ff at a finger landing: selector 0 the cursor, count 177, 5 columns, 2
// rows reported and a third in view, first row and scroll state as the Pokedex list's).
constexpr uint16_t kClassShop = 0x111, kClassShopList = 0x10b;
constexpr uint32_t kShopList = 0x32e;
// The PC's item list (bottom row, middle button): its three rows are child
// kPcItemsList, class kClassPcItemsList, selector 0 (count 3, 1 column; a phone probe 2026-12-01). Each row is a kNameButton [item] of
// layout kLayPcItemsRow, 884 x 190 at x 128 (one column: a row's own x is its column), y kPcItemsTop + kPcItemsPitch * row.
constexpr uint16_t kClassPcItems = 0x12d, kClassPcItemsList = 0x149;
constexpr uint32_t kPcItemsList = 0x2e4, kLayPcItemsRow = 3777591150u;
constexpr float kPcItemsTop = 207.f, kPcItemsPitch = 210.f;
// The L / R header (layout kLayHeader, the Pokedex's, Settings', Tips'): its tab icons at the top are parts numbered by tab, their
// names' stem (the name without its number) hashed FNV-1a 32 to kHeaderTabStem (pane dump of the Pokedex, run 2026-11-30: three
// parts 200 x 90 at a 96 px pitch, centres x 864 / 960 / 1056, part n = the Pokedex's selector 0 index n).
constexpr uint32_t kLayHeader = 1538580510u, kHeaderTabStem = 1461005959u;
// The player's selected slot (the world HUD's handy bag cursor): u16 at save root + kSelectedSlot (player 1), kHandySlot0 + n the
// handy bag row's slot n. kSetSlot(player character, slot) stores it; the HUD follows after kItemBarRefresh(player index, 1, 1).
constexpr uint64_t kSelectedSlot = V300(0x140de60ull, 0x13e0990ull), kSetSlot = M(0x317340);
constexpr uint32_t kHandySlot0 = 0x78;
// ---- from a finger to a target (ui/pkp_touch_map.cpp) ----
// Layout ids (stable across runs and devices) of the entry panes the touch map reads, with the entry pane names it numbers.
constexpr uint32_t kLayBagGrid = 4084873301u;    // item slots (kStemItemSlot) numbered NN = 30 * page + slot
constexpr uint32_t kLayBoxGrid = 2781949366u;    // the same slots 0..19 (2 rows of 10): an open storage box's own grid, above the bag
// A standard storage box's slots: selector 0 indexes 0..19, so the bag grid starts at 20 (+kBagGridFirst; a probe run 2026-11-27 and the
// a phone run 2026-11-30: count 60, bag slot k = 20 + k). A big box (three pages of 20) is the same: its selector 0 holds the shown
// page's 20 slots (a phone probe 2026-12-01).
constexpr int kBoxPageSlots = 20;
constexpr uint32_t kLayDexList = 3762217574u;    // the Pokedex list (class 0xbd): its cells are cursor-flagged panes numbered k (kDexList)
// The child lists' cells, fixed in place while the content scrolls through them, numbered k in reading order like the Pokedex's (probe
// run 2026-11-30): the Habitat Dex cells kStemHabitatCard (0..11, 344 x 240 at a 322 x 240 pitch, the card's own part
// marks the selected one), the Tips topics kStemTip (0..5, 732 x 120).
constexpr uint32_t kLayHabitatList = 2589110226u, kLayTipsList = 3635617455u;
// The challenge cards: one instance of the card part per card shown, no number (a phone run 2026-12-01, 80 challenges,
// 3 columns, 2 rows in view and a third under the prompts): kHeadChallengeCard [item] the card, 608 x 344, at
// x kChallengeLeft + kChallengeColPitch * column, y kChallengeTop + kChallengePitch * row at rest.
constexpr uint32_t kLayChallengeCard = 1054866666u;
constexpr float kChallengeLeft = 48.f, kChallengeTop = 210.f, kChallengeColPitch = 608.f, kChallengePitch = 368.f;
// The Shop's cards: one instance of layout kLayShopCard per card shown, no number: kNameShopCard [item], 312 x 308, at x
// kShopLeft + kShopColPitch * column, y kShopTop + kShopPitch * row at rest (a phone probe 2026-12-01: 196 / 804 x 183 at first row 0,
// 196 x 182 / 500 at first row 4).
constexpr uint32_t kLayShopCard = 859201789u;
constexpr float kShopLeft = 196.f, kShopTop = 182.f, kShopColPitch = 304.f, kShopPitch = 318.f;
// Panels drawn inside the PC's screen (static reading): the environment level details' comfort lines (0x11a, drawn only while the
// details are open; the level badge of the details' own layout 2759345121 is drawn on the top page too; five lines 1386 x 128 at
// x 267 from y 378, d-pad down / up scrolls them a line, a phone run 2026-12-01) and the checkbox popup 0x109. The PC's popup 0x100's
// layout is not known: 3540116391, taken for it from the static reading, is the event badge on the Shop button (a phone probe
// 2026-12-01), drawn on the PC's own page, so it is no panel.
constexpr uint32_t kLayComfortLine = 1579343493u, kLayPcCheckbox = 3535661297u;
constexpr float kComfortPitch = 128.f;   // a comfort line's height (static reading 1386 x 128): one step of the details' scroll
// A push button part kHeadInputButton: a PC page's button (1363..1875 x 823..951, its
// screen 0x127 has no selector; A confirms it; a phone probe 2026-12-01).
constexpr uint32_t kLayInputButton = 2103664201u;
// The Shop item detail's (screen 0x10f) one button, buy: part layout kLayShopBuyButton (class 0x10e), kHeadBuyButton
// 774..1146 x 743..863 with a Confirm (A) prompt (a phone probe 2026-12-01).
constexpr uint32_t kLayShopBuyButton = 90529354u;
// Settings rows: one instance of the row part per row shown, no number: kNameSettingsRow the row (1424 x 180), rows at y kSettingsTop +
// kSettingsPitch * slot at rest; a 2 to 4 value row has a strip of layout kLaySettingsValues inside it: kStemSettingsValue value k
// left to right, kNameValueCursor on the current value (probe run 2026-11-30).
constexpr uint32_t kLaySettingsRow = 2408049848u, kLaySettingsValues = 628456233u;
constexpr float kSettingsTop = 172.f, kSettingsPitch = 190.f;
constexpr float kSettingsLeft = 248.f, kSettingsRight = 1672.f;   // the rows' x range (kNameSettingsRow 248..1672, same probe)
// A Pokedex entry page's tab strip: kStemDexPageTab k (60 x 60 at a 92 px pitch) over tab k's icon (probe run 2026-11-30).
constexpr uint32_t kLayDexPageTabs = 2602808363u;
constexpr uint32_t kLayHandyRow = 2043459221u;   // the same slots 0..9: the bag's handy bag row and the world HUD's quick pouch
constexpr uint32_t kLayMainMenu = 2816112205u;   // kStemMainMenuNode N, N = the node
constexpr uint32_t kLayChoices = 936515796u;     // kStemChoicePart N, six parts (kChoiceParts): index as touch_map's choice_index
constexpr uint32_t kLayRequests = 1923091978u;   // kStemRequestCard N, N = selector 0's index
constexpr uint32_t kLayDlc = 2862752903u;        // kStemDlcTile N (selector 0), kStemDlcButton M (selector 1 = M + 1)
// The PC (kClassPcTop): its buttons are parts of layout kLayPcTopRow (the top row, two: selector 1's
// columns) and kLayPcBottomRow (the bottom row, three: selector 2's), one kNamePcTopRow / kNamePcBottomRow [item] per
// instance; selector 0 is the row (a probe run 2026-11-27).
constexpr uint32_t kLayPcTopRow = 993504250u, kLayPcBottomRow = 1550248833u;
// The bag's carried stack (an item picked up with Swap): its own layout, kNameFrame its root, a tile,
// kNameDragIcon, kNameDragCount the count; drawn above the right of the cursor's slot (a phone run 2026-11-30).
constexpr uint32_t kLayDragItem = 3437266175u;
// Photo mode's round buttons: kNameButton [item] instances, five: Y (frame), X (selfie), A (the shutter), left to right, each with a glyph
// pane, and two small ones beside Y and X with none. The glyph panes all have one name (kHeadKeyGlyphWide; the game sets each
// one's sprite), so the button is the instance's place (a phone run 2026-11-30); the drawn disc is kNamePhotoDisc (Y, X) or kNamePhotoShutterDisc (A).
// The zoom bar's ZL / ZR glyphs are panes of another layout, named alike.
constexpr uint32_t kLayPhotoButtons = 1366979507u;
// The key guide action of the world's put-away prompt (B), shown while an item is in hand.
constexpr uint16_t kActionPutAway = 26;
// The bag's drop prompt (+): drops the selected stack at the player's feet, no picker or confirm (a desktop test 2026-12-01). The storage
// box's prompt sets have none (a phone shot). The touch modes give it no grown or finger margin; mode 2 presses it only
// after a hold (ui/pkp_menu_touch.cpp).
constexpr uint16_t kActionDrop = 136;
// A key guide row (data table 1523, 8 bytes: u16 input action, u8 second key, u8, u8 label, u8, u16 flags) asks for a hold when its
// label is one of these (static reading of the table): Y's pull and retrieve (20, 30), the bag's sort (120), D-up's part ways (123), A's
// visualize (177), ZL's focus (234). The action alone cannot tell them: the sort shares X's a130 with the swap, pull a153 with pick up.
constexpr uint32_t kGuideLabel = 4;   // the label byte's offset in the row
constexpr uint8_t kGuideHoldLabels[] = {20, 30, 120, 123, 177, 234};
// Key guide labels by meaning (static reading of the label table LD 4655; several labels share a word), for mode 2's prompt icons
// (ui/pkp_touch_feedback.cpp): close, back or quit; confirm; info or details; favourite; sort; settings.
constexpr uint8_t kGuideCloseLabels[] = {2, 3, 5, 58, 59, 67, 178};
constexpr uint8_t kGuideConfirmLabels[] = {4, 6, 63, 93, 205, 227};
constexpr uint8_t kGuideInfoLabels[] = {64, 76, 82, 111, 167, 212, 237};
constexpr uint8_t kGuideFavoriteLabel = 75, kGuideSortLabel = 89, kGuideSettingsLabel = 216;
// The world's interaction cross (the A / Y / X bubble beside a resident, Leave at the house exit; key guide cross 0x83): layout 291948134,
// kNameFrame its body (the large key and the three faint ones), kHeadCrossBackdrop + <set> its backdrop under the key and
// the text. Only the shown set's panes are drawn (a probe run). Also found by the pane scan beside the house exit
// bubble (x panes while it showed: the one layout id present only then).
constexpr uint32_t kLayBubbleCross = 291948134u;
constexpr uint32_t kLayMoveHud = 1387503661u;    // the world HUD's move wheel, bottom right: kNameMoveCentre = its centre (ZR, use the move)
// Pane names the touch map matches, hashed FNV-1a 32 (ui/pkp_menu_picture.h): kName* the whole name, kStem* the name without its
// trailing number (the number is the part's), kHead* its first `len` bytes (pane dumps and probe runs 2026-11-27 .. 2026-12-01).
struct NameHead { uint32_t hash; size_t len; };
constexpr uint32_t kNameFrame = 32807288u;           // a part's frame (its root): as wide as the longest text the part may hold
constexpr uint32_t kNameButton = 155426747u;         // a part's button pane (a PC item list row; the photo buttons' instances)
constexpr uint32_t kNameMoveCentre = 3510864501u;    // the move wheel's centre (kLayMoveHud)
constexpr uint32_t kNamePcTopRow = 2569326287u, kNamePcBottomRow = 2384772478u;   // the PC's buttons, per row part
constexpr uint32_t kNameShopCard = 859770681u;       // a Shop card (kLayShopCard)
constexpr uint32_t kNameSettingsRow = 4286629693u;   // a Settings row's frame (kLaySettingsRow)
constexpr uint32_t kNameValueCursor = 2748116859u;   // the marker on a Settings value strip's current value (kLaySettingsValues)
constexpr uint32_t kNameGaugeBar = 2718253064u, kNameGaugeKnob = 1981676328u;   // a Settings slider's bar and knob
constexpr uint32_t kNameDexPageL = 3235539828u, kNameDexPageR = 2614182138u;   // a Pokedex entry page's own L / R
constexpr uint32_t kNameHeaderL = 2914723992u, kNameHeaderR = 3149610658u;     // the L / R header's page buttons
constexpr uint32_t kNameKeyGuidePill0 = 2964010325u; // a key guide part's pill, instance 0 (a prompt's backdrop, never an entry)
constexpr uint32_t kNameDragIcon = 831974634u, kNameDragCount = 887662785u;   // the carried stack's icon and count text (kLayDragItem)
constexpr uint32_t kNamePhotoDisc = 3386197382u, kNamePhotoShutterDisc = 364106635u;   // a photo button's drawn disc (Y, X; the shutter A)
constexpr uint32_t kStemItemSlot = 923379525u;       // an item slot: bag grid, storage box grid, handy bag row, HUD pouch
constexpr uint32_t kStemMainMenuNode = 2111442524u;  // a main menu icon (kLayMainMenu), N = the node
constexpr uint32_t kStemChoicePart = 1626259655u;    // a choice part (kLayChoices), N = 0..5 (kChoiceParts)
constexpr uint32_t kStemRequestCard = 544788199u;    // a Requests card (kLayRequests), N = selector 0's index
constexpr uint32_t kStemDlcTile = 245124790u, kStemDlcButton = 4196290977u;   // DLC: a tile (selector 0 N), a button (selector 1 N + 1)
constexpr uint32_t kStemHabitatCard = 1847529947u, kStemTip = 37125696u;      // a Habitat Dex cell, a Tips topic (numbered k)
constexpr uint32_t kStemDexPageTab = 479005959u;     // a Pokedex entry page's tab hit area (kLayDexPageTabs), k = the tab
constexpr uint32_t kStemSettingsValue = 188509788u;  // a Settings value strip's value k, left to right (kLaySettingsValues)
constexpr NameHead kHeadGroup = {3241650433u, 5};          // a grouping pane (no drawn entry of its own)
constexpr NameHead kHeadRoundButton = {1620731481u, 15};   // a habitat's round Pokemon button (kLayRoundButton)
constexpr NameHead kHeadChallengeCard = {155605183u, 19};  // a challenge card (kLayChallengeCard)
constexpr NameHead kHeadBagPage = {524510031u, 18};        // the bag's own L / R page buttons (left half L, right half R)
constexpr NameHead kHeadBoxPage = {3569542384u, 27}, kHeadBoxPageInner = {2954084914u, 24};   // a big box's own L / R (kLayBoxGrid)
constexpr NameHead kHeadKeyGuidePill = {2350543010u, 21};  // a key guide part's pill, drawn kPillMargin inside its pane
constexpr NameHead kHeadKeyGlyph = {3013365931u, 9}, kHeadKeyGlyphWide = {2280016886u, 11};   // a button glyph (two part families)
constexpr NameHead kHeadKey = {3561374648u, 8};            // any key pane of a key guide part
constexpr NameHead kHeadCrossBackdrop = {1755638872u, 32}; // the interaction cross's backdrop under the key and the text (+ its set)
constexpr NameHead kHeadInputButton = {2406722854u, 15};   // a push button part's button (kLayInputButton)
constexpr NameHead kHeadBuyButton = {2896524413u, 14};     // the Shop item detail's button (kLayShopBuyButton)
constexpr NameHead kHeadChoiceWindow = {893618954u, 16};   // a choice box's window, one per count 2..6 (kLayChoices)
constexpr NameHead kHeadTalkArrow = {2442164028u, 14};     // the talk window's advance arrow
constexpr NameHead kHeadWindow = {2638302034u, 4};        // a window sprite pane (a key guide pill, a backdrop)
constexpr NameHead kHeadGroupAny = {4147353540u, 4};      // a grouping pane, by its name's first four bytes
// The move wheel screen (L held, screen class 0xd8; found by x panes with the wheel open): 8 slots (its [item] panes)
// on a ring centred near canvas 960, 504, clockwise from the top; a learned move's slot holds an icon instance (kLaySkillIcon), an empty one does not.
constexpr uint32_t kLayMoveWheel = 3265178779u;
constexpr uint32_t kClsWheel = 0xd8;           // the wheel screens' class (move wheel, emote wheel; screens::Top::cls)
// Screens with no adapter where a tap beside the screen must never press B, whatever prompts they draw (touch map's unmapped outside,
// classes from the static reading): the minigames 0x99, text input 0x4c / 0x37, the passcode keypad 0x165 /
// 0x167 / 0x168 and character creation 0x13b / 0x140. The title is a kind of its own (screens::Kind::Title).
constexpr uint32_t kClsNoOutside[] = {0x99, 0x4c, 0x37, 0x165, 0x167, 0x168, 0x13b, 0x140};
// The amount picker (how many to craft, take, put in: screen class 0x2d, static reading): d-pad up / down step its number (+ / -).
constexpr uint32_t kClsAmountPicker = 0x2d;
// The bag's inline handy bag display toggle (hide it / always show it, the right stick's click, action a247; it opens a
// Yes / No talk): layout 4181028139 (sub 6), its pill (layout::kNameKeyGuidePill0) at 1346,667..1618,739 (desk pane dump). The
// bag fills it outside the key guide hook, so no prompt record knows its button.
constexpr uint32_t kLayHandyToggle = 4181028139u;
// The key guide part (one instance per entry of a key guide widget, ui/pkp_key_guide.h): its frame (kNameFrame), its pill
// (kHeadKeyGuidePill, instance 0 kNameKeyGuidePill0), the glyph (kHeadKeyGlyph) and two label text panes. Two-button prompts (a bag
// prompt while a stack is carried, a handy row prompt on ZL + Y) are another layout with the same pill name, drawn in the row with no
// fill reported by the key guide hook (a phone run).
constexpr uint16_t kActionChangeMoves = 246;   // L (the wheel key, action 246)
// The part layout of a move's icon (x panes): one instance in the world HUD's move wheel at its centre button (the current move) and one in every
// learned slot of the move wheel screen (an empty slot has none). Its picture pane (kind 1 or 3 at kPaneKind) carries the sprite's UV record (kPaneTexture):
// the HUD's equals that of the slot showing the same move.
constexpr uint32_t kLaySkillIcon = 4022056759u;
// ---- the world's prompt list held shown (ui/pkp_touch_guide.cpp) ----
// The bottom-left prompt list (Bag, Menu, ...) is the UI object of class kClassPromptList in the kUiOwner list: entry -> holder ->
// {widget** data, u64 count}, data[player]; vtable main+kPromptListVtable. i32 +kWidgetShown its state: 1 showing (in-animation),
// 2 shown, 3 hiding (out-animation), 4 hidden (main+0xeaeea0), 0 before its first show. Its frame update (main+0xf62efc) hides it
// while kHudAllows(player) is false or the player's state lacks the "guide may show" bit (walking, acting), and while its timer f32
// +kPromptListTimer (seconds, reloaded from data, about 4.2, while that holds) runs down after; then it calls kWidgetShow(widget)
// (it asks the widget's vtable slot 0x30 first; plays the in-animation +0x20, or with none jumps to 2). kWidgetPlayer(widget +
// kWidgetPlayerArg) -> the player index the update passes to kHudAllows (true while class 0x8c's widget is up and active).
constexpr uint16_t kClassPromptList = 0x73;
constexpr uint64_t kPromptListVtable = M(0x34ae370), kPromptListTimer = 0xa4;
// u8 widget + kPromptListCamera: set while the right stick click changes the camera distance here (its chooser main+0xf6290c lists
// the camera distance prompt and hides the run prompt while it is set; the feeder, vtable slot 5 main+0xf62e0c, writes it from the
// player's zone test main+0x4af08)
constexpr uint64_t kPromptListCamera = 0xa8;
// The feeder's source: the local player's class (vtable main+kPlayerVtable) slot kPlayerInZone (main+0x2df72c): bool (player) "stands
// inside a zone" ([[main+0x3561710] + 0x98], main+0x4af08 with its position). The flag itself goes stale while mode 2 holds the list
// hidden (phone run: 0 in the house and outdoors; the feeder runs only while the widget is active)
constexpr uint64_t kPlayerVtable = M(0x3399e18), kPlayerInZone = V300(0x240ull, 0x238ull);
constexpr uint64_t kWidgetShow = M(0xf69a68), kHudAllows = M(0xb9cc88), kWidgetPlayer = M(0xb52398), kWidgetPlayerArg = 0x30;
// kWidgetHide(widget, 0): no-op in states 0 / 4, else plays the out-animation (+0x28, state 3).
constexpr uint64_t kWidgetHide = M(0xf691c0);
// The handy bag row's key guide ids (rows of the key guide table) that mode 2 drops (ui/pkp_touch_guide.cpp): found by a log of
// the row widget's entries (key_guide::Entries) and each id's table row: idle {250 (action 141, ZL, label 47), 175 (action 246, L,
// label 163)} drawn as the take-out and the move change prompts; a berry in hand {0 (the item verb), 128 (action 26, the
// put-away prompt), 121 (action 141, label 142, the put-in-bag prompt), 175}.
// Id 0 is the in-hand item's verb (its use prompt), whose text the game sets by another path than the key guide fill.
constexpr uint16_t kGuideChangeMoves = 175, kGuideTakeOut = 250, kGuideItemVerb = 0;

// ---- gimmick ownership, the tester log (pkp_coop_owner.cpp) ----
constexpr uint64_t kPlacedObjects = M(0x36e3c30);      // [main+]: the placed-object manager (its map at +0x46d0)
constexpr uint64_t kPlacedObjectAt = M(0x7daea0);    // (manager, x, y, z) -> the placed object at the cell, 0 when none
// ---- the story's materials drop (pkp_coop_deposit.cpp, pkp_coop_records.cpp; modding-docs coop-v2/role-census/build/
// materials-deposit.md): class 0x326dc98, placed kind 0x1d9, container type 0x11 (one record, slots 1295..1297 of the common store) ----
constexpr uint64_t kDropClass = M(0x33daa28);        // main +: the class's vtable
constexpr uint16_t kDropKind = 0x1d9;
constexpr uint8_t kDropType = 0x11;                 // its container type (gimmick +0x4b)
constexpr uint64_t kDropStage = 0x4a, kDropScreen = 0x4c, kDropTimer = 0x50;   // gimmick +: u8 stage, u8 screen up, f32 open timer
constexpr uint64_t kDropUse = M(0x877464);             // (g, player selector): the class's use after the press's free check
constexpr uint64_t kDropBlock = M(0x877be0);           // (g, open): the block's open state, as the use and the close set it
constexpr uint64_t kPlayerEvent = M(0x7d7820);         // (event, on, ptr, selector, 0): the use's and the close's event 0xf
constexpr uint64_t kDropEventPtr = M(0x35fa540);       // GOT: the pointer the close passes to kPlayerEvent as x2
constexpr uint64_t kSceneQueue = M(0x3156c0);          // (selector, scene, &u16, -1, 0, 0, 0, 0; stack u8 +0, u16 +8, u8 +0x10)
constexpr uint64_t kSceneActorPtr = M(0x35f98a0);      // GOT: the u16 the close passes by address as x2 of kSceneQueue
constexpr uint64_t kStoreSlice = M(0x61a9c4);          // (holder, type, id, temp, &first, &count) -> the store the slice is in
constexpr uint64_t kStoreHolder = V300(0x1401df0ull, 0x13d4920ull);        // save root +: the item holder (common store at +0x1050)
constexpr uint64_t kFlagTest = M(0x34484);             // (flag) -> bit 0: the save's flag is set
constexpr uint64_t kDropTest = M(0x622594), kDropTestArg = V300(0x16f5430ull, 0x1718bb0ull);   // (save root + arg) -> bit 0: stage 8's condition (category 0x13)
constexpr uint64_t kSaveDrop = V300(0x758f30ull, 0x73b258ull);          // save root +: m_rocketHouse (2 x 16 B): +0 u32 x | y << 16, +4 u16 z,
constexpr uint64_t kSaveCampaignHistory = V300(0x6ec2c0ull, 0x6cec38ull); // save root +: m_eventCampaignHistory, 15 slots x 6 B (slot 0 unused, areas 1..14):
constexpr size_t kCampaignHistoryBytes = 0x5a;      //   byte 0 bit 0 / bit 3 read by the campaign creatures' talk test 0x29d910 / 0x284660
constexpr size_t kDropRecordBytes = 0x20;           //   +8 u32 electricity (category 1), +0xc u16 the stage
constexpr uint64_t kDropStagesTable = V300(0xb10ull, 0xa20ull);        // data-table manager +0x10 +: #1108, the stages (16 B rows)
constexpr uint64_t kDropItemsTable = V300(0x438ull, 0x3d0ull);         // data-table manager +0x10 +: #514, u16 item and u8 category per row (101 rows)
constexpr uint64_t kPlayedScenes = V300(0x4af1f0ull, 0x4a2cecull);        // save root +: m_playedContentsSkitFlag, scene s at bit s & 7 of byte s / 8
// ---- co-op, a creature's talk record (pkp_coop_talkrec.cpp): 0x38 bytes per chara (< kFriendCount), save root + ----
constexpr uint64_t kTalkRecOwn = 0x93ba0, kTalkRecHostCopy = V300(0x1526a78ull, 0x15567a8ull), kTalkRecCloud = V300(0xb040a8ull, 0xae5138ull), kTalkRecSize = 0x38;
constexpr uint64_t kTalkRecArmed = 0x10;   // u8, set by script callback slot 195 (0x4ae68c), read by conditions 29 / 31 of main+0x34c3060
// talk record + : m_TalkComponentSaveParam (+8 f32 walk-up timer, +0xc u16, +0xe / +0xf / +0x10 / +0x11 u8, +0x12 pad); the story
// skit fields follow from +0x14 (serializer 0x5eb6c0)
constexpr uint64_t kTalkRecParams = 0x8, kTalkRecParamBytes = 0xc;
// ---- co-op stage mode (pkp_coop_stage.cpp): the save and area-load points of Cloud Island's record set (m_saveStage, STGDAT) ----
// The pre-save fixups (R): called by the autosave snapshot 0x5ae428 (game thread) and by the serialize 0x5aa0e0 for every save type
// but 5 (TaskMgr thread), before either copies the save data.
constexpr uint64_t kPreSave = M(0x612ee4);
// The save request (MGR, req*, mode, flag), game thread: the type-5 CMNDAT saves (menu save, save_now, the pause menu's Save and
// Quit), which 0x5aa0e0 later serializes from live data without the pre-save fixups.
constexpr uint64_t kSaveRequest = M(0x25d82c);
// A stage data load posted (job, &GM+0x18, mode, slot), from the loader 0x241b20 (0x241cf0 / 0x241e14) and the boot load 0x2458c0:
// mode 0 with the entry kind (x1 + kLoadEntryKind, GM+0x24) 1 reads a visited area's STGDAT, which replaces all of m_saveStage, the
// Cloud set included. u8 [x1] is the load's stage.
constexpr uint64_t kLoadJob = M(0x610d48);
constexpr uint64_t kLoadEntryKind = 0xc;
// The post-STGDAT-load fix-up (R), called from stage start 0xb2920 (at 0xb29d4) only when GM+0x24 == 1, before the actors spawn.
constexpr uint64_t kLoadFixup = M(0x6182c0);
constexpr uint64_t kArrivalEvent = M(0x25f6bc);   // the stage loader's arrival step: w1 = event 0x1084 / 0x1085 before the start 0x2400e0 (#1200)
// ---- the area entry and the trip window (pkp_coop_entry.cpp; modding-docs coop-v2/sync-overhaul RE-Q1-Q2-stage-entry.md) ----
// The trip act step (record): files every trip of a record (only caller 0xbb22c); u32 record + kTripActKind is the record's kind
// (0 offline move, 1 host move, 2 member move, 5 planned trip, ...). It sets GM+0x50 = 1, so the loader reads CMNDAT again.
constexpr uint64_t kTripAct = M(0xc7320);
constexpr uint64_t kTripActKind = 4;
// The stage play start (GM), loader state 0x13 (0x241f00, its one caller): game thread, once per stage entry on every process, after
// the loads and the join sync and before the first contents notice and tick.
constexpr uint64_t kPlayStart = M(0xbdb40);
// Loader state 0xc's step (GM; its one caller 0x2421c8): game thread, after the CMNDAT read and the join sync, before the stage
// start 0xb2920 (GmSetupSub, state 0xd); no character or world yet.
constexpr uint64_t kStageData = M(0xbc0b4);
// Game state: u32, the entry's load kind (copied from the trip's +0x54 at 0x241968): 1 the own stage file, 2 a visitor (no STGDAT).
constexpr uint64_t kStateLoadKind = V300(0x3cull, 0x24ull);
// ---- a player's leave and drop, a lost session (pkp_coop_drop.cpp; modding-docs coop-session/LEAVE-DOORS-RE.md, DISCONNECT-RE.md) ----
// The trip filers (main offsets of their entries): 0xbd45c(record, reason, member, flag) files a leave or a send-home, 0xbdc68(record)
// the host's Close the Connection; both file only while the record's u32 phase (game state + kTripRecord) is >= kTripRecordReady.
constexpr uint64_t kFileTrip = M(0xc799c), kCloseTrip = M(0xc81cc);
constexpr uint64_t kTripRecord = V300(0x43c3e0ull, 0x3bb600ull);
constexpr uint32_t kTripRecordReady = 5;
// Return addresses into the filers' callers: the pause menu's 0xbd45c call (state 0x10: reason 0 the host disbands, 4 a teammate
// leaves; doors refuse reason 2) and the kick handler 0x5483a0's (RequestRejectMember: reason 1, kind 8 home).
constexpr uint64_t kPauseFileReturn = M(0x10d2be0), kKickFileReturn = M(0x5accbc);
constexpr uint32_t kTripDisband = 0, kTripLeave = 4;
// kStateAutosaveFlags: a save was asked for now (the autosave starts it at its next step).
constexpr uint32_t kAutosaveAskedNow = 0x4;
// The network manager NM = *(main + kNetManager); NM + kNetQualityTimer: f32 seconds a member's ping has been over 1499 (0x53ca60;
// at 20 s it self-disconnects, reason 0).
constexpr uint64_t kNetManager = M(0x36e3f68), kNetQualityTimer = V300(0xb662cull, 0xb3374ull);
// NM + kNetPending: u64 the reliable-send queue's count (0x53be50 self-disconnects at more than 511). The self-disconnect's own fields
// (0x5373b8 arms them): NM + kNetCutState u32 (0 armed, 1 leaving, 2 left, -1 idle) and kNetCutReason u32 (0..9); kNetStartFsm u32 the
// online start-up step (the arm needs >= 6); kNetOwnIndex u8 this player's member index (pkp_coop_cutoff.cpp).
constexpr uint64_t kNetPending = 0x28, kNetCutState = V300(0xb6618ull, 0xb3360ull), kNetCutReason = V300(0xb661cull, 0xb3364ull),
                   kNetStartFsm = V300(0xb6604ull, 0xb334cull), kNetOwnIndex = V300(0xb6639ull, 0xb3381ull);
// NM + kNetHostIndex: u8 the session host's member index, 0..3 (> 3: no host; modding-docs coop/online/SESSION-RE.md 1).
constexpr uint64_t kNetHostIndex = V300(0xb6638ull, 0xb3380ull);
// The same step's results: the level (u32; 0 good, 1 and 2 "unstable", 3 the warning before the game's self-disconnect), the signal bars (f32), the worst
// member's loss (10000 minus its received / sent ratio in 1/10000, i32) and ping (ms, i32).
constexpr uint64_t kNetQualityLevel = V300(0xb6624ull, 0xb336cull), kNetQualityBars = V300(0xb6628ull, 0xb3370ull),
                   kNetQualityLoss = V300(0xb6630ull, 0xb3378ull), kNetQualityPing = V300(0xb6634ull, 0xb337cull);
// Error 3103: KTGL_ONLINE_E_SESSIONP2P_NETWORK_LOST, the result 0x547278 shows when the session's network is gone.
constexpr uint32_t kErrorSessionLost = 0x80401103;

// The party manager PG = *(main + kPartyManager): the creatures following the players. Its lists start at PG + kPartyLists, each
// kPartyListSize bytes (+0 the u16 actor ids, +8 u64 their count): lists 0..kPartySlotLists-1 the creatures each session player
// invited, by the player's session slot (on every process); list kPartyStoryList the story's followers of this process's own
// player (never sent); list kPartyOwnList every follower of this process's own player (0x373f58 returns it).
constexpr uint64_t kPartyManager = M(0x36e88f8), kPartyLists = 8, kPartyListSize = 0x28;
constexpr uint64_t kPartySlotLists = 4, kPartyStoryList = 9, kPartyOwnList = 10;
// The follow rows: one per character in the player's own save (save root + kFollowRows, index = the character's save index, the
// u32 at its party block +0xc; an index of kFollowRowCount or more reads row 0), byte kFollowRowStory the story's mark of a
// follower. A visiting game reads the host's rows in its mirror (kFollowRowsVisiting), Cloud Island its own copy.
constexpr uint64_t kFollowRows = 0x23c3d0, kFollowRowsVisiting = V300(0x16cf2a8ull, 0x16fefd8ull), kFollowRowSize = 0x10, kFollowRowStory = 0xa;
constexpr uint32_t kFollowRowCount = 0x41a;

// ---- world server mode (runtime/games/pkp/world; modding-docs world-server/gate0 G0.1, G0.5, G0.6) ----
// The player manager's player objects: PM + kManagerPool + slot * kPlayerObjectSize (spawned in place); PM + kManagerIdCount i32 the
// players' id count; PM + kManagerKind2 + 8 * i (i < kManagerKind2Count): the kind-2 actors (residents), non-empty once a stage is up.
constexpr uint64_t kManagerPool = 0x10, kPlayerObjectSize = V300(0xb9a0ull, 0xab10ull), kManagerIdCount = V300(0x4d4ull, 0x2acull), kManagerKind2 = V300(0x58ull, 0x50ull), kManagerKind2Count = V300(128ull, 64ull);
constexpr uint64_t kPlayerActorId = V300(0x2a10ull, 0x27feull);       // player character + : u16 its actor id, 0x1000 | (member index + 1)
// (PM, pm slot, member index, place, local) -> the player made in that slot. A player made in slot 1..3 once the stage is up gets the
// init mode 0x91 (u16 kPlayerInitMode) and is never drawn until it is written 0; local 0 loads no look (kLookLoad / kLookApply do).
constexpr uint64_t kSpawnPlayer = M(0x2b1460);
constexpr uint64_t kDeletePlayer = M(0x2b3680);    // (PM, pm slot): the slot's player is removed at once
constexpr uint64_t kPlayerInitMode = V300(0x2624ull, 0x2474ull);
// Actor draw/visibility fields (render handle, occlusion-dither fade, and model/draw/transform gate bytes; verified runtime):
constexpr uint64_t kActorModelFlag = V300(0x198full, 0x186full), kActorXformFlag = V300(0x22ecull, 0x21acull),
                   kActorRenderHandle = V300(0x2514ull, 0x23d4ull);
constexpr uint64_t kActorDrawAlpha = V300(0x2520ull, 0x23e0ull), kActorDrawFlag = V300(0x25dbull, 0x2431ull);
constexpr uint64_t kPlayerLook = V300(0x39c8ull, 0x37a8ull);         // player character + : the appearance component A
constexpr uint64_t kLookLoad = M(0x304c6c);          // (A, generate): 1 makes a random look
constexpr uint64_t kLookApply = M(0x304fa0);       // (A): builds the model from the look
constexpr uint64_t kPlayerVfLocal = V300(0x208ull, 0x200ull);       // player vtable + : () -> bit 0, the player is this process's own (input bound)
// (player, &pos vec4, 0, 1, 1, 1, 0, 0, [sp] u8 0): the warp (eight registers and one stack byte)
constexpr uint64_t kWarpPlayer = M(0x29bf80);
// A client's "logic off" switches (G0.5-RUNTIME): the resident's own update (x0 = actor, vtable kResidentVtable), the population
// driver and the character manager frame: an entry hook returning 1 skips each. Save root + kClockState u8 = kClockFastForward: the
// clock tick adds no time and skips its 10 s resync, the rollover and the zone update (m_daytime at save root + kDaytime holds).
// 3.0.0: the resident's update is no longer its vtable slot +0x108 (a bare `ret` now) but 0x2bdc38(actor, s0 dt), called from the
// residents' job callback 0x2bdb9c after the actor update's first half 0x2916bc (2.0.1a: vt +0x108 = 0x298b20 from 0x26b0f0).
constexpr uint64_t kResidentUpdate = M(0x2bdc38), kResidentVtable = M(0x3399840), kPopulationDriver = M(0xc4940), kCharacterManagerFrame = M(0x2f5660);
constexpr uint64_t kClockState = V300(0x4b0d08ull, 0x4a4404ull), kDaytime = V300(0x1400b04ull, 0x13d363cull);
constexpr uint8_t kClockFastForward = 3;
// The creature AI state tick (vt 0x32500a8 slot 5, AI thread): carries out AIState orders and starts the behaviours' actions and
// bubbles; it returns at once on a visitor (0x376c4), so an entry hook returning 1 is the visitor's own path (P2D-NOTES section 2).
constexpr uint64_t kCreatureAiTick = M(0x34cb80);
constexpr uint64_t kTitleResultGetter = M(0xb6b53c);   // () -> the title's result; its only caller is the save load sequence's state 7
// Entities (world-server P2c, R5-ENTITIES.md, G0.4 / G0.5-RUNTIME): a resident (kind-2 actor) + kResidentChara u32 = its CharacterStatus
// index (< kCharaCount; the record at save root + kCharaStatus + index * kCharaStatusStride: +0x10 position, +0x20 heading).
// Actor vtable + kActorSetPosition: (actor, &pos vec4, 1) and + kActorSetHeading: (actor, s0 heading) (residents 0x29e100 / 0x29e230,
// players 0x2e4314 for the heading). A player's position: kPlayerSetPosition (player, &pos vec4, 1) (undone the next frame on a player
// with input; remote bodies keep it, G0.6). Actor + kPosition / kHeading hold both kinds' drawn transform.
constexpr uint64_t kResidentChara = V300(0x3a9cull, 0x382cull);
constexpr uint64_t kActorSetPosition = 0x130, kActorSetHeading = 0x150, kPlayerSetPosition = M(0x29cee4);
// The game's own resident spawn and removal (R5-ENTITIES 2, RESIDENTS-RE 5; world-server P2D-NOTES). CM = **(main + kCharaManagerRoot)
// + kCharaManagerOffset (the character manager, as the spawn primitive 0x1c9dfc and quest effect 0x0f pass it).
// kSpawnResident(CM, chara - kSpawnCharaBias, 0, 1, kSpawnResidentMode, 0, 0) -> the actor or 0: its id is the CharacterStatus /
// AIState index minus 4 (it reads row id + 4: 0x2c2fbc adds 4 before both lookups; verified runtime P2d: the bare index made none).
// Refuses on a visitor, when AIState + kAiStateKind of the row is 0, or when an actor of that chara is alive; places it at its
// CharacterStatus position (warp 0x275760). kRemoveResident(CM, actor, 1, 0): the actor removed (it is gone the next frame).
constexpr uint64_t kCharaManagerRoot = M(0x35fa538), kCharaManagerOffset = 0x10;
constexpr uint64_t kSpawnResident = M(0x2ed340), kRemoveResident = M(0x2b58a8);
constexpr uint32_t kSpawnResidentMode = 0x387, kSpawnCharaBias = 4;
// Back to the title (world-server re/R10-BOOT.md 5.1; verified runtime P2d run l1): the pause menu's Save and Quit tail with no save.
// GM + kQuitRequest = {u32 2, u16 0, u8 0, pad, u64 kQuitNoSave (kind -1: no save), u16 0xffff}, then kSceneSubmit(TM, kSceneLeave) on
// the game thread, TM = *(main + kTripManager). The leave sequence unloads the stage and, the trip request being empty, submits scene
// kind 1 (save load + title): the title shows ~2.5 s later and CMNDAT is read again from the save volume.
constexpr uint64_t kQuitRequest = V300(0x98ull, 0x78ull), kQuitNoSave = 0x1ffffffffull, kTripManager = M(0x36e3de0), kSceneSubmit = M(0x1281800);
constexpr uint32_t kSceneLeave = 4;
constexpr uint64_t kAiStateKind = 0x8;
// The environment (G0.5-RUNTIME): *(main + kEnvironment); + kEnvClock the clock C, + kEnvWeather the weather W. After a daytime write
// (clock held at kClockFastForward) kZoneUpdate(C) moves the time zone (the scene's light) at once. Save root + kElapsedDays u32 the day
// count, + kWeatherId u8 the weather shown; kSetWeather(W, id, lock 1, s0 0, s1 -1) changes it (drawn at once).
constexpr uint64_t kEnvironment = M(0x36e3c38), kEnvClock = 0x58, kEnvWeather = 0x10, kZoneUpdate = M(0x2101a8), kSetWeather = M(0x20ef60);
constexpr uint64_t kElapsedDays = V300(0x1400b00ull, 0x13d3638ull), kWeatherId = V300(0x1400f1eull, 0x13d3a56ull);
// The four live look records (split/IDENTITY-GUEST-RE 2): save root + kLookRecords + i * kLookRecordSize, payload (kLookBytes: sex, hair,
// hat, bag, upper, lower, shoes, hair / skin / hat / bag / shoes colour) at + kLookPayload. Appearance component A (player + kPlayerLook)
// + kLookIndex u32: the record it reads; kLookLoad(A, 0) loads that record into A, kLookLoad(A, 1) makes a random look and writes it there.
constexpr uint64_t kLookRecords = V300(0x25d0d0ull, 0x250bf0ull), kLookRecordSize = V300(0x20ull, 0x18ull), kLookPayload = 0x08, kLookIndex = 0x0c;
constexpr size_t kLookBytes = 12;
// A player's body (G0.7-RUNTIME): *(player + kPlayerBody); body + kBodyStep vec4 the per-frame displacement the movement controller
// made (kSetMovementStep(player, &vec4) writes it, the call the movement update 0x714628 makes at 0x714aac), body + kBodyFlags u16
// (0x2 on the ground, bit kBodyAirborne set in the air).
constexpr uint64_t kPlayerBody = V300(0x19c8ull, 0x18a8ull), kBodyStep = 0x30, kBodyFlags = 0xb8, kSetMovementStep = M(0x29e20c);
constexpr uint16_t kBodyAirborne = 0x8;
// The stage save's member UUID table (world-server re/R9-SLOTS.md S11, m_accessFlowerHoney): save root + kSlotUuids + slot *
// kSlotUuidStride, 16 bytes (the setter 0x5d6304 writes there; the byte before each is a per-slot value it leaves alone).
constexpr uint64_t kSlotUuids = V300(0x13fefbfull, 0x13d32ffull), kSlotUuidStride = 0x11;
// World server P4 (modding-docs world-server/P4-NOTES.md). The cell replication leaf (G0.4): kCellApply(world, &{stream, 0}, &cell word,
// &flags u8 1, &out u8) over a stream on a kCellRecordSize-byte record (+8 u16 block id, +0xc u8 upper bits, +0x18 u16 0xff), made with
// kStreamInit(stream), kStreamSet(stream, rec, 0, size) and closed with kStreamEnd + kStreamFree. It compares with the live cell and
// writes only a difference (through the cell writer).
constexpr uint64_t kCellApply = M(0x226ae0), kStreamInit = M(0x18d0218), kStreamSet = M(0x18d0280), kStreamEnd = M(0x18d02a4), kStreamFree = M(0x18d0250);
constexpr uint64_t kCellRecordSize = 0x1c;
// The block break leaf (value arguments only: w0, x w1, y w2, z w3, x4, w5..w7 bytes, seven stack words; it calls 0xbb640, 0x135a84 and
// the break core 0x17f818). Callers: the tool code 0x427ae0, 0x42b188, 0x42f77c.
constexpr uint64_t kBreakLeaf = M(0xa99c70);
// The placed-part break leaf (P6e, P6-NOTES 22): the swing tools' hit on a placed part (callers 0x42c8a0 at 0x42cc08, 0x42f77c). Value
// arguments as kBreakLeaf (w0 lane, w1 x, w2 y u8, w3 z, x4 unused, w6, w7, seven stack words; stack +0x28 bit 0 set: returns at once)
// plus x5, a pointer: the tool caller's x6 record (the swing's tool record; a stack struct of the tool hit, +4 u32 read with mask 0xfff,
// may be 0). The leaf puts x5 in its break descriptor (+8); the break core 0x17f818(x, y, z, &desc) reads [x5 + 4] and hands x5 to
// kPartRemove. It calls the broken notice 0x135b00(contents scheduler, ...) first. The part's own item is not spawned here: the tool
// hit spawns it right after through kBreakDrop (a container's contents are dropped by the remove itself).
constexpr uint64_t kBreakPartLeaf = M(0xa9a9f0);
constexpr size_t kBreakPartTool = 0x18;   // bytes of the x5 record a client sends (only +4 is known to be read)
// The swing tool's drop of what it broke (only caller 0x42c3dc in the tool hit 0x42b188, right after kBreakLeaf or kBreakPartLeaf: the
// block's item, the part's item; neither leaf spawns it): x0 the drop manager (GM + kDropManager), x1 &item slot {kItemSlotVtable, u32
// word, u8 count}, x2 &position (3 floats), w3, w5, w6, s0, [sp] u8; x4 and x7 are 0. It fills a spawn descriptor and calls 0x9c1df8
// (-> 0x9c25bc -> 0x9ce940 -> kDropSpawn).
constexpr uint64_t kBreakDrop = M(0x47851c);
// The block placement (x1 item stack, item word at +8; x2 cell s16[3]; returns 0 placed, 4 not) and the cell writer it calls
// (world, x, y, z, block id, upper, &record 0x16 bytes, flag) for the placed block; the writer's return address lies inside
// [kPlaceBlock, kPlaceBlockEnd).
constexpr uint64_t kPlaceBlock = M(0x5fb190), kPlaceBlockEnd = M(0x5fc0c0), kCellWriter = M(0x14a5a0);
constexpr uint64_t kPlaceRecordBytes = 0x16;
// The bag drop (player, w1 count) -> w0 1 dropped: takes the bag slot under the player's pad cursor (kBarSlotOf(save root + kSaveCommon,
// pad = player + kPlayerModeByte): u16 cursor at save root + kSelectedSlot for pad 0) from the bag, spawns it on the ground (kDropSpawn
// with w4 1) and removes it from the bag.
constexpr uint64_t kBagDrop = M(0x31ab6c);
constexpr uint64_t kBarSlotOf = M(0x31b04c);        // (save root + kSaveCommon, bar slot) -> the bag slot it shows (the drop's own lookup)
constexpr uint64_t kDigSpotReward = M(0xa4af20);    // run by the cell writer for a natural cell (relic / dig spot, drop, found bit)
// The dig-spot manager RM = *(main + kDigSpotRoot) + kDigSpotManager (modding-docs coop/GLOW-RE.md). Both lists draw glow effect 0x1b1;
// kGlowKill(0, &handle) ends one, kGlowNone is "no effect".
//   list 1, buried items / relics: kRelicCount entries of kRelicSize at RM: + kRelicCell s16[3], + kRelicGlow u16 handle, + kRelicValid
//           u8 (+0x21, +0x25 cleared with it). Entry i is the save's m_relicSaveData entry i (save root + kRelicSave: u64 bitset, then
//           entry i's cell s16[3] at + i * 8 + kRelicSaveCell; kRelicSaveEnd ends it, 424 B).
//   list 2, story dig spots (id 1..kSpotCount): RM + kSpots + (id - 1) * kSpotSize: + kSpotGlow handle, + kSpotStage u8, + kSpotKey u16
//           data row, + kSpotValid u8. kSpotCell(RM, id) -> x | y << 16 | z << 32 (s16 each). Found bits at save root + kSpotFound (bit id).
// The per-frame 0x97dfc0 skips a found id without touching its live entry, and list 1 is never rebuilt from the save while entries exist:
// only 0x980ca0 (cut on a world client) ends either.
constexpr uint64_t kDigSpotRoot = M(0x36e3e48), kDigSpotManager = V300(0x30e360ull, 0x2f30e0ull);
constexpr uint64_t kRelicSize = 0x28, kRelicCell = 0x12, kRelicGlow = 0x18, kRelicValid = 0x20;
constexpr uint32_t kRelicCount = 0x34;
constexpr uint64_t kRelicSave = V300(0xa70470ull, 0xa51500ull), kRelicSaveCell = 0xa, kRelicSaveEnd = V300(0xa70618ull, 0xa516a8ull);
constexpr uint64_t kSpots = 0x820, kSpotSize = 10, kSpotGlow = 2, kSpotStage = 4, kSpotKey = 6, kSpotValid = 8;
constexpr uint32_t kSpotCount = 19;
constexpr uint64_t kSpotFound = V300(0x75f7b4ull, 0x7416ccull), kSpotCell = M(0xa169fc), kGlowKill = M(0x95c18);
constexpr uint16_t kGlowNone = 0x401;
// The drop manager: *(GM + kDropManager). Runtime entries of kDropEntrySize: the important list at + kDropImportant (kDropImportantCount),
// the normal list at + kDropNormal (kDropNormalCount); entry +0 -> its save element (+kDropElemItem u32 item word, +kDropElemCount u8,
// +kDropElemPos vec4). Net slot = important index, or kDropImportantCount + normal index.
constexpr uint64_t kDropManager = V300(0xd8ull, 0xb8ull), kDropImportant = 0x10, kDropNormal = 0x6810, kDropEntrySize = 0xd0;
constexpr uint32_t kDropImportantCount = 0x80, kDropNormalCount = 0x200;
constexpr uint64_t kDropElemItem = 0x10, kDropElemCount = 0x14, kDropElemPos = 0x20;
// kDropSpawn(mgr, &item slot {vtable, u32 word, u8 count}, &pos vec4, &fling vec3, w4 player drop, x5 optional, w6, w7, [sp] u8) ->
// runtime entry (0 when none); x2 and x3 are both read (a null x2 faults at 0x74f7c8);
// kDropPickup(mgr, entry, player, w3 auto, w4 forced); kDropRemove(entry, quiet).
constexpr uint64_t kDropSpawn = M(0x7d7440), kDropPickup = M(0xaac460), kDropRemove = M(0xaa9f40);
// World server P4b (P4-NOTES.md P4b). Every cell writer (the cell writer, the part add / remove, the placed objects) marks the cell
// through 0x3f4344 -> kCellMark(world, &u32 cell word, w2 kind < 6, w3, w4, x5); the mark does its work only on a Link Play host, its
// entry runs on every process. kCellSerialize(world, &{0, stream}, &cell word, &flags u8) writes what kCellApply reads (flags bit 0: the
// kCellRecordSize-byte record: block, upper bits, and the part anchored at the cell with its direction, variant and state; bit 1: the
// anchored part's id + its on bit; bit 2: the part's variant bytes or the block) to a writer stream {vtable, buffer +8, capacity +0x10,
// position +0x18}: kWriterInit(stream), kWriterSet(stream, buffer, 0, capacity), kWriterUsed(stream) -> bytes written.
constexpr uint64_t kCellMark = M(0x224f80), kCellSerialize = M(0x225c40);
constexpr uint64_t kWriterInit = M(0x18d0398), kWriterSet = M(0x18d0400), kWriterUsed = M(0x18d04b8);
constexpr uint64_t kWriterBytes = 0x40;   // a stream object, with room
// Items: record + kItemKindByte u8 (1 a block, 2 a placed part, 7 food, ...), + kItemBlockId u16 the block a kind-1 item places.
constexpr uint64_t kItemKindByte = 0x3a, kItemBlockId = 0xc;
constexpr uint8_t kItemKindBlock = 1, kItemKindPart = 2;
// The natural-block table (byte per block id, [GOT kNaturalTable]): nonzero = a natural block (the placement may store a variant of the
// item's block, 0x14a0c0).
constexpr uint64_t kNaturalTableGot = M(0x35fa640);
// Placed parts. The pool: *(world + kPartPool); its capacity u32 at pool + kPartPoolCap; handle -> record index u32 at pool + handle * 4 +
// kPartPoolIndex. Records: *GOT(kPartRecordsGot) + index * 0x10: +4 u32 part id (bits 0..11) | x & 31 << 13 | y << 18 | z & 31 << 25 |
// dir << 30; +8 u32 (>> 4: handle). The handle at a cell: u16 [*GOT(kPartHandlesGot) + (local + chunk * 0x20000) * 2] | (byte 2 of
// [*(world + chunk * kPartLayerStride + kPartLayer) + local * 3] & 0xf) << 16, local = y << 10 | (z & 31) << 5 | x & 31; valid when
// handle - 1 < 0xc7fff and handle < capacity. kPartAnchor(record, &u16[3]) -> the part's anchor cell.
constexpr uint64_t kPartPool = 0x6c050b0, kPartPoolCap = 0x640020, kPartPoolIndex = 0x18;
constexpr uint64_t kPartRecordsGot = M(0x35fa528), kPartHandlesGot = M(0x35fa520), kPartLayer = 0x6001038, kPartLayerStride = 0xc040;
constexpr uint64_t kPartAnchor = M(0x8a7c4);
// kPartAdd(world, &rec, x2 out u8*, x3 desc (null: the default), w4, x5, x6, x7 out pos u16*, [sp] u8) -> 1 placed. rec (kPartRecBytes):
// +0 u16 part id, +2/+4/+6 u16 x, y, z, +0xa u8 direction, +0xe..+0x10 the variant bytes, +0x11 flags. The player's placement
// kPartPlace (0x594da0) calls it at kPartAddFromPlace (its return address) and the part remove kPartRemove (the replaceable parts in the
// footprint) at kPartRemoveFromPlace. kPartItem(part id) -> the item id the part is picked up as.
constexpr uint64_t kPartAdd = M(0x229b20), kPartRemove = M(0x149d80), kPartItem = M(0x11958);
constexpr uint64_t kPartAddFromPlace = M(0x5fdbd0), kPartRemoveFromPlace = M(0x5fdb88);
// After a part is placed, the player's placement tells the contents scheduler (*(*(main + kGameState) + kContentsScheduler)):
// kPlacedNotice(scheduler, part id, x, y, z, dir) (quests that wait for a placed object; pkp_coop_placement.cpp).
constexpr uint64_t kPlacedNotice = M(0x147fec);
constexpr uint64_t kPartRecBytes = 0x14, kPartDescBytes = 0x4c;
// kPartPickUp(pool record, w1 lane: 0 the player in PM slot 0, else slot 1): the item goes into the bag and the part is removed (offline).
// kPartAutoPickUp(pool record, w1 lane): inhale/walk-over auto pickup (checks part_row + 14 bit 12).
constexpr uint64_t kPartPickUp = M(0x1bd808), kPartAutoPickUp = M(0x1bd194);
// The player's placement (x0 player, ...): calls kPlaceBlock and kPartPlace (0x593a38 / 0x593a94); logged on a client.
constexpr uint64_t kPlayerPlace = M(0x5fa400);
// The player's ability (u8 player + kPlayerAbility: 2 Rototiller, 3 Water Gun, 4 Rock Smash, 5 Cut); the d-pad cycles it.
constexpr uint64_t kPlayerAbility = V300(0x3c6aull, 0x396aull);
// World server P4c (P4-NOTES.md P4c). The player input component's update kInputUpdate(component) (virtual; component + 8 = the
// player): 13 hold timers f32 at component + kInputTimers (+4 per action: 3 use item, 11 the bag on X), the per-action pad bytes at
// component + kInputHeld + pad action id (the ids: u16[] at *GOT kInputActionIds), the local pad index u8 at component + kInputLocal.
constexpr uint64_t kInputUpdate = M(0x342520), kInputTimers = 0x634, kInputHeld = 0x230, kInputLocal = 0x640, kInputActionIds = M(0x35fbc20);
// The component is pad 0's sub-object A of the pad router below (component = router + kRouterA, verified runtime): its listener
// node at component + kInputNode, with component + kInputBound u64 the node's owner (the component while bound) and + kInputPad u8
// its pad; its deinit 0x3127ac (vtable + 0x18) clears both (0, 0xff) and takes the node out of the pad listener list.
constexpr uint64_t kInputBound = 0x18, kInputPad = 0x20, kInputNode = 0x10;
constexpr unsigned kInputActions = 13;
// The pad listener list: *( *(main + kPadListenersRoot) + kPadListenerList ); kPadListenerAdd(list, node) appends a node unless it
// is in already (array at list + 0x18, u64 count at + 0x20, capacity + 0x28); 0x104eb40(list, node) removes one. A node: + 8 its
// owner, + 0x10 u8 its pad (0xff: none); the input manager hands the pad state to the owner.
constexpr uint64_t kPadListenersRoot = M(0x36e3ca8), kPadListenerList = V300(0x1200ull, 0x11f8ull), kPadListenerAdd = M(0x1171da0);
constexpr uint64_t kListCount = 0x20;
// The local pad router: *( GM + kPadRouter ), GM = **GOT kGameManagerGot. One block per local pad (stride kPadRouterStride): + 0x460
// the player input component above (vtable: + 0x10 init, + 0x18 deinit; + 8 = router + 0x468 the pad's player), its node + 0x470;
// + 0x1280 + 0x40 * pad a second sub-object with its node at + 0x1290 (pad byte + 0x12a0, + 0x12b8 a second pad byte). Its stage
// setup 0x2ffe04(router, player) inits both for pad 0 and adds both nodes to the list (pad 0). Removing pad 0's player
// (0x298240(router, player), from kDeletePlayer) deinits them and takes both nodes out of the list; the spawn's 0x2d8508(router,
// pad, player) sets + 0x468 again but adds the nodes only for pad 1, so a pad-0 player made again gets no buttons (the stick moves it
// on another path) until they are bound again (P4-NOTES.md P4c).
constexpr uint64_t kGameManagerGot = M(0x35fa560), kPadRouter = V300(0xc0ull, 0xa0ull), kPadRouterStride = V300(0x740ull, 0x710ull);
constexpr uint64_t kRouterA = V300(0x860ull, 0x460ull), kRouterAPlayer = V300(0x868ull, 0x468ull), kRouterANode = V300(0x870ull, 0x470ull), kRouterAPad2 = V300(0xed0ull, 0xac8ull);
constexpr uint64_t kRouterB = V300(0x16e0ull, 0x1280ull), kRouterBNode = V300(0x16f0ull, 0x1290ull), kRouterBPad2 = V300(0x1718ull, 0x12b8ull);
constexpr uint64_t kVfInit = 0x10;
// The component's pad callback 0x667680 (vtable + 0x68; x1 = the pad state) writes the held (+0x230), trigger (+0x30) and release
// (+0x430) bytes per pad action; it does nothing while GM + kPadGateFlags has bit kPadGateBit set (GM = *(main + kPadGateRoot), the
// game manager; set while loading, clear in play).
constexpr uint64_t kPadGateRoot = M(0x36e3c50), kPadGateFlags = 0x10;
constexpr uint8_t kPadGateBit = 0x10;

// World server P5a: talks (modding-docs world-server/P5-NOTES.md, gate0/EVENT-LANES-*.md). The A press handler 0x31347c calls the talk
// start kTalkStart(ctx, lane, &u16 target actor id, 1) (return address kTalkStartFromPress; ctx = *(*(main + kTalkCtxGot))) and, when it
// returns 1, the contents notice kTalkedNotice(*(GM + kGameContents), &u16 target id) (GM = **GOT kGameManagerGot). The talk start runs the
// talk selector 0x4c3ec8 on the lane's player (PM + 0x30 for lane 0, PM + 0x38 otherwise) and queues the talk's record on the lane
// (kEventQueue lane, kQueuePending + 1); a busy lane drops it (EVENT-LANES-RUNTIME 4).
constexpr uint64_t kTalkStart = M(0x348880), kTalkStartFromPress = M(0x344060), kTalkCtxGot = M(0x35fb140);
constexpr uint64_t kTalkedNotice = M(0x147c6c), kGameContents = V300(0xf8ull, 0xd8ull);
// The press handler kPressHandler(component, player) (static, 0x31347c): it returns 0 at once while the player moves (player +
// kPressMover -> +0x40/+0x48 speed^2 >= 0.01), the camera manager's +0xccc + slot byte is set, player + kPressBusy u8 is set or player +
// kPressState u32 is 1 or 3. Then a talk needs component + kPressTalk u8 (a talk target picked) and not +0x33 / +0x32 / +0x4cf, the
// target id at component + kPressTarget (u16, kind bits >> 12 in 1..4); the resident's part (actor vt+0x410) then passes 0x29d910,
// 0x2f190c(player), 0x317f18, its +0x249c not 1..5 and 0x317fc0(ER, &id) false, or the press gets notice 0xf1 instead of the talk start.
// Component + kPressPickup / kPressCarry (+0x36 / +0xc9) route to pickups first.
constexpr uint64_t kPressHandler = M(0x3432a8), kPressMover = V300(0x19c8ull, 0x18a8ull), kPressBusy = V300(0x67e0ull, 0x5a10ull),
                   kPressState = V300(0x57c8ull, 0x53a8ull);
constexpr uint64_t kPressTalk = 0x436, kPressTarget = V300(0x674ull, 0x66cull), kPressPickup = 0x36, kPressCarry = 0xc9,
                   kPressCameraBusy = V300(0xd0cull, 0xcccull);
// comp + kPressPopSlot: the population target slot of the press handler's newcomer branch (0x314284: 0x1cc5d8 check, then 0x1ca554
// plays event 3708, the appear; verified static).
constexpr uint64_t kPressPopSlot = V300(0x67cull, 0x674ull);
// The lanes: two (runner kEventRunners + lane * kRunnerSize, queue lane kEventQueue + lane * kQueueSlot). kRunnerTick(runner) is one
// runner's state machine (the game's per-frame tick 0x475e40 runs it on lane 0 only offline); kQueueDispatch(Q, lane) starts the lane's
// next ready record. Runner + kRunnerSlot u8 = its lane, + kRunnerSkip u16 bit 0 = the skip bit every 0x4520c4 caller reads (the command
// finishes at once).
constexpr uint64_t kRunnerTick = M(0x4c8058), kQueueDispatch = M(0x4cb5c0), kRunnerSkip = V300(0x2018ull, 0x2002ull);
constexpr unsigned kTalkLanes = 2;
// The script dispatcher kScriptDispatch(track, &command {u32 id, args}) (track + kTrackRunner = its runner); before commands in its
// close sets (ids <= 0x29 in kCloseMaskLow, 0x79 + i for bit i of kCloseMaskHigh) it closes the lane's open message window.
constexpr uint64_t kScriptDispatch = M(0x49def0), kTrackRunner = 0x38, kTrackStep = 0x6c;
constexpr uint64_t kCloseMaskLow = 0x2600c000021ull, kCloseMaskHigh = 0x321;
// The message body kMessageBody(track, ...) (a step machine at track + kTrackStep, 0..6) asks the lane's window (w0 = runner + kRunnerSlot)
// through these, and only these, window calls (verified static, 0x44f820..0x450ebc):
//   kWinCanOpen(slot) -> bit 0: no window up, open a new one: kWinOpen(slot, &msg) -> handle (stored at runner + 0x1fec), or the timed
//   one kWinOpenTimed(s0 15.0, slot, &msg, 1, 1); else kWinCanNext(slot, &msg) -> bit 0: kWinNext(slot, &msg) puts the text in the open one.
//   kWinShowing(slot) -> nonzero while the text is up (step 3 waits; kWinAuto(slot) -> bit 0 lets it pass anyway).
//   kWinChoices(slot, &list) opens the choice list (kChoiceListBytes, proto kChoice*), then kWinChoiceArg(slot, w1).
//   kWinPicked(slot) -> the picked entry's text id, < 0 while none; kWinPickedIndex(slot) -> its index (step 5).
//   kWinChoiceDone(slot) -> kWinChoiceClose(slot); kWinChoiceDone2(slot) -> kWinChoiceClose2(slot) (after a pick).
//   kWinUp(slot) -> bit 0: a window is up; kWinUpClosable(slot); kWinClose(slot) and kWinCloseStyle(slot) close it.
constexpr uint64_t kMessageBody = M(0x49e060), kMessageBodyEnd = M(0x49f7fc);
// Step 1 (before the window is asked) holds the message (returns 1, step stays 1) while either holds (static, 0x44f820 case 1):
//   the lane's camera entry (kLaneStates is the camera manager) + slot * kLaneStateStride has +kLaneStateMode == 1 (the event
//   camera) and +kLaneStateBusy != 0 (its move is under way; only slot 0's camera is ticked offline, so slot 1's never finishes:
//   verified runtime, P5 run 6, lane 1 held 660+ dispatches with mode 1 busy 1)
//   (unless the command's flag argument skips that test), or runner + kRunnerHoldMotion is 1..2000 and kBodyMotion(the lane's body,
//   PM+0x30 / +0x38) returns it (the message waits for the body to leave that motion); a fade test holds it 180 frames at most.
constexpr uint64_t kLaneStates = M(0x36e3e90), kLaneStateStride = 0x150, kLaneStateMode = 0x4a0, kLaneStateBusy = 0x5d1;
constexpr uint64_t kRunnerHoldMotion = V300(0x160cull, 0x15f4ull), kBodyMotion = M(0x2a4820);
constexpr uint64_t kWinCanOpen = M(0xb87cc4), kWinOpen = M(0xb8619c), kWinOpenTimed = M(0xb86460), kWinCanNext = M(0xb87bec), kWinNext = M(0xb862b0);
constexpr uint64_t kWinShowing = M(0xb86ccc), kWinAuto = M(0xc9810), kWinChoices = M(0xb86388), kWinChoiceArg = M(0xb88020);
constexpr uint64_t kWinPicked = M(0xb871dc), kWinPickedIndex = M(0xb8702c), kWinChoiceDone = M(0xb87da0), kWinChoiceClose = M(0xb87890);
constexpr uint64_t kWinChoiceDone2 = M(0xb880f8), kWinChoiceClose2 = M(0xb87f4c);
constexpr uint64_t kWinUp = M(0xb87a3c), kWinUpClosable = M(0xb872b4), kWinClose = M(0xb87464), kWinCloseStyle = M(0xb8753c);
// (list): clears a choice list (kChoiceListBytes) as 0x44f820 step 4 does first. Step 4 then writes per entry i (text id valid,
// 1..0xf9f) u32 0x1c at + i * 0x358 + 8 and u16 id at + 0x10, every id at + kChoiceIds + 4 * i, then the tail: u8 count + 0x1430,
// u32 + 0x1434 (cancel index), + 0x1438, + 0x143c (0x480046 when the cancel index < 6), u8 + 0x1442 (cancel index < 6).
constexpr uint64_t kChoiceListInit = M(0x27e3c0), kChoiceIds = 0x1418;
constexpr float kWinTimedSeconds = 15.0f;

// World server P5b (modding-docs world-server/P5-NOTES.md P5b). Text: kTextLookup(&text ref) -> the bank's UTF-8 text with its tags
// (0x248338, by text kind); kTextExpand(x0 unused, w1 slot 0..1, in, size <= 0x1000, out, args, w6 n <= 6, w7 0) resolves every tag
// for that window slot (it stores the slot in a global byte the resolvers read) into `out` (in == out allowed; the caller 0xa80a40
// renders a pane's text this way). Args: n x 0x18 bytes {u64 kTextArgVtable, u32 type (1 number, 5 string), u64 value}, built by
// 0xa80a40 from a text ref's 0x88-byte args (type 0..5 a number at +8, 6 a char pointer at +8, 7 an inline string at +8).
constexpr uint64_t kTextLookup = M(0x265018), kTextExpand = M(0xf8cda0), kTextArgVtable = M(0x34b35f8);
constexpr uint64_t kTextArgSize = 0x18, kTextBuf = 0x1000;
// Event runner layout for a Ui wait: the tracks at runner + kRunnerTracks + i * proto::kTrackBytes (track + kTrackRunner = the runner),
// the generic handler step at track + kTrackHandlerStep (0x42's step 0..3; the message body's own step is kTrackStep).
constexpr uint64_t kRunnerTracks = 0x38, kTrackHandlerStep = 0x68;
// A track's script (#1266, lifted 0x4520c4, the skip / timeout test of 66 handlers): u64 track + kTrackScript -> script object (+
// kScriptCommandArray u64 -> commands of kScriptCommandSize bytes {u32 id, u64 args, u32 count}, + kScriptCommandCount u32), u32 track +
// kTrackCommandIndex the command it runs. Both live in the process that started the talk: a copied runner image carries the server's.
constexpr uint64_t kTrackScript = 0x48, kTrackCommandIndex = 0x50;
constexpr uint64_t kScriptCommandArray = 0x18, kScriptCommandCount = 0x20, kScriptCommandSize = 0x18;
// The creature status panel (UI class 0xcf; #1265): kStatusPanelOpen(&u16 actor id) shows it (command 0x3a with an int arg1 != 0),
// kStatusPanelClose() hides it (0x3a otherwise, and the talk end 0x3daea0 on the process that ran the talk).
constexpr uint64_t kStatusPanelOpen = M(0xb786f0), kStatusPanelClose = M(0xb78794);
// Talk-replay census (R15-TALK-REPLAY-CENSUS.md): server heap pointers in the runner image (must be zeroed on the client),
// actor resolve/find for cue null-checks, and closers for commands that leave UI/camera/fade active or are aborted mid-wait.
constexpr uint64_t kRunnerActorArray = 0x1a88, kRunnerActorCount = 0x1a90;
constexpr uint64_t kActorResolve = M(0x4a0460), kActorFind = M(0x2a8384);
// The highest actor code a camera cue's arg resolves to an actor (R15: codes 1024..1057 go 0x456814 -> kActorFind); the cue check
// tests 1..kCueActorCodeMax, other values name no actor and need no check.
constexpr int32_t kCueActorCodeMax = 1057;
constexpr uint64_t kEventCamRestore = M(0x4a2a58);       // (u8 slot, bool instant): restores Event Camera mode 2 (runner cleanup 0x47f260)
constexpr uint64_t kMaterialsDropClose = M(0xb788a8);    // (): closes uiMgr+4568 widget left open by command 0x8a (arg0 >= 1)
constexpr uint64_t kTipPopupClose = M(0xb6dd14);         // (u8 slot): closes tutorial popup 0xde (0x05)
constexpr uint64_t kInfoCardClose = M(0xb6a874);         // (): closes info card 0xc3 (0x25, 0x39, 0xca)
constexpr uint64_t kPreviewModelMgr = M(0x36e3da0), kPreviewModelUnload = M(0x2152bc);   // (mgr): unloads 3D preview (0x25, 0xca)
constexpr uint64_t kBagUiClose = M(0xb7e0d8);            // (u8 slot, 0, 0): closes bag/storage UI 0x8d (0x29, 0x42)
constexpr uint64_t kShopUiClose = M(0xb7928c);           // (): closes shop UI 0x132 (0x2b)
constexpr uint64_t kMenuLockClear = M(0xb69e24);         // (0): clears PC menu lock bit (0x57)
constexpr uint64_t kGateUiClose = M(0xb80254);         // (u8 slot): closes gate destination UI 0x61 (0x9b)
// Command 0x42 (0x43ce14, "show an item": step 0 closes the message window, 1 opens the bag picker 0xa99e98(slot, params), 2 waits on
// 0xa9a37c(slot, 8)); on a pick it stores the picked bag slot (R + 0x13e0990 / 0x13e0992 by the bag, -1 when > 130) as u16 at the
// lane's player body + kShowItemSlot, which the talk's reaction reads.
constexpr uint64_t kShowItemSlot = V300(0xb7baull, 0xa98aull);
// What a Ui command leaves on the causer's own body that the server's script reads after it (a client reports these in its UiDone).
struct UiBodyField {
    uint32_t command;
    uint32_t at;
    uint8_t size;
};
inline constexpr UiBodyField kUiBodyFields[] = {{0x42, static_cast<uint32_t>(kShowItemSlot), 2}};
// The player's lock bytes (player + kPlayerLocks, 3 bytes): the field's action handlers 0x31703c run only while all are 0 (P4-NOTES P4c).
constexpr uint64_t kPlayerLocks = V300(0xb83aull, 0xa9eaull);
constexpr unsigned kPlayerLockBytes = 3;
// The event-script handler table (0x34c1230, 209 entries, extract/script_commands.tsv): what a client calls for a Ui wait.
constexpr uint64_t kScriptHandlers = M(0x3641330);
constexpr unsigned kScriptCommands = 0xd1;
// The lane-image swap (gate0/EVENT-LANES-RUNTIME.md 5): what a lane-1 talk owns besides runner 1 and queue lane 1.
constexpr uint64_t kLaneImageByte = V300(0x4061ull, 0x4021ull);                     // ER + 0x4021
constexpr uint64_t kEventModeWord = M(0x36e7fe8), kEventModeLane1 = 0x144;   // *(main + 0x36e7fe8) + 0x144

// World server P6a (modding-docs world-server/P6-NOTES.md; re/R7-UI.md, R9-SLOTS.md). The menu operations a client sends as intents:
// kShopBuy(w0 screen player, w1 entry 1..0x7ff, w2 count, w3 flag) -> bit 0 bought (stock 0xe88568, price 0xe88424, money on CM,
// purchase record 0x5bdc5c, then the give 0xe889f8: bag add, recipe); its UI caller 0xf154a0 sets screen + 201 bit 0 on a buy.
// kChallengeClaim(x0 CM, w1 id 1..kChallengeMax): state 3 -> 4 (0x63732c, kind 7 raised) and the coins (0x637480) when not a visitor.
// kBagCommit / kContainerCommit(w0 player, w1 kind, x2 &{data, length} of 16-byte slots (+8 item word, +0xc count), w3 type, w4 id) -> 1:
// the screen's temp copy written over the live slots (kind 0 or 4: the 130 bag slots of the player; another kind: the slice
// kSliceOf(w0 type, w1 id, &first, &count) of kStoreOf(w0 player, w1 kind, w2 type, w3 id, w4 0)). Only the container screen's staged
// path (an item held with X, commit 0xff3be8) goes through them; its A "Add" / "Take" moves write the live slots directly (P6-NOTES 18),
// so a client watches the open screen's slots (kContainerScreenFrame, x0 = the screen: kind u8 +0x168, type u8 +0x148, id u16 +0x154).
constexpr uint64_t kShopBuy = M(0xf7e0e8), kChallengeClaim = M(0x6bfeb0);
constexpr uint64_t kBagCommit = M(0xf651e0), kContainerCommit = M(0xf653e0), kStoreOf = M(0xf625cc), kSliceOf = M(0x31d290);
constexpr uint64_t kContainerScreenFrame = M(0x11081f8), kContainerScreenType = 0x148, kContainerScreenId = 0x154, kContainerScreenKind = 0x168;
// The screen's u32 state at + kContainerScreenState (kContainerBrowsing: no item held); kContainerScreenCanAct(screen) bit 0: the container
// is still there; kContainerScreenRefresh(screen): both panels re-read the live slots (ui/pkp_sort uses the same three).
constexpr uint64_t kContainerScreenState = 0x160, kContainerScreenCanAct = M(0x11085a0), kContainerScreenRefresh = M(0x110a668);
constexpr uint32_t kContainerBrowsing = 1;
constexpr uint32_t kCommitKindBag = 0, kCommitKindBag2 = 4, kCommitKindNone = 9;
// The funnel every item that enters a player's bag goes through: kBagGiveFunnel(x0 player, x1 stack (+8 u16 item & 0x1fff, +0xc count),
// ...) (co-op's give log, pkp_coop_gives.cpp). P6a's craft probe logs its callers on a client (the craft commit is not found, R7 O1).
constexpr uint64_t kBagGiveFunnel = M(0x3132e0);
// The save regions the world shares (world/server/pkp_world_regions.h): save root + [from, to). Left out on purpose: the friendship
// rows (save root + 0x120 .. 0x62f20, per player), the bags (0x13d5150 + 130 x 16, per player), the money (kSaveMoney, per player),
// the identity (0x13d3a89), the clock (0x4a4404, the world time message), m_systemSave, the character status (0x7419d0 on: positions)
// and the map data (cells: the cell deltas). Also the u32 at 0x741490 (just before m_developmentLevel): a client writes its own value
// there again after every put-back and digest replace (rig3 run 4: drift put it back every 4 scans, the shared-regions digest never
// matched); its writer is not mapped, so it stays each process's own.
struct SharedRegion {
    uint32_t from, to;
    const char* name;
};
inline constexpr SharedRegion kSharedRegions[] = {
    {0x8b860, 0x93ba0, "homes (m_Home: which habitat or house each creature lives in, P7w)"},
    {0x22fef0, 0x23c3d0, "general requests (one entry per chara, P6b)"},
    {V300(0x4aeba0u, 0x4a26a0u), V300(0x4b0d08u, 0x4a4404u), "story and abilities"},
    {V300(0x4b0d0cu, 0x4a4408u), V300(0x4b1d30u, 0x4a5410u), "story and abilities (after the clock)"},
    {V300(0x6b1e10u, 0x6a54f0u), V300(0x75f348u, 0x741490u), "contents, challenges, shop, histories"},
    {V300(0x75f34cu, 0x741494u), V300(0x75f498u, 0x7415e0u), "area levels and contents (after the own u32)"},
    {V300(0x75f75eu, 0x74169au), V300(0x75f794u, 0x7416acu), "contents before the money (after the stamp card: kStampCard .. kStampCardEnd is each player's own)"},
    {V300(0x75f798u, 0x7416b0u), V300(0x75faf0u, 0x7419d0u), "contents tail (after the money)"},
    {V300(0x987c60u, 0x9659a0u), V300(0x98e8c0u, 0x96c600u), "quests (27 KB, PLAN 14; rounded up)"},
    {V300(0xa310e0u, 0xa0ee20u), V300(0xa70618u, 0xa516a8u), "gimmicks, growth, placement, habitats (to kRelicSaveEnd: the last two buried items' cells)"},
    {V300(0x1402e40u, 0x13d5970u), V300(0x1408c90u, 0x13db7c0u), "common store"},
    {V300(0x1417e78u, 0x13ea9a8u), V300(0x148f908u, 0x1462438u), "stage store"},
};
constexpr uint64_t kFriendGain = M(0x3dfb74);    // (comp, s16 amount, w2 flag): every friendship gain; comp +0xc = u32 chara
constexpr uint64_t kFriendGainChara = 0xc;

// World server P6b (modding-docs world-server/P6-NOTES.md P6b; coop-v2/REQUESTS-RE.md 1, U1, U2). The general request entries: one per
// chara (< kGeneralRequestCount) at save root + kGeneralRequests + chara * kGeneralRequestSize (the own CMNDAT copy; offline the game's
// 3-way select takes it): +8 u8 state (0 none, 2 offered, 3 accepted, 4 fulfilled, 5 done), +0xe u8 progress, +0xf u8 type, +0x10 u16 the
// request id, +0x12 u8 the target count, +0x14 u16 the reward item, +0x16 u8 its count, +0x18 u8 active (a request today). The unique
// request manager MU = *(main + kUniqueManager): per id a 16-byte slot at MU + id * 16, +0 u16 the bound resident's actor id.
constexpr uint64_t kGeneralRequests = 0x22fef0, kGeneralRequestSize = 0x30;
constexpr uint32_t kGeneralRequestCount = 0x41a;
constexpr uint64_t kGeneralState = 8, kGeneralProgress = 0xe, kGeneralType = 0xf, kGeneralId = 0x10, kGeneralTarget = 0x12;
constexpr uint64_t kGeneralReward = 0x14, kGeneralRewardCount = 0x16, kGeneralActive = 0x18;
constexpr uint64_t kUniqueManager = M(0x36e8060), kUniqueSlotSize = 0x10;
// A UI the game opens for a script's player (by the runner's slot byte, kRunnerSlot) reads and answers that slot's runner
// (ER + slot * kRunnerSize): command 0x42's bag picker (0x43ce14 step 1) takes per slot an enable filter (GOT 0x34857e8 = 0x456cb4 for
// slot 0, 0x34857e0 = 0x456d00 for slot 1 -> 0x46eb30(slot, item): reads the runner's subject actor id at + kRunnerSubject (bit 0xb set
// or kind (id >> 12) not 1..4: every item greyed, A does nothing) and a pick callback (GOT 0x34857f0 = 0x456d4c slot 0, 0x3485800 =
// 0x456d58 slot 1 -> 0x473a60(slot, _, pick)) that opens the confirm and writes its handle to runner(slot) + kRunnerAnswer, which step 2
// polls with 0xaa1f44 (a handle of -1 is never answered: 0xfe20f4). (0x456d64 / 0x456d70 -> 0x473be0 are another picker's pair.)
constexpr uint64_t kRunnerAnswer = 0x1fec, kRunnerSubject = 0x1a86;

// World server P6c (modding-docs world-server/P6-NOTES.md P6c). The workbench crafting screen (UI class 0xe3, one instance, vtable
// pointer main + kCraftScreenVtable): per frame kCraftScreenFrame(x0 screen) while shown; + kCraftScreenState u32 (1 browsing, 6 the
// yes / no confirm, 7 crafting (handler 0xeec9e0), 9 after). The general requests' met checker kGeneralChecker(x0 the request manager
// M6): 3 <-> 4 from the bag count of the game's own player (coop-v2/REQUESTS-RE.md; called every frame by the general tick 0x61f220).
constexpr uint64_t kCraftScreenFrame = M(0xfe84e0), kCraftScreenVtable = M(0x34b3800), kCraftScreenState = 0xa8;
// CM (kCharacterManagerFrame's x0) + kComfortPassBusy: u8 set while a comfort tally pass 0x2c17c0 runs (the pass's cursor u16 at
// CM + 0x800a4); the PC's per-frame open 0x7d41f4 reads it as *(GOT kCharaManagerRoot) + 0x800b8 and opens nothing while it is set.
constexpr uint64_t kComfortPassBusy = 0x800a8;
// The player's call of a world object's interaction handler (midhook kObjectPressCall: x0 the object, w1 kind 4 = press; the handler
// is vtable + kObjectPressSlot). The PC object (kPcClass, kPcPending, kPcMenuOpen above) + kPcTimer: f32 the open delay.
constexpr uint64_t kObjectPressCall = M(0x343eb0), kObjectPressSlot = 0x28;
constexpr uint64_t kPcTimer = 0x3c;
constexpr uint64_t kGeneralChecker = M(0x698a80);

// ---- World server H6: building kits and construction (BUILDING-RE.md, BUILD-KIT-1205-RE.md, BUILD-KIT-TIMER-RE.md) ----
// Three building classes (all derived from placed-object base 0x32643d0): vtables kBuildClass0/1/2.
// Object fields: +0x18 u32 / +0x1c u16 = 6-byte object key (same 6 bytes kPlacedObjectByKey 0x7716c0 takes),
// +0x51 s8 BuildState (kBuildState), +0x52 u8 pre-screen state (kBuildBeforeScreen), +0x57 u8 scaffold step (kBuildStep),
// +0x59 u8 build record slot 0..15 / 0xff (kBuildSlot).
// Build record R + kBuildRecords + slot * kBuildRecordSize: +0 6-byte key, +6 active (bit 0), +8 u16 worker chara id,
// +0x10 f32 start time, +0x18 s8 state, +0x19 u8 scaffold step, +0x20 u8 worker-at-work.
constexpr uint64_t kBuildClass0 = M(0x33ed740), kBuildClass1 = M(0x33ee0d8), kBuildClass2 = M(0x33eea70);
constexpr uint64_t kBuildObjKey = 0x18, kBuildBeforeScreen = V300(0x56ull, 0x52ull);
constexpr uint64_t kBuildRecordWorker = 0x08, kBuildRecordStep = 0x19, kBuildRecordWorking = 0x20;
constexpr uint64_t kBuildKitStart = M(0x91538c);          // kit deposit / start screen close (x0 = building)
constexpr uint64_t kBuildKitScreenDone = M(0xb778e4);     // () -> bit 0: kit screen closed
constexpr uint64_t kBuildKitScreenStarted = M(0xb77918);  // () -> bit 0: player chose Start (else Cancel)
constexpr uint64_t kBuildRecall = M(0x92e044);            // vt+0x4b8 of 0x327cf68/0x327e248: state-9 worker recall -> 0xa
constexpr uint64_t kBuildTick7 = M(0x924e50);             // vt+0x870: state-7 construction tick (s0 = dt, x0 = building)
constexpr uint64_t kBuildTick8 = M(0x925480);           // vt+0x878: state-8 construction tick (s0 = dt, x0 = building)
constexpr uint64_t kBuildVtSetState = V300(0x798ull, 0x778ull);           // SetBuildState 0x865da4(obj, state, from, leave_screen)
constexpr uint64_t kBuildVtScreenClose = V300(0x920ull, 0x900ull);        // 0x872160(obj, 0): close presser's kit screen UI
constexpr uint64_t kBuildVtPreStart = V300(0x950ull, 0x928ull);          // called with (obj, 0) before SetBuildState(obj, 6, 0xff, 1)

// World server P7: area travel (modding-docs world-server/P7-NOTES.md, re/R11-AREAS.md). The filers on the trip record (kTripRecord):
// kMoveByStage(rec, stage, w2, w3, w4, w5), kMoveByIndex(rec, destination index, w2); kIndexStage(index) -> the stage. Save root +
// kVisitedBits u8[4]: a bit per stage visited (byte stage >> 3, bit stage & 7), which the act 0xbcde0 turns into GM + kStateLoadKind
// (1 read STGDAT, 0 reset the stage). Dream Island's filer calls kMoveByStage from three exact return sites.
constexpr uint64_t kMoveByStage = M(0xc7ae0), kMoveByIndex = M(0xc7f80), kIndexStage = M(0xb1f9f8);
constexpr uint64_t kVisitedBits = 0x98;
constexpr uint64_t kDreamIslandMoveRet0 = M(0xa666b8), kDreamIslandMoveRet1 = M(0xa66934), kDreamIslandMoveRet2 = M(0xa67218);
// The map page's departures (UI step 0xfb9270's confirm), each void and followed by the map closing: kDepartEvent(w0 player, w1 event,
// w2 flag, w3 stage) for the events kDepartPlain / kDepartOnline (the same entry starts other events too), kDepartFollower(w0 player,
// x1 &chara, w2 flag, w3 stage) and kDepartFollower2(w0 player, w1 flag, w2 stage). The event's callback 0x4b1b34 files kMoveByStage
// (rec, stage, w2, 1, 0, 0) with w2 = 0, but for kPaletteTown the bit 1 of **(main + kFlagRoot) + kPaletteFlag when kPaletteAsk() is true.
constexpr uint64_t kDepartEvent = M(0x25fd40), kDepartFollower = M(0x4b4580), kDepartFollower2 = M(0x4b4420);
constexpr uint32_t kDepartPlain = 0xeb1, kDepartOnline = 0xed8;
constexpr uint64_t kFlagRoot = M(0x35fa568), kPaletteFlag = V300(0x14015a0ull, 0x13d40d0ull), kPaletteAsk = M(0xaca5c);
constexpr uint8_t kPaletteTown = 0xc;
// An area gate's entry kGateEntry(x0 trigger): its door kRoomFind(*(main + kRoomManager), &{u32 trigger + kTriggerKey, u16 + 4}), door +
// kDoorGate s8 the gate id, kGateIndex(gate) -> the destination index (0xff none). Its passage's exit files kMoveByIndex.
constexpr uint64_t kGateEntry = M(0x83e260), kRoomManager = M(0x36fb930), kRoomFind = M(0x7a9f80), kTriggerKey = 0x18, kDoorGate = 0x118;
constexpr uint64_t kGateIndex = M(0x8597fc);
// Progress of a move (log hooks): the leave sequence's step kLeaveStep(x0 seq) and the stage loader's step kLoaderStep(x0 loader), each
// u32 state at + kStepState; the loader state 4 body kVisitedWriter (writes the visited bit of the stage it loads).
constexpr uint64_t kLeaveStep = M(0x25c960), kLoaderStep = M(0x25e420), kStepState = 0xc, kVisitedWriter = M(0xbaa80);
// The loader's entry is over at state kLoaderSettled (0x26, after the fade-in of states 0x23 / 0x24, ~6 s headless). Its job thread
// GmSetupSub 0x241e60 (thread slot 8) loops on 100 ms sleeps until the state is 0x26 or 0x28, and the loader's exit 0x241a30 (vtable
// 0x322ee88 slot 3, run by the trip manager 0x113b4dc when the next sequence is swapped in) joins that thread. So a move filed
// before 0x26 deadlocks the game thread in 0x241a30 for good (P7 run s1: filed at state 0x23, no frame after).
constexpr uint32_t kLoaderSettled = 0x26;

// World server P7w: the world-state domains (modding-docs world-server/P7W-NOTES.md; extract/save_fields.tsv, serializer 0x5ca320: save
// root = its object + 0x108). One world (owner call): every domain below is one copy, the server's; all of them lie in kSharedRegions.
// Named for the logs (digests, a client's own writes) and the digest of each.
struct WorldDomain {
    uint32_t from, to;
    const char* name;
};
inline constexpr WorldDomain kWorldDomains[] = {
    {0x8b860, 0x93ba0, "homes"},                     // m_Home 0x41a x 0x20 (writer 0x2c6bc0: +8 type, +0xa house id, +0xc stage)
    {V300(0x4aebacu, 0x4a26a8u), V300(0x4aebccu, 0x4a26c8u), "abilities"},               // m_functionFlag, 256 bits (bag capacity reads 0x3f..0x42)
    {V300(0x4b0d04u, 0x4a4400u), V300(0x4b0d05u, 0x4a4401u), "trainer level"},           // m_trainerLevel (only writer 0x10c248)
    {V300(0x6dc4d0u, 0x6bee48u), V300(0x6ec2b8u, 0x6cec30u), "user history"},            // m_UserHistorySaveData
    {V300(0x6ed4b8u, 0x6cfdd8u), V300(0x6ed4c0u, 0x6cfde0u), "tip flags"},               // m_flags, m_flags2 (tutorial / hint bits)
    {V300(0x6ed4ccu, 0x6cfdecu), V300(0x6ef7f4u, 0x6d2114u), "recipes"},                 // m_recipeHistory (kSaveRecipes, 6 B per id)
    {V300(0x6f3859u, 0x6d6179u), V300(0x6f4fc9u, 0x6d7371u), "item history"},            // m_itemHistory (3.0.0: m_itemHistory_v2, 6000 B; kSaveItemHistory, 1 B per item)
    {V300(0x6f5a4cu, 0x6d7df4u), V300(0x6f5e4cu, 0x6d81f4u), "tutorials"},               // m_tutorialHistory
    {V300(0x6f5f44u, 0x6d82ecu), V300(0x6f614cu, 0x6d84f4u), "skills"},                  // m_pokeSkillHistory + m_pokeSkillWheelHistory
    {V300(0x6f614cu, 0x6d84f4u), V300(0x6f624bu, 0x6d8574u), "emotes"},                  // m_emoteHistory (3.0.0: m_emoteHistory_v2, 255 B) (R9's S35 row named 0x6d6179: that is m_itemHistory)
    {V300(0x6f627bu, 0x6d85a4u), V300(0x71667cu, 0x6f89a4u), "habitat hints"},           // m_pokemonHistory 0x400 x 0x81
    {V300(0x71667cu, 0x6f89a4u), V300(0x717e7cu, 0x6fa1a4u), "habitat history"},         // m_habitatHistory 500 x 0xc
    {V300(0x717e7cu, 0x6fa1a4u), V300(0x7186e1u, 0x6faa09u), "dex"},                     // m_pokemonDexHistory, m_pokemonDexReadHistory, m_pokeDexLvFinishHistory
    {V300(0x7187e1u, 0x6fab09u), V300(0x7188b1u, 0x6fabd9u), "photo histories"},         // m_photoDoneHistory, m_photoFrameHistory, m_photoFilterHistory
    {V300(0x718cb2u, 0x6fafdau), V300(0x75820au, 0x73a532u), "challenge history"},       // m_challengeStateHistory (claims overlaid per player: kSaveChallenges)
    {V300(0x758f50u, 0x73b278u), V300(0x758fd0u, 0x73b2f8u), "refine recipes"},          // m_refineRecipeTableHistory
    {V300(0x75de9cu, 0x740158u), V300(0x75df01u, 0x7401bdu), "item recipes"},            // m_itemAcquireRecipe
    {V300(0xa63278u, 0xa44198u), V300(0xa6d2a0u, 0xa4e1c0u), "habitat records"},         // the stage's habitat records 0x401 x 0x28
};
// Bytes in kSharedRegions that are each player's own and never the world's: the camera (m_cameraRotationX / Y, m_cameraDistance).
constexpr uint32_t kClientOwnFrom = V300(0x6ed4c0u, 0x6cfde0u), kClientOwnTo = V300(0x6ed4ccu, 0x6cfdecu);
// The world-state writers (log hooks on the server; on a client the decisions are cut while its logic is off):
// kHabitatRecompute (homes; spawns and removes residents 0x1c9dfc / 0x28ccc8) and kPopulationBatch run only while byte GM + 0x8c bit 7
// is set (`ldrsb; tbnz #31`: mask bit 7, set in the offline pattern; coop-story/MASK-RE.md's "bit 31, set = skip" is wrong).
// kHomeWrite(w0 chara, w1 type, w2 house id, w3 stage). kHabitatDetect(x0 habitat manager, w1, w2 placed index): a placed habitat's
// detection (the world scan 0x9aa160 -> 0x9abe40 -> 0x9b1ebc). kHabitatFound(w0 hab) / kHabitatScene(w0 slot, w1 hab, w2 placed, w3
// flag) / kDexSetters[i](w0 creature): bit i of the dex byte / kDexScene(w0 slot, x1 &actor id) / kRecipeLearn (kRecipeMax above):
// coop-v2/DISCOVERY-RE.md. kWeatherTick(W) applies a pending weather and rolls every 1800 s of game time (ENVIRONMENT-RE.md).
constexpr uint64_t kHabitatRecompute = M(0x1e1160), kPopulationBatch = M(0x1e0e40), kHomeWrite = M(0x2f17a0);
constexpr uint64_t kHabitatDetect = M(0xa219d0), kHabitatFound = M(0xb7acbc), kHabitatScene = M(0x4add60);
inline constexpr uint64_t kDexSetters[4] = {M(0xb7c084), M(0xb7c1a8), M(0xb7c2b8), M(0xb7c39c)};
constexpr uint64_t kDexScene = M(0x3f5e60), kRecipeLearn = M(0x315e20), kWeatherTick = M(0x2127e4);
// m_Home (kSaveHome above, kHomeSize per chara): + kHomeHouse u16 the house id (HOME-RE.md). m_habitatHistory: save root +
// kHabitatHistory + hab * kHabitatHistorySize (hab < kHabitatMax): byte +0 bit 0 found, bit 1 scene shown.
constexpr uint64_t kHomeHouse = 0xa;
constexpr uint64_t kHabitatHistory = V300(0x71667cull, 0x6f89a4ull), kHabitatHistorySize = 0xc;

// ---- World server P7 people domains: followers, passcode boxes, the event queue (modding-docs world-server/P7F-NOTES.md) ----
// The party (offline one party, the local player's): kFollowInvite(PG, &u16 leader id, &u16 creature id, w3, w4) takes, offline,
// only a leader whose player is this process's own (0x658fc0: vt+0x200); kFollowLeave(PG, w1 slot, &leader id, &creature id, w4,
// w5) (w5 bit 0 skips the "still near" test); kFollowLeaveNpc(w0 0, &creature id, w2, w3) = the leave of whoever leads it (it reads
// the leader from the block); kFollowStoryAttach(PG, &leader id, &creature id, x3). A resident (actor vt + kActorIsResident true):
// part = actor vt + kFollowPart; part + kFollowBlock = its party block: + kFollowSaveIndex u32 its follow row index, + kFollowLeader
// u16 its leader's actor id (offline the invite writes none; the follow walk reads it); part + kFollowDataId u16 its data id.
// Follow row (kFollowRows) byte kFollowRowOn: following (0x3f1090).
constexpr uint64_t kFollowInvite = M(0x6d3220), kFollowLeave = M(0x6d4da8), kFollowLeaveNpc = M(0x2cafe0), kFollowStoryAttach = M(0x6d4aa0);
// The player's follow call (likely the d-pad Up handler 0x2da9c0 -> 0x3fc460(x0, player)): per nearby creature kFollowCall(w0 lane,
// &u16 creature id, w2 1, w3 1), which invites with leader = lane 0 ? [PM+0x30]+0x27fe : [PM+0x38]+0x27fe (lane = player vt+0x218).
// kFollowCallFromPlayer: its return address in 0x3fc460. Other callers (0x117b98, 0x12cae4) are the event / contents side (a talk's
// "follow me") (verified static).
constexpr uint64_t kFollowCall = M(0x44c8f4), kFollowCallFromPlayer = M(0x444048);
// The stamp rally (each player's own, so not in kSharedRegions; player_data keeps it per UUID): save root + kStampCard .. kStampCardEnd.
// The weekly reset 0x64ecc0 clears +0 .. +0xa2 (u8 +0 the card); u8 +0xa1 flags (bits 3-4 tested); 0x741682 the dates (u64, u32, u64,
// u32). Cloud Island keeps its own at kStampCardCloud (outside every region). The PC's stamp rally screen update kStampScreen (vtable slot
// main+0x333a7e8, per frame while shown) pays the exchange with the coin setter 0x645ebc (verified static; the end 0x74169a likely).
constexpr uint32_t kStampCard = V300(0x75f498u, 0x7415e0u), kStampCardEnd = V300(0x75f75eu, 0x74169au),
                   kStampCardCloud = V300(0x10038acu, 0xfd83f4u);
constexpr uint64_t kStampScreen = M(0x10e6b20);
constexpr uint64_t kActorIsResident = 0x1d8, kFollowPart = V300(0x420ull, 0x408ull), kFollowBlock = V300(0x3830ull, 0x35e0ull), kFollowSaveIndex = 0xc, kFollowLeader = 0x10;
constexpr uint64_t kFollowDataId = V300(0x3c68ull, 0x39f0ull), kFollowRowOn = 9;
// The area-move carry (save root + kFollowCarry, kFollowCarryCount entries of kFollowCarrySize: u16 data id, +2 16-byte parents id
// (all zero = empty), +0x12 flag): read and cleared by the arrival 0x6571a0, offline only; each creature is found or spawned beside
// PM slot 0's player and invited to it.
constexpr uint64_t kFollowCarry = V300(0x75de38ull, 0x7400f4ull), kFollowCarrySize = 0x14, kFollowCarryCount = 5, kFollowCarryParents = 2;
// Passcode boxes: kUserIdOf(x0 &16-byte out, x1 player) = the player's user id (offline: the save's own id, save root + kOwnUserId).
// Callers kPasscodeRegisterRet (inside 0x7784a0, the box's registration at placement: x1 = the placing actor (obj+0x40); one box per
// id) and kPasscodeOwnerRet (inside 0x784800, "is this box mine": x1 = PM slot 0's player). Records: save root + kPasscodeBoxes,
// kPasscodeBoxCount of kPasscodeBoxSize: +8 u32 x | y << 16, +0xc u16 z, +0xe bit 0 in use, +0x18 u32 passcode, + kPasscodeOwner 16-byte id.
constexpr uint64_t kUserIdOf = M(0x2fbc28), kPasscodeRegisterRet = M(0x8035b0), kPasscodeOwnerRet = M(0x810d40);
constexpr uint64_t kPasscodeBoxes = V300(0xa58b98ull, 0xa35ad8ull), kPasscodeBoxSize = 0x30, kPasscodeBoxCount = 32, kPasscodeOwner = 0x1c;

// ---- World server H8: Dream Island trips (modding-docs world-server/re/DREAM-ISLAND-WS-RE.md) ----
// Stage 0xb (Dream Island, map 0xb). Enter: kDreamIslandEnter(s0 scale, x0 islandState, w1 requester, w2 seed, w3 theme, w4 themed, w5 param)
// writes seed/theme/themed to *(GM + kDreamGenObj) + kDreamGenSeed/Theme/Themed (memory-only) and islandState = *(main + kDreamStateRoot) +
// kDreamStateOffset (memory-only), then 0x99ae98 saves the return stage into R + kDreamReturnStage (saved in CMNDAT) and files stage 0xb.
// Leave: kDreamIslandLeave(x0 islandState, w1 requester) -> 0x99d380 -> 0x99bea8 -> return stage from R + kDreamReturnStage.
// Save: kSaveRequest(mgr, &req, mode, flag) refuses kind 0/1 when stage_table[stage]+3 == 0; kind 2 passes and writes CMNDAT + STGDAT11 + SCSHDAT.
// Stage 0xb (Dream Island, map 0xb) has no static map data; offline Dream Island runs on stage 0xc (kStageDreamOffline) with w4 = 1
// (GM + 0x41 = 1) and GM + kGmDreamFlags bit 0 set (#1270). Loader state 11 (0xb2748) checks *(islandState + kDreamStateThemed) != 0
// and calls 0x99cac0 with seed/theme/themed from *(GM + kDreamGenObj) + kDreamGenSeed/Theme/Themed; state 22 -> 27 (0xb2834) waits
// for 0x99ae98 terrain gen. islandState + kDreamStateTarget (+0x1f0) is the return stage from R + kDreamReturnStage.
constexpr uint8_t kStageDreamIsland = 0xb, kStageDreamOffline = 0xc;
constexpr uint64_t kGmDreamFlags = 0x10;   // GM + 0x10 bit 0: Dream Island active in-place on stage 0xc
constexpr uint64_t kGmDreamOffline = V300(0x5bull, 0x41ull);  // GM + 0x41 (u8): the move's w4 (1 = offline Dream Island load)
// Read by the loader stall log (#1270, loader states 22 / 27): *(main + kWorld) + these.
constexpr uint64_t kWorldMeshProgress = 0x6c050e8;   // f32, terrain mesh build progress
constexpr uint64_t kWorldGenDone = 0x6c050c0;        // u32, terrain generator job completion word
constexpr uint64_t kDreamIslandEnter = M(0xa6fc4c), kDreamIslandLeave = M(0xa6fe00);
// kOwnMemberIndexFn() -> u8 at kOwnMemberIndex of *(main + kOwnMemberIndexRef): this process's own member index. The enter's 0x99cac0
// keeps island phase 1 only when its requester (w1) equals it, else it sets phase 0 (rig3 run 2: requester 0, phase 0, enter refused).
constexpr uint64_t kOwnMemberIndexFn = M(0x27a9a8);
constexpr uint64_t kDreamStateRoot = M(0x35fa5d0), kDreamStateOffset = V300(0x342fc0ull, 0x327d40ull);
constexpr uint64_t kDreamStateReq = 0x0, kDreamStatePhase = 0x4, kDreamStateLeavePhase = 0x8;
constexpr uint64_t kDreamStateParam = 0x1b8, kDreamStateScale = 0x1bc, kDreamStateThemed = 0x1dc, kDreamStateTarget = 0x1f0;
constexpr uint64_t kDreamGenObj = V300(0xb8ull, 0x98ull), kDreamGenSeed = 0xa1ec, kDreamGenTheme = 0xa1f0, kDreamGenThemed = 0xa1f2;
constexpr uint64_t kDreamReturnStage = V300(0x75f7c2ull, 0x7416daull);

// ---- World server H11: home-return arrival flag (modding-docs world-server/re/HOME-ARRIVAL-RE.md) ----
// GM + kStateArriveHome u8: copied from kMoveByStage's w3 & 1 (rec+0x10 -> 0xbcde0 GM+0x68 -> GM+0x38 on load).
// When 1 offline, stage arrival 0xb3480 calls 0x4e7c40(home_mgr, 0, 1) reading save root + kHomeRecord (u16 room +0,
// u32 flag +4), and loader 0x24316c queues event 0xeb2 ("Your home could not be found...") when no home exists.
// When 0, 0xb3480 uses normal area entrance / 0x6ffb90 safe arrival and 0x24316c skips event 0xeb2.
constexpr uint64_t kStateArriveHome = 0x38;
constexpr uint64_t kHomeRecord = V300(0xa54360ull, 0xa316a0ull);
// ---- World server H14: crafting result replay (world/client/pkp_world_craft.*, world/server/pkp_world_craft.*) ----
// kCraftExecute(x0 workbench, w1 recipe_id 1..1499, w2 count, w3 consume, w4 skip_online): runs local craft, updates
// craft count (R+kCraftCountSave), challenge progress (kChallengeCraft), and reports (kCraftReport).
constexpr uint64_t kCraftExecute = M(0x7d5c00);
constexpr uint64_t kCraftRecipeTable = M(0x35fa4c0);        // GOT: data-table manager (**); recipe table at +0x330 (+0x10)
constexpr uint64_t kCraftResultNullRec = M(0x35fa618);    // GOT: fallback recipe record when [entry+8] == 0
constexpr uint32_t kCraftCountSave = V300(0x75f798u, 0x7416b0u);          // save root +: u16 total craft count (clamped to 9999 = 0x270f)
constexpr uint32_t kItemHistory = V300(0x6f3859u, 0x6d6179u);            // save root +: m_itemHistory (1 B per item, bits 0/1/6)
constexpr uint32_t kItemHistoryMax = V300(0x1770u, 0x11f8u);
constexpr uint32_t kRecipeHistory = V300(0x6ed4ccu, 0x6cfdecu);          // save root +: m_recipeHistory base (0x2328 B)
constexpr uint32_t kRecipeHistoryFlags = V300(0x6ed4d0u, 0x6cfdf0u);      // save root +: flags byte at +id*6 (bit 1 learned, bit 4 crafted)
constexpr uint32_t kRecipeHistoryStride = 6;
constexpr uint32_t kRecipeHistoryMax = 1499;
constexpr uint32_t kRecipeHistoryBytes = 0x2328;
constexpr uint32_t kChallengeHistory = V300(0x718cb2u, 0x6fafdau);        // save root +: m_challengeStateHistory
constexpr uint32_t kChallengeHistoryBytes = 0x3f558;
constexpr uint64_t kItemHistoryMark = M(0x313bb0);          // (player, item_id, show_notice, w3, count): sets R+0x6d6179 bits
constexpr uint64_t kItemAcquireRecipes = M(0x314a00);       // (player, item_id, quiet, out_info, w4): unlocks item-acquire recipes
constexpr uint64_t kRecipeCraftedCheck = M(0x49f85c);       // (recipe_id) -> bit 0: m_recipeHistory bit 4 (already crafted)
constexpr uint64_t kChallengeCraft = M(0x6ba120);           // (challenge_mgr, recipe_id, count, is_first_craft)
constexpr uint64_t kRecipeSetCrafted = M(0x629d4c);         // (recipe_id, bool): sets bit 4 (0x10) of R+0x6cfdf0+id*6
constexpr uint64_t kCraftReport = M(0x127d1f4);           // (result_item_id, count, total_craft_count)
// ---- World server H15: photos (world/client/pkp_world_photo.*, world/server/pkp_world_photo.*) ----
// Album (R+0x1718bb0, /G00/SCSHDAT.BIN) stays local per client via the save overlay keep list.
// Photo histories: R+kPhotoHistory (0xd0 B, bit 0 = taken, bit 1 = viewed), reported via kHistoryReport(4, subject).
// Island photo slots: R+kPhotoSlots (inside m_saveStage / STGDAT), 40 slots x 0x6400 B at [mgr + kPhotoSlotBuf],
// sizes u64 at mgr + kPhotoSlotSizes + slot * 8, written by kPhotoSlotWrite(mgr, slot, image, size).
constexpr uint32_t kPhotoHistory = V300(0x7187e1u, 0x6fab09u);
constexpr uint32_t kPhotoHistoryBytes = 0xd0;
constexpr uint64_t kHistoryReport = M(0x127cc80);         // (w0 kind: 2=recipe, 3=item, 4=photo subject; w1 id)
constexpr uint32_t kPhotoSlots = V300(0x125e800u, 0x1232b40u);             // save root +: stage photo slot manager (40 slots)
constexpr uint32_t kPhotoSlotBuf = 0x8;                  // mgr +: u8* buffer (40 * 0x6400 B)
constexpr uint32_t kPhotoSlotSizes = 0x678;              // mgr +: u64 sizes[40]
constexpr uint32_t kPhotoSlotCount = 40;
constexpr uint64_t kPhotoSlotWrite = M(0x687514);         // (mgr, slot < 40, image_ptr, size <= 0x6400) -> 1
// ---- World server H16: server-forwarded moments + client challenge-tick cut ----
// Moments forwarded to the acting client (world/server/pkp_world_moments.*, world/client/pkp_world_moments.*):
//   kDexScene(slot, &actor_id), kRecipeLearn(player, id, quiet, w3..w7) -> kRecipeNotice(slot, id, w2..w6),
//   kHabitatScene(slot, habitat, placed, flag). (kDexScene, kRecipeLearn, kHabitatScene are declared above.)
// Client challenge-history writer (o.client-challenge-history-writer): kChallengeTick(CM) steps 15 challenges/frame
// and calls 0x637040 to reset R+0x6fb0ae+id*0xd8 to 0x01; skipped on a logic-off client.
// kDexScene, kRecipeLearn and kHabitatScene are declared with the P7w writers above (same addresses).
constexpr uint64_t kRecipeNotice = M(0x324500);
constexpr uint64_t kChallengeTick = M(0x6aa920);
// Client fruit-tree gimmick writers (#1269; R+0xa27b98 266 x 72 B fruit slots, the server's). The tick vt+0xb0 0x7a7440 calls fruit
// create 0x7a6e0c per spot; on a failed create it stores -1 into its object and, at kFruitSlotStore0/1 (`str w25, [x8, #16/#40]`,
// x8 = slot + spot*4), into the save slot. The fall 0x7a82a0 clears slots and drops the fruit.
constexpr uint64_t kFruitTreeTick = M(0x8348e0), kFruitTreeFall = M(0x835740);
constexpr uint64_t kFruitSlotStore0 = M(0x834b18), kFruitSlotStore1 = M(0x834bcc), kFruitSlotOff0 = 16, kFruitSlotOff1 = 40;
// ---- World server H17: follower leave-all cut and player stop-following (world/server/pkp_world_followers.cpp) ----
// kFollowLeaveAll() reads [PM+0x30]+0x27fe and calls 0x551b40(&id), which offline walks PG+0x148 (all seated players' followers)
// and calls kFollowLeave (0x659588) at return offset kFollowLeaveAllCall (0x551e60).
constexpr uint64_t kFollowLeaveAll = M(0x4c3e60);
constexpr uint64_t kFollowLeaveAllCall = M(0x5b69c0);
// ---- World server H18: lane-1 identity & PM[0] swap (world/server/pkp_world_acting.*) ----
// Save root + kOwnPlayerName (0x13d3a68): 33 B m_PlayerName + 16 B m_UserID at kOwnUserId (0x13d3a89) = 49 B total.
// kMoveInLeaderCmp (0x4dbcbc, midhook in main.sites): inside 0x4db9f4 ("Wanna move in here?"), compares w8 (creature
// leader actor id) against w9 ([PM+0x30]+0x27fe).
constexpr uint64_t kOwnPlayerName = V300(0x1400f38ull, 0x13d3a68ull);
constexpr size_t kOwnPlayerNameSize = 0x21;
constexpr size_t kOwnIdentityBytes = kOwnPlayerNameSize + kUserIdSize;
static_assert(kOwnPlayerName + kOwnPlayerNameSize == kOwnUserId && kOwnIdentityBytes == 49, "49 B identity block");
constexpr uint64_t kMoveInLeaderCmp = M(0x53dccc);
// ---- World server H19: stage-scoped island photo slots + passcode box IDs ----
// R+kPhotoSlots (0x1232b40) = m_saveStage.m_photoSlotSaveData (per-stage STGDAT; serializer 0x610188 writes
// m_sPhotoSlotInfo +0x10, m_bPhotoSlotValid +0x650, m_arImageDataSize +0x678, and the heap buffer [mgr+8] 40*0x6400 B).
// Passcode box (gimmick 0x1b, "safe"): item id 1677 (0x68d), placed variation / part id 2958 (0xb8e, 1x1x1).
constexpr uint32_t kPhotoSlotValid = 0x650;              // mgr +: u8 m_bPhotoSlotValid[40]
constexpr uint32_t kPasscodeBoxItem = 1677;              // 0x68d "safe"
constexpr uint16_t kPasscodeBoxPart = 2958;              // 0xb8e 1x1x1 (gimmick 0x1b)

// ---- Clean-room terminal client M3: rendering parity & pure puppet pipeline ----
// Primary/alternate in-world frame arms and outside-frame cut-roots (main-relative):
constexpr uint64_t kFrameInWorld = M(0xc21c0);
constexpr uint64_t kFrameAltArm = M(0xc1f40);
constexpr uint64_t kGmPostFrame = M(0xc52e4);
constexpr uint64_t kTargetScan = M(0x30ba30);
constexpr uint64_t kAutoPickup = M(0x443220);
constexpr uint64_t kPlayerPickupStateOff = V300(0x1ff1ull, 0x1ec1ull); // u8: 0x26 walk-over, 0x28 inhale/suck-in
constexpr uint64_t kHitCellsPtrOff = 0x8, kHitCellsCountOff = 0x10;
constexpr uint64_t kHitDropsOff = 0xa8, kHitDropsCountOff = 0x1a8;
constexpr uint64_t kPlayerLogic = M(0x306960);
// In-world visual/A1/A2/A6 calls and GOT slots:
constexpr uint64_t kStageBringUp = M(0xc31fc);              // 23-state stage/sky/lighting bring-up FSM
constexpr uint64_t kWindAndShader = M(0xc37e0);             // cosmetic wind & shader time
constexpr uint64_t kWorldDirtyReset = M(0xc3cc0);           // world render dirty-flag reset & 3s temp list decay
constexpr uint64_t kMovementMgr = M(0x7213c0);              // slot-0 movement components
constexpr uint64_t kEnvRender = M(0x1f9a20);                // env/sky/lighting render uniforms (eye 0 / 1)
constexpr uint64_t kWeatherVisualApply = M(0x1ef0f0);       // pure visual weather sky/fog/rain applier (no R writes)
constexpr uint64_t kChunkMeshStep = M(0xc4e40);             // focus pos + chunk/terrain mesh updater (0x2015a0)
constexpr uint64_t kStageChangeFsm = M(0xc4ff4);            // stage-change FSM (GM + 0x3bb600)
constexpr uint64_t kGlowDraw1 = M(0xa474c0), kGlowDraw2 = M(0xa47620), kGlowDraw3 = M(0xa478a0);
constexpr uint64_t kGotStageBringUp = M(0x35faa18);
constexpr uint64_t kGotWind = M(0x35faa90);
constexpr uint64_t kGotMovement = M(0x35faa58);
constexpr uint64_t kGotCameraMgr = M(0x35fa820);
constexpr uint64_t kGotChunkMesh = M(0x35fa518);
constexpr uint64_t kGotEnvRender = M(0x35faaa8);
constexpr uint64_t kGotWeatherVisual = M(0x35faa50);
constexpr uint64_t kGotTwoPlayerSwitch = M(0x35fa4d8);
constexpr uint64_t kGotReadyA = M(0x35faa80), kGotReadyB = M(0x35faa88);
constexpr uint64_t kGotAttachMgr = M(0x35fb860);
constexpr uint64_t kGotRenderRoot = M(0x35fa5d0);
constexpr uint64_t kGmFlagsOff = 0x10;
constexpr uint8_t kGmActiveBit = 0x20;
constexpr uint64_t kGmPlayerCtrlOff = V300(0xc0ull, 0xa0ull);
constexpr uint64_t kGmActionTimelineOff = V300(0xc8ull, 0xa8ull);
constexpr uint64_t kGmAbilityHitboxOff = V300(0xd0ull, 0xb0ull);
constexpr uint64_t kGmActionLockOff = V300(0x100ull, 0xe0ull);
constexpr uint64_t kGmStageChangeOff = V300(0x43c3e0ull, 0x3bb600ull);
constexpr uint64_t kActionTimelineSlotBase = V300(0x7090ull, 0x4c70ull);
constexpr uint64_t kActionTimelineSlotStride = 2536;
constexpr uint32_t kActionTimelineSlotCount = V300(143u, 75u);
constexpr uint64_t kActionTimelineActorOff = 2424;
constexpr uint64_t kActionTimelineSlotTick = M(0x5eb900); // (slot, dt): advances own-player action timeline (Water Gun/Leafage) & clears action_id
constexpr uint64_t kActionEffectTickA = M(0x5f75e0);      // (mgr + 0x10, dt): terrain/water/leafage ability beam effect pass A
constexpr uint64_t kActionEffectTickB = M(0x5f7960);      // (mgr + 0x10, dt): terrain/water/leafage ability beam effect pass B
constexpr uint64_t kAbilityHitboxTick = M(0x4717c0);      // (*(GM + kGmAbilityHitboxOff), dt): active ability hitboxes, block/voxel hits, cooldown expiry, interact sensor
constexpr uint64_t kActionLockTick = M(0x47c580);         // (GM + kGmActionLockOff, dt): clears player action-lock bits after ability casts
constexpr uint64_t kGotObjectMgr = M(0x35fa5a0);          // GOT -> ptr -> placed-object / gimmick manager (PC, chest, workbench, door, bed)
constexpr uint64_t kObjectMgrTick = M(0x7f6c20);          // (ObjectMgr, dt): ticks placed-object interact FSMs so pressing A opens PC/Chest/Workbench/Door/Bed
constexpr uint64_t kPadBytesOff = 1704;
constexpr uint64_t kTwoPlayerFlagOff = 562;
// StageBringUp (0xb93fc) diagnostic / ready fields:
constexpr uint64_t kSbuStateOff = 0x28;                  // u32 FSM state (0..22; 0x16 = ready)
constexpr uint64_t kSbuFlagsOff = 0x30;                  // u32 flags (bit 0 set when 0xbb52c completes)
constexpr uint64_t kSbuStepOff = 0x34;                   // s8 progress counter (>= 7 for state 0x16)
// EnvRender / Weather visual offsets:
constexpr uint64_t kEnvRender2pFlag = 0x80471;
constexpr uint64_t kEnvRender2pClearA = 0x700f0, kEnvRender2pClearB = 0x70114, kEnvRender2pClearC = 0x7011c;
constexpr uint64_t kEnvWeatherActiveOff = 0x150c0;
constexpr uint64_t kEnvWeatherDirtyOff = 0x44;           // (Env + kEnvWeather) + 68: dirty flag set by kSetWeather
constexpr uint64_t kEnvWeatherTimerOff = 0x8;            // (Env + kEnvWeather) + 8: float transition timer
constexpr uint64_t kEnvWeatherHoldOff = 0x108;           // Env + 264: weather hold byte cleared each post-frame
constexpr uint64_t kWorldIndoorFlagOff = V300(0x8bdff48ull, 0x8bba738ull);
// Pure puppet pipeline (replaces 0x288574/0x26b0f0 + 0x288c80/vt+0x58/vt+0x60 without AI, warps, or R writes):
constexpr uint64_t kManagerKind3 = V300(0x458ull, 0x250ull);               // PM +: 2 kind-3 special actor slots
constexpr unsigned kManagerKind3Count = 2;
constexpr uint64_t kManagerKind4 = V300(0x468ull, 0x260ull);               // PM +: 5 kind-4 extra actor slots
constexpr unsigned kManagerKind4Count = 5;
constexpr uint64_t kActorRemovedStateOff = V300(0x1ff1ull, 0x1ec1ull);      // u8 == 8 when actor pending cleanup
constexpr uint64_t kGotPauseGate = M(0x35fb870);
constexpr uint64_t kGotVisCfg = M(0x35fa578);              // GOT -> ptr -> +8 -> +0x6b8 s32 actor fade-in ms (tail of 0x26944c)
constexpr uint64_t kVisCfgPtrOff = 0x08;
constexpr uint64_t kActorVisFadeMsOff = V300(0x6c4ull, 0x6b8ull);   // 3.0.0: 0x28fcc8 in the tail of 0x28f9a4 [0x26944c]
constexpr uint64_t kGotMoveRef = M(0x35fa778);             // GOT -> float default/reference speed for 0x26b0f0 move-target sync
constexpr uint64_t kPauseGateQuery = M(0x8fca4);         // (obj) -> bit 0 paused/cutscene gate
constexpr uint64_t kPlayerCtrlSlot0Off = 0x238;          // pctrl + 0x238: own-player controller (slot 0); +0x18..+0x230 are resident CreatureAIs
constexpr uint64_t kPlayerCtrlActiveOff = 0x179;         // ctrl + 0x179: active byte
constexpr uint64_t kPlayerCtrlVtTick = 0x28;             // ctrl->vt[+0x28](ctrl, dt)
constexpr uint64_t kActorVtGetPos = 0x10;
constexpr uint64_t kActorVtPreStep = 0x58;
constexpr uint64_t kActorVtPostStep = 0x60;
constexpr uint64_t kActorVtLogic = 0x108;
constexpr uint64_t kActorVtPostBone = 0x110;
constexpr uint64_t kActorVtModelReady = V300(0x3f8ull, 0x3e0ull);
constexpr uint64_t kActorVtXformPost = V300(0x460ull, 0x438ull);            // actor->vt[+0x438](actor, dt) tail of 0x273abc
constexpr uint64_t kActorVtMoveGate = V300(0x4a0ull, 0x478ull);            // actor->vt[+0x478](actor) -> bit 0 move-sync gate
constexpr uint64_t kActorMoveGateCheck = M(0x763390);       // (u16 id) -> u32 move-sync gate fallback
constexpr uint64_t kActorPreStepA = M(0x28bea0);            // (actor + 0x20)
constexpr uint64_t kActorPreStepB = M(0x28c1f8);            // (actor + 0x08)
constexpr uint64_t kActorSubAnimA = M(0x3fe9f8);            // (actor + 0x4f8, dt)
constexpr uint64_t kActorSubAnimB = M(0x3feb38);            // (actor + 0x4f8)
constexpr uint64_t kActorSubAnimC = M(0x3ff160);            // (actor + 0x4f8, dt)
constexpr uint64_t kActorSubVisA = M(0x28c7e4);             // (actor + 0x598)
constexpr uint64_t kActorSubVisB = M(0x28c988);             // (actor + 0x580)
constexpr uint64_t kActorXformStep = M(0x28caa8);           // (actor + 0x20b0, dt)
constexpr uint64_t kActorVisStep = M(0x28ce80);             // (actor + 0x21c0)
constexpr uint64_t kActorDitherQuery = M(0xf70a8);         // (target_actor) -> bit 0 occluded
constexpr uint64_t kActorRenderSubmit = M(0x117be4);        // (render_mgr, render_handle, alpha)
constexpr uint64_t kActorFadeSet = M(0x24effc);             // (actor, mode, val, fade_sec)
constexpr uint64_t kActorFlagSync = M(0x28ed90);            // (actor, kind, val)
constexpr uint64_t kActorModelFsm = M(0x28ef00);            // 4-state model/motion-pack loader FSM (sets kActorModelFlag/kActorDrawFlag)
constexpr uint64_t kActorAttachStep = M(0x28f798);          // (slot, dt)
constexpr uint64_t kActorAttachSlotCount = M(0x11a78);     // () -> u32 extra attachment slots
constexpr uint64_t kActorAttachNotify = M(0x28f87c);        // (attach_mgr, byte)
constexpr uint64_t kActorModelPostB = M(0x28fd40);          // (actor + 0xfb0, actor, dt)
constexpr uint64_t kActorModelPostC = M(0x2900d4);          // (actor + 0x1570, actor, dt)
constexpr uint64_t kActorModelPostD = M(0x290420);          // (actor + 0x1980, actor)
constexpr uint64_t kActorAnimPre = M(0x2919a0);             // (actor + 0x18f8)
constexpr uint64_t kActorAnimPlay = M(0x291c20);            // (actor + 0x1980, actor, dt)
constexpr uint64_t kActorAnimFace = M(0x292158);            // (actor + 0x1f10, actor, dt)
constexpr uint64_t kActorAnimScale = M(0x4344b0);           // (actor + 0x1f80, actor)
constexpr uint64_t kActorAnimGroundA = M(0x292318);         // (actor)
constexpr uint64_t kActorAnimGroundB = M(0x292820);         // (actor)
constexpr uint64_t kActorAnimPostA = M(0x2930f0);           // (actor)
constexpr uint64_t kActorAnimPostB = M(0x2931fc);           // (actor, dt)
constexpr uint64_t kActorAnimPostE = M(0x293ce8);           // (actor)
constexpr uint64_t kActorPostSync = M(0x293f54);            // (actor, 0, dt)
constexpr uint64_t kActorAttachSnap = M(0x29ad34);          // (actor, xform_vec, kind, flag): visual bone/xform snap from 0x273abc
constexpr uint64_t kActorXformBias = M(0x294a5b0);          // rodata float4 visual bias added to actor + 0x2110 in 0x273abc
constexpr uint64_t kActorPlayerPostBone = M(0x442340);      // (player + 0x28b0, player): visual IK/bone post-pass from Player vt+0x110 (0x2df798)
constexpr uint64_t kActorSkelCommit = M(0x42b374);          // (actor + 0x5b8, dt): commits world render skeleton
constexpr uint64_t kActorVisBudget = V300(0ull, 0x288e80ull);   // 2.0.1a only (PM): distance-sorts actors, requests motion packs, arms 0x268a80
// 3.0.0 only: 0x288e80 is gone, the PM update 0x2b09a0 inlines a rewritten budget at 0x2b0ba0..0x2b0dd0 (ported in the puppets module):
constexpr uint64_t kVisBudgetRefresh = V300(0x2b3ca0ull, 0ull);   // (PM): 1 s refresh (viewer positions, distance keys + sort, fades); zeroes kPmVisTimer
constexpr uint64_t kActorMotionRequest = V300(0x2b0dfcull, 0ull); // (actor) -> bit 0: a motion pack was requested (0x98d300)
constexpr uint64_t kPmVisCount = V300(0x6880ull, 0ull);         // PM +: i32 count of the in-flight id list, u16 ids from + 4 (128), spare id at + 0x104
constexpr uint64_t kPmVisTimer = V300(0x6ad4ull, 0ull);         // PM +: f32 seconds since the last kVisBudgetRefresh (summed dt, refresh at >= 1)
constexpr uint64_t kPmVisList = V300(0x4e0ull, 0ull);           // PM +: u16* the budget's walk list (ids), i32 count at kPmVisListCount
constexpr uint64_t kPmVisListCount = V300(0x4ecull, 0ull);
constexpr uint64_t kVisGateCmByte = V300(0x18ull, 0ull);        // **(main + kCharaManagerRoot) +: u8, budget runs when set and island phase not 3..14
constexpr uint8_t kVisGateGmBits = 0xa0;                        // else GM + kGmFlagsOff must have both bits (0x80 | kGmActiveBit)
constexpr uint64_t kVisBudgetCapOff = V300(0xcull, 0ull);       // *(**(main + kGotVisCfg)) +: i32 max motion packs in flight
constexpr uint64_t kActorVisState = V300(0x2a0dull, 0ull);      // actor +: u8 budget state (1 wait for model, 2 wants a motion pack)
constexpr uint64_t kActorVisInflight = V300(0x2a0eull, 0ull);   // actor +: u8 counted as in flight when edge-flags bit 7 is clear
constexpr uint64_t kActorModelPhase = V300(0x25daull, 0ull);    // actor +: u8 model load phase (> 3 loaded; 2 loaded with kActorModelFlag)
constexpr uint64_t kActorVisRearm = V300(0x25d1ull, 0ull);      // actor +: u8, bit 1 set with the extra timer when a state-1 actor is re-armed
constexpr uint64_t kActorVtVisOwner = V300(0x420ull, 0ull);     // actor->vt[+0x420](actor) -> object whose f32 + kVisOwnerCooldown must be <= 0
constexpr uint64_t kVisOwnerCooldown = V300(0x3c40ull, 0ull);
constexpr uint64_t kManagerKind5 = V300(0x490ull, 0ull);        // PM +: 4 kind-5 actor slots (new in 3.0.0; actor id kind 5, every PM phase runs them)
constexpr unsigned kManagerKind5Count = 4;
// Actor sub-component offsets used by pure puppet steps:
constexpr uint64_t kActorOffPreB = 0x08, kActorOffPreA = 0x20;
// 3.0.0 values from the resident vt+0x58 0x28b6e0 and vt+0x60 0x29a23c (+0x120 against 0x265780 / 0x273a44):
constexpr uint64_t kActorOffSubAnim = V300(0x618ull, 0x4f8ull), kActorOffPostDirty = V300(0x635ull, 0x515ull),
                   kActorOffSubVisB = V300(0x6a0ull, 0x580ull);
constexpr uint64_t kActorOffSubVisA = V300(0x6b8ull, 0x598ull), kActorOffSkel = V300(0x6d8ull, 0x5b8ull),
                   kActorOffModelPostB = V300(0x10d0ull, 0xfb0ull);
constexpr uint64_t kActorOffModelPostC = V300(0x1690ull, 0x1570ull), kActorOffAttach0 = V300(0x1980ull, 0x1860ull),
                   kActorOffAttachN = V300(0x1998ull, 0x1878ull);
constexpr uint64_t kActorAttachSlotStride = 24, kActorAttachSlotActiveOff = 15;
constexpr uint64_t kActorOffAnimPre = V300(0x1a18ull, 0x18f8ull), kActorOffAnimFlagSrc = V300(0x1a64ull, 0x1944ull),
                   kActorOffAnimPlay = V300(0x1aa0ull, 0x1980ull);
constexpr uint64_t kActorOffModelPostDGate = V300(0x1f8cull, 0x1e6cull), kActorOffAnimFace = V300(0x2040ull, 0x1f10ull);
constexpr uint64_t kActorOffScaleTimer = V300(0x20b0ull, 0x1f70ull), kActorOffAnimScale = V300(0x20c0ull, 0x1f80ull), kActorAnimScaleValOff = 0xe4;
constexpr uint64_t kActorOffXformStep = V300(0x21f0ull, 0x20b0ull), kActorOffVisStep = V300(0x2300ull, 0x21c0ull);
constexpr uint64_t kActorOffXformVecA = V300(0x2240ull, 0x2100ull), kActorOffXformPos = V300(0x2250ull, 0x2110ull),
                   kActorOffXformVecB = V300(0x2270ull, 0x2130ull), kActorOffXformSkip = V300(0x22f6ull, 0x21b6ull);
constexpr uint64_t kActorOffDitherTarget = V300(0x2510ull, 0x23d0ull), kActorOffRenderClearA = V300(0x2518ull, 0x23d8ull),
                   kActorOffRenderClearB = V300(0x251cull, 0x23dcull);
constexpr uint64_t kActorOffModelReadyFlag = V300(0x2596ull, 0x23eeull), kActorOffAnimFlagByte = V300(0x25cbull, 0x2423ull),
                   kActorOffVisBit = V300(0x25cfull, 0x2427ull);
constexpr uint64_t kActorOffFadeTimer = V300(0x25e0ull, 0x2438ull);
constexpr uint64_t kActorOffMoveDst = V300(0x25e4ull, 0x243cull), kActorOffMoveSrcA = V300(0x25ecull, 0x2444ull),
                   kActorOffMoveSrcB = V300(0x25f4ull, 0x244cull);
constexpr uint64_t kActorOffAttachByte = V300(0x25feull, 0x2456ull), kActorOffEdgeFlags = V300(0x2606ull, 0x245eull),
                   kActorOffExtraTimer = V300(0x261cull, 0x246cull);
constexpr uint64_t kActorOffPlayerPostBone = V300(0x2ad0ull, 0x28b0ull);
constexpr uint64_t kRenderMgrFromWorld = V300(0x30f5d0ull, 0x2f4350ull);      // [*(GOT 0x3483bc8)] + 3096576 + 848 = 0x2f4350
// Follow camera (via kGotCameraMgr -> CameraManager + 0x10 for local player 0):
constexpr uint64_t kCamMgrFollow0 = 0x10;                // CameraManager + 0x10: player 0 embedded follow camera
constexpr uint64_t kCamOffPitch = 0xa0, kCamOffYaw = 0xa4, kCamOffDist = 0xb0, kCamOffDistTgt = 0xb4, kCamOffDistBase = 0xb8;
constexpr uint64_t kCamOffManual = 0xff, kCamOffPreset = 0x120;
constexpr uint64_t kCamOffTwinPitch = 0x124, kCamOffTwinYaw = 0x128, kCamOffIdle = 0x13c, kCamOffSnap = 0x148;
// Title 9-language player name table (R + 0x741799 raw m_PlayerName; R + 0x74187c unpacked table checked by kTitleNameMissing 0xf71250):
constexpr uint64_t kPlayerNameRaw = V300(0x75f881ull, 0x741799ull);           // R +: 9 * 0x19 B raw UTF-8 name per language
constexpr uint64_t kPlayerNameRawStride = 0x19;
constexpr uint64_t kPlayerNameTable = V300(0x75f97cull, 0x74187cull);         // R +: 9 * 0x20 B unpacked (25 B UTF-8 + u32 lang at +0x1c)
constexpr uint64_t kPlayerNameTableStride = 0x20;
constexpr uint64_t kPlayerNameLangOff = 0x1c;
constexpr uint32_t kPlayerNameLangs = V300(10u, 9u);
// Stage-enter daily spawn-date refresh (0xb5340 -> 0x9c8d8c -> 0x993460; writes 18x12 B date slots at R+0x13d3344/0x13d33b8):
constexpr uint64_t kDailySpawnRefresh = M(0xa5df20);
// Native talk Message (0x370 B) & text_ref field offsets for kWinOpen / kWinNext / kWinChoices:
constexpr uint64_t kTextRefTextId = 0x08, kTextRefArgsCount = 0x18, kTextRefArgsCap = 0x20, kTextArgPtrOff = 0x08;
constexpr uint32_t kTextArgTypePtr = 6;
constexpr uint64_t kMsgClosable = 0x366;

// M6: off-R player position/heading accessors, native block outline renderer, and ability wheel/setter:
constexpr uint64_t kPlayerSetPosHook = M(0x312760), kPlayerGetPosHook = M(0x3129c8);
constexpr uint64_t kPlayerSetHeadHook = M(0x312c58), kPlayerGetHeadHook = M(0x312d64);
constexpr uint64_t kBodyPos0 = 0x70, kBodyPos1 = 0x80;
constexpr uint64_t kSetPosGuardRoot = M(0x36e8018);
constexpr uint64_t kSetPosGuardMode = 0x58, kSetPosGuardActive = 0x85, kSetPosLimitOff = 0x24c;
constexpr uint64_t kOutlineMgrOff = 0x20, kOutlineClear = M(0x9f50c0), kOutlineAdd = M(0x9f4c40), kOutlineGroundClear = M(0x9f5508);
constexpr uint64_t kTargetAbilityShape = M(0x44cb64), kTargetPlaceGhost = M(0x44cd00), kTargetFollowPrompt = M(0x44eb88);
constexpr uint64_t kGotTargetActive = M(0x35fa560), kGotTargetUiGate = M(0x35fa820), kGotTargetOutlineRoot = M(0x35fa5d0);
constexpr uint64_t kGotEventQueueMgr = M(0x35fa8e0), kEventQueueSlot0Count = 0x20e08;
constexpr uint64_t kAbilitySet = M(0x3277c0), kAbilityCycle = M(0x427578), kAbilityPresent = M(0x30403c);
constexpr uint64_t kPlayerAbilityComp = V300(0x3c50ull, 0x3950ull);

// M7: drop-spawn notice client cut, pure-visual drop sync (0x9cd380 pools), and block break-drop lookup:
constexpr uint64_t kDropSpawnNotice = M(0x33c634);
constexpr uint64_t kDropVisPos = M(0x439648), kDropVisTick = M(0x43b2cc), kDropVisOff = 0x10;
constexpr uint64_t kDropThird = 0x20810, kDropThirdCount = 128;
constexpr uint64_t kDropCamRefRoot = M(0x35f9820), kDropCamRefOff = 0x30;
constexpr uint64_t kBlockHasDrop = M(0x191820), kBlockDropItem = M(0x20ab60);
constexpr uint64_t kGotBlockDropMgr = M(0x35fa690), kBlockDropMgrOff = 0x11058;

// M8: native Bag (0x8d) open wrapper (0xa99e04(slot=0, flag=0) -> 0xa99cb0), R-writer cuts, and drop intercept:
constexpr uint64_t kBagScreenOpen = M(0xb7dcc4);
constexpr uint64_t kBagHotbarSyncA = M(0x31ecb4), kBagHotbarSyncB = M(0x31aef8);
constexpr uint64_t kBagDropSelected = M(0xf64cd4);
constexpr uint64_t kBagSortR = M(0xf64ad0), kItemAcquireNotice = M(0x314970);
// Native item-acquired HUD toast: kPickupToast(slot=0, item_id, count, is_new) -> UI layer 0x8c (0xf6ab40, zero R writes).
constexpr uint64_t kPickupToast = M(0xb71b4c);

// M9: native MainMenu (0xba) open wrapper (0xa8977c(slot=0), gated on kFlagTest(kFeatureMainMenu)) and PC/Shop/Challenges/Dex leaf R-writer cuts:
constexpr uint64_t kMainMenuOpen = M(0xb6caa4);
constexpr uint32_t kFeatureMainMenu = 0x4c;
constexpr uint64_t kPcObjCloseR = M(0x863f10);
constexpr uint64_t kPcCloseCheck2p = M(0x20f34);         // (): returns bit 0 = 1 if 2P split-screen active
constexpr uint64_t kGotPcInteractLockArg = M(0x35fa540); // GOT -> arg2 passed to kInteractLockSet (0x7d7820)
constexpr uint64_t kInteractLockSet = M(0x7d7820);       // (mask, set, arg2, slot, 0): sets/clears off-R interact lock (0x10=PC, 0x8=Chest)
constexpr uint64_t kPcTopLevelR = M(0xff9ed0), kPcTopPopupA = M(0xffc8fc), kPcTopPopupB = M(0xffcd30);
constexpr uint64_t kChallengeFavR = M(0x1002840);
constexpr uint64_t kShopSubPaneR = M(0x10154b4);
constexpr uint64_t kPcItemsR1 = M(0x104bdf4), kPcItemsR2 = M(0x104d808);
constexpr uint64_t kDexUnreadA = M(0xfea884), kDexUnreadB = M(0x1088ff0), kDexUnreadC = M(0x109b4a8);

// M10: native Stamp Rally (0x127) coin getter/setter, coins-due sum, current-stamp bytes, and stamp-card R-writer cuts (kCraftExecute & kContainerCommit already defined):
constexpr uint64_t kMoneyGet = M(0x6c0108), kMoneySet = M(0x6c00dc), kStampExchangeSum = M(0x6cb060);
constexpr uint64_t kStampCardWriteA = M(0x6cada0), kStampCardWriteB = M(0x6cb78c), kStampCardWriteC = M(0x6cb5d4);
constexpr uint32_t kStampCurrent = V300(0x75ab92u, 0x73ce4eu), kStampCurrentSize = 5;
constexpr uint16_t kClassStampRally = 0x127;

// Root-cause fixes: puppet motion-graph local-control gate, ability actor-hit handler, room transition tick & visitor cut, follower idle flag, and unified remote talk UIs:
constexpr uint64_t kMoveIsLocalControlled = M(0x764f00); // (u16 mov_idx) -> bit 0: 1 if locally controlled (0 for remote puppets)
constexpr uint64_t kMoveGraphEval = M(0x753d38);         // (motion_ctrl): per-frame motion-graph transition eval (skips 0x6e25c0 when offline)
constexpr uint64_t kAbilityActorHit = M(0x474520);       // (handler, attacker, target, w3..w7, [sp+0..0x10]): ability hitbox hit on actor
constexpr uint64_t kAbilityHitVfx = M(0x7a36b0);         // (u16 mov_idx, u8 hit_type): pure-visual hit flash/VFX
constexpr uint64_t kAbilityHitHandlerOff = 0xc39a98;     // *(GM + kGmAbilityHitboxOff) + 0xc39a98 = handler passed to kAbilityActorHit
constexpr uint64_t kRoomManagerTick = M(0xa2a620);       // (RoomManager, dt): room enter/exit transition FSM (zero R writes)
constexpr uint64_t kRoomInteriorWrite = M(0xa0f920);     // offline/host room interior R+0xa4f880 writer (skipped by Link Play visitors)
constexpr uint64_t kDoorVtIsAreaGate = V300(0x118ull, 0x110ull); // door vtable slot -> bit 0 = 1 if area gate (0 if indoor/building door)
constexpr uint64_t kPlayerIdleTimer = V300(0x5450ull, 0x5150ull); // player + f32 standing-idle seconds
constexpr uint64_t kPlayerIdleFlag = V300(0x5454ull, 0x5154ull);  // player + u8 is_standing_idle (read by follower AI 0x4b2e0 -> 0x2a8ad0)
// Unified remote talk UIs (0x42, 0x43, 0x71, 0xcf, 0x4a, 0x88, 0x05, 0x25/0x39/0xca, 0x8a/0x8b, 0x8c/0x8d/0x8e, 0x9b):
constexpr uint64_t kBagPickEligible = M(0x4c0410);       // (u8 lane, u32 item_id) -> bit 0: item eligible for 0x42 bag picker
constexpr uint64_t kBagPickOpen = M(0xb7dd58);           // (u8 slot, const void* params): opens 0x8d bag picker (params = 0xb8 bytes)
constexpr uint64_t kBagPickParamsBytes = 0xb8;           // size of params struct passed to kBagPickOpen (built by 0x489028 [0x43ce14])
constexpr uint64_t kBagPickEmptyFnBase = M(0x36e9a08);   // +0/+8 tail ptrs, +V300(0xe58,0xe48) default std::function triple
constexpr uint64_t kBagPickCbGotBase = M(0x35fc328);     // GOT slots for 0x42 mode-indexed callback tables
constexpr uint64_t kBagPickModeFnTable = M(0x33bdfa8);   // mode -> u32(*)(u8 lane) for params + 0xa4
constexpr uint64_t kBagPickOpenCheck = M(0xb7e2e4);      // (u8 slot, u32 mode): returns bit 0 = 1 while 0x8d picker is open
constexpr uint64_t kBagPickResult = M(0xb7e5f0);         // (u8 slot) -> u16 picked bag slot (<130 or 0xffff)
constexpr uint64_t kBagPickItemPtr = M(0xb7e5f4);        // (u8 slot) -> Item* of picked bag slot
constexpr uint64_t kQtyReqItemId = M(0x4a5160);          // (u8 lane) -> u32 request item id (0x43)
constexpr uint64_t kQtyStockBag = M(0x318b60);           // (u8 lane, u32 item_id) -> u32 bag stock
constexpr uint64_t kQtyStockStorage = M(0x318d8c);       // (u8 lane, u32 item_id) -> u32 storage stock
constexpr uint64_t kQtyPickOpen = M(0xb7f390);           // (u32 item_id, u32 min, u32 max, u8 flag): opens 0xae qty picker (0x43)
constexpr uint64_t kQtyPickCheck = M(0xb7f430);          // () -> bit 0 = 1 while 0xae qty picker is open (0x43)
constexpr uint64_t kQtyPickResult = M(0xb7f4d8);         // () -> u32 chosen qty (0x43)
constexpr uint64_t kQtyItemBuild = M(0xaa906c);          // (out_item*, u32 item_id)
constexpr uint64_t kQtyPick2Open = M(0xb77094);          // (item*, u32 min, u32 max, u8 flag, u32 stock): opens 0xae (0x71/0xcf)
constexpr uint64_t kQtyPick2Check = M(0xb77138);         // () -> bit 0 = 1 while open (0x71/0xcf)
constexpr uint64_t kQtyPick2Result = M(0xb771e0);        // () -> u32 chosen qty (0x71/0xcf)
constexpr uint64_t kVariantItemOpen = M(0xb7ee74);       // (Item*, u32 mode): opens 0xfd item variant picker (0x4a)
constexpr uint64_t kVariantCheck = M(0xb7efac);          // () -> bit 0 = 1 while 0xfd is open (0x4a/0x88)
constexpr uint64_t kVariantResult = M(0xb7f060);         // () -> const u32[6]* result (0x4a)
constexpr uint64_t kTipPopupOpenA = M(0xb6dbd4);         // (u8 slot, u32 id, u8 a, u8 b): tutorial popup 0xde (0x05)
constexpr uint64_t kTipPopupOpenB = M(0xb706a0);         // (u8 slot, u32 id, u32 a, u8 b): tutorial popup 0x8c (0x05)
constexpr uint64_t kTipPopupCheck = M(0xb6dd80);         // (u8 slot) -> bit 0 = 1 while 0xde/0x8c open
constexpr uint64_t kTipUnlockCall = M(0x63f980);         // (R + 0x108, u32 id, u8 1): server tutorial unlock
constexpr uint64_t kTipSeenBase = V300(0x6f5a4dull, 0x6d7df5ull); // R + kTipSeenBase + id * 2 bit 2 = seen
constexpr uint64_t kInfoCardOpenA = M(0xb6a55c);         // (u32 card_id): 0x25
constexpr uint64_t kInfoCardOpenB = M(0xb6a5fc);         // (u32 card_id, u32 sub): 0x39
constexpr uint64_t kInfoCardOpenC = M(0xb6a690);         // (u32 card_id): 0xca
constexpr uint64_t kInfoCardCheck = M(0xb6a8d0);         // (u8 slot) -> bit 0 = 1 while 0xc3 open
constexpr uint64_t kMaterialsDropCheck = M(0xb788c8);    // (u8 a, u8 b) -> bit 0 = 1 while widget open (0x8b)
constexpr uint64_t kBannerOpenA = M(0xb76624);           // (u32 id): 0x8c
constexpr uint64_t kBannerOpenB = M(0xb766c8);           // (u32 id): 0x8d
constexpr uint64_t kBannerCheck = M(0xb7676c);           // () -> bit 0 = 1 while 0xaa banner open (0x8e)
constexpr uint64_t kRunnerQty43 = V300(0x1670ull, 0x1658ull);     // runner + u32 qty result (0x43)
constexpr uint64_t kRunnerQty71 = V300(0x1690ull, 0x1678ull);     // runner + u32 qty result (0x71)
constexpr uint64_t kRunnerQtyCfItem = V300(0x1628ull, 0x1610ull); // runner + u32 item_id, +4 cap, +8 result (0xcf)
constexpr uint64_t kRunnerVariantOut = V300(0x16dcull, 0x16c4ull);// runner + u32s (0x4a)

}  // namespace nxrt::games::pkp::layout
