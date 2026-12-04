/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Controls temperature, wind, and natural disasters */

/* 4.07: Game.Weather (Game+0x2d58 = 0x44f6f8). Planet's weather fields come
   first in the same order; 4.07 then embeds the clouds, lightnings, the
   earthquake and the volcanoes that Planet turned into objects (FXP1,
   FXL1, FXQ1, FXV1). The sub-object class names are invented (4.07 only). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const int C4MaxCloud        =  5,
          C4MaxLightning    = 10,
          C4MaxVolcano      = 50,
          C4MaxWeatherTimer = 10,
          C4LightningMaxPhase = 25;

// 4.07: sizeof 0x20 (Weather+0x34, 5 of them; ScenarioInit uses Min(Width/500,4) clamped to 1..4)
class C4Cloud
  {
  public:
    C4Cloud(); // 4.07: 0x42d5f0 (ZeroMem)
  public:
    int x;              // +0x00
    int Width;          // +0x04
    int Strength;       // +0x08 0..100: chance of precipitation per frame (Random(50)<Strength)
    int Speed;          // +0x0c
    char Precipitation[C4M_MaxName+1]; // +0x10 material name (SCopyL max 15)
  public:
    // 4.07: 0x42d610
    void Init(int iX, int iWidth, int iStrength, int iSpeed, const char *szPrecipitation);
    // 4.07: 0x42d660
    // Precipitation PXS (Water turns to Snow below 0 degrees); drifts with the wind.
    void Execute(int iWind, int iTemperature);
  };

// 4.07: sizeof 0x144 (Weather+0xd4, 10 of them)
class C4Lightning
  {
  public:
    int Status;                      // +0x000 0 off, else the launch type (1)
    int Phase;                       // +0x004 number of segments (max 25)
    int X[C4LightningMaxPhase];      // +0x008
    int Y[C4LightningMaxPhase];      // +0x06c
    int Connected[C4LightningMaxPhase]; // +0x0d0 point hit an object or branched
    int XDir,XRange,YDir,YRange;     // +0x134, +0x138, +0x13c, +0x140
  public:
    // 4.07: 0x42d750
    void Default();
    // 4.07: 0x42d770
    void Clear();
    // 4.07: 0x42d780
    // 'Thunder*' sound in one of five launches.
    BOOL Launch(int iType, int iX, int iY, int iXDir, int iXRange, int iYDir, int iYRange);
    // 4.07: 0x42d800
    // Grows the bolt; objects hit get 'LightningStrike' calls.
    void Execute();
    // 4.07: 0x42dac0
    // DrawViewportBolt for each segment.
    void Draw();
  };

// 4.07: sizeof 0x14 (Weather+0xd7c)
class C4Earthquake
  {
  public:
    int Active;     // +0x00
    int Duration;   // +0x04 frames left
    int x,y;        // +0x08, +0x0c
    int Radius;     // +0x10
  public:
    // 4.07: 0x42d420
    void Default();
    // 4.07: 0x42d440
    // Loops the 'Earthquake' sound at Radius/4.
    void Launch(int iX, int iY, int iRadius, int iDuration);
    // 4.07: 0x42d480
    // ShakeFree around the center, sometimes Game.ShakeObjects.
    void Execute(); // 4.07? Ghidra shows an int result, which no caller uses
    // 4.07: 0x42d590
    void Stop();
  };

// 4.07: sizeof 0x18 (Weather+0xd90, 50 of them)
class C4Volcano
  {
  public:
    C4Volcano(); // 4.07: 0x42db00 (calls Clear)
  public:
    int Status;     // +0x00 0 off, 1 rising, 2 erupting
    int Phase;      // +0x04 timer
    int x,y;        // +0x08, +0x0c
    int Size;       // +0x10
    int Mat;        // +0x14
  public:
    // 4.07: 0x42db10
    void Clear();
    // 4.07: 0x42db20
    // Only into liquid or solid (density >= 25); 'Lava*' sound.
    void Launch(int iMat, int iX, int iY, int iSize);
    // 4.07: 0x42dcd0
    // Rising lava channel, branches (Weather.LaunchVolcano), then erupts (PXS Cast, BlastCastObjects).
    void Execute(); // 4.07? Ghidra shows an int result, which no caller uses
  };

// 4.07: sizeof 0x14 (Weather+0x1240, 10 of them). Invented name; nothing
// in 4.07 starts one (4.07? purpose unknown).
class C4WeatherTimer
  {
  public:
    int Active;            // +0x00
    int Unknown0x4;        // +0x04 4.07? only cleared
    int Unknown0x8;        // +0x08 4.07? only cleared
    int Duration;          // +0x0c
    int Counter;           // +0x10
  public:
    // 4.07: 0x42d5b0
    void Default();
    // 4.07: 0x42d5d0
    void Execute();
  };

// 4.07: sizeof 0x1308 (Game+0x2d58; Game.Landscape follows at Game+0x4060)
class C4Weather
  {
  public:
    C4Weather(); // 4.07: 0x42e050 (Default inlined: TemperatureRange=30)
  public:
    int Season,YearSpeed,SeasonDelay;       // +0x00, +0x04, +0x08
    int Wind,TargetWind;                    // +0x0c, +0x10
    int Temperature,TemperatureRange,Climate; // +0x14, +0x18, +0x1c (Climate is stored as 50-C4S Climate)
    int MeteoriteLevel,VolcanoLevel,EarthquakeLevel; // +0x20, +0x24, +0x28
    int CloudCount;                         // +0x2c
    int LightningLevel;                     // +0x30
    C4Cloud Cloud[C4MaxCloud];              // +0x034
    C4Lightning Lightning[C4MaxLightning];  // +0x0d4
    C4Earthquake Earthquake;                // +0xd7c
    C4Volcano Volcano[C4MaxVolcano];        // +0xd90
    C4WeatherTimer Timer[C4MaxWeatherTimer]; // +0x1240
  public:
    // 4.07: 0x42e610
    void Clear(); // stops the earthquake
    // 4.07: 0x42e240
    void Execute(); // 4.07? Ghidra shows an int result, which no caller uses
    // 4.07: 0x42e100
    void ScenarioInit();
    // 4.07: 0x42e680
    // 4.07 only: draws the lightnings.
    void Draw();
    // 4.07: 0x42e6a0
    // 0 inside IFT pixels, else Wind.
    int GetWind(int x, int y);
    // 4.07: 0x42e6d0
    int GetTemperature();
    // 4.07: 0x42e6e0
    // 4.07 only (invented name): the viewports shake with it.
    C4Earthquake *GetEarthquake();
    // 4.07: 0x42e620
    // First free of the 10 lightnings.
    BOOL LaunchLightning(int iType, int x, int y, int xdir, int xrange, int ydir, int yrange);
    // 4.07: 0x42e6f0
    // First free of the 50 volcanoes, plus an earthquake.
    BOOL LaunchVolcano(int mat, int x, int y, int size);
  };

// 4.07: 0x42dbe0
// 4.07 only (invented name): draws a mat line of the given width from
// (x1,y1) up to (x2,y2) for the rising volcano (keeps IFT, Rnd3 shades).
void DrawVolcanoLine(int mat, int x1, int y1, int x2, int y2, int width);
