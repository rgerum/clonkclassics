# Engine architecture (Clonk 4.07)

This is a map of the 4.07 engine (`Clonk.c4x`) as the headers in `src/`
describe it. The headers are the contract for the `.cpp` files: every
engine function in `names/Clonk.c4x.tsv` (897 below 0x42ee00) is declared
exactly once in them, with `// 4.07: 0xADDR`. `tests/headers_compile.cpp`
(the `c4headers` target) checks that all of them compile together.

## Shape of the code

4.07 is a C-with-classes program. It has one big object, `C4Game Game`
(0x44c9a0, sizeof 0x36e10), and many free functions working on globals. Where
Planet has a class instance (`C4GraphicsSystem`, `C4PlayerList`,
`C4SoundSystem`, `C4Engine` ...), 4.07 usually has cdecl functions and file
globals. The headers keep that:

- **thiscall in the binary**: a normal member function.
- **cdecl, but the class has a 4.07 instance** (for example
  `C4Landscape::GetPix`, `C4Object::AddCommand`): a `static` member. The
  object, if any, is passed explicitly.
- **cdecl, and there is no instance**: either a free function (the TSV
  name is in the comment, e.g. `PositionTaken`, the DDrawX API) or a class
  with only static members, where free names like `Init`/`Execute`/`Draw`
  would collide (`C4GraphicsSystem`, `C4GraphicsResource`, `C4PXSSystem`,
  `C4Sky`, `C4SoundSystem`, `C4MusicSystem`, `C4Engine`, `C4Menu`,
  `C4GameMessageList`).
- The definitions of all globals are in `src/engine/C4Globals.cpp`, grouped by
  subsystem in 1998 address order. That file only compiles for now (it is
  in `c4headers`, not `c4engine`).

## Subsystems and their headers

| Subsystem | Headers | Main state |
|---|---|---|
| Standard library | `Standard.h`, `StdFile.h`, `CStdFile.h`, `Fixed.h` | string, file and memory helpers; 16.16 `FIXED` |
| Platform (DirectX era, SDL2 later) | `StdWindows.h`, `StdDDraw.h`, `Bitmap256.h`, `StdFont.h`, `DInputX.h`, `DSoundX.h`, `Midi.h`, `StdRegistry.h`, `StdResStr.h`, `StdJoystick.h` | `SURFACE` (opaque 8-bit surface), `lpPrimary`/`lpBack`/`lpTarget` (0x44acdc..0x44ace4), clip rects, mouse state, `lpDS` |
| Groups, log | `C4Group.h`, `C4Log.h` | `GroupReadSurface` (BMP into a surface) |
| Constants, ids | `C4Constants.h`, `C4Prototypes.h`, `C4Id.h`, `C4IDList.h`, `C4NameList.h` | shared limits (`C4MaxPlayer` 4, `C4MaxMaterial` 21 ...), OCF/CNAT/COM/COMD |
| Config | `C4Config.h` | `Game.Config` (+0, 0xbe0), registry `Software\RedWolf Design\Clonk 4` |
| Scenario, cores | `C4Scenario.h`, `C4InfoCore.h` | `Game.C4S` (+0x2dca0), binary `.c4b`/`.c4o` cores |
| Definitions | `C4Def.h` | `Game.Defs` (+0xbe0, a linked list of `C4Def`) |
| Materials, textures | `C4Material.h`, `C4Texture.h` | `Game.Material` (+0xbe4), `Game.TextureMap` (+0x4114), `MVehic`, `MEarth` ... (0x445f94..) |
| Landscape | `C4Landscape.h`, `C4Map.h` | `C4Landscape::Width/Height/Surface` (0x48380c, 0x4837b0, 0x494304), the scan part `Game.Landscape` (+0x4060) |
| Loose material | `C4MassMover.h`, `C4PXS.h` | `Game.MassMover` (+0x4240, 10000 movers); PXS in 20 chunks of 500 (0x49b6c8) |
| Particles | `C4Effect.h` | `Game.Effects` (+0x21708, 3000 particles; blast, smoke, bubble) |
| Weather, sky | `C4Weather.h`, `C4Sky.h` | `Game.Weather` (+0x2d58: clouds, lightning, earthquake, volcanos); sky surface 0x494308 |
| Objects | `C4Object.h` (with `C4Action`), `C4ObjectList.h`, `C4Shape.h`, `C4Movement.h` | `Game.Objects` (+0x2d4c); movement constants (`GravAccel` ... 0x494360..) |
| Object control | `C4ObjectCom.h`, `C4Command.h` | 0-based command ids (`C4CMD_*`), `Con2Com` |
| Script | `C4Script.h`, `C4Thread.h`, `C4ScriptHost.h` | label interpreter; `C4ScriptFnMap[149]` (0x4463e0); scenario script `Game.Script` |
| Players | `C4Player.h`, `C4PlayerList.h`, `C4ObjectInfo.h`, `C4ObjectInfoList.h`, `C4RankSystem.h`, `C4GamePadCon.h` | `Game.Players[4]` (+0xbec, stride 0x858), `Game.Rank` (+0x411c), `Game.GamePadCon[4]` |
| Graphics | `C4GraphicsSystem.h`, `C4Viewport.h`, `C4GraphicsResource.h`, `C4Facet.h`, `C4GameMessage.h`, `C4Menu.h` | `Viewports` (new[] of 0xfa78), `ViewportCount`, `CurrentViewport`, `BufferIndex`, `ScreenUpdate`/`LandscapeUpdate` lists, resource facets, `GameMessage[6]` |
| Sound, music | `C4SoundSystem.h`, `C4MusicSystem.h` | sound effect list (0x49d860), `SoundFile`/`MusicFile` groups |
| Game, engine | `C4Game.h`, `C4Random.h`, `C4Engine.h` | `Game`, `iTick*`, `GameTime`, `GameGo`, `OSTR`; `hMainWindow`, `AppState` |

`C4Include.h` includes everything in dependency order.

## Ownership

- `Game` owns, by value: `Config`, `Defs` (owns every `C4Def`), `Material`
  (owns the `C4Material` array), `Players[4]` (each owns its `Crew` links and
  its `C4ObjectInfo` chain), `Objects` (owns every `C4Object`; `Contents`, `Crew`
  and the like only hold links), `Weather`, `Landscape` (scan part),
  `TextureMap`, `Rank`, `MassMover`, `Effects`, `C4S`, the groups
  `ScenarioFile`, `RecordFile` and `GraphicsFile`, and `GamePadCon[4]`.
- The landscape pixels, the sky, the PXS chunks, the viewports, the update
  lists, the graphics resources, the game messages and the sound list are
  globals with a lifetime from `Init` to `Clear` of their subsystem.
- Objects point at each other (`Contained`, `Action.Target`, commands,
  `Player.Cursor` ...). When an object goes away, `C4Game::ClearPointers` clears every
  such pointer, and `ObjectRemovalCheck` deletes objects whose `Status` is 0.

## Start-up and the game loop

1. `WinMain` (0x42e760) calls `InitApplication`: it creates the window and calls
   `C4Engine::Init`, which loads the config, the language DLL (`C4XLng%s.dll`),
   starts the 28 ms critical timer, DirectDraw, DirectInput and DirectSound,
   and calls `C4Game::Init` with the command line.
2. `C4Game::Init` (0x40fb40): seeds the random numbers, shows the loader
   screen, parses `/RECORD:`, `/REPLAY`, the `.c4s` and the `.c4p` files, then:
   InitReplay/InitRecord, players, `OpenScenario`, sound and music,
   `DefaultTicks`, `InitDefs`, `GraphicsSystem::Init`, `InitMaterialTexture`,
   `Defs.ColorizeByMaterial`, `Landscape::Init` (map creation, sky, landscape
   surface), landscape and player scenario init (placement: InEarth,
   vegetation, animals, ready crew/base/vehicles/material),
   `Weather.ScenarioInit`, `Rank.Init`, the scenario script's `Initialize`,
   and the players' `FinalInit`.
3. The message loop calls `ExecuteApplication` (0x42ed40) whenever the
   queue is empty. It runs `Game.Execute()`. When that returns game over, it
   runs `GameOver();` in the scenario script and shows the end message; on
   quit it calls `C4Engine::Clear`.
4. The timer callback sets `GameGo`; `C4Game::Execute` (0x410400) runs one
   frame only when it is set. The window procedure feeds keys into
   `C4Game::KeyDown` and the one-second timer into `C4Game::Sec1Timer`.

### Frame order (`C4Game::Execute`)

1. `Ticks` (iTick2/3/5/10/35/255/500/1000, game time), `RecordCommand(NULL)`, `FrameCounter++`
2. `C4Landscape::LockQBA` (direct pixel access to the landscape)
3. `ExecObjects`: `C4Object::Execute` for every object (OCF, command,
   action, movement, fire, life, base, menu), the definition's `TimerCall`
   every 35 frames, re-sorting, `CrossCheckObjects` (hits, collection),
   `ObjectRemovalCheck`
4. `C4PXSSystem::Execute`, `Game.MassMover.Execute`, `Game.Effects.Execute`,
   `Game.Weather.Execute`, `Game.Landscape.Execute` (material scan)
5. `C4Player::Execute` for the four players (home base production, value,
   control, and redrawing the player panel)
6. `C4Landscape::UnLockQBA`
7. `C4GraphicsSystem::Execute`: background, `C4GameMessageList::Execute`,
   `DistributeLandscapeUpdates`, `DrawViewports`, `PageFlip`. Each
   `C4Viewport::Draw` restores the changed parts from its update list,
   blits the landscape, then draws PXS, `C4Game::Draw` (weather, particles,
   objects), cursors, messages, the frame and the player panel (status or
   menu, `C4Menu.h`).
8. `ResetObjectRedraw`, `C4GamePadControl::Execute` ×4,
   `C4SoundSystem::Execute`, `C4MusicSystem::Execute`
9. `GameOverCheck` every 255 frames, `ExecRecordScript` (replay)

## Work packages

The remaining 725 functions split into nine packages of `.cpp` files. A
function goes into the `.cpp` named after its header, with these
exceptions (the 4.07 code placement and Planet agree on them):

- `C4Object.h`: `ClearCommands`, `ClearCommand`, `AddCommand`, `SetCommand`
  (0x40a9c0..0x40aae0) go to `C4Command.cpp`; `CallControl`,
  `ContainedControl`, `DirectCom` go to `C4ObjectCom.cpp`; the movement members
  0x41eda0..0x41f8d0 (`Contact` .. `ExecMovement`) go to `C4Movement.cpp`;
  `Call` (0x42bae0) goes to `C4Script.cpp`.
- `C4Game::ScriptCall` (0x42bc00) goes to `C4Script.cpp`.
- `C4Group.h`: `SubReadDDB`, `ReadDDBSection`, `GroupReadSurface` and
  `DeleteBitmap` go to `C4SurfaceFile.cpp`; `Distance` (Standard.h) goes to
  `StdDDraw.cpp`.

Already done (172 functions): `Standard.cpp`, `StdFile.cpp`,
`CStdFile.cpp`, `C4Group.cpp`, `C4Id.cpp`, `C4NameList.cpp`,
`C4InfoCore.cpp`, and the core loaders in `C4Def.cpp`, `C4Scenario.cpp`,
`C4IDList.cpp`, `C4Material.cpp`.

| Package | `.cpp` files | Headers | Functions to do | Depends on |
|---|---|---|---:|---|
| 1. Platform graphics (SDL2) | `StdDDraw.cpp`, `Bitmap256.cpp`, `StdFont.cpp`, `C4Facet.cpp`, `C4SurfaceFile.cpp` | `StdDDraw.h`, `StdWindows.h`, `Bitmap256.h`, `StdFont.h`, `C4Facet.h` | 68 | Standard |
| 2. Platform input, sound, system | `DInputX.cpp`, `DSoundX.cpp`, `Midi.cpp`, `StdRegistry.cpp`, `StdResStr.cpp`, `StdJoystick.cpp`, `C4Log.cpp`, `C4Config.cpp`, `C4GamePadCon.cpp`, `C4SoundSystem.cpp`, `C4MusicSystem.cpp`, `C4Engine.cpp` | `DInputX.h`, `DSoundX.h`, `Midi.h`, `StdRegistry.h`, `StdResStr.h`, `StdJoystick.h`, `C4Log.h`, `C4Config.h`, `C4GamePadCon.h`, `C4SoundSystem.h`, `C4MusicSystem.h`, `C4Engine.h` | 75 | 1 (window, timer) |
| 3. Landscape and materials | `C4Landscape.cpp`, `C4Map.cpp`, `C4MassMover.cpp`, `C4PXS.cpp`, `C4Material.cpp`, `C4Texture.cpp` | `C4Landscape.h`, `C4Map.h`, `C4MassMover.h`, `C4PXS.h`, `C4Material.h`, `C4Texture.h` | 90 | 1 (surfaces) |
| 4. Physics and environment | `C4Movement.cpp`, `C4Shape.cpp`, `C4Effect.cpp`, `C4Weather.cpp`, `C4Sky.cpp` | `C4Movement.h`, `C4Shape.h`, `C4Effect.h`, `C4Weather.h`, `C4Sky.h` | 72 | 3 |
| 5. Object core | `C4Object.cpp`, `C4ObjectList.cpp` | `C4Object.h`, `C4ObjectList.h` | 86 | 3, 4 |
| 6. Object control and commands | `C4ObjectCom.cpp`, `C4Command.cpp` | `C4ObjectCom.h`, `C4Command.h`, `C4Constants.h` (controls) | 78 | 5 |
| 7. Script and players | `C4Script.cpp`, `C4Thread.cpp`, `C4Player.cpp`, `C4PlayerList.cpp`, `C4ObjectInfoList.cpp`, `C4RankSystem.cpp` | `C4Script.h`, `C4Thread.h`, `C4ScriptHost.h`, `C4Player.h`, `C4PlayerList.h`, `C4ObjectInfo.h`, `C4ObjectInfoList.h`, `C4RankSystem.h` | 78 | 5, 6 |
| 8. Graphics system, viewports, panel and menus | `C4GraphicsSystem.cpp`, `C4Viewport.cpp`, `C4GraphicsResource.cpp`, `C4GameMessage.cpp`, `C4Menu.cpp` | `C4GraphicsSystem.h`, `C4Viewport.h`, `C4GraphicsResource.h`, `C4GameMessage.h`, `C4Menu.h` | 98 | 1 |
| 9. Game, definitions, scenario | `C4Game.cpp`, `C4Def.cpp`, `C4Scenario.cpp`, `C4IDList.cpp`, `C4Random.cpp` | `C4Game.h`, `C4Def.h`, `C4Scenario.h`, `C4IDList.h`, `C4Random.h` | 80 | everything (integration) |
| | | | **725** | |

Package 9 also owns `C4Globals.cpp` and moves it into the engine library
once the engine links. All packages can start at once against the headers;
the "depends on" column only says whose code a package needs to run, not
to compile.

## Not covered by the TSV

- The script function table at 0x4463e0 has 149 entries. Ghidra split only
  about 25 of them into functions; `C4Script.h` declares the other 120 with
  their table addresses and a generic parameter list, marked `4.07?`.
- The window procedure (0x42eb80) and the timer callback (0x42e930) are not
  TSV functions; `C4Engine.h` describes them. Port: SDL replaces both.
- Two functions were folded by the linker into identical code elsewhere and
  have no address of their own: `C4TextureMap::Default` (= 0x41e310) and
  `C4MassMover::Cease` (= 0x428e90). They are `Port:` inlines.
