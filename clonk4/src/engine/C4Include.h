/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Main header to include all others */

/* 4.07: the engine headers in dependency order. Port: <Platform.h>
   replaces <Windows.h>, <StdWindows.h> holds the few Win32 types the
   DirectX-era interfaces still name. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

#include <Standard.h>
#include <Fixed.h>
#include <StdFile.h>
#include <CStdFile.h>
#include <StdRegistry.h>
#include <StdResStr.h>
#include <StdDDraw.h>
#include <StdFont.h>
#include <StdJoystick.h>
#include <Bitmap256.h>
#include <DInputX.h>
#include <DSoundX.h>
#include <Midi.h>

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Log.h>
#include <C4Group.h>
#include <C4Facet.h>
#include <C4Id.h>
#include <C4IDList.h>
#include <C4NameList.h>
#include <C4Random.h>
#include <C4Config.h>
#include <C4RankSystem.h>
#include <C4Scenario.h>
#include <C4InfoCore.h>
#include <C4Shape.h>
#include <C4Thread.h>
#include <C4Script.h>
#include <C4ScriptHost.h>
#include <C4Def.h>
#include <C4Material.h>
#include <C4Texture.h>
#include <C4Map.h>
#include <C4ObjectInfo.h>
#include <C4ObjectInfoList.h>
#include <C4Command.h>
#include <C4ObjectList.h>
#include <C4Object.h>
#include <C4ObjectCom.h>
#include <C4Movement.h>
#include <C4Landscape.h>
#include <C4MassMover.h>
#include <C4PXS.h>
#include <C4Effect.h>
#include <C4Sky.h>
#include <C4Weather.h>
#include <C4GamePadCon.h>
#include <C4Player.h>
#include <C4PlayerList.h>
#include <C4Viewport.h>
#include <C4GraphicsResource.h>
#include <C4GraphicsSystem.h>
#include <C4GameMessage.h>
#include <C4Menu.h>
#include <C4SoundSystem.h>
#include <C4MusicSystem.h>
#include <C4Game.h>
#include <C4Engine.h>
