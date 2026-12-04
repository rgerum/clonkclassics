/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Forward declarations */

/* 4.07: every engine class, so that headers only include each other for
   members held by value. The header that defines each class is noted. */

#pragma once

// Port: the DirectDraw surface is an opaque 8-bit paletted surface that
// src/platform implements (StdDDraw.h).
typedef struct StdSurface *SURFACE;

class CStdFile;            // CStdFile.h
class CBitmap256Info;      // Bitmap256.h
class CStdFont;            // StdFont.h

class C4Group;             // C4Group.h
class C4GroupEntry;
class C4GroupHeader;
class C4Config;            // C4Config.h
class C4Game;              // C4Game.h
class C4Engine;            // C4Engine.h
class C4Scenario;          // C4Scenario.h
class C4SVal;
class C4PlayerInfoCore;    // C4InfoCore.h
class C4ObjectInfoCore;
class C4PhysicalInfo;
class C4RoundResult;
class C4DefCore;           // C4Def.h
class C4ActionDef;
class C4Def;
class C4DefList;
class C4IDList;            // C4IDList.h
class C4NameList;          // C4NameList.h
class C4Rect;              // C4Shape.h
class C4TargetRect;
class C4Shape;
class C4MaterialCore;      // C4Material.h
class C4Material;
class C4MaterialMap;
class C4TexMapEntry;       // C4Texture.h
class C4Texture;
class C4TextureMap;
class C4Landscape;         // C4Landscape.h
class C4MapCreator;        // C4Map.h
class C4MassMover;         // C4MassMover.h
class C4MassMoverSet;
class C4PXS;               // C4PXS.h
class C4PXSSystem;
class C4EffectParticle;    // C4Effect.h
class C4EffectList;
class C4Weather;           // C4Weather.h
class C4Cloud;
class C4Lightning;
class C4Earthquake;
class C4Volcano;
class C4WeatherTimer;
class C4Sky;               // C4Sky.h
class C4Facet;             // C4Facet.h
class C4ObjectInfo;        // C4ObjectInfo.h
class C4Object;            // C4Object.h
class C4Action;
class C4ObjectLink;        // C4ObjectList.h
class C4ObjectList;
class C4Command;           // C4Command.h
class C4Menu;              // C4Menu.h
class C4Player;            // C4Player.h
class C4RankSystem;        // C4RankSystem.h
class C4Thread;            // C4Thread.h
class C4GraphicsSystem;    // C4GraphicsSystem.h
class C4GraphicsResource;  // C4GraphicsResource.h
class C4Viewport;          // C4Viewport.h
class C4UpdateRect;
class C4UpdateList;
class C4GameMessage;       // C4GameMessage.h
class C4GameMessageList;
class C4SoundEffect;       // C4SoundSystem.h
class C4SoundSystem;
class C4MusicSystem;       // C4MusicSystem.h
class C4GamePadControl;    // C4GamePadCon.h
