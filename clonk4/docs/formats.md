# Binary core formats (Clonk 4.07)

Clonk 4.07 stores its "cores" as raw dumps of 1998 32-bit MSVC structs:
little-endian, `int` 4 bytes with 4-byte alignment, `char` arrays unaligned
and padded up to the next `int`. Planet 4.65 replaced them with text cores
(DefCore.txt, Scenario.txt ...) that keep most of the field names. The
loaders check the exact file size and a core version stored in the first
two `int`s. The tables below are generated from the layouts of the
headers in `src/engine/` (`clang -fdump-record-layouts`), which check every
offset with `CHECK_OFFSET`/`CHECK_SIZE`. `tests/test_cores.sh` loads every
core of the release with `c4dump`.

Notation: `Unknown0xNNN` fields have no known meaning; `fbuf` fields are
reserve areas (zero in all data). A `4.07?` meaning is a guess. Text is
Windows-1252. Ids (`C4ID`) are four characters stored as a little-endian
`DWORD` (`CLNK` = 0x4b4e4c43), 0 = none.

| File | Where | Struct | Size | Version | Loaded by |
|---|---|---|---|---|---|
| `C4DefCore.c4b` | each `*.c4d` | C4DefCore | 0x774 (1908) | 1.6 | C4Def::Load 0x40def0 |
| `ActMap.c4b` | `*.c4d` with actions | C4ActionDef[n] | n x 0x16c (364) | none | C4Def::Load 0x40def0 |
| `C4Scenario.c4b` | each `*.c4s` | C4Scenario | 0x3500 (13568) | 1.6 | C4Scenario::Load 0x41ca10 |
| `C4Player.c4b` | each `*.c4p` | C4PlayerInfoCore | 0x3e4 (996) | 0.9 | C4PlayerInfoCore::Load 0x41d320 |
| `<Name>.c4o` | each `*.c4p` (crew) | C4ObjectInfoCore | 0x1d4 (468) | 0.7 | C4ObjectInfoCore::LoadNext 0x41d510 |
| `<Name>.c4m` | `Material.c4g` | C4MaterialCore | 0x278 (632) | 0.5 | C4MaterialMap::Load 0x41e360 |

The version check is `10*Ver1+Ver2 == 16/9/7` for scenarios, players and
crew, `Ver1==1 && Ver2==6` for definitions and `Ver1==0 && Ver2==5` for
materials. Saving (C4Scenario::Save, C4PlayerInfoCore::Save,
C4ObjectInfoCore::Add) writes the struct as is with `C4Group::Add`.

`Material.c4g` also holds `TexMap.txt`, a text file of `index=Material-Texture`
lines (`#` comments; index clamped to 0..127 by C4TextureMap::LoadMap
0x41e790), and the texture bitmaps. Everything else in the groups (scripts,
`Names.txt`, `Desc*.txt`, `Title.txt`, bitmaps, sounds, MIDI) is plain data.

## Shared types

A `C4Rect` is four `int32` (x, y, Wdt, Hgt, 0x10 bytes). A `C4TargetRect`
adds tx, ty (0x18 bytes): a section of `Graphics.bmp` and where it is drawn
relative to the object.

### C4SVal (0x10 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Std | Standard value |
| 0x004 | 0x4 | int32 | Rnd | Random deviation (Evaluate: Std +- Rnd, bounded by Min/Max) |
| 0x008 | 0x4 | int32 | Min | Minimum |
| 0x00c | 0x4 | int32 | Max | Maximum |

### C4IDList (0xf0 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x78 | C4ID[30] | id | 30 ids (0 = empty) |
| 0x078 | 0x78 | int32[30] | Count | 30 counts |

### C4NameList (0x160 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x136 | char[10][31] | Name | 10 names of up to 30 chars |
| 0x138 | 0x28 | int32[10] | Count | 10 counts |

## Object definitions: C4DefCore.c4b and ActMap.c4b

### C4DefCore (0x774 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Ver1 | Core version, 1 (C4Def::Load rejects others) |
| 0x004 | 0x4 | int32 | Ver2 | Core version, 6 |
| 0x008 | 0x4 | C4ID | id | Definition id, e.g. CLNK |
| 0x00c | 0x1f | char[31] | Name | Name (German); C4Def::Load replaces it from Names.txt for the language |
| 0x02b | 0x21 | char[33] | Unknown0x2b | Unknown; zero in all data, not seen read |
| 0x04c | 0xac | C4PhysicalInfo | Physical | Default physical (C4PhysicalInfo), copied into new crew infos |
| 0x0f8 | 0x2f4 | C4Shape | Shape | Shape and vertices (C4Shape); Wdt/Hgt is the size of one picture in Graphics.bmp |
| 0x3ec | 0x10 | C4Rect | Entrance | Entrance rect, relative to the object position |
| 0x3fc | 0x10 | C4Rect | Collection | Collection rect |
| 0x40c | 0x10 | C4Rect | PictureRect | Menu picture section of Graphics.bmp (whole shape if empty) |
| 0x41c | 0x18 | C4TargetRect | SolidMask | Solid mask section of Graphics.bmp + target offset |
| 0x434 | 0x18 | C4TargetRect | TopFace | Top face section of Graphics.bmp + target offset |
| 0x44c | 0xf0 | C4IDList | Component | Components (C4IDList) |
| 0x53c | 0x4 | C4ID | BurnTurnTo | Id to change into when burnt |
| 0x540 | 0x4 | C4ID | BuildTurnTo | Id to change into when built |
| 0x544 | 0x4 | int32 | GrowthType | Grows like a tree (0/1) |
| 0x548 | 0x4 | int32 | Basement | Basement drawn under the structure when it is placed (0 none) |
| 0x54c | 0x4 | int32 | CanBeBase | Can be a home base |
| 0x550 | 0x4 | int32 | CrewMember | Can be a crew member |
| 0x554 | 0x4 | int32 | Mass | Mass |
| 0x558 | 0x4 | int32 | Value | Value (wealth) |
| 0x55c | 0x4 | int32 | Exclusive | Exclusive (blocks construction overlap) |
| 0x560 | 0x4 | int32 | Category | C4D_* category bits (Planet's values) |
| 0x564 | 0x4 | int32 | Growth | Growth speed |
| 0x568 | 0x4 | int32 | Rebuyable | Can be bought back after selling (C4Player::Sell2Home) |
| 0x56c | 0x4 | int32 | ContactIncinerate | Incinerated by contact: 0 off, 1 high .. 5 low |
| 0x570 | 0x4 | int32 | BlastIncinerate | Incinerated by blast: 0 off, else damage threshold |
| 0x574 | 0x4 | int32 | Constructable | Can be built by a Clonk |
| 0x578 | 0x4 | int32 | Pushable | 0 not, 1 push, 2 grab only |
| 0x57c | 0x4 | int32 | Carryable | Can be carried |
| 0x580 | 0x4 | int32 | Rotateable | Can rotate |
| 0x584 | 0x4 | int32 | Chopable | Can be chopped |
| 0x588 | 0x4 | int32 | Float | Floats in liquid; depth offset in pixels at full Con |
| 0x58c | 0x4 | int32 | ColorByOwner | Takes the owner's color |
| 0x590 | 0x4 | int32 | NoHorizontalMove | No horizontal movement |
| 0x594 | 0x4 | int32 | BorderBound | 1 sides, 2 top, 4 bottom |
| 0x598 | 0x4 | int32 | LiftTop | Lift top offset (elevator) |
| 0x59c | 0x4 | int32 | CollectionLimit | 4.07: a flag, holds one item |
| 0x5a0 | 0x4 | int32 | GrabPutGet | 1 put, 2 get |
| 0x5a4 | 0x4 | int32 | ContainBlast | Contains explosions of its contents |
| 0x5a8 | 0x4 | int32 | UprightAttach | CNAT direction to attach to while upright (8 = bottom) |
| 0x5ac | 0x4 | int32 | ContactFunctionCalls | Calls contact script functions |
| 0x5b0 | 0x4 | int32 | MaxUserSelect | 4.07?: never read by the engine; Clonk 5, objects 20 (Planet's MaxUserSelect) |
| 0x5b4 | 0x1e | char[30] | TimerCall | Script function called every 35 frames (4.07 has no Timer interval) |
| 0x5d2 | 0x10 | char[16] | ColorByMaterial | Material whose colors the graphics take |
| 0x5e4 | 0x4 | int32 | Line | Line type: 1 power, 2 source pipe, 3 drain pipe |
| 0x5e8 | 0x4 | int32 | LineConnect | Line connection bits: 1 power in, 2 power out, 4/8 liquid, 0x10 power producer, 0x20 consumer, 0x40 pump |
| 0x5ec | 0x4 | int32 | NoBurnDecay | Does not decay while burning |
| 0x5f0 | 0x4 | int32 | IncompleteActivity | Acts while incomplete (Con < 100%) |
| 0x5f4 | 0x4 | int32 | Placement | 0 surface, 1 liquid, 2 air |
| 0x5f8 | 0x4 | int32 | Prey | Is prey (for monsters) |
| 0x5fc | 0x4 | int32 | Edible | 4.07?: never read by the engine; set only for Bush |
| 0x600 | 0x4 | int32 | rC4XVer1 | Required engine version (C4DefList::CheckEngineVersion with 4.0.7) |
| 0x604 | 0x4 | int32 | rC4XVer2 |  |
| 0x608 | 0x4 | int32 | rC4XVer3 |  |
| 0x60c | 0x4 | int32 | Unknown0x60c | Unknown; zero in all data, never read |
| 0x610 | 0x4 | int32 | AttractLightning | Attracts lightning (OCF) |
| 0x614 | 0x160 | int32[88] | fbuf | Reserve; zero in all data |

### C4PhysicalInfo (0xac bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Energy | Max energy (100000 = 100) |
| 0x004 | 0x4 | int32 | Breath | Speed/strength (100000 scale) |
| 0x008 | 0x4 | int32 | Walk | Speed/strength (100000 scale) |
| 0x00c | 0x4 | int32 | Jump | Speed/strength (100000 scale) |
| 0x010 | 0x4 | int32 | Scale | Speed/strength (100000 scale) |
| 0x014 | 0x4 | int32 | Hangle | Speed/strength (100000 scale) |
| 0x018 | 0x4 | int32 | Dig | Speed/strength (100000 scale) |
| 0x01c | 0x4 | int32 | Swim | Speed/strength (100000 scale) |
| 0x020 | 0x4 | int32 | Throw | Speed/strength (100000 scale) |
| 0x024 | 0x4 | int32 | Push | Speed/strength (100000 scale) |
| 0x028 | 0x4 | int32 | Fight | Speed/strength (100000 scale) |
| 0x02c | 0x4 | int32 | Magic | Speed/strength (100000 scale) |
| 0x030 | 0x4 | int32 | CanScale | Ability flag (PromotionUpdate sets some by rank) |
| 0x034 | 0x4 | int32 | CanHangle | Ability flag (PromotionUpdate sets some by rank) |
| 0x038 | 0x4 | int32 | CanDig | Ability flag (PromotionUpdate sets some by rank) |
| 0x03c | 0x4 | int32 | CanConstruct | Ability flag (PromotionUpdate sets some by rank) |
| 0x040 | 0x4 | int32 | CanChop | Ability flag (PromotionUpdate sets some by rank) |
| 0x044 | 0x4 | int32 | CanSwimDig | Ability flag (PromotionUpdate sets some by rank) |
| 0x048 | 0x4 | int32 | CorrosionResist | Ability flag (PromotionUpdate sets some by rank) |
| 0x04c | 0x4 | int32 | BreatheWater | Ability flag (PromotionUpdate sets some by rank) |
| 0x050 | 0x4 | int32 | Float | Float (100000 scale) |
| 0x054 | 0x58 | int32[22] | fbuf | Reserve |

### C4Shape (0x2f4 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | x | Rectangle relative to the object position |
| 0x004 | 0x4 | int32 | y |  |
| 0x008 | 0x4 | int32 | Wdt | Size; also the size of one picture in Graphics.bmp |
| 0x00c | 0x4 | int32 | Hgt |  |
| 0x010 | 0x4 | int32 | FireTop | Flames start here |
| 0x014 | 0x4 | int32 | VtxNum | Number of vertices (max 30) |
| 0x018 | 0x78 | int32[30] | VtxX | Vertex x |
| 0x090 | 0x78 | int32[30] | VtxY | Vertex y |
| 0x108 | 0x78 | int32[30] | VtxCNAT | Vertex contact directions (CNAT bits) |
| 0x180 | 0x78 | int32[30] | VtxFriction | Vertex friction |
| 0x1f8 | 0x4 | int32 | ContactCNAT | Runtime |
| 0x1fc | 0x4 | int32 | ContactCount | Runtime |
| 0x200 | 0x4 | int32 | AttachMat | Runtime; Default sets -1 |
| 0x204 | 0x78 | int32[30] | VtxContactCNAT | Runtime |
| 0x27c | 0x78 | int32[30] | VtxContactMat | Runtime |

### C4ActionDef (0x16c bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x1f | char[31] | Name | Action name |
| 0x01f | 0x1f | char[31] | ProcedureName | Procedure name (WALK, FLIGHT ... CONNECT) |
| 0x040 | 0x4 | int32 | Procedure | DFA_* index; -1 in the file, resolved on load |
| 0x044 | 0x4 | int32 | Directions | Number of directions (rows in Graphics.bmp) |
| 0x048 | 0x4 | int32 | Length | Number of phases |
| 0x04c | 0x4 | int32 | Delay | Frames per phase (0 = no animation) |
| 0x050 | 0x1f | char[31] | NextActionName | Action after the last phase |
| 0x070 | 0x4 | int32 | NextAction | Its index, precompiled in the file (-2 = Hold, -1 = none) |
| 0x074 | 0x1f | char[31] | InLiquidAction | Action to switch to in liquid |
| 0x094 | 0x4 | int32 | FacetBase | Draw the base face under the action facet |
| 0x098 | 0x18 | C4TargetRect | Facet | Facet section of Graphics.bmp (x,y,Wdt,Hgt) + target offset |
| 0x0b0 | 0x4 | int32 | FacetTopFace | Draws the top face in this action |
| 0x0b4 | 0x1f | char[31] | StartCall | Script function called when the action starts |
| 0x0d4 | 0x4 | int32 | NoOtherAction | The action can't be changed |
| 0x0d8 | 0x4 | int32 | Disabled | Object is disabled (no OCF) in this action |
| 0x0dc | 0x4 | int32 | DigFree | Digs free while active (radius) |
| 0x0e0 | 0x4 | int32 | FacetTargetStretch | 4.07?: set in one action; not seen read |
| 0x0e4 | 0x1f | char[31] | Sound | Looping sound while active |
| 0x104 | 0x4 | int32 | EnergyUsage | Energy used per frame if Realism.StructuresNeedEnergy |
| 0x108 | 0x64 | int32[25] | fbuf | Reserve; zero in all data |

## Scenarios: C4Scenario.c4b

Each section ends in a reserve area that its `Default()` clears. 4.07 has
no Planet C4SDefinitions or C4SEnvironment. `C4SLandscape::Default` clears
0x180 bytes from `fbuf` although only 0x170 remain, so it also clears the
first 16 bytes of `Animals.FreeLife` (a 4.07 bug, reproduced in
`C4Scenario::Default`).

### C4Scenario (0x3500 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x31c | C4SHead | Head | C4SHead |
| 0x31c | 0x5ac | C4SGame | Game | C4SGame |
| 0x8c8 | 0x1d60 | C4SPlrStart[4] | PlrStart | C4SPlrStart[4] |
| 0x2628 | 0x608 | C4SLandscape | Landscape | C4SLandscape |
| 0x2c30 | 0x370 | C4SAnimals | Animals | C4SAnimals |
| 0x2fa0 | 0x200 | C4SWeather | Weather | C4SWeather |
| 0x31a0 | 0x1c0 | C4SDisasters | Disasters | C4SDisasters |
| 0x3360 | 0x1a0 | C4SRealism | Realism | C4SRealism |

### C4SHead (0x31c bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Ver1 | Core version, 1 (Load needs 10*Ver1+Ver2 == 16) |
| 0x004 | 0x4 | int32 | Ver2 | Core version, 6 |
| 0x008 | 0x201 | char[513] | Title | Title (Title.txt overrides it per language) |
| 0x209 | 0x1f | char[31] | MissionAccess | Needs this entry in the player's mission access list (NoMissionAccess) |
| 0x228 | 0x1f | char[31] | AddOnKey | 4.07: registration-key name of an add-on; needs a key computed from the registered name (IsUnregisteredExtension). Name invented |
| 0x248 | 0x4 | int32 | EnableRoundOptions | Frontend may change round options |
| 0x24c | 0x4 | int32 | Unknown0x24c | 4.07?: Default sets 0; zero in all data; the engine never reads it |
| 0x250 | 0x4 | int32 | Icon | Frontend icon index (29 = recording) |
| 0x254 | 0x4 | int32 | Replay | 4.07: a recorded demo that only starts in replay mode (CloseRecord sets 1; Planet has NoInitialize here) |
| 0x258 | 0x4 | int32 | EnableUnregisteredAccess | Unregistered users may play it (only if the group maker is "RedWolf Design") |
| 0x25c | 0x4 | int32 | MaxPlayer | Maximum number of players |
| 0x260 | 0x4 | int32 | C4XVerMode | 4.07: C4S_C4XVer_*; OpenScenario checks C4XVer1-3 by it |
| 0x264 | 0x4 | int32 | C4XVer1 | Engine version for C4XVerMode |
| 0x268 | 0x4 | int32 | C4XVer2 |  |
| 0x26c | 0x4 | int32 | C4XVer3 |  |
| 0x270 | 0xac | int32[43] | fbuf | Reserve, cleared by Default |

### C4SGame (0x5ac bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Mode | 0 cooperative, 1 melee |
| 0x004 | 0x4 | int32 | Elimination | 0 kill the captain, 1 eliminate crew, 2 capture the flag |
| 0x008 | 0x4 | int32 | EnableRemoveFlag | Players may remove the flag |
| 0x00c | 0x4 | int32 | EnableSurrender | Players may surrender |
| 0x010 | 0x4 | int32 | AverageScore | 4.07?: if set, every player's round score is the average value gain of all players (C4Player::Evaluate). Name invented; Default sets 1 |
| 0x014 | 0xc4 | int32[49] | fbuf | Reserve, cleared by Default |
| 0x0d8 | 0x4 | int32 | ValueGain | Value gain goal (player wins at this gain) |
| 0x0dc | 0xf0 | C4IDList | CreateObjects | Cooperative goal: all these objects exist (complete) |
| 0x1cc | 0xf0 | C4IDList | ClearObjects | Cooperative goal: fewer than these objects exist |
| 0x2bc | 0x160 | C4NameList | ClearMaterial | Cooperative goal: less than these material amounts |
| 0x41c | 0x4 | int32 | CooperativeGoal | Goal selection for the frontend: 0 none, 1 goldmine, 2 monsterkill, 3 value gain, 4 extended |
| 0x420 | 0x18c | int32[99] | fbuf2 | Reserve, cleared by Default |

### C4SPlrStart (0x758 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x10 | C4SVal | Crew | Number of crew members |
| 0x010 | 0x10 | C4SVal | Wealth | Start wealth |
| 0x020 | 0x4 | int32 | PositionX | Start position (-1 = random) |
| 0x024 | 0x4 | int32 | PositionY |  |
| 0x028 | 0xf0 | C4IDList | ReadyBase | Structures built at the start |
| 0x118 | 0xf0 | C4IDList | ReadyVehic | Vehicles |
| 0x208 | 0xf0 | C4IDList | ReadyMaterial | Material (in the first base) |
| 0x2f8 | 0xf0 | C4IDList | BuildKnowledge | Construction plans |
| 0x3e8 | 0xf0 | C4IDList | HomeBaseMaterial | Buyable home base material |
| 0x4d8 | 0xf0 | C4IDList | HomeBaseProduction | Home base production per unit |
| 0x5c8 | 0xf0 | C4IDList | Magic | Magic spells |
| 0x6b8 | 0xa0 | int32[40] | fbuf | Reserve, cleared by Default |

### C4SLandscape (0x608 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x10 | C4SVal | VegLevel | Vegetation amount |
| 0x010 | 0xf0 | C4IDList | Vegetation | Vegetation ids |
| 0x100 | 0x10 | C4SVal | InEarthLevel | In-earth objects amount |
| 0x110 | 0xf0 | C4IDList | InEarth | In-earth object ids |
| 0x200 | 0x4 | int32 | BottomOpen | Open landscape borders |
| 0x204 | 0x4 | int32 | TopOpen |  |
| 0x208 | 0x4 | int32 | LeftOpen |  |
| 0x20c | 0x4 | int32 | RightOpen |  |
| 0x210 | 0x4 | int32 | AutoScanSideOpen | Set Left/RightOpen from the landscape edges |
| 0x214 | 0x65 | char[101] | SkyDef | Sky bitmap names (';' list; one is picked at random) |
| 0x27c | 0x18 | int32[6] | SkyDefFade | Sky color fade: R,G,B top and bottom (all 0 = default palette) |
| 0x294 | 0x10 | C4SVal | MapWdt | Dynamic map width (map pixels) |
| 0x2a4 | 0x10 | C4SVal | MapHgt | Dynamic map height |
| 0x2b4 | 0x10 | C4SVal | MapZoom | Landscape pixels per map pixel |
| 0x2c4 | 0x10 | C4SVal | Amplitude | Map surface wave amplitude |
| 0x2d4 | 0x10 | C4SVal | Phase | Map surface phase |
| 0x2e4 | 0x10 | C4SVal | Period | Map surface period |
| 0x2f4 | 0x10 | C4SVal | Random | Map surface randomness |
| 0x304 | 0x10 | C4SVal | LiquidLevel | Liquid level |
| 0x314 | 0x4 | int32 | MapPlayerExtend | Map width grows with the player count |
| 0x318 | 0x160 | C4NameList | Layers | Material-Texture layers with amounts |
| 0x478 | 0x20 | char[32] | Liquid | Liquid Material-Texture |
| 0x498 | 0x170 | int32[92] | fbuf | Reserve (Default clears 0x180 bytes from here: 4.07 bug) |

### C4SAnimals (0x370 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0xf0 | C4IDList | FreeLife | Animals placed freely |
| 0x0f0 | 0xf0 | C4IDList | EarthNest | Nests placed in earth |
| 0x1e0 | 0x190 | int32[100] | fbuf | Reserve, cleared by Default |

### C4SWeather (0x200 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x10 | C4SVal | Climate | Climate (temperature = 50 - climate) |
| 0x010 | 0x10 | C4SVal | StartSeason | Start season |
| 0x020 | 0x10 | C4SVal | YearSpeed | Season speed |
| 0x030 | 0x10 | C4SVal | Rain | Cloud precipitation strength |
| 0x040 | 0x10 | C4SVal | Lightning | Lightning level |
| 0x050 | 0x10 | C4SVal | Wind | Wind |
| 0x060 | 0x10 | char[16] | Precipitation | Precipitation material |
| 0x070 | 0x190 | int32[100] | fbuf | Reserve, cleared by Default |

### C4SDisasters (0x1c0 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x10 | C4SVal | Volcano | Volcano level |
| 0x010 | 0x10 | C4SVal | Earthquake | Earthquake level |
| 0x020 | 0x10 | C4SVal | Meteorite | Meteorite level |
| 0x030 | 0x190 | int32[100] | fbuf | Reserve, cleared by Default |

### C4SRealism (0x1a0 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | ConstructionNeedsMaterial | Construction needs the components |
| 0x004 | 0x4 | int32 | MassAffectsPushing | 4.07: pushing force is divided by the pushed object's mass (C4Object::Push). Name invented |
| 0x008 | 0x4 | int32 | StructuresNeedEnergy | Actions with EnergyUsage need energy |
| 0x00c | 0x4 | int32 | StructuresSnowIn | 4.07: if 0, structures dig free Snow and FlyAshes inside their shape (C4Object::Execute). Name invented |
| 0x010 | 0x190 | int32[100] | fbuf | Reserve, cleared by Default |

## Players: C4Player.c4b and the crew *.c4o

### C4PlayerInfoCore (0x3e4 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Ver1 | Core version, 0 (Load needs 10*Ver1+Ver2 == 9) |
| 0x004 | 0x4 | int32 | Ver2 | Core version, 9 |
| 0x008 | 0x1f | char[31] | Name | Player name |
| 0x027 | 0x65 | char[101] | Comment | Comment |
| 0x08c | 0x4 | int32 | Rank | Player rank |
| 0x090 | 0x1f | char[31] | RankName | Rank name |
| 0x0b0 | 0x4 | int32 | Score | Total score |
| 0x0b4 | 0x4 | int32 | Rounds | Rounds played |
| 0x0b8 | 0x4 | int32 | RoundsWon |  |
| 0x0bc | 0x4 | int32 | RoundsLost |  |
| 0x0c0 | 0x4 | int32 | TotalPlayingTime | Seconds |
| 0x0c4 | 0xc8 | int32[50] | fbuf | Always zero in 4.07; Planet's AutomaticReanimation and PrefMouse came later |
| 0x18c | 0x24c | C4RoundResult | LastRound | C4RoundResult of the last round |
| 0x3d8 | 0x4 | int32 | PrefColor | Preferred color (0..3) |
| 0x3dc | 0x4 | int32 | PrefControl | Preferred control (keyboard set, 4/5 gamepad) |
| 0x3e0 | 0x4 | int32 | PrefPosition | Preferred start position |

### C4RoundResult (0x24c bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x201 | char[513] | Title | Scenario title |
| 0x204 | 0x4 | time32_t | Date | time() at the end of the round (32 bit) |
| 0x208 | 0x4 | int32 | Duration | Seconds |
| 0x20c | 0x4 | int32 | Won |  |
| 0x210 | 0x4 | int32 | Score | Value gain, or the average in AverageScore scenarios |
| 0x214 | 0x4 | int32 | FinalScore | (Score+Bonus)*Level/100 |
| 0x218 | 0x4 | int32 | TotalScore | Player score after the round |
| 0x21c | 0x4 | int32 | Bonus | 100 if won |
| 0x220 | 0x4 | int32 | Level | Difficulty rating of the scenario, 0..100 (C4Scenario::GetDifficulty) |
| 0x224 | 0x28 | int32[10] | fbuf | Reserve |

### C4ObjectInfoCore (0x1d4 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Ver1 | Core version, 0 (LoadNext needs 10*Ver1+Ver2 == 7) |
| 0x004 | 0x4 | int32 | Ver2 | Core version, 7 |
| 0x008 | 0x4 | C4ID | id | Definition id (CLNK, ACLK ...) |
| 0x00c | 0x1f | char[31] | Name | Crew member name (also the file name, Name.c4o) |
| 0x02c | 0x4 | int32 | Participation | Takes part in rounds |
| 0x030 | 0x4 | int32 | Rank | Rank |
| 0x034 | 0x1f | char[31] | RankName | Rank name |
| 0x054 | 0x4 | int32 | Experience | Experience |
| 0x058 | 0x4 | int32 | Rounds | Rounds survived |
| 0x05c | 0x4 | int32 | DeathCount | Deaths |
| 0x060 | 0xc8 | int32[50] | fbuf | Always zero in 4.07 (Default clears it); Planet's TypeName, Birthday and TotalPlayingTime came later |
| 0x128 | 0xac | C4PhysicalInfo | Physical | C4PhysicalInfo, from the definition, raised by PromotionUpdate |

## Materials: *.c4m

### C4MaterialCore (0x278 bytes)

| Offset | Size | Type | Name | Meaning |
|---|---|---|---|---|
| 0x000 | 0x4 | int32 | Ver1 | Core version, 0 (C4MaterialMap::Load needs 0.5) |
| 0x004 | 0x4 | int32 | Ver2 | Core version, 5 |
| 0x008 | 0x10 | char[16] | Name | Material name |
| 0x018 | 0x24 | int32[9] | Color | 3 RGB colors (landscape palette entries 128+3*index ..) |
| 0x03c | 0x4 | int32 | MapChunkType | 0 flat, 1 top flat, 2 smooth, 3 rough |
| 0x040 | 0x4 | int32 | Density | 0 background, 25 liquid, 50 solid, 100 vehicle |
| 0x044 | 0x4 | int32 | Friction | Friction |
| 0x048 | 0x4 | int32 | DigFree | Can be dug |
| 0x04c | 0x4 | int32 | BlastFree | Can be blasted |
| 0x050 | 0x4 | C4ID | Dig2Object | Object made from dug material |
| 0x054 | 0x4 | int32 | Dig2ObjectRatio | Pixels per object |
| 0x058 | 0x4 | int32 | Dig2ObjectOnRequestOnly | Only on request |
| 0x05c | 0x4 | C4ID | Blast2Object | Object made from blasted material |
| 0x060 | 0x4 | int32 | Blast2ObjectRatio |  |
| 0x064 | 0x4 | int32 | Blast2PXSRatio |  |
| 0x068 | 0x4 | int32 | Instable | Falls when unsupported (mass mover) |
| 0x06c | 0x4 | int32 | MaxAirSpeed | Maximum PXS speed |
| 0x070 | 0x4 | int32 | MaxSlide | How far it slides sideways |
| 0x074 | 0x4 | int32 | WindDrift | PXS wind drift |
| 0x078 | 0x4 | int32 | Inflammable | Burns |
| 0x07c | 0x4 | int32 | Incindiary | Incinerates (lava); hisses with Extinguisher |
| 0x080 | 0x4 | int32 | Extinguisher | Extinguishes (water) |
| 0x084 | 0x4 | int32 | Corrosive | Corrodes others, percent chance |
| 0x088 | 0x4 | int32 | Corrode | Is corroded, percent chance |
| 0x08c | 0x4 | int32 | Soil | Plants grow on it |
| 0x090 | 0x10 | char[16] | szBlastShiftTo | Material after a blast |
| 0x0a0 | 0x10 | char[16] | szInMatConvert | Converts when in this material ... |
| 0x0b0 | 0x10 | char[16] | szInMatConvertTo | ... into this |
| 0x0c0 | 0x4 | int32 | BelowTempConvert | Converts below this temperature ... |
| 0x0c4 | 0x10 | char[16] | szBelowTempConvertTo | ... into this |
| 0x0d4 | 0x4 | int32 | AboveTempConvert | Converts above this temperature ... |
| 0x0d8 | 0x10 | char[16] | szAboveTempConvertTo | ... into this |
| 0x0e8 | 0x4 | int32 | ColorAnimation | Palette rotation |
| 0x0ec | 0x4 | int32 | TempConvStrength | Temperature conversion strength |
| 0x0f0 | 0x188 | int32[98] | fbuf | Reserve |

At runtime `C4Material` (0x28c bytes) appends five `int32` material indices
(BlastShiftTo, InMatConvert, InMatConvertTo, BelowTempConvertTo,
AboveTempConvertTo at 0x278-0x288, -1 = none) that
`C4MaterialMap::CrossMapMaterials` resolves from the `sz*` names.
