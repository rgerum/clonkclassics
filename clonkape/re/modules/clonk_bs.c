// ==== 1584:0009 Randomize3

/* Randomize3() */

void __cdecl16far Randomize3(void)

{
  long *plVar1;
  int local_4;
  
  for (local_4 = 0; local_4 < 500; local_4 = local_4 + 1) {
    plVar1 = random((long *)0x3);
    ((undefined2 *)&FRndBuf)[local_4] = (int)plVar1 + -1;
  }
  return;
}


// ==== 1584:0036 LoadSound

/* LoadSound(int, unsigned char**) */

uint __cdecl16far LoadSound(undefined2 param_1,undefined2 *param_2)

{
  char cVar1;
  uint uVar2;
  byte extraout_AH;
  undefined2 *puVar3;
  undefined2 uVar4;
  undefined2 local_6;
  uint local_4;
  
  uVar4 = (undefined2)((ulong)param_2 >> 0x10);
  puVar3 = (undefined2 *)param_2;
  puVar3[1] = 0;
  *param_2 = 0;
  cVar1 = DOSRead(param_1,&local_4);
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    uVar2 = _dos_allocmem((local_4 >> 4) + 1,&local_6);
    if (uVar2 == 0) {
      puVar3[1] = local_6;
      *param_2 = 0;
      cVar1 = DOSRead(param_1,*param_2,puVar3[1],local_4);
      if (cVar1 == '\0') {
        _dos_freemem(puVar3[1]);
        puVar3[1] = 0;
        *param_2 = 0;
        uVar2 = (uint)extraout_AH << 8;
      }
      else {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = uVar2 & 0xff00;
    }
  }
  return uVar2;
}


// ==== 1584:00d5 BatSeqSoundGen

/* BatSeqSoundGen() */

void __cdecl16far BatSeqSoundGen(void)

{
  char cVar1;
  byte local_7;
  undefined2 local_6;
  int local_4;
  
  local_7 = 0;
  uRam0002f3b4 = 0x2729;
  pcRam0002f3b2 = (char *)s_0D___D__VD___SOUND_LOADING_ERROR_2729_41fa + 0xc;
  cVar1 = DOSOpen((char *)s_CLONK_BS_SND_2729_421b,0x2729,&local_6);
  if (cVar1 == '\0') {
    EmMessage((char *)s_Sound_file_CLONK_BS_SND_not_foun_2729_4228,0x2729);
  }
  else {
    for (local_4 = 0; local_4 < 0xf; local_4 = local_4 + 1) {
      cVar1 = LoadSound(local_6,(undefined *)&Sound + local_4 * 4,0x2729);
      if (cVar1 == '\0') break;
      local_7 = local_7 + 1;
    }
    DOSClose(local_6);
    if (local_7 < 0xf) {
      sprintf((char *)&OSTR,(char *)0x2729,(char *)s_File_Memory_error__d_sounds_not_a_2729_424b,
              0x2729,0xf - (uint)local_7);
      EmMessage((undefined1 *)&OSTR,0x2729);
    }
    SNDLoaded = 1;
  }
  return;
}


// ==== 1584:0188 BatSeqSoundDeGen

/* BatSeqSoundDeGen() */

void __cdecl16far BatSeqSoundDeGen(void)

{
  int local_4;
  
  for (local_4 = 0; local_4 < 0xf; local_4 = local_4 + 1) {
    if (*(int *)((undefined *)&Sound + local_4 * 4) != 0 || *(int *)(local_4 * 4 + 0x3dd5) != 0) {
      _dos_freemem(*(undefined2 *)(local_4 * 4 + 0x3dd5));
    }
    *(undefined2 *)(local_4 * 4 + 0x3dd5) = 0;
    *(undefined2 *)((undefined *)&Sound + local_4 * 4) = 0;
  }
  return;
}


// ==== 1584:01d4 BatSeqSpriteGen

/* BatSeqSpriteGen() */

void __cdecl16far BatSeqSpriteGen(void)

{
  int local_6;
  int local_4;
  
  for (local_4 = 0; local_4 < 0x58; local_4 = local_4 + 1) {
    CreateASprite(local_4 * 0x34 + 0x8e1,0x2729,2,(local_4 % 4) * 0x30 + 0x80,(local_4 / 4) * 9,8,9)
    ;
  }
  CreateASprite(0x1ac1,0x2729,2,0,0x84,8,9);
  CreateASprite(0x1b91,0x2729,2,0,0x8d,8,9);
  for (local_4 = 0; local_4 < 4; local_4 = local_4 + 1) {
    CreateASprite((undefined *)&FireSpr + local_4 * 0x34,0x2729,2,0,local_4 * 10 + 0x5c,8,10);
    CreateBSprite(local_4 * 0xd + 0x8ad,0x2729,2,0x70,local_4 * 10 + 0x5c,0x10,10);
    CreateASprite((undefined *)&RckSpr + local_4 * 0x34,0x2729,2,0,local_4 * 4 + 0x96,4,4);
    CreateASprite(local_4 * 0x34 + 0x1e01,0x2729,2,0x20,local_4 * 4 + 0x96,4,4);
    CreateASprite(local_4 * 0x34 + 0x1ed1,0x2729,2,0,local_4 * 4 + 0xa6,4,4);
    CreateASprite(local_4 * 0x34 + 0x1fa1,0x2729,2,0x20,local_4 * 4 + 0xa6,4,4);
  }
  for (local_4 = 0; local_4 < 6; local_4 = local_4 + 1) {
    CreateBSprite(local_4 * 0xd + 0x7b6,0x2729,2,local_4 << 4,0x48,0x10,0x14);
  }
  for (local_6 = 0; local_6 < 2; local_6 = local_6 + 1) {
    for (local_4 = 0; local_4 < 6; local_4 = local_4 + 1) {
      CreateBSprite(local_6 * 0x4e + local_4 * 0xd + 0x804,0x2729,2,local_4 << 4,
                    local_6 * 0x10 + 0x28,0x10,0x10);
    }
  }
  CreateBSprite(0x8a0,0x2729,2,0,0x14,0x10,10);
  for (local_4 = 0; local_4 < 2; local_4 = local_4 + 1) {
    CreateASprite((undefined *)&MonSpr + local_4 * 0x9c,0x2729,2,0x30,local_4 * 0xf + 0x5c,0xc,6);
    CreateASprite(local_4 * 0x9c + 0x20a5,0x2729,2,0x30,local_4 * 0xf + 0x62,0xc,7);
    CreateASprite(local_4 * 0x9c + 0x20d9,0x2729,2,0x30,local_4 * 0xf + 0x69,8,2);
  }
  for (local_4 = 0; local_4 < 9; local_4 = local_4 + 1) {
    CreateASprite((undefined *)&WipfSpr + local_4 * 0x34,0x2729,2,0x40,local_4 * 7 + 0x82,8,7);
  }
  CreateASprite(0x21a9,0x2729,2,0x30,0x7a,0xc,8);
  return;
}


// ==== 1584:04da BatSeqSpriteDeGen

/* BatSeqSpriteDeGen() */

void __cdecl16far BatSeqSpriteDeGen(void)

{
  int local_6;
  int local_4;
  
  for (local_4 = 0; local_4 < 6; local_4 = local_4 + 1) {
    DestroyBSprite(local_4 * 0xd + 0x7b6,0x2729);
  }
  for (local_6 = 0; local_6 < 2; local_6 = local_6 + 1) {
    for (local_4 = 0; local_4 < 6; local_4 = local_4 + 1) {
      DestroyBSprite(local_6 * 0x4e + local_4 * 0xd + 0x804,0x2729);
    }
  }
  for (local_4 = 0; local_4 < 0x60; local_4 = local_4 + 1) {
    DestroyASprite(local_4 * 0x34 + 0x8e1,0x2729);
  }
  for (local_4 = 0; local_4 < 4; local_4 = local_4 + 1) {
    DestroyASprite((undefined *)&FireSpr + local_4 * 0x34,0x2729);
    DestroyBSprite(local_4 * 0xd + 0x8ad,0x2729);
  }
  for (local_4 = 0; local_4 < 0x10; local_4 = local_4 + 1) {
    DestroyASprite((undefined *)&RckSpr + local_4 * 0x34,0x2729);
  }
  for (local_4 = 0; local_4 < 7; local_4 = local_4 + 1) {
    DestroyASprite((undefined *)&MonSpr + local_4 * 0x34,0x2729);
  }
  for (local_4 = 0; local_4 < 9; local_4 = local_4 + 1) {
    DestroyASprite((undefined *)&WipfSpr + local_4 * 0x34,0x2729);
  }
  DestroyBSprite(0x8a0,0x2729);
  return;
}


// ==== 1584:0623 DrawSkyBack

/* DrawSkyBack(unsigned char) */

void __cdecl16far DrawSkyBack(undefined1 param_1)

{
  int local_6;
  int local_4;
  
  LPage(param_1);
  for (local_4 = 0x14; local_4 < 0xb4; local_4 = local_4 + 1) {
    for (local_6 = 0; local_6 < 0x140; local_6 = local_6 + 1) {
      DrawSkyPix(local_6,local_4);
    }
  }
  return;
}


// ==== 1584:0667 DrawGroundBack

/* DrawGroundBack(unsigned char, int*, int*) */

void DrawGroundBack(undefined2 param_1,undefined1 param_2)

{
  code *pcVar1;
  undefined2 extraout_DX;
  
  LPage(param_2);
  random((long *)0x2);
  random((long *)0x64);
  pcVar1 = (code *)swi(0x3b);
  (*pcVar1)();
  in(extraout_DX);
  pcVar1 = (code *)swi(0x35);
  (*pcVar1)();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ==== 1584:08e6 TitleBars

/* TitleBars(unsigned char) */

void __cdecl16far TitleBars(undefined1 param_1)

{
  undefined1 extraout_AH;
  undefined2 uVar1;
  undefined1 extraout_AH_00;
  undefined1 uVar3;
  undefined1 extraout_AH_01;
  int iVar2;
  undefined1 extraout_AH_02;
  int local_6;
  int local_4;
  
  LPage(param_1);
  uVar3 = extraout_AH;
  if (*DAT_2729_378e != '\0') {
    SOutS((char *)DAT_2729_378e,DAT_2729_378e._2_2_,1,1,
          CONCAT11(extraout_AH,DAT_2729_3796 * '\x04' + -0x1d),0,0);
    SOutS((char *)s_CCaptain_2729_4294 + 1,0x2729,1,8,0xf,0,0);
    DBox(1,0xe,100,0x12,0);
    if (0 < DAT_2729_3798) {
      uVar1 = Min(DAT_2729_3798,DAT_2729_3798 >> 0xf,99,0,0x11,CONCAT11(0x27,CRD));
      DBox(2,0xf,uVar1);
    }
    DBox(1,0xb5,0xb,0xbb,0);
    SOutS(0x429d,0x2729,0xe,0xb6,0xf,0,0);
    sprintf((char *)&OSTR,(char *)0x2729,0x42a4,0x2729,DAT_2729_379c);
    SOut((undefined1 *)&OSTR,0x2729,3,0xb6,0xf,0xffff,0);
    RWCopy(CONCAT11(extraout_AH_00,param_1),0x24,9,CONCAT11(extraout_AH_00,param_1),0x1f,9,4,4,0);
    uVar3 = 0x27;
    if ((DAT_2729_4b95 != '\0') && (-1 < DAT_2729_23c1)) {
      local_4 = DAT_2729_23c1;
      local_6 = 0;
      if (2 < DAT_2729_23c1) {
        local_6 = DAT_2729_23c1 + -3;
        local_4 = 3;
      }
      ASprite((undefined *)&RckSpr + (local_6 + local_4 * 4) * 0x34,0x2729,param_1,0x1f,9);
      uVar3 = extraout_AH_01;
    }
  }
  if (*DAT_2729_3792 != '\0') {
    SOutS((char *)DAT_2729_3792,DAT_2729_3792._2_2_,0x13e,1,
          CONCAT11(uVar3,DAT_2729_3797 * '\x04' + -0x1d),0,2);
    SOutS((char *)s_Captain_2729_42a9,0x2729,0x13e,8,0xf,0,2);
    DBox(0xdb,0xe,0x13e,0x12,0);
    if (0 < DAT_2729_379a) {
      iVar2 = Min(DAT_2729_379a,DAT_2729_379a >> 0xf,99,0,0x11,CONCAT11(0x27,CRD));
      DBox(0xdc,0xf,iVar2 + 0xda);
    }
    DBox(0x134,0xb5,0x13e,0xbb,0);
    SOutS(0x42b1,0x2729,0x130,0xb6,0xf,0,2);
    sprintf((char *)&OSTR,(char *)0x2729,0x42b8,0x2729,DAT_2729_379e);
    SOut((undefined1 *)&OSTR,0x2729,0x136,0xb6,0xf,0xffff,0);
    RWCopy(CONCAT11(extraout_AH_02,param_1),0x113,9,CONCAT11(extraout_AH_02,param_1),0x11d,9,4,4,0);
    if ((DAT_2729_4b95 != '\0') && (-1 < DAT_2729_2550)) {
      local_4 = DAT_2729_2550;
      local_6 = 0;
      if (2 < DAT_2729_2550) {
        local_6 = DAT_2729_2550 + -3;
        local_4 = 3;
      }
      ASprite((undefined *)&RckSpr + (local_6 + local_4 * 4) * 0x34,0x2729,param_1,0x11d,9);
    }
  }
  DFrame(0x8b,0xb5,0xb4,0xbb,0);
  DFrame(0x8c,0xb5,0xb4,0xbb,0);
  sprintf((char *)&OSTR,(char *)0x2729,(char *)s_Round__d___s_2729_42bd,0x2729,DAT_2729_378a,
          *(undefined2 *)((undefined *)&ModeName + (uint)BSA * 4),
          *(undefined2 *)((uint)BSA * 4 + 0x4592));
  SOutS((undefined1 *)&OSTR,0x2729,0xa0,0xbf,0xf,0,1);
  return;
}


// ==== 1584:0c32 CreateBack

/* CreateBack(unsigned char) */

uint __cdecl16far CreateBack(undefined1 param_1)

{
  uint uVar1;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined1 extraout_AH_03;
  undefined1 extraout_AH_04;
  undefined1 uVar2;
  undefined1 local_302 [768];
  
  uVar1 = LoadAGC2PageOld(0x42ca,0x2729,CONCAT11((char)((uint)local_302 >> 8),param_1),0,0,0,0,0,0,
                          local_302);
  if ((char)uVar1 == '\0') {
    B4Move(3,0,0x14,3,0,0xb4,0x50,0x14);
    DrawSkyBack(CONCAT11(extraout_AH,param_1));
    TitleBars(CONCAT11(extraout_AH_00,param_1));
    DrawGroundBack(0x1000,CONCAT11(extraout_AH_01,param_1),(undefined2 *)&DAT_2729_37a4,0x2729,
                   (undefined2 *)&DAT_2729_37a6,0x2729);
    uVar2 = extraout_AH_02;
    if ((*DAT_2729_378e != '\0') && (DAT_2729_37c8 != 0)) {
      TBMove(2,(uint)DAT_2729_37c8 * 0x14 + -0x14,0,CONCAT11(extraout_AH_02,param_1),0,DAT_2729_37a4
             ,0x14,0x14);
      uVar2 = extraout_AH_03;
    }
    if ((*DAT_2729_3792 != '\0') && (DAT_2729_37c9 != 0)) {
      TBMove(2,(uint)DAT_2729_37c9 * 0x14 + -0x14,0,CONCAT11(uVar2,param_1),300,DAT_2729_37a6,0x14,
             0x14);
      uVar2 = extraout_AH_04;
    }
    uVar1 = CONCAT11(uVar2,1);
  }
  else {
    uVar1 = uVar1 & 0xff00;
  }
  return uVar1;
}


// ==== 1584:0d21 TimeSpeed

/* TimeSpeed(unsigned int, unsigned char) */

void __cdecl16far TimeSpeed(uint param_1,undefined1 param_2)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = param_1 % 0x3c;
  uVar1 = BoundBy(uVar2,0,0,0,0x3b,0,param_2);
  uVar3 = param_1 % 0x3c;
  uVar1 = BoundBy(param_1 / 0x3c,0,0,0,0x3b,0,uVar1,uVar2);
  sprintf((char *)&OSTR,(char *)0x2729,0x42e7,0x2729,uVar1,uVar3);
  LPage(3);
  SOut((undefined1 *)&OSTR,0x2729,0xa1,0xb6,0xf,0,1);
  LowFPS = FPS < 0xf;
  return;
}


// ==== 1584:0db3 InitPXS

/* InitPXS() */

void __cdecl16far InitPXS(void)

{
  int local_4;
  
  for (local_4 = 1; local_4 < 0xf; local_4 = local_4 + 1) {
    *(undefined2 *)(local_4 * 4 + 0x204) = 0;
    *(undefined2 *)(local_4 * 4 + 0x202) = 0;
  }
  puRam00027492 = &PXSCChunk1;
  for (local_4 = 0; local_4 < 200; local_4 = local_4 + 1) {
    ((undefined *)puRam00027492)[local_4 * 7] = 0;
  }
  return;
}


// ==== 1584:0e0a DeInitPXS

/* DeInitPXS() */

void __cdecl16far DeInitPXS(void)

{
  int local_4;
  
  for (local_4 = 1; local_4 < 0xf; local_4 = local_4 + 1) {
    if (*(int *)(local_4 * 4 + 0x202) != 0 || *(int *)(local_4 * 4 + 0x204) != 0) {
      DOSFreemem(local_4 * 4 + 0x202,0x2729);
    }
  }
  return;
}


// ==== 1584:0e45 ChunkMsg

/* ChunkMsg() */

void __cdecl16far ChunkMsg(void)

{
  undefined1 uVar1;
  int local_4;
  
  for (local_4 = 0; local_4 < 0xf; local_4 = local_4 + 1) {
    if (*(int *)(local_4 * 4 + 0x202) == 0 && *(int *)(local_4 * 4 + 0x204) == 0) {
      uVar1 = 0x5f;
    }
    else {
      uVar1 = 0x41;
    }
    ((undefined1 *)&OSTR)[local_4] = uVar1;
  }
  DAT_2729_4ba7 = 0;
  SOut((undefined1 *)&OSTR,0x2729,0xbe,0xc2,0xf,0,0);
  return;
}


// ==== 1584:0ea5 PXSOut

/* PXSOut(unsigned char, int, int, int) */

void __cdecl16far PXSOut(char param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  char cVar1;
  undefined4 local_a;
  int local_6;
  int local_4;
  
  if ((param_1 != '\x02') || (DAT_2729_4b94 != '\0')) {
    for (local_4 = 0; local_4 < 0xf; local_4 = local_4 + 1) {
      if (*(int *)(local_4 * 4 + 0x202) == 0 && *(int *)(local_4 * 4 + 0x204) == 0) {
        cVar1 = DOSAllocmem(local_4 * 4 + 0x202,0x2729,0x578,0);
        if (cVar1 == '\0') {
          LowMem = 1;
          return;
        }
        local_6 = 0;
        local_a = (char *)CONCAT22(*(undefined2 *)(local_4 * 4 + 0x204),
                                   (undefined1 *)*(undefined2 *)(local_4 * 4 + 0x202));
        for (; local_6 < 200; local_6 = local_6 + 1) {
          *local_a = 0;
          local_a = (char *)CONCAT22(local_a._2_2_,(char *)local_a + 7);
        }
      }
      local_6 = 0;
      local_a = (char *)CONCAT22(*(undefined2 *)(local_4 * 4 + 0x204),
                                 (char *)*(undefined2 *)(local_4 * 4 + 0x202));
      for (; local_6 < 200; local_6 = local_6 + 1) {
        if (*local_a == '\0') {
          *local_a = param_1;
          *(undefined2 *)((char *)local_a + 1) = param_2;
          *(undefined2 *)((char *)local_a + 3) = param_3;
          *(undefined2 *)((char *)local_a + 5) = param_4;
          return;
        }
        local_a = (char *)CONCAT22(local_a._2_2_,(char *)local_a + 7);
      }
    }
  }
  return;
}


// ==== 1584:0f9d MoveWater

/* MoveWater(PXSTYPE*) */

void __cdecl16far MoveWater(undefined1 *param_1)

{
  int iVar1;
  bool bVar2;
  char cVar3;
  undefined1 uVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined2 uVar7;
  char local_d;
  char local_c;
  int local_a;
  int local_4;
  
  uVar7 = (undefined2)((ulong)param_1 >> 0x10);
  puVar6 = (undefined1 *)param_1;
  local_4 = *(int *)(puVar6 + 1);
  if (Tick2 != '\0') {
    local_4 = local_4 + Wind / 0x17;
  }
  iVar1 = *(int *)(puVar6 + 3);
  iVar5 = iVar1 + 1;
  if ((((local_4 < 0) || (0x13f < local_4)) || (iVar5 < 0)) || (0x9f < iVar5)) {
    *param_1 = 0;
  }
  else {
    cVar3 = PXSPixFree(local_4,iVar5);
    if (cVar3 == '\0') {
      bVar2 = false;
      local_d = '\x01';
      local_c = '\x01';
      local_a = 1;
      while (((char)(local_c + local_d) != '\0' && (!bVar2))) {
        if (*(int *)(puVar6 + 1) < local_a) {
          local_c = '\0';
        }
        if (0x13f < *(int *)(puVar6 + 1) + local_a) {
          local_d = '\0';
        }
        if (local_c != '\0') {
          cVar3 = PXSPixFree(*(int *)(puVar6 + 1) - local_a,*(undefined2 *)(puVar6 + 3));
          if (cVar3 == '\0') {
            local_c = '\0';
          }
          cVar3 = PXSPixFree(*(int *)(puVar6 + 1) - local_a,iVar5);
          if (cVar3 != '\0') {
            *(int *)(puVar6 + 1) = *(int *)(puVar6 + 1) - local_a;
            *(int *)(puVar6 + 3) = iVar5;
            bVar2 = true;
          }
        }
        if ((local_d != '\0') && (!bVar2)) {
          cVar3 = PXSPixFree(*(int *)(puVar6 + 1) + local_a,*(undefined2 *)(puVar6 + 3));
          if (cVar3 == '\0') {
            local_d = '\0';
          }
          cVar3 = PXSPixFree(*(int *)(puVar6 + 1) + local_a,iVar5);
          if (cVar3 != '\0') {
            *(int *)(puVar6 + 1) = *(int *)(puVar6 + 1) + local_a;
            *(int *)(puVar6 + 3) = iVar5;
            bVar2 = true;
          }
        }
        local_a = local_a + 1;
      }
      if ((bVar2) || ((local_a <= *(int *)(puVar6 + 1) && (*(int *)(puVar6 + 1) + local_a < 0x140)))
         ) {
        if (!bVar2) {
          uVar4 = GPixA(local_4,iVar1 + 0x15,0x7e,0,0x7f,0);
          cVar3 = Inside(uVar4,0);
          if (cVar3 == '\0') {
            uVar4 = GPixA(*(undefined2 *)(puVar6 + 1),*(int *)(puVar6 + 3) + 0x14);
            cVar3 = Inside(uVar4,0,0x90,0,0x94,0);
            if (cVar3 == '\0') {
              cVar3 = Inside(uVar4,0,0xc0,0,0xdf,0);
              if (cVar3 == '\0') {
                cVar3 = Inside(uVar4,0,0x85,0,0x86,0);
                if (cVar3 == '\0') {
                  *param_1 = 0;
                }
                else {
                  *(int *)(puVar6 + 3) = *(int *)(puVar6 + 3) + -1;
                }
              }
              else {
                SPixA(*(undefined2 *)(puVar6 + 1),*(int *)(puVar6 + 3) + 0x14,0x85);
                *param_1 = 0;
              }
            }
            else {
              SPixA(*(undefined2 *)(puVar6 + 1),*(int *)(puVar6 + 3) + 0x14,0x86);
              *param_1 = 0;
            }
          }
          else {
            *param_1 = 4;
          }
        }
      }
      else {
        *param_1 = 0;
      }
    }
    else {
      *(int *)(puVar6 + 1) = local_4;
      *(int *)(puVar6 + 3) = iVar5;
    }
  }
  return;
}


// ==== 1584:1273 MoveSnow

/* MoveSnow(PXSTYPE*) */

void __cdecl16far MoveSnow(undefined1 *param_1)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined2 uVar6;
  int local_4;
  
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  puVar5 = (undefined1 *)param_1;
  local_4 = *(int *)(puVar5 + 1);
  if (Tick2 != '\0') {
    local_4 = local_4 + Wind / 0x14;
  }
  iVar1 = *(int *)(puVar5 + 3);
  iVar4 = iVar1 + 1;
  if (local_4 < 0x13f) {
    if (local_4 < 1) {
      cVar2 = PXSPixFree(0x13e,*(undefined2 *)(puVar5 + 3));
      if (cVar2 == '\0') {
        *param_1 = 0;
      }
      else {
        *(undefined2 *)(puVar5 + 1) = 0x13e;
      }
    }
    else if ((iVar4 < 0) || (0x9f < iVar4)) {
      *param_1 = 0;
    }
    else {
      cVar2 = PXSPixFree(local_4,iVar4);
      if (cVar2 == '\0') {
        cVar2 = PXSPixFree(local_4 + -1,iVar4);
        if (cVar2 == '\0') {
          cVar2 = PXSPixFree(local_4 + 1,iVar4);
          if (cVar2 == '\0') {
            uVar3 = GPixA(local_4,iVar1 + 0x15,0x85,0,0x86,0);
            cVar2 = Inside(uVar3,0);
            if (cVar2 == '\0') {
              uVar3 = GPixA(*(undefined2 *)(puVar5 + 1),*(int *)(puVar5 + 3) + 0x14);
              cVar2 = Inside(uVar3,0,0x90,0,0x94,0);
              if (cVar2 == '\0') {
                cVar2 = Inside(uVar3,0,0xc0,0,0xdf,0);
                if (cVar2 == '\0') {
                  cVar2 = Inside(uVar3,0,0x85,0,0x86,0);
                  if (cVar2 == '\0') {
                    *param_1 = 0;
                  }
                  else {
                    *param_1 = 0;
                  }
                }
                else {
                  SPixA(*(undefined2 *)(puVar5 + 1),*(int *)(puVar5 + 3) + 0x14,0x7f);
                  *param_1 = 0;
                }
              }
              else {
                SPixA(*(undefined2 *)(puVar5 + 1),*(int *)(puVar5 + 3) + 0x14,0x7e);
                *param_1 = 0;
              }
            }
            else {
              *param_1 = 1;
            }
          }
          else {
            *(int *)(puVar5 + 1) = local_4 + 1;
            *(int *)(puVar5 + 3) = iVar4;
          }
        }
        else {
          *(int *)(puVar5 + 1) = local_4 + -1;
          *(int *)(puVar5 + 3) = iVar4;
        }
      }
      else {
        *(int *)(puVar5 + 1) = local_4;
        *(int *)(puVar5 + 3) = iVar4;
      }
    }
  }
  else {
    cVar2 = PXSPixFree(1,*(undefined2 *)(puVar5 + 3));
    if (cVar2 == '\0') {
      *param_1 = 0;
    }
    else {
      *(undefined2 *)(puVar5 + 1) = 1;
    }
  }
  return;
}


// ==== 1584:14af MoveSmoke

/* MoveSmoke(PXSTYPE*) */

void __cdecl16far MoveSmoke(undefined1 *param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  int local_a;
  int local_8;
  int local_4;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  puVar4 = (undefined1 *)param_1;
  iVar3 = *(int *)(puVar4 + 3) + -1;
  if (Tick2 == '\0') {
    local_4 = Tick3 - 1;
  }
  else {
    local_4 = Wind / 0x12;
  }
  local_4 = *(int *)(puVar4 + 1) + local_4;
  if ((((local_4 < 1) || (0x13e < local_4)) || (iVar3 < 1)) || (0x9e < iVar3)) {
    *param_1 = 0;
  }
  else {
    cVar2 = PXSPixFree(local_4,iVar3);
    if (cVar2 == '\0') {
      local_8 = *(int *)(puVar4 + 1);
      local_a = local_8;
      while ((1 < local_8 || (local_a < 0x13e))) {
        if (1 < local_8) {
          iVar1 = local_8 + -1;
          cVar2 = PXSPixFree(iVar1,*(undefined2 *)(puVar4 + 3));
          if (cVar2 == '\0') {
            local_8 = 0;
          }
          else {
            cVar2 = PXSPixFree(iVar1,iVar3);
            local_8 = iVar1;
            if (cVar2 != '\0') {
              local_8 = 0;
              local_4 = iVar1;
            }
          }
        }
        if (local_a < 0x13e) {
          iVar1 = local_a + 1;
          cVar2 = PXSPixFree(iVar1,*(undefined2 *)(puVar4 + 3));
          if (cVar2 == '\0') {
            local_a = 0x13f;
          }
          else {
            cVar2 = PXSPixFree(iVar1,iVar3);
            local_a = iVar1;
            if (cVar2 != '\0') {
              local_a = 0x13f;
              local_4 = iVar1;
            }
          }
        }
      }
      cVar2 = PXSPixFree(local_4,iVar3);
      if (cVar2 != '\0') {
        *(int *)(puVar4 + 1) = local_4;
        *(int *)(puVar4 + 3) = iVar3;
      }
    }
    else {
      *(int *)(puVar4 + 1) = local_4;
      *(int *)(puVar4 + 3) = iVar3;
    }
  }
  return;
}


// ==== 1584:160b CheckMenSting

/* CheckMenSting(MANTYPE*, int, int) */

void __cdecl16far CheckMenSting(int *param_1,undefined2 param_2,int param_3,int param_4)

{
  char cVar1;
  int iVar2;
  long *plVar3;
  undefined2 uVar4;
  undefined4 local_6;
  
  local_6 = (int *)CONCAT22(param_2,param_1);
  while( true ) {
    if ((int *)((int)param_1 + 399) <= (int *)local_6) {
      return;
    }
    iVar2 = Rnd3();
    uVar4 = (undefined2)((ulong)local_6 >> 0x10);
    if ((((iVar2 == 0) && (((int *)local_6)[3] != 6)) &&
        (cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,10,0), cVar1 != '\0')) &&
       ((cVar1 = Inside(param_3 - *local_6,param_3 - *local_6 >> 0xf,1,0,7,0), cVar1 != '\0' &&
        (cVar1 = Inside(param_4 - ((int *)local_6)[1],param_4 - ((int *)local_6)[1] >> 0xf,1,0,8,0),
        cVar1 != '\0')))) break;
    local_6 = (int *)CONCAT22(uVar4,(int *)((int)(int *)local_6 + 0x13));
  }
  ((int *)local_6)[5] = ((int *)local_6)[5] + -10;
  ((int *)local_6)[7] = 0;
  ((int *)local_6)[6] = 0xf;
  ((int *)local_6)[3] = 6;
  iVar2 = Rnd3();
  if (iVar2 == 0) {
    STP = 0xe;
    return;
  }
  plVar3 = random((long *)0x3);
  STP = (int)plVar3 + 7;
  return;
}


// ==== 1584:16f7 MoveZap

/* MoveZap(PXSTYPE*) */

void __cdecl16far MoveZap(undefined1 *param_1)

{
  char cVar1;
  long *plVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  puVar4 = (undefined1 *)param_1;
  *(int *)(puVar4 + 5) = *(int *)(puVar4 + 5) + -1;
  if (*(int *)(puVar4 + 5) < 1) {
    *param_1 = 0;
  }
  uVar9 = 0;
  uVar8 = 0x13f;
  uVar7 = 0;
  uVar6 = 0;
  plVar2 = random((long *)0x3);
  iVar3 = (int)plVar2 + *(int *)(puVar4 + 1) + -1;
  uVar6 = BoundBy(iVar3,iVar3 >> 0xf,uVar6,uVar7,uVar8,uVar9);
  uVar10 = 0;
  uVar9 = 0x9f;
  uVar8 = 0;
  uVar7 = 0;
  plVar2 = random((long *)0x3);
  iVar3 = (int)plVar2 + *(int *)(puVar4 + 3) + -1;
  uVar7 = BoundBy(iVar3,iVar3 >> 0xf,uVar7,uVar8,uVar9,uVar10);
  if (Tick3 == '\0') {
    iVar3 = Rnd3();
    if (iVar3 == 0) {
      CheckMenSting((undefined2 *)&Men1,0x2729,*(undefined2 *)(puVar4 + 1),
                    *(undefined2 *)(puVar4 + 3));
    }
    iVar3 = Rnd3();
    if (iVar3 == 0) {
      CheckMenSting((undefined2 *)&Men2,0x2729,*(undefined2 *)(puVar4 + 1),
                    *(undefined2 *)(puVar4 + 3));
    }
  }
  cVar1 = PXSPixFree(uVar6,uVar7);
  if (cVar1 == '\0') {
    cVar1 = PXSPixFree(*(undefined2 *)(puVar4 + 1),*(undefined2 *)(puVar4 + 3));
    if (cVar1 == '\0') {
      *param_1 = 0;
    }
  }
  else {
    *(undefined2 *)(puVar4 + 1) = uVar6;
    *(undefined2 *)(puVar4 + 3) = uVar7;
  }
  return;
}


// ==== 1584:1809 ExecPXS
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x000106d2) overlaps instruction at (ram,0x000106d1)

// ==== 1584:197a DrawPXS

/* WARNING: Instruction at (ram,0x00010089) overlaps instruction at (ram,0x00010086)
    */
/* WARNING: Unable to track spacebase fully for stack */
/* DrawPXS() */

char * __cdecl16far
DrawPXS(undefined4 param_1,int param_2,char *param_3,int param_4,int param_5,undefined2 param_6,
       int param_7,char param_8)

{
  char *pcVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  code *pcVar4;
  char *pcVar5;
  char cVar6;
  byte bVar7;
  char *pcVar8;
  undefined2 uVar9;
  char *in_AX;
  long *plVar10;
  undefined1 extraout_AH;
  byte in_CL;
  uint uVar11;
  undefined2 extraout_DX;
  undefined2 extraout_DX_00;
  char *pcVar12;
  int iVar13;
  int *piVar14;
  int *piVar15;
  undefined1 *puVar16;
  char *pcVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  int unaff_DI;
  undefined2 uVar20;
  int unaff_SS;
  bool bVar21;
  undefined4 uVar22;
  undefined2 uVar23;
  undefined2 uVar24;
  undefined4 local_c;
  undefined4 local_6;
  
  uVar9 = 0x2729;
  local_6 = (int *)0x0;
  do {
    uVar11 = local_6._2_2_;
    if (0xe < (int)local_6._2_2_) {
      return in_AX;
    }
    if (*(int *)(local_6._2_2_ * 4 + 0x202) == 0 && *(int *)(local_6._2_2_ * 4 + 0x204) == 0) {
      in_AX = (char *)0x0;
    }
    else {
      local_6 = (int *)((ulong)local_6._2_2_ << 0x10);
      in_AX = (char *)*(uint *)(uVar11 * 4 + 0x204);
      pbVar3 = (byte *)*(undefined2 *)(uVar11 * 4 + 0x202);
      local_c = (byte *)CONCAT22(in_AX,pbVar3);
      while ((int)(int *)local_6 < 200) {
        if ((*local_c != 0) &&
           (in_AX = (char *)(*local_c - 1), in_AX < "orland C++ - Copyright 1991 Borland Intl.")) {
          piVar14 = (int *)((int)in_AX * 2);
          switch(in_AX) {
          case (char *)0x0:
            uVar24 = 0xffff;
            uVar9 = CONCAT11(0x27,WT1);
            uVar23 = 0x61;
            uVar20 = 0xa0;
            plVar10 = random((long *)0x3);
            SOut(*(undefined2 *)
                  ((char *)s_0D___D__VD___SOUND_LOADING_ERROR_2729_41fa + (int)plVar10 * 4),
                 *(undefined2 *)
                  ((char *)s_0D___D__VD___SOUND_LOADING_ERROR_2729_41fa + 2 + (int)plVar10 * 4),
                 uVar20,uVar23,uVar9,uVar24);
            SCOPY_((int)param_1,param_1._2_2_,(undefined1 *)&BSA,0x2729);
            for (iVar13 = 0; iVar13 < 2; iVar13 = iVar13 + 1) {
              MemCopy(iVar13 * 0x300 + (uint)DAT_2729_3796 * 0x18 + 0x382c,0x2729,
                      iVar13 * 0x300 + 0x388c,0x2729,0x18,0);
              MemCopy(iVar13 * 0x300 + (uint)DAT_2729_3797 * 0x18 + 0x382c,0x2729,
                      iVar13 * 0x300 + 0x38a4,0x2729,0x18,0);
            }
            cVar6 = CreateBack(3);
            if (cVar6 == '\0') {
              pcVar8 = (char *)0x0;
            }
            else {
              if (DAT_2729_4da5 == '\x01') {
                uRam0002f3b4 = 0x2729;
                pcRam0002f3b2 = (char *)s__SOUND_CARD_INIT_ERROR_2729_4467;
                bVar7 = InitCTVSound(0x4daa,0x2729,DAT_2729_4da6,DAT_2729_4da8);
                if (bVar7 == 0) {
                  if (SNDLoaded == '\0') {
                    BatSeqSoundGen();
                  }
                }
                else {
                  SCopy(*(undefined2 *)((uint)bVar7 * 4 + 0xa0),
                        *(undefined2 *)((uint)bVar7 * 4 + 0xa2),(undefined1 *)&OSTR,0x2729,100);
                  if (bVar7 == 1) {
                    sprintf((char *)&OSTR,(char *)0x2729,
                            (char *)s__s_DRV_CT_VOICE_DRV_not_found__M_2729_447e,0x2729,0x4daa,
                            0x2729);
                  }
                  EmMessage((undefined1 *)&OSTR,0x2729);
                }
              }
              else if (DAT_2729_4da5 == '\x02') {
                uRam0002f3b4 = 0x2729;
                pcRam0002f3b2 = (char *)s__SOUND_CARD_INIT_ERROR_2729_44c8;
                cVar6 = InitDSPSound((undefined2 *)&DAT_2729_4da6,0x2729);
                if (cVar6 == '\0') {
                  EmMessage((char *)s_Sound_init_error_2729_44df,0x2729);
                }
                else if (SNDLoaded == '\0') {
                  BatSeqSoundGen();
                }
              }
              PlayRound_1584();
              if (DAT_2729_4da5 == '\x01') {
                DeInitCTVSound();
              }
              else if (DAT_2729_4da5 == '\x02') {
                DeInitDSPSound();
              }
              if (LowMem != '\0') {
                EmMessage((char *)s_Note__During_the_battle_sequence_2729_44f0,0x2729);
              }
              SCOPY_((undefined1 *)&BSA,0x2729,(int)param_1,param_1._2_2_);
              pcVar8 = (char *)CONCAT11(extraout_AH,1);
            }
            return pcVar8;
          case "":
            pcVar5 = (char *)((int)piVar14 + unaff_DI + 0x7b);
            *pcVar5 = *pcVar5 + (char)((uint)in_AX >> 8);
            goto code_r0x0001008d;
          case "":
            pcVar8 = (char *)ASprite((undefined *)&WipfSpr + (local_6._2_2_ + -2) * 0x34,0x2729,
                                     CONCAT11(0x27,CPGE),
                                     *(undefined2 *)((int)(undefined2 *)&Wipf + (int)param_1 * 0x13)
                                     ,*(int *)((int)(undefined2 *)&DAT_2729_3654 +
                                              (int)param_1 * 0x13) + 0x16);
            return pcVar8;
          case "":
            goto switchD_1000_7218_caseD_3;
          case "Borland C++ - Copyright 1991 Borland Intl.":
            pcVar4 = (code *)swi(0x21);
            pbRam00010260 = pbVar3;
            uVar22 = (*pcVar4)();
            uVar20 = uRam000272bc;
            iVar13 = iRam00027292;
            uVar9 = (undefined2)((ulong)uVar22 >> 0x10);
            *(undefined2 *)0x7d = (int)uVar22;
            *(undefined2 *)0x7b = local_c._2_2_;
            *(undefined2 *)0x77 = uVar20;
            *(int *)0x91 = iVar13;
            FUN_1000_017a();
            pcVar5 = (char *)*(undefined4 *)0x75;
            uVar20 = (undefined2)((ulong)pcVar5 >> 0x10);
            pcVar17 = (char *)pcVar5;
            uVar11 = 0x7fff;
            pcVar12 = pcVar17;
            pcVar8 = pcVar17;
          }
          goto LAB_1000_0034;
        }
        local_c = (byte *)CONCAT22(local_c._2_2_,(byte *)local_c + 7);
        local_6 = (int *)CONCAT22(local_6._2_2_,(int *)((int)(int *)local_6 + 1));
      }
    }
    local_6 = (int *)((ulong)(local_6._2_2_ + 1) << 0x10);
  } while( true );
switchD_1000_7218_caseD_3:
  while( true ) {
    piVar14[3] = param_7;
    plVar10 = random((long *)&DAT_2729_000a);
    local_c._2_2_ = (undefined2)((ulong)local_6 >> 0x10);
    piVar15 = (int *)local_6;
    piVar15[5] = (int)(plVar10 + 0x14);
    piVar15[7] = 0;
    piVar15[6] = 0;
    if (param_8 == '\0') {
      piVar15[8] = -1;
    }
    else {
      piVar15[8] = 0;
    }
    *(undefined1 *)(piVar15 + 9) = 0;
    piVar14 = (int *)((int)piVar15 + 0x13);
    local_6 = (int *)CONCAT22(local_c._2_2_,piVar14);
    if ((int *)((int)param_1 + param_2 * 0x13) <= piVar14) break;
    plVar10 = random((long *)(param_5 - param_4));
    *local_6 = param_4 + (int)plVar10;
    *(undefined2 *)((int)piVar15 + 0x15) = param_6;
    *(int *)((int)piVar15 + 0x17) = *local_6;
    plVar10 = random((long *)0x8);
    *(undefined2 *)((int)piVar15 + 0x1b) = plVar10;
  }
  *(undefined2 *)((int)param_1 + 10) = param_3;
  return param_3;
  while( true ) {
    if (uVar11 == 0) goto LAB_1000_007b;
    pcVar12 = pcVar12 + 1;
    if (*pcVar8 == (char)pcVar5) break;
LAB_1000_0034:
    if (uVar11 != 0) {
      uVar11 = uVar11 - 1;
      pcVar1 = pcVar8;
      pcVar8 = pcVar8 + 1;
      if ((char)pcVar5 != *pcVar1) goto LAB_1000_0034;
    }
  }
  *(int *)0x75 = -(uVar11 | 0x8000);
  *(uint *)0x79 = (int)pcVar12 * 4 + 0x10U & 0xfff0;
  if (_stklen < 0x200) {
    _stklen = (undefined1 *)0x200;
  }
  in_CL = 4;
  uVar11 = ((uint)_stklen >> 4) + 1;
  if ((uint)(iVar13 - unaff_SS) < uVar11) {
LAB_1000_007b:
    abort();
    return pcVar17;
  }
  iVar13 = uVar11 + unaff_SS;
  *(int *)0x89 = iVar13;
  *(int *)0x8d = iVar13;
code_r0x0001008d:
  pcVar4 = (code *)swi(0x21);
  (*pcVar4)();
  pbVar3 = pbRam00010260;
  puVar18 = (undefined1 *)((int)(byte *)local_c << (in_CL & 0x1f));
  puVar19 = (undefined1 *)0x8d36;
  _stklen = puVar18;
  for (iVar13 = 0x9e; iVar13 != 0; iVar13 = iVar13 + -1) {
    puVar2 = puVar19;
    puVar19 = puVar19 + 1;
    *puVar2 = 0;
  }
  if (0x14 < *(uint *)&_nfile) {
    bVar21 = *(byte *)0x7d < 3;
    if ((!bVar21) && ((3 < *(byte *)0x7d || (bVar21 = *(byte *)&_osminor < 0x1e, !bVar21)))) {
      pcVar4 = (code *)swi(0x21);
      pcVar8 = (char *)(*pcVar4)();
      if (!bVar21) {
        pcVar4 = (code *)swi(0x21);
        pcVar8 = (char *)(*pcVar4)();
        if (!bVar21) {
          pcVar4 = (code *)swi(0x21);
          pcVar8 = (char *)(*pcVar4)();
          if (!bVar21) {
            *(int *)0x91 = (int)(pcVar8 + 1);
            pcVar4 = (code *)swi(0x21);
            pcVar8 = (char *)(*pcVar4)();
            if (!bVar21) {
              pcVar4 = (code *)swi(0x21);
              pcVar8 = (char *)(*pcVar4)();
              if (!bVar21) goto LAB_1000_0109;
            }
          }
        }
      }
      abort();
      return pcVar8;
    }
  }
LAB_1000_0109:
  pcVar4 = (code *)swi(0x1a);
  cVar6 = (*pcVar4)();
  *(undefined2 *)0x81 = extraout_DX_00;
  *(int *)0x83 = iVar13;
  if (cVar6 != '\0') {
    DAT_0000_0470 = 1;
  }
  *(undefined2 *)(puVar18 + -2) = 0x135;
  FUN_1000_01ea();
  *(undefined2 *)(puVar18 + -2) = *(undefined2 *)&LAB_2729_0072_1;
  *(undefined2 *)(puVar18 + -4) = *(undefined2 *)&_C0environ;
  *(undefined2 *)(puVar18 + -6) = *(undefined2 *)&LAB_2729_006e_1;
  *(undefined2 *)(puVar18 + -8) = *(undefined2 *)&_C0argv;
  *(undefined2 *)(puVar18 + -10) = *(undefined2 *)&_C0argc;
  *(undefined2 *)(puVar18 + -0xc) = 0x1000;
  puVar16 = puVar18 + -0xe;
  *(undefined2 *)(puVar18 + -0xe) = 0x14e;
  uVar9 = func_0x0002727f();
  *(undefined2 *)(puVar16 + -2) = uVar9;
  *(undefined2 *)(puVar16 + -4) = 0x271b;
  *(undefined2 *)(puVar16 + -6) = 0x154;
  exit(*(int *)(puVar16 + -2));
  *(undefined2 *)(puVar16 + -4) = 0x8cfa;
  *(undefined2 *)(puVar16 + -6) = 0x8d2a;
  *(undefined2 *)(puVar16 + -8) = 0x164;
  pcVar8 = (char *)FUN_1000_01ea();
  return pcVar8;
}


// ==== 1584:1abd DrawWipf

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x000126f1) overlaps instruction at (ram,0x000126f0)
    */
/* WARNING: Removing unreachable block (ram,0x0001ec6e) */
/* DrawWipf(int) */

FILE * __cdecl16far
DrawWipf(FILE *param_1,int param_2,int param_3,int param_4,FILE *param_5,undefined2 *param_6)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  uint uVar3;
  long lVar4;
  code *pcVar5;
  char cVar6;
  undefined1 uVar7;
  byte bVar13;
  int iVar8;
  FILE *pFVar9;
  int iVar10;
  long *plVar11;
  undefined1 *puVar12;
  int in_CX;
  undefined2 uVar14;
  int iVar15;
  int iVar16;
  undefined2 extraout_DX;
  undefined1 *puVar17;
  undefined1 unaff_BP;
  undefined1 *unaff_SI;
  undefined1 *unaff_DI;
  char *__buf;
  undefined2 unaff_ES;
  undefined1 *puVar18;
  undefined2 unaff_SS;
  bool bVar19;
  longdouble in_ST0;
  int in_stack_00000000;
  char in_stack_00000002;
  undefined2 in_stack_0000001c;
  byte abStackY_7ffe [12760];
  long alStackY_4e26 [4985];
  char acStackY_42 [42];
  undefined2 uStackY_18;
  undefined2 uStackY_16;
  undefined2 uStackY_14;
  int *piVar20;
  int in_stack_0000fff8;
  int *piVar21;
  int *piVar22;
  int local_4;
  
  local_4 = 0;
  if (*(char *)((int)param_1 * 0x13 + 0x3664) != '\0') {
    in_stack_0000fff8 = *(int *)((int)(undefined2 *)&Wipf + (int)param_1 * 0x13) + (uint)Tick2;
    unaff_ES = 0x2729;
    random((long *)0x4);
    ASprite();
  }
  lVar4 = (long)(int)param_1 * 0x13;
  uVar14 = (undefined2)((ulong)lVar4 >> 0x10);
  iVar8 = (int)lVar4;
  uVar3 = *(uint *)((int)(undefined2 *)&DAT_2729_3658 + iVar8);
  if (0xb < uVar3) {
    pFVar9 = (FILE *)ASprite();
    return pFVar9;
  }
  bVar19 = (int)uVar3 < 0;
  puVar17 = (undefined1 *)(uVar3 * 2);
  puVar18 = (undefined1 *)0x1000;
  bVar13 = (byte)lVar4;
  switch(uVar3) {
  case 0:
    cVar6 = (char)(iVar8 + -0x3b7d);
    puVar17[4] = cVar6;
    pFVar9 = (FILE *)param_5;
    __buf = (char *)((ulong)param_5 >> 0x10);
    if (cVar6 < '\0') {
      *(undefined1 *)&pFVar9->_IO_read_end = 0xff;
      pFVar9->_IO_read_ptr = (char *)0x0;
    }
    else {
      iVar8 = isatty((int)*(char *)&pFVar9->_IO_read_end);
      if (iVar8 != 0) {
        pFVar9->_IO_read_ptr = (char *)((uint)pFVar9->_IO_read_ptr | 0x200);
      }
      uStackY_14 = 0x1000;
      uStackY_16 = 0x3677;
      iVar8 = setvbuf(pFVar9,__buf,0,
                      CONCAT22(0x200,(uint)(((uint)pFVar9->_IO_read_ptr & 0x200) != 0)));
      if (iVar8 == 0) {
        pFVar9->_IO_buf_end = (char *)0x0;
        return pFVar9;
      }
      fclose(pFVar9);
    }
    return (FILE *)0x0;
  case 1:
    unaff_SI[(int)register0x00000010 + 0x42e] =
         unaff_SI[(int)register0x00000010 + 0x42e] ^ (byte)puVar17;
    func_0x0005f286();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 2:
    iVar8 = in_stack_0000fff8 + (int)(char)bVar13 * (int)acStackY_42[(int)unaff_DI];
    iVar10 = iVar8 + 10;
    iVar8 = iVar8 + 0x12;
    DFrame();
    iVar8 = iVar10 + iVar8 * 6 + 0x12;
    DFrame();
    DrawIcon();
    DrawIcon();
    if (0 < iVar8) {
      pFVar9 = (FILE *)FUN_2729_8c4d();
      return pFVar9;
    }
    pFVar9 = (FILE *)DBox();
    if (0 < *(int *)((int)param_1 * 0x123 + 0x77c3)) {
      uStackY_14 = 0x1da8;
      uStackY_16 = 0xa1;
      BoundBy();
      pFVar9 = (FILE *)DBox();
    }
    return pFVar9;
  case 3:
    do {
      RemoveRFrame();
      bVar13 = Mousebut();
      if ((FILE *)(uint)bVar13 != (FILE *)0x0) {
        return (FILE *)(uint)bVar13;
      }
      local_4 = MouseX();
      MouseY();
      uStackY_14 = 0xebd0;
      iVar8 = BoundBy();
      param_5->_flags = iVar8;
      puVar18 = (undefined1 *)0x1d32;
      uStackY_14 = 0xebf6;
      uVar14 = BoundBy();
      *param_6 = uVar14;
switchD_1000_7381_caseD_6:
      DrawRFrame();
      do {
        cVar6 = Mousebut();
        if ((cVar6 != '\0') || (iVar8 = MouseX(), iVar8 != local_4)) break;
        puVar17 = puVar18;
        puVar12 = (undefined1 *)MouseY();
      } while (puVar12 == puVar17);
    } while( true );
  case 4:
    (puVar17 + (int)unaff_SI)[-0x33] =
         (puVar17 + (int)unaff_SI)[-0x33] + (char)((ulong)lVar4 >> 0x10) +
         (CARRY1(bVar13,puVar17[(int)unaff_SI]) || CARRY1(bVar13 + puVar17[(int)unaff_SI],bVar19));
    pcVar5 = (code *)swi(0x35);
    uVar7 = (*pcVar5)();
    out(extraout_DX,uVar7);
    pcVar5 = (code *)swi(0x3d);
    (*pcVar5)();
    PathC();
    FTOL_();
    pFVar9 = (FILE *)RemoveRFrame();
    return pFVar9;
  case 5:
    pFVar9 = param_1;
    break;
  case 6:
    goto switchD_1000_7381_caseD_6;
  case 7:
    if (bVar19 || puVar17 == (undefined1 *)0x0) goto LAB_1e7a_0244;
    while( true ) {
      uVar14 = 0xe9ef;
      uVar7 = GPixF();
      *(undefined1 *)CONCAT22(local_4,puVar18) = uVar7;
      puVar17 = (undefined1 *)0x1da8;
      puVar18 = (undefined1 *)0x1da8;
      iVar8 = -0x15f5;
      uVar7 = GPixF();
      *(undefined1 *)CONCAT22(uVar14,puVar17) = uVar7;
      in_stack_0000fff8 = iVar8 + 1;
      iVar8 = param_2;
      if ((int)(param_1->_shortbuf + param_3 + -0x28) < in_stack_0000fff8) break;
LAB_1e7a_0244:
      local_4 = in_stack_0000fff8;
    }
    while (iVar8 + 1 <= param_2 + param_4 + -2) {
      puVar18 = (undefined1 *)0x1da8;
      uVar7 = GPixF();
      *(undefined1 *)CONCAT22(param_1,puVar18) = uVar7;
      puVar18 = (undefined1 *)0x1da8;
      iVar8 = -0x15aa;
      uVar7 = GPixF();
      *(undefined1 *)CONCAT22(param_1->_shortbuf + param_3 + -0x28,puVar18) = uVar7;
    }
    pFVar9 = param_1;
    while (iVar8 = param_2, (int)pFVar9 <= (int)(param_1->_shortbuf + param_3 + -0x28)) {
      SPixF();
      iVar8 = 0x1da8;
      SPixF();
      pFVar9 = (FILE *)(iVar8 + 1);
    }
    while (pFVar9 = (FILE *)(param_2 + param_4 + -2), iVar8 + 1 <= (int)pFVar9) {
      SPixF();
      iVar8 = 0x1da8;
      SPixF();
    }
    return pFVar9;
  case 8:
    do {
      iVar10 = CONCAT11((char)((uint)in_CX >> 8),param_1._0_1_);
      do {
        while( true ) {
          iVar15 = iVar10;
          out(uVar14,(byte)iVar8);
          puVar2 = unaff_DI;
          unaff_DI = unaff_DI + 1;
          puVar1 = unaff_SI;
          unaff_SI = unaff_SI + 1;
          *puVar2 = *puVar1;
          bVar13 = (char)((uint)iVar8 >> 8) + 1;
          if ((bVar13 & 1) != 0) break;
          puVar17 = puVar17 + 1;
          iVar8 = CONCAT11(bVar13,*puVar17);
          iVar10 = iVar15 + -1;
          if (iVar15 + -1 == 0) goto LAB_1000_0403;
        }
        iVar8 = CONCAT11(bVar13,(byte)iVar8 >> 4);
        iVar10 = iVar15 + -1;
      } while (iVar15 + -1 != 0);
LAB_1000_0403:
      in_CX = iVar15 + -1;
      unaff_DI = unaff_DI + in_stack_00000000;
      unaff_SI = unaff_SI + in_stack_00000000;
      in_stack_00000002 = in_stack_00000002 + -1;
      if (in_stack_00000002 == '\0') {
        out(0x3ce,(FILE *)CONCAT11(unaff_BP,5));
        return (FILE *)CONCAT11(unaff_BP,5);
      }
    } while( true );
  case 9:
    if (1 < DAT_2729_37c9) {
      uStackY_14 = 2;
      uStackY_16 = 0x1000;
      uStackY_18 = 0x76d8;
      TBMove();
    }
    for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
      if (-1 < (int)((undefined2 *)&DAT_2729_26d3)[local_4 * 5]) {
        DrawTree();
      }
    }
    DrawExplosion();
    DrawComet();
    for (local_4 = 0; local_4 < 0x15; local_4 = local_4 + 1) {
      uStackY_14 = 0x7748;
      cVar6 = Inside();
      if (cVar6 != '\0') {
        DrawMan();
      }
      uStackY_14 = 0x7776;
      cVar6 = Inside();
      if (cVar6 != '\0') {
        DrawMan();
      }
    }
    for (local_4 = 0; local_4 < 0xfa; local_4 = local_4 + 1) {
      if (-1 < (int)((undefined2 *)&DAT_2729_279b)[local_4 * 7]) {
        DrawRock();
      }
    }
    for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
      if (-1 < *(int *)(local_4 * 0x13 + 0x35f9)) {
        DrawMonster();
      }
    }
    for (local_4 = 0; local_4 < 0xf; local_4 = local_4 + 1) {
      if (-1 < *(int *)((int)(undefined2 *)&DAT_2729_3658 + local_4 * 0x13)) {
        DrawWipf();
      }
    }
    if (-1 < CatS1) {
      DrawCat();
    }
    if (-1 < CatS2) {
      DrawCat();
    }
    if (-1 < CarS1) {
      DrawCar();
    }
    if (-1 < CarS2) {
      DrawCar();
    }
    DrawLightning();
    pFVar9 = (FILE *)CPageY();
    FPS = FPS + 1;
    return pFVar9;
  case 10:
    (puVar17 + (int)unaff_DI)[0x50c3] =
         (char)(CONCAT11(bVar19,(puVar17 + (int)unaff_DI)[0x50c3]) >> 1);
    *(long *)((int)alStackY_4e26 + (int)unaff_SI) = (long)in_ST0;
    if (CONCAT11((char)((ulong)lVar4 >> 8),bVar13 + 0x2e) == -1) {
      return (FILE *)0x0;
    }
    __first = uVar14;
    __last = uVar14;
    *(undefined2 *)0x0 = puVar17;
    *(undefined2 *)0x2 = uVar14;
    return (FILE *)0x4;
  case 0xb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  do {
    if ((FILE *)(param_1[3]._unused2 + 0x19) <= pFVar9) {
      return (FILE *)(param_1[3]._unused2 + 0x19);
    }
    piVar22 = (int *)0x0;
    uStackY_14 = 0xa80b;
    cVar6 = Inside();
    if (cVar6 == '\0') {
      piVar22 = (int *)0x0;
      uStackY_14 = 0xa829;
      cVar6 = Inside();
      if (cVar6 != '\0') goto LAB_1584_4ff3;
    }
    else {
LAB_1584_4ff3:
      piVar21 = (int *)0x2729;
      piVar20 = (int *)&Rocks;
      while (piVar20 < (int *)&Expln) {
        if ((piVar20[2] == 2) && (*piVar20 == *(int *)CONCAT22(iVar8,piVar21) + 2)) {
          iVar10 = piVar21[1] + 8;
          iVar15 = iVar10 >> 0xf;
          iVar16 = *(int *)(iVar15 + 2) >> 0xf;
          uStackY_14 = 0xa881;
          cVar6 = Inside();
          if ((cVar6 != '\0') && (*(int *)(iVar15 + 0x10) == -1)) {
            *(undefined2 *)(iVar15 + 0x10) = *(undefined2 *)(iVar16 + 0xc);
            *(undefined2 *)(iVar16 + 4) = 0xffff;
          }
        }
        piVar22 = (int *)0x0;
        piVar21 = (int *)0x1;
        iVar10 = 0;
        uStackY_14 = 0xa8c0;
        cVar6 = Inside();
        if (cVar6 != '\0') {
          piVar21 = (int *)(*(int *)CONCAT22(iVar8,piVar22) + 3);
          piVar22 = (int *)((int)piVar21 >> 0xf);
          iVar10 = *(int *)CONCAT22(iVar8,piVar22) + 1 >> 0xf;
          uStackY_14 = 0xa8ee;
          cVar6 = Inside();
          if (cVar6 != '\0') {
            piVar21 = (int *)(piVar22[1] + 6);
            piVar22 = (int *)((int)piVar21 >> 0xf);
            iVar10 = piVar22[1] >> 0xf;
            uStackY_14 = 0xa91e;
            cVar6 = Inside();
            if (cVar6 != '\0') {
              piVar22[5] = piVar22[5] + -5;
              if (piVar22[5] < 1) {
                piVar22[5] = 0;
              }
              if (piVar22[3] % 2 == 0) {
                piVar22[7] = -1;
              }
              else {
                piVar22[7] = 1;
              }
              piVar22[3] = 6;
              piVar22[4] = 0;
              piVar22[6] = 0;
              if (*(int *)(iVar10 + 0xc) != 2) {
                piVar22 = (int *)0x3;
                piVar21 = (int *)0x1d32;
                iVar10 = -0x566f;
                plVar11 = random((long *)0x3);
                STP = (int)plVar11 + 7;
              }
            }
          }
        }
        piVar20 = (int *)(iVar10 + 0xe);
      }
    }
    pFVar9 = (FILE *)((int)piVar22 + 0x13);
  } while( true );
}


// ==== 1584:1c48 DrawLightning

/* DrawLightning() */

void __cdecl16far DrawLightning(void)

{
  int local_4;
  
  LPage(CONCAT11(0x27,CPGE));
  for (local_4 = 1; local_4 <= Lgtn; local_4 = local_4 + 1) {
    if ((int)((undefined2 *)&DAT_2729_35a1)[local_4] < (int)((undefined2 *)&DAT_2729_35a3)[local_4])
    {
      DLine(((undefined2 *)&Lgtn)[local_4],((undefined2 *)&DAT_2729_35a1)[local_4] + 0x14,
            ((undefined2 *)&DAT_2729_3553)[local_4],((undefined2 *)&DAT_2729_35a3)[local_4] + 0x14,
            0x87);
    }
  }
  return;
}


// ==== 1584:1cc0 DrawExplosion

/* WARNING: Control flow encountered bad instruction data */
/* DrawExplosion() */

void __cdecl16far DrawExplosion(void)

{
  code *pcVar1;
  int iVar2;
  undefined2 extraout_DX;
  undefined2 unaff_BP;
  undefined2 uVar3;
  bool bVar4;
  char cVar5;
  char cVar6;
  undefined1 uStack0000;
  int in_stack_0000ffee;
  int iVar7;
  undefined2 uVar8;
  double *in_stack_0000fff2;
  undefined1 auStack_a [4];
  undefined4 in_stack_0000fffa;
  uint6 uVar9;
  
  if (0x7fff < Expln) {
    return;
  }
  uVar9 = CONCAT24(unaff_BP,in_stack_0000fffa) & 0xffff0000ffff;
  pcVar1 = (code *)swi(0x3b);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x39);
  (*pcVar1)();
  uVar3 = 0x1584;
  do {
    iVar7 = in_stack_0000ffee;
    FUN_1584_5ab8();
    in_stack_0000ffee = 30000;
    cos(in_stack_0000fff2,(double)CONCAT26(_uStack0000,uVar9));
    cVar6 = SCARRY2((int)(auStack_a + -4),8);
    cVar5 = (int)(auStack_a + 4) < 0;
    bVar4 = &uStack0000 == (undefined1 *)0x6;
    pcVar1 = (code *)swi(0x37);
    uVar8 = uVar3;
    (*pcVar1)();
    uVar3 = 0x1000;
  } while (bVar4 || cVar6 != cVar5);
  iVar2 = (Expln - (int)(uVar9 >> 0x10)) + 2;
  BoundBy(iVar2,iVar2 >> 0xf,0,0,0xf,0,in_stack_0000ffee,uVar8);
  pcVar1 = (code *)swi(0x37);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x37);
  (*pcVar1)();
  out(*(undefined1 *)(iVar7 + 1),extraout_DX);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 1584:1dd9 DrawScr

/* DrawScr() */

void __cdecl16far DrawScr(void)

{
  char cVar1;
  undefined2 *local_c;
  undefined2 *local_8;
  int local_4;
  
  CPage(3,CONCAT11(0x27,CPGE));
  LPage(CONCAT11(0x27,CPGE));
  DrawPXS();
  if (1 < DAT_2729_37c8) {
    TBMove(2,(FPhase / 2) * -8 + 0x54,(uint)DAT_2729_3796 * 10,CONCAT11(0x27,CPGE),0xc,DAT_2729_37a4
           ,8,10);
  }
  if (1 < DAT_2729_37c9) {
    TBMove(2,((FPhase / 2 + 2) % 4) * -8 + 0x54,(uint)DAT_2729_3797 * 10,CONCAT11(0x27,CPGE),0x138,
           DAT_2729_37a6,8,10);
  }
  for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
    if (-1 < (int)((undefined2 *)&DAT_2729_26d3)[local_4 * 5]) {
      DrawTree((undefined2 *)&Trees + local_4 * 5,0x2729);
    }
  }
  DrawExplosion();
  DrawComet();
  local_8 = (undefined2 *)&Men1;
  local_c = (undefined2 *)&Men2;
  for (local_4 = 0; local_4 < 0x15; local_4 = local_4 + 1) {
    cVar1 = Inside(local_8[3],(int)local_8[3] >> 0xf,0,0,0xb,0);
    if (cVar1 != '\0') {
      DrawMan(local_8,0x2729,0);
    }
    cVar1 = Inside(local_c[3],(int)local_c[3] >> 0xf,0,0,0xb,0);
    if (cVar1 != '\0') {
      DrawMan(local_c,0x2729,1);
    }
    local_8 = (undefined2 *)((int)local_8 + 0x13);
    local_c = (undefined2 *)((int)local_c + 0x13);
  }
  for (local_4 = 0; local_4 < 0xfa; local_4 = local_4 + 1) {
    if (-1 < (int)((undefined2 *)&DAT_2729_279b)[local_4 * 7]) {
      DrawRock((undefined2 *)&Rocks + local_4 * 7,0x2729);
    }
  }
  for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
    if (-1 < *(int *)(local_4 * 0x13 + 0x35f9)) {
      DrawMonster(local_4);
    }
  }
  for (local_4 = 0; local_4 < 0xf; local_4 = local_4 + 1) {
    if (-1 < *(int *)((int)(undefined2 *)&DAT_2729_3658 + local_4 * 0x13)) {
      DrawWipf(local_4);
    }
  }
  if (-1 < CatS1) {
    DrawCat(0,CatS1,0,DAT_2729_37a4 + 5);
  }
  if (-1 < CatS2) {
    DrawCat(1,CatS2,0x130,DAT_2729_37a6 + 5);
  }
  if (-1 < CarS1) {
    DrawCar(0,CarS1,DAT_2729_37a4);
  }
  if (-1 < CarS2) {
    DrawCar(1,CarS2,DAT_2729_37a6);
  }
  DrawLightning();
  CPageY(3,0,CONCAT11(0x27,CPGE),0,0x14);
  FPS = FPS + 1;
  return;
}


// ==== 1584:207f ReleaseWater

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ReleaseWater(int, int) */

long * __cdecl16far ReleaseWater(long *param_1)

{
  int *piVar1;
  char cVar2;
  byte bVar3;
  long *in_AX;
  long *plVar4;
  int in_DX;
  int *piVar5;
  int *piVar6;
  undefined1 *puVar7;
  long *unaff_BP;
  long *plVar8;
  long *plVar9;
  int unaff_SI;
  undefined2 uVar10;
  int *piVar11;
  int unaff_SS;
  undefined1 local_10c [250];
  undefined2 uStack_12;
  code *pcStack_10;
  int *piStack_e;
  int iVar12;
  long *local_a;
  uint local_8;
  int *local_6;
  
  if (((-1 < (int)(long *)param_1) && ((int)(long *)param_1 < 0x140)) && (-1 < (long)param_1)) {
    local_8 = 0x1584;
    local_a = (long *)0x78ed;
    bVar3 = GPixA();
    in_AX = (long *)(bVar3 - 0x7e);
    if (in_AX < (long *)0x9) {
      piVar5 = (int *)0x1000;
      cVar2 = (char)((uint)in_DX >> 8);
      plVar8 = (long *)(local_10c + 0x10a);
      plVar9 = (long *)(local_10c + 0x10a);
      plVar4 = (long *)param_1;
      switch(in_AX) {
      case (long *)0x0:
        plVar8 = in_AX;
      case (long *)0x2:
        plVar9 = plVar8;
      case (long *)0x4:
        *(char *)(unaff_SI + 0x13) = *(char *)(unaff_SI + 0x13) + cVar2;
        if (DAT_2729_2550 != caphas2) {
          caphas2 = DAT_2729_2550;
          *(undefined1 *)((int)plVar9 - 5) = 1;
        }
        return (long *)CONCAT11((char)((uint)DAT_2729_2550 >> 8),*(undefined1 *)((int)plVar9 - 5));
      default:
        if (((char)in_AX != '\0') && (in_AX = random((long *)0x96), in_AX == (long *)0x0)) {
          GPixA();
          bVar3 = Inside();
          in_AX = (long *)(uint)bVar3;
          if (in_AX == (long *)0x0) {
            iRam0002a891 = iRam0002a889 * -2 + 1;
            uRam0002a88f = 0xfff9;
            iRam0002a889 = 6;
            in_AX = (long *)0x0;
            uRam0002a88b = 0;
            STP = 0xb;
          }
        }
        return in_AX;
      case (long *)0x5:
        do {
          _local_6 = (int *)CONCAT22(piVar5,(int *)0xb057);
          plVar4 = random(unaff_BP);
          *(undefined2 *)0xb05b = plVar4;
          piVar6 = piVar5;
          while( true ) {
            while( true ) {
              while( true ) {
                piVar11 = piVar6;
                if (CarS1 == 0xf) {
                  iVar12 = DAT_2729_37a4 + 0x13;
                  piVar5 = (int *)(DAT_2729_37a4 + 10 >> 0xf);
                  _local_6 = (int *)CONCAT22(iVar12,piVar5);
                  piVar11 = (int *)0x1d32;
                  pcStack_10 = (code *)0xb162;
                  piStack_e = piVar6;
                  cVar2 = Inside();
                  if ((cVar2 != '\0') && (*_local_6 < 9)) {
                    piVar5[3] = -1;
                    DAT_2729_37a0 = DAT_2729_37a0 + 1;
                    CarS1 = CarS1 + 1;
                    STP = 0xd;
                  }
                }
                piVar5 = piVar11;
                if (CarS2 == 0xf) {
                  iVar12 = DAT_2729_37a6 + 0x13;
                  piVar6 = (int *)(DAT_2729_37a6 + 10 >> 0xf);
                  _local_6 = (int *)CONCAT22(iVar12,piVar6);
                  piVar5 = (int *)0x1d32;
                  pcStack_10 = (code *)0xb1b4;
                  piStack_e = piVar11;
                  cVar2 = Inside();
                  if ((cVar2 != '\0') && (0x12e < *_local_6)) {
                    piVar6[3] = -1;
                    DAT_2729_37a2 = DAT_2729_37a2 + 1;
                    CarS2 = CarS2 + 1;
                    STP = 0xd;
                  }
                }
                plVar4 = (long *)(uint)Tick3;
                if (plVar4 == (long *)0x0) {
                  _local_6 = (int *)CONCAT22((int *)_local_6,piVar5);
                  plVar4 = (long *)CheckWipf();
                }
                DAT_2729_37c0 = DAT_2729_37c0 + 1;
                do {
                  do {
                    piVar11 = local_6;
                    piVar6 = (int *)((int)local_6 + 0x13);
                    puVar7 = (undefined1 *)((ulong)_local_6 >> 0x10);
                    _local_6 = (int *)CONCAT22(puVar7,piVar6);
                    if ((int *)0x376e < piVar6) {
                      return plVar4;
                    }
                  } while (0x7fff < *(uint *)((int)piVar11 + 0x19));
                  _local_6 = (int *)0x0;
                  plVar4 = (long *)MoveMan();
                } while (10 < iRam00000006);
                if (iRam00000004 != _LAB_0000_0000) break;
                _local_6 = (int *)0x80000;
                piVar6 = (int *)0x1d32;
                pcStack_10 = (code *)Wait;
                piStack_e = piVar5;
                cVar2 = Inside();
                if (cVar2 == '\0') {
                  if (iRam00000090 < 1) {
                    _local_6 = (int *)0x1d32afbb;
                    plVar4 = random((long *)0x28);
                    iRam000282eb = (int)plVar4 + 0x1e;
                    if (Tick3 == 0) {
                      STP = 0xc;
                    }
                  }
                  uVar10 = (undefined2)((ulong)_local_6 >> 0x10);
                  piVar5 = (int *)_local_6;
                  piVar5[4] = piVar5[4] + 1;
                  if (7 < piVar5[4]) {
                    piVar5[4] = 0;
                  }
                  piVar5[8] = piVar5[8] + -1;
                  if (piVar5[8] < 1) {
                    _local_6 = (int *)0x1d32b00d;
                    plRam00028331 = random((long *)0x138);
                  }
                }
                else {
                  _local_6 = (int *)0x1d32af9d;
                  plRam000282c1 = random((long *)0x138);
                }
              }
              piVar6 = piVar5;
              if (_LAB_0000_0000 == 0) break;
              if (iRam00000006 < 2) {
                _local_6 = (int *)CONCAT22(piVar5,(int *)0xb083);
                plVar4 = random(DAT_2729_4b90);
                if (plVar4 == (long *)0x0) {
                  _local_6 = (int *)0x860000;
                  pcStack_10 = (code *)0xb0b0;
                  piStack_e = piVar5;
                  GPixA();
                  piStack_e = (int *)0x1000;
                  pcStack_10 = (code *)0xb0bd;
                  cVar2 = Inside();
                  piVar6 = (int *)0x1d32;
                  if (cVar2 == '\0') {
                    iRam0000086e = iRam00000866 * -2 + 1;
                    uRam0000086c = 0xfffe;
                    _local_6 = (int *)0x940000;
                    piStack_e = (int *)0x1d32;
                    pcStack_10 = (code *)0xb108;
                    GPixA();
                    piStack_e = (int *)0x1000;
                    pcStack_10 = (code *)0xb115;
                    cVar2 = Inside();
                    if (cVar2 != '\0') {
                      uRam0000094c = 0xfff9;
                    }
                    uRam00000946 = 6;
                    uRam00000948 = 0;
                    piVar6 = (int *)0x1d32;
                  }
                }
              }
            }
            plVar4 = random((long *)0x2);
            if (plVar4 == (long *)0x0) break;
            _local_6 = (int *)CONCAT22(piVar5,(int *)0xb03d);
            plVar4 = random((long *)0x2);
            *(int *)0xb041 = (int)plVar4 * 0x137;
          }
          unaff_BP = (long *)0x138;
        } while( true );
      case (long *)0x6:
        piVar1 = (int *)((int)in_AX * 2 + unaff_SI + -0x81);
        *piVar1 = *piVar1 + 1;
        *(char *)(unaff_SI + 6) = *(char *)(unaff_SI + 6) + cVar2;
        return (long *)CONCAT11((char)((uint)in_AX >> 8),(char)((uint)(param_1._2_2_ + 0x14) >> 8));
      case (long *)0x7:
        do {
          plVar8 = local_a;
          if (in_AX == (long *)0x0) {
            local_a = (long *)0x13f;
            plVar8 = plVar4;
          }
          else {
            local_8 = 0x1000;
            local_a = (long *)0x6dfe;
            cVar2 = PXSPixFree();
            if (cVar2 != '\0') {
              local_a = (long *)0x13f;
            }
          }
          do {
            if ((local_8 < 2) && (0x13d < local_a)) {
              plVar4 = (long *)PXSPixFree();
              if ((char)plVar4 != '\0') {
                *(int *)((int)(long *)param_1 + 1) = (int)plVar8;
                *(int *)((int)(long *)param_1 + 3) = (int)plVar8;
                plVar4 = plVar8;
              }
              return plVar4;
            }
            if (1 < local_8) {
              plVar8 = (long *)(local_8 - 1);
              local_a = (long *)0x6d9d;
              cVar2 = PXSPixFree();
              if (cVar2 == '\0') {
                local_8 = 0;
              }
              else {
                plVar8 = (long *)0x1000;
                local_8 = 0x1000;
                local_a = (long *)0x6db8;
                cVar2 = PXSPixFree();
                if (cVar2 != '\0') {
                  plVar8 = (long *)0x1000;
                  local_8 = 0;
                }
              }
            }
          } while (0x13d < local_a);
          plVar4 = (long *)((int)local_a + 1);
          local_8 = 0x1000;
          local_a = (long *)0x6de3;
          bVar3 = PXSPixFree();
          in_AX = (long *)(uint)bVar3;
        } while( true );
      case (long *)0x8:
        goto switchD_1000_7901_caseD_8;
      }
    }
  }
  return in_AX;
switchD_1000_7901_caseD_8:
  puVar7 = (undefined1 *)((int)in_AX + in_DX + 0xe);
  iVar12 = 0x1000;
  piStack_e = (int *)0xff3b;
  DBox();
  if ((int)(puVar7 + *(int *)((int)(long *)param_1 * 0x123 + 0x77c5)) <
      *(int *)((int)(long *)param_1 * 0x123 + 0x77c3)) {
    piStack_e = (int *)0xff93;
    SCopy();
    puVar7 = (undefined1 *)0xffff;
    piStack_e = (int *)local_10c;
    pcStack_10 = (code *)0x1d32;
    uStack_12 = 0xfff8;
    SOut();
    iVar12 = unaff_SS;
  }
  if ((int)(puVar7 + 1) < iVar12) {
    plVar4 = (long *)FUN_2729_8c4d();
    return plVar4;
  }
  iVar12 = 0x1da8;
  piStack_e = (int *)0x44;
  plVar4 = (long *)DBox();
  if (0 < *(int *)((int)(long *)param_1 * 0x123 + 0x77c3)) {
    iVar12 = (iVar12 * iVar12 * 6) / *(int *)((int)(long *)param_1 * 0x123 + 0x77c3);
    piStack_e = (int *)(iVar12 - (iVar12 << 4) / *(int *)((int)(long *)param_1 * 0x123 + 0x77c3));
    pcStack_10 = (code *)0x1da8;
    uStack_12 = 0xa1;
    BoundBy();
    piStack_e = (int *)0x11d;
    plVar4 = (long *)DBox();
  }
  return plVar4;
}


// ==== 1584:2244 DigFree

/* DigFree(int, int, int) */

void DigFree(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x3b);
  (*pcVar1)();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ==== 1584:23ef MeltFree

/* MeltFree(int, int, int) */

void __cdecl16far MeltFree(undefined2 param_1,undefined2 param_2,int param_3)

{
  code *pcVar1;
  
  if (param_3 <= -param_3) {
    return;
  }
  pcVar1 = (code *)swi(0x3b);
  (*pcVar1)();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ==== 1584:24d8 MoveMan

/* WARNING: Instruction at (ram,0x00010202) overlaps instruction at (ram,0x00010201)
    */
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* MoveMan(MANTYPE*, unsigned char, unsigned char) */

int * __cdecl16far
MoveMan(int *param_1,char *param_2,int param_3,int param_4,uint param_5,uint param_6,char param_7)

{
  undefined1 *puVar1;
  char *pcVar2;
  int *piVar3;
  byte bVar4;
  code *pcVar5;
  byte bVar6;
  char cVar7;
  int *piVar8;
  int *piVar9;
  long *plVar10;
  undefined1 *puVar11;
  uint *puVar12;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  uint uVar13;
  int iVar14;
  int iVar15;
  uint in_CX;
  undefined2 extraout_DX;
  undefined2 extraout_DX_00;
  undefined2 extraout_DX_01;
  uint *in_DX;
  int *piVar16;
  uint *puVar17;
  undefined1 *puVar18;
  char *pcVar19;
  uint *unaff_SI;
  undefined1 *puVar20;
  char *pcVar21;
  uint *unaff_DI;
  undefined2 uVar22;
  int unaff_SS;
  bool bVar23;
  byte in_AF;
  uint auStackY_7ffe [16372];
  uint uStackY_10;
  uint *puStack_6;
  undefined2 uStack_4;
  
  puStack_6 = (uint *)CONCAT22(uStack_4,unaff_SI);
  piVar9 = (int *)LPage();
  piVar16 = (int *)param_1;
  iVar14 = (int)((ulong)param_1 >> 0x10);
  if (Tick2 != '\0') {
    GPixA();
    in_DX = (uint *)0x0;
    piVar9 = (int *)Inside();
    if ((char)piVar9 != '\0') {
      *(char *)(piVar16 + 9) = '\0';
    }
  }
  if ((char)piVar16[9] != '\0') {
    if (Tick3 == 0) {
      piVar16[5] = piVar16[5] + -1;
    }
    random((long *)0x14);
    in_DX = (uint *)(*param_1 + (uint)Tick3 + 2);
    piVar9 = (int *)PXSOut();
  }
  if ((piVar16[5] < 1) && (piVar16[5] = 0, piVar16[3] != 6)) {
    piVar16[3] = 0xb;
  }
  uVar13 = piVar16[3];
  if (0xc < uVar13) {
    return piVar9;
  }
  puVar17 = (uint *)(uVar13 * 2);
  bVar6 = (byte)piVar9;
  pcVar19 = (char *)param_2;
  piVar8 = (int *)((ulong)param_2 >> 0x10);
  switch(uVar13) {
  case 0:
    *(uint *)((int)register0x00000010 + 0x22c + (int)unaff_DI) =
         *(uint *)((int)register0x00000010 + 0x22c + (int)unaff_DI) & in_CX;
    *(char *)((int)register0x00000010 + 0x2c1c + (int)unaff_DI) =
         *(char *)((int)register0x00000010 + 0x2c1c + (int)unaff_DI) + (char)in_CX;
    piRam00027305 = (int *)CONCAT22(puVar17,(int *)piRam00027305);
    iRam0002730b = iVar14;
    puRam00027321 = auStackY_7ffe + 0x3ffe;
    FUN_1000_017a();
    uVar22 = (undefined2)((ulong)piRam00027305 >> 0x10);
    piVar8 = (int *)piRam00027305;
    uVar13 = 0x7fff;
    piVar16 = piVar8;
    piVar9 = piVar8;
LAB_1000_0034:
    do {
      if (uVar13 != 0) {
        uVar13 = uVar13 - 1;
        piVar3 = piVar9;
        piVar9 = (int *)((int)piVar9 + 1);
        if ((char)piRam00027305 != (char)*piVar3) goto LAB_1000_0034;
      }
      if (uVar13 == 0) goto LAB_1000_007b;
      piVar16 = (int *)((int)piVar16 + 1);
    } while ((char)*piVar9 != (char)piRam00027305);
    piRam00027305 = (int *)CONCAT22(uVar22,(int *)-(uVar13 | 0x8000));
    uRam00027309 = (int)piVar16 * 4 + 0x10U & 0xfff0;
    if (_stklen < 0x200) {
      _stklen = (undefined1 *)0x200;
    }
    bVar6 = 4;
    uVar13 = ((uint)_stklen >> 4) + 1;
    if ((uint)((int)auStackY_7ffe + (0x7ffc - unaff_SS)) < uVar13) {
LAB_1000_007b:
      abort();
      return piVar8;
    }
    iRam00027319 = uVar13 + unaff_SS;
    pcVar5 = (code *)swi(0x21);
    iRam0002731d = iRam00027319;
    (*pcVar5)();
    uVar22 = uRam00010260;
    puVar20 = (undefined1 *)((int)unaff_SI << (bVar6 & 0x1f));
    puVar11 = (undefined1 *)0x8d36;
    _stklen = puVar20;
    for (iVar14 = 0x9e; iVar14 != 0; iVar14 = iVar14 + -1) {
      puVar1 = puVar11;
      puVar11 = puVar11 + 1;
      *puVar1 = 0;
    }
    if (((0x14 < _nfile) && (bVar23 = bRam0002730d < 3, !bVar23)) &&
       ((3 < bRam0002730d || (bVar23 = _osminor < 0x1e, !bVar23)))) {
      pcVar5 = (code *)swi(0x21);
      piVar9 = (int *)(*pcVar5)();
      if (!bVar23) {
        pcVar5 = (code *)swi(0x21);
        piVar9 = (int *)(*pcVar5)();
        if (!bVar23) {
          pcVar5 = (code *)swi(0x21);
          piVar9 = (int *)(*pcVar5)();
          if (!bVar23) {
            puRam00027321 = (uint *)((int)piVar9 + 1);
            pcVar5 = (code *)swi(0x21);
            piVar9 = (int *)(*pcVar5)();
            if (!bVar23) {
              pcVar5 = (code *)swi(0x21);
              piVar9 = (int *)(*pcVar5)();
              if (!bVar23) goto LAB_1000_0109;
            }
          }
        }
      }
      abort();
      return piVar9;
    }
LAB_1000_0109:
    pcVar5 = (code *)swi(0x1a);
    cVar7 = (*pcVar5)();
    if (cVar7 != '\0') {
      DAT_0000_0470 = 1;
    }
    uRam00027311 = extraout_DX_00;
    iRam00027313 = iVar14;
    *(undefined2 *)(puVar20 + -2) = 0x135;
    FUN_1000_01ea();
    *(undefined2 *)(puVar20 + -2) = _LAB_2729_0072_1;
    *(undefined2 *)(puVar20 + -4) = __C0environ;
    *(undefined2 *)(puVar20 + -6) = _LAB_2729_006e_1;
    *(undefined2 *)(puVar20 + -8) = __C0argv;
    *(undefined2 *)(puVar20 + -10) = __C0argc;
    *(undefined2 *)(puVar20 + -0xc) = 0x1000;
    puVar18 = puVar20 + -0xe;
    *(undefined2 *)(puVar20 + -0xe) = 0x14e;
    uVar22 = func_0x0002727f();
    *(undefined2 *)(puVar18 + -2) = uVar22;
    *(undefined2 *)(puVar18 + -4) = 0x271b;
    *(undefined2 *)(puVar18 + -6) = 0x154;
    exit(*(int *)(puVar18 + -2));
    *(undefined2 *)(puVar18 + -4) = 0x8cfa;
    *(undefined2 *)(puVar18 + -6) = 0x8d2a;
    *(undefined2 *)(puVar18 + -8) = 0x164;
    piVar9 = (int *)FUN_1000_01ea();
    return piVar9;
  case 2:
  case 6:
    do {
      MoveMan();
      if ((*(int *)((int)(undefined2 *)&DAT_2729_23b7 + uStack_4 * 0x13) != 0xb) && (uStack_4 != 0))
      {
        puStack_6 = (uint *)CONCAT22(uStack_4,(uint *)((int)puVar12 + 1));
      }
      do {
        iVar14 = uStack_4 + 1;
        puStack_6 = (uint *)CONCAT22(iVar14,puVar12);
        if (0x14 < iVar14) {
          if (Tick3 == 0) {
            if (puVar12 != DAT_2729_379c) {
              piVar9 = (int *)0x100;
              DAT_2729_379c = puVar12;
            }
            if (DAT_2729_23bb != DAT_2729_3798) {
              DAT_2729_3798 = DAT_2729_23bb;
              piVar9 = (int *)0x100;
            }
            if ((DAT_2729_4b95 != '\0') && (DAT_2729_23c1 != caphas1)) {
              caphas1 = DAT_2729_23c1;
              piVar9 = (int *)0x100;
            }
          }
          puVar12 = (uint *)0x0;
          for (uStack_4 = 0; bVar6 = (byte)((uint)piVar9 >> 8), (int)uStack_4 < 0x15;
              uStack_4 = uStack_4 + 1) {
            if (-1 < *(int *)((int)(undefined2 *)&DAT_2729_2546 + uStack_4 * 0x13)) {
              puVar12 = (uint *)0x2729;
              uStack_4 = 2;
              piVar9 = (int *)0x2566;
              MoveMan();
              if ((*(int *)((int)(undefined2 *)&DAT_2729_2546 + uStack_4 * 0x13) != 0xb) &&
                 (uStack_4 != 0)) {
                puVar12 = (uint *)0x272a;
              }
            }
          }
          if (Tick3 == 0) {
            if (puVar12 != (uint *)DAT_2729_379e) {
              bVar6 = 1;
              DAT_2729_379e = (int)puVar12;
            }
            if (DAT_2729_254a != DAT_2729_379a) {
              DAT_2729_379a = DAT_2729_254a;
              bVar6 = 1;
            }
            if ((DAT_2729_4b95 != '\0') && (DAT_2729_2550 != caphas2)) {
              caphas2 = DAT_2729_2550;
              bVar6 = 1;
            }
          }
          return (int *)(uint)bVar6;
        }
      } while (*(int *)((int)(undefined2 *)&DAT_2729_23b7 + iVar14 * 0x13) < 0);
      piVar9 = (int *)0x23c4;
      puStack_6 = (uint *)0x12729;
    } while( true );
  case 3:
    cVar7 = '\x02';
    if (((uint)piVar9 & 0x4000) == 0) {
      cVar7 = '\x03';
    }
    iRam0002f950 = (int)cVar7;
    *"rland C++ - Copyright 1991 Borland Intl." = cVar7;
    piVar9 = (int *)0x2729;
    iVar14 = 10;
    do {
      pcVar5 = (code *)swi(0x21);
      (*pcVar5)();
      iVar14 = iVar14 + -1;
    } while (iVar14 != 0);
    pcVar5 = (code *)swi(0x21);
    (*pcVar5)();
    pcVar5 = (code *)swi(0x21);
    (*pcVar5)();
    piVar16 = piVar9;
    if ((*(int *)0x86c0 != 0) &&
       (CONCAT11((char)*(undefined2 *)0x7d,(char)((uint)*(undefined2 *)0x7d >> 8)) == 0x1403)) {
      pcVar5 = (code *)swi(0x21);
      (*pcVar5)();
      piVar16 = (int *)0x1000;
    }
    while( true ) {
      pcVar5 = (code *)swi(0x37);
      piVar8 = (int *)(*pcVar5)();
      if (iVar14 != 0) {
        *(undefined2 *)&LAB_2729_0020 = 0;
        *(undefined2 *)0x22 = 0;
        uStackY_10 = *(uint *)0x86d4;
        if (2 < *(int *)0x86c0) {
          uStackY_10 = uStackY_10 | 2;
        }
        pcVar5 = (code *)swi(0x35);
        (*pcVar5)();
        out((char)*unaff_SI,extraout_DX_01);
        *(uint *)0x2 = *(uint *)0x2 & uStackY_10;
        return (int *)0x0;
      }
      *piVar9 = *piVar9 - (int)&uStack_4;
      if (*(int *)0x86c0 < 0) break;
      pcVar5 = (code *)swi(0x37);
      (*pcVar5)();
      if (iVar14 != 0) {
        iVar14 = 0xb;
        do {
          pcVar5 = (code *)swi(0x21);
          (*pcVar5)();
          iVar14 = iVar14 + -1;
        } while (iVar14 != 0);
        pcVar5 = (code *)swi(0x21);
        (*pcVar5)();
        pcVar5 = (code *)swi(0x21);
        piVar9 = (int *)(*pcVar5)();
        return piVar9;
      }
      iVar14 = 0;
      piVar16 = piVar8;
    }
    return piVar8;
  case 4:
    do {
      if ((((ulong)puStack_6 & 1) == 0) && (-1 < param_3)) {
        SPixF();
      }
      puStack_6 = (uint *)CONCAT22(uStack_4 >> 1,
                                   (uint *)(CONCAT12(((ulong)puStack_6 & 0x10000) != 0,puVar12) >> 1
                                           ));
      unaff_DI = (uint *)((int)unaff_DI + 1);
      while (2 < (int)unaff_DI) {
        unaff_SI = (uint *)((int)unaff_SI + 1);
        if (4 < (int)unaff_SI) {
          if (-1 < param_3) {
            DFrame();
          }
          return (int *)0x1;
        }
        puVar11 = (undefined1 *)(((byte)param_1 / 10) * 5 + (int)unaff_SI);
        uVar22 = ((undefined2 *)&DAT_2729_5e5c)[(int)puVar11 * 2];
        puStack_6 = (uint *)CONCAT22(uVar22,((undefined2 *)&FnBas)[(int)puVar11 * 2]);
        puVar12 = (uint *)LXURSH_();
        puStack_6 = (uint *)CONCAT22(uVar22,puVar12);
        unaff_DI = (uint *)0x0;
      }
      if (((ulong)puStack_6 & 1) != 0) {
        SPixF();
      }
    } while( true );
  case 7:
    in_AF = 9 < (bVar6 & 0xf) | in_AF;
    piVar9 = (int *)(CONCAT11((char)((uint)piVar9 >> 8) - in_AF,bVar6 + in_AF * -6) & 0xff0f);
    do {
      bVar6 = (byte)((uint)piVar9 >> 8);
      if (unaff_SI == (uint *)0x8cfa) {
        bVar4 = *(byte *)((int)puVar17 + 1);
        bVar23 = bVar4 < bVar6;
      }
      else {
        bVar4 = *(byte *)((int)puVar17 + 1);
        bVar23 = bVar6 < bVar4;
      }
      if (bVar23 || bVar6 == bVar4) {
        piVar9 = (int *)CONCAT11(*(undefined1 *)((int)puVar17 + 1),(char)piVar9);
        in_DX = puVar17;
      }
      do {
        puVar17 = puVar17 + 3;
        while (puVar17 == unaff_DI) {
          if (in_DX == unaff_DI) {
            return piVar9;
          }
          uVar13 = *in_DX;
          *(undefined1 *)in_DX = 0xff;
          if ((char)uVar13 == '\0') {
            bVar6 = (*(code *)in_DX[1])();
          }
          else {
            bVar6 = (*(code *)in_DX[1])();
          }
          if (unaff_SI == (uint *)0x8cfa) {
            piVar9 = (int *)CONCAT11(0xff,bVar6);
          }
          else {
            piVar9 = (int *)(uint)bVar6;
          }
          in_DX = unaff_DI;
          puVar17 = unaff_SI;
        }
      } while ((char)*puVar17 == -1);
    } while( true );
  case 8:
    out(0xa0,0x20);
    out(0x20,0x20);
    pcVar5 = (code *)swi(2);
    piVar9 = (int *)(*pcVar5)();
    return piVar9;
  case 9:
    *puVar17 = *puVar17 & (uint)puVar17;
    return piVar9;
  case 10:
    out(0x7c,bVar6);
    piVar9 = piVar16;
    while ((int)piVar9 <= (int)((char *)((int)piVar16 + (int)pcVar19) + -1)) {
      SPixF();
      puStack_6 = (uint *)CONCAT22(uStack_4,(undefined1 *)((int)puVar12 + 1));
      iVar15 = CONCAT11(extraout_AH,*(undefined1 *)puStack_6);
      SPixF();
      puStack_6 = (uint *)CONCAT22(uStack_4,(uint *)((int)puVar12 + 1));
      piVar9 = (int *)(iVar15 + 1);
    }
  case 1:
    iVar15 = iVar14;
    while (piVar9 = (int *)((int)piVar8 + iVar14 + -2), iVar15 + 1 <= (int)piVar9) {
      SPixF();
      puStack_6 = (uint *)CONCAT22(uStack_4,(undefined1 *)((int)puVar12 + 1));
      iVar15 = CONCAT11(extraout_AH_00,*(undefined1 *)puStack_6);
      SPixF();
      puStack_6 = (uint *)CONCAT22(uStack_4,(uint *)((int)puVar12 + 1));
    }
    return piVar9;
  case 0xb:
    iVar15 = iVar14;
    while( true ) {
      *(undefined1 *)(puVar17 + 9) = 0;
      puVar17 = (uint *)((int)puVar12 + 0x13);
      puStack_6 = (uint *)CONCAT22(uStack_4,puVar17);
      if ((uint *)((int)piVar16 + (int)pcVar19 * 0x13) <= puVar17) break;
      plVar10 = random((long *)(param_4 - param_3));
      *puStack_6 = param_3 + (int)plVar10;
      uVar22 = (undefined2)((ulong)puStack_6 >> 0x10);
      ((uint *)puStack_6)[1] = param_5;
      ((uint *)puStack_6)[2] = *puStack_6;
      plVar10 = random((long *)0x8);
      uVar22 = (undefined2)((ulong)puStack_6 >> 0x10);
      ((uint *)puStack_6)[4] = (uint)plVar10;
      ((uint *)puStack_6)[3] = param_6;
      plVar10 = random((long *)&DAT_2729_000a);
      iVar15 = (int)((ulong)puStack_6 >> 0x10);
      puVar17 = (uint *)puStack_6;
      puVar17[5] = (uint)(plVar10 + 0x14);
      puVar17[7] = 0;
      puVar17[6] = 0;
      if (param_7 == '\0') {
        puVar17[8] = 0xffff;
      }
      else {
        puVar17[8] = 0;
      }
    }
    piVar16[5] = (int)piVar8;
    return piVar8;
  case 0xc:
    iVar15 = param_3;
    pcVar21 = pcVar19;
    do {
      if (iVar15 == 0) break;
      iVar15 = iVar15 + -1;
      pcVar2 = pcVar21;
      pcVar21 = pcVar21 + 1;
    } while (*pcVar2 != '\0');
    piVar9 = piVar16;
    for (param_3 = param_3 - iVar15; param_3 != 0; param_3 = param_3 + -1) {
      piVar3 = piVar9;
      piVar9 = (int *)((int)piVar9 + 1);
      pcVar2 = pcVar19;
      pcVar19 = pcVar19 + 1;
      *(char *)piVar3 = *pcVar2;
    }
    for (; iVar15 != 0; iVar15 = iVar15 + -1) {
      piVar3 = piVar9;
      piVar9 = (int *)((int)piVar9 + 1);
      *(char *)piVar3 = '\0';
    }
    return piVar16;
  }
  if (puVar17 == (uint *)0x0) {
    piVar16[1] = piVar16[1] + piVar16[7];
  }
  cVar7 = Inside();
  if (cVar7 == '\0') {
LAB_1584_315d:
    piVar16[3] = piVar16[3] + -9;
    piVar16[4] = 0;
    piVar9 = (int *)*param_1;
    piVar16[2] = (int)piVar9;
  }
  else {
    GPixA();
    cVar7 = Inside();
    if (cVar7 == '\0') {
      GPixA();
      cVar7 = Inside();
      if (cVar7 == '\0') goto LAB_1584_315d;
    }
    if ((0x94 < piVar16[1]) && (0 < piVar16[7])) {
      piVar16[7] = 0;
    }
    GPixA();
    piVar9 = (int *)Inside();
    if ((char)piVar9 != '\0') {
      piVar16[3] = piVar16[3] + -2;
      piVar16[4] = 0;
      piVar16[6] = 200;
    }
  }
  return piVar9;
}


// ==== 1584:32cf MoveMen

/* MoveMen() */

bool __cdecl16far MoveMen(void)

{
  bool bVar1;
  bool local_7;
  int local_6;
  int local_4;
  
  local_7 = false;
  local_6 = 0;
  for (local_4 = 0; local_4 < 0x15; local_4 = local_4 + 1) {
    if (-1 < *(int *)((int)(undefined2 *)&DAT_2729_23b7 + local_4 * 0x13)) {
      MoveMan((int)(undefined2 *)&Men1 + local_4 * 0x13,0x2729,1,0);
      if ((*(int *)((int)(undefined2 *)&DAT_2729_23b7 + local_4 * 0x13) != 0xb) && (local_4 != 0)) {
        local_6 = local_6 + 1;
      }
    }
  }
  if (Tick3 == '\0') {
    bVar1 = local_6 != DAT_2729_379c;
    if (bVar1) {
      DAT_2729_379c = local_6;
    }
    local_7 = DAT_2729_23bb != DAT_2729_3798;
    if (local_7) {
      DAT_2729_3798 = DAT_2729_23bb;
    }
    local_7 = local_7 || bVar1;
    if ((DAT_2729_4b95 != '\0') && (DAT_2729_23c1 != caphas1)) {
      caphas1 = DAT_2729_23c1;
      local_7 = true;
    }
  }
  local_6 = 0;
  for (local_4 = 0; local_4 < 0x15; local_4 = local_4 + 1) {
    if (-1 < *(int *)((int)(undefined2 *)&DAT_2729_2546 + local_4 * 0x13)) {
      MoveMan((int)(undefined2 *)&Men2 + local_4 * 0x13,0x2729,2,0);
      if ((*(int *)((int)(undefined2 *)&DAT_2729_2546 + local_4 * 0x13) != 0xb) && (local_4 != 0)) {
        local_6 = local_6 + 1;
      }
    }
  }
  if (Tick3 == '\0') {
    if (local_6 != DAT_2729_379e) {
      DAT_2729_379e = local_6;
      local_7 = true;
    }
    if (DAT_2729_254a != DAT_2729_379a) {
      DAT_2729_379a = DAT_2729_254a;
      local_7 = true;
    }
    if ((DAT_2729_4b95 != '\0') && (DAT_2729_2550 != caphas2)) {
      caphas2 = DAT_2729_2550;
      local_7 = true;
    }
  }
  return local_7;
}


// ==== 1584:342c CheckMenHit

/* CheckMenHit(int, int, MANTYPE*, int) */

void __cdecl16far CheckMenHit(int param_1,int param_2,int *param_3,undefined2 param_4,int param_5)

{
  char cVar1;
  long *plVar2;
  undefined2 uVar3;
  undefined4 local_6;
  
  local_6 = (int *)CONCAT22(param_4,param_3);
  while ((int *)local_6 < (int *)((int)param_3 + 399)) {
    uVar3 = (undefined2)((ulong)local_6 >> 0x10);
    cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,10,0);
    if (((cVar1 != '\0') &&
        (cVar1 = Inside(*local_6,*local_6 >> 0xf,param_1 - param_5,param_1 - param_5 >> 0xf,
                        param_1 + param_5,param_1 + param_5 >> 0xf), cVar1 != '\0')) &&
       (cVar1 = Inside(((int *)local_6)[1],((int *)local_6)[1] >> 0xf,param_2 - param_5,
                       param_2 - param_5 >> 0xf,param_2 + param_5,param_2 + param_5 >> 0xf),
       cVar1 != '\0')) {
      ((int *)local_6)[5] = ((int *)local_6)[5] + -0xf;
      if (((int *)local_6)[3] % 2 == 0) {
        ((int *)local_6)[7] = -1;
      }
      if (((int *)local_6)[3] % 2 != 0) {
        ((int *)local_6)[7] = 1;
      }
      ((int *)local_6)[3] = 6;
      ((int *)local_6)[4] = 0;
      ((int *)local_6)[6] = 0;
      plVar2 = random((long *)0x3);
      STP = (int)plVar2 + 7;
    }
    local_6 = (int *)CONCAT22(uVar3,(int *)((int)(int *)local_6 + 0x13));
  }
  return;
}


// ==== 1584:352f CheckTreeHit

/* CheckTreeHit(int, int) */

void __cdecl16far CheckTreeHit(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  long *plVar3;
  int local_4;
  
  for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
    if (((((uint)((undefined2 *)&DAT_2729_26d3)[local_4 * 5] < 0x8000) &&
         (cVar1 = Inside(((undefined2 *)&DAT_2729_26d5)[local_4 * 5],
                         (int)((undefined2 *)&DAT_2729_26d5)[local_4 * 5] >> 0xf,0,0,1,0),
         cVar1 != '\0')) &&
        (iVar2 = ((undefined2 *)&Trees)[local_4 * 5] + 8,
        cVar1 = Inside(iVar2,iVar2 >> 0xf,param_1 + -10,param_1 + -10 >> 0xf,param_1 + 10,
                       param_1 + 10 >> 0xf), cVar1 != '\0')) &&
       (iVar2 = ((undefined2 *)&DAT_2729_26d1)[local_4 * 5] + 10,
       cVar1 = Inside(iVar2,iVar2 >> 0xf,param_2 + -10,param_2 + -10 >> 0xf,param_2 + 10,
                      param_2 + 10 >> 0xf), cVar1 != '\0')) {
      ((undefined2 *)&DAT_2729_26d5)[local_4 * 5] = 3;
      plVar3 = random((long *)0x32);
      ((undefined2 *)&DAT_2729_26d7)[local_4 * 5] = 300 - (int)plVar3;
    }
  }
  return;
}


// ==== 1584:361a Explode

/* Explode(int, int) */

void __cdecl16far Explode(int param_1,int param_2)

{
  long *plVar1;
  long *plVar2;
  int iVar3;
  int local_4;
  
  DigFree(0x1584,param_1,param_2,DBSP);
  for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
    plVar1 = random((long *)0x1e);
    plVar2 = random((long *)0x14);
    iVar3 = (int)plVar2 + param_2 + -10;
    plVar2 = random((long *)0x14);
    PXSOut(2,(int)plVar2 + param_1 + -10,iVar3,plVar1);
  }
  CheckMenHit(param_1,param_2,(undefined2 *)&Men1,0x2729,0xc);
  CheckMenHit(param_1,param_2,(undefined2 *)&Men2,0x2729,0xc);
  CheckTreeHit(param_1,param_2);
  Expln = 7;
  DAT_2729_3545 = param_1;
  DAT_2729_3547 = param_2;
  STP = 1;
  return;
}


// ==== 1584:36ce ZapNest

/* ZapNest(int, int, unsigned char) */

void __cdecl16far ZapNest(int param_1,int param_2,byte param_3)

{
  char cVar1;
  long *plVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  int local_4;
  
  for (local_4 = 0; local_4 < (int)((uint)param_3 * -0x32 + 0x4b); local_4 = local_4 + 1) {
    uVar7 = 0;
    uVar6 = 0x13f;
    uVar5 = 0;
    uVar4 = 0;
    plVar2 = random((long *)&LAB_2729_000b);
    iVar3 = (int)plVar2 + param_1 + -5;
    uVar4 = BoundBy(iVar3,iVar3 >> 0xf,uVar4,uVar5,uVar6,uVar7);
    uVar8 = 0;
    uVar7 = 0x9f;
    uVar6 = 0;
    uVar5 = 0;
    plVar2 = random((long *)&LAB_2729_000b);
    iVar3 = (int)plVar2 + param_2 + -5;
    uVar5 = BoundBy(iVar3,iVar3 >> 0xf,uVar5,uVar6,uVar7,uVar8);
    cVar1 = PXSPixFree(uVar4,uVar5);
    if (cVar1 != '\0') {
      plVar2 = random((long *)0xc8);
      PXSOut(5,uVar4,uVar5,plVar2 + 0x7d);
    }
  }
  STP = 0xe;
  return;
}


// ==== 1584:3784 MoveRocks
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00010c15) overlaps instruction at (ram,0x00010c14)

// ==== 1584:3e37 MoveLight
// decompile failed: Exception while decompiling 1584:3e37: ghidra.program.model.address.AddressOutOfBoundsException: Offset must be between 0x0 and 0x10ffef, got 0x27293551 instead!

// ==== 1584:438d MoveTrees

/* MoveTrees() */

void __cdecl16far MoveTrees(void)

{
  char cVar1;
  undefined1 uVar2;
  long *plVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  undefined4 local_6;
  
  local_6 = &Trees;
  while ((int *)local_6 < (int *)&Rocks) {
    uVar6 = (undefined2)((ulong)local_6 >> 0x10);
    if (((uint)((int *)local_6)[2] < 0x8000) &&
       (cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,3,0,5,0), cVar1 != '\0')) {
      LPage(3);
      if (Tick2 != '\0') {
        plVar3 = random((long *)0x3);
        ((int *)local_6)[3] = (int)plVar3 + 3;
      }
      ((int *)local_6)[4] = ((int *)local_6)[4] + -1;
      if (((int *)local_6)[4] % 0x14 == 0) {
        MeltFree(*local_6 + 8,((int *)local_6)[1] + 9,9);
      }
      if (((int *)local_6)[4] < 1) {
        ((int *)local_6)[3] = 2;
      }
      uVar2 = GPixA(*local_6 + 8,((int *)local_6)[1] + 0x20,0x85,0,0x86,0);
      cVar1 = Inside(uVar2,0);
      if (cVar1 != '\0') {
        ((int *)local_6)[3] = 2;
      }
      plVar3 = random((long *)0x28);
      iVar4 = (int)plVar3 + 0x1e;
      plVar3 = random((long *)0x6);
      iVar5 = (int)plVar3 + ((int *)local_6)[1] + 2;
      plVar3 = random((long *)&LAB_2729_000b);
      PXSOut(2,(int)plVar3 + *local_6 + 3,iVar5,iVar4);
    }
    local_6 = (int *)CONCAT22(uVar6,(int *)local_6 + 5);
  }
  return;
}


// ==== 1584:44cf MoveComet

/* MoveComet() */

void __cdecl16far MoveComet(void)

{
  undefined1 uVar1;
  char cVar2;
  long *plVar3;
  
  if (Comet < 0x8000) {
    LPage(3);
    uVar1 = GPixA((int)DAT_2729_354b + 2,DAT_2729_354d + 0x16,0x7e,0,0x84,0);
    cVar2 = Inside(uVar1,0);
    if (cVar2 != '\0') {
      Comet = Comet - 1;
      Explode((int)DAT_2729_354b + 2,DAT_2729_354d + 2);
      plVar3 = random((long *)0xc8);
      DAT_2729_354b = plVar3 + 0xf;
      DAT_2729_354d = -0xf;
      plVar3 = random((long *)0x7);
      DAT_2729_354f = (int)plVar3 + -3;
    }
    DAT_2729_354d = DAT_2729_354d + 4;
    DAT_2729_354b = (long *)((int)DAT_2729_354b + DAT_2729_354f);
    cVar2 = Inside(DAT_2729_354d,DAT_2729_354d >> 0xf,0xfff1,0xffff,0x9b,0);
    if ((cVar2 == '\0') ||
       (cVar2 = Inside(DAT_2729_354b,(int)DAT_2729_354b >> 0xf,0,0,0x13b,0), cVar2 == '\0')) {
      Comet = Comet - 1;
      plVar3 = random((long *)0xc8);
      DAT_2729_354b = plVar3 + 0xf;
      DAT_2729_354d = -0xf;
      plVar3 = random((long *)0x7);
      DAT_2729_354f = (int)plVar3 + -3;
    }
  }
  else if ((Tick3 != '\0') &&
          (plVar3 = random((long *)((DAT_2729_37ac * -400 + 0xe10) * 3)), plVar3 == (long *)0x0)) {
    Comet = 0;
    plVar3 = random((long *)0xc8);
    DAT_2729_354b = plVar3 + 0xf;
    DAT_2729_354d = -0xf;
    plVar3 = random((long *)0x7);
    DAT_2729_354f = (int)plVar3 + -3;
  }
  return;
}


// ==== 1584:4620 MoveMonster
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0001037c) overlaps instruction at (ram,0x0001037b)

// ==== 1584:48e5 NewRockOut

/* NewRockOut(int, int, int, int, int, int, int) */

void __cdecl16far
NewRockOut(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
          undefined2 param_5,undefined2 param_6,undefined2 param_7)

{
  int local_4;
  
  local_4 = 0;
  while( true ) {
    if (0xf9 < local_4) {
      return;
    }
    if ((int)((undefined2 *)&DAT_2729_279b)[local_4 * 7] < 0) break;
    local_4 = local_4 + 1;
  }
  ((undefined2 *)&DAT_2729_279b)[local_4 * 7] = param_2;
  ((undefined2 *)&DAT_2729_279d)[local_4 * 7] = param_5;
  ((undefined2 *)&Rocks)[local_4 * 7] = param_3;
  ((undefined2 *)&DAT_2729_2799)[local_4 * 7] = param_4;
  ((undefined2 *)&DAT_2729_279f)[local_4 * 7] = param_6;
  ((undefined2 *)&DAT_2729_27a1)[local_4 * 7] = param_7;
  ((undefined2 *)&DAT_2729_27a3)[local_4 * 7] = param_1;
  return;
}


// ==== 1584:498c CaptStop

/* CaptStop(MANTYPE*) */

void __cdecl16far CaptStop(undefined2 *param_1)

{
  char cVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  puVar2 = (undefined2 *)param_1;
  puVar2[2] = *param_1;
  cVar1 = Inside(puVar2[3],(int)puVar2[3] >> 0xf,9,0,10,0);
  if (cVar1 != '\0') {
    puVar2[3] = puVar2[3] + -9;
  }
  return;
}


// ==== 1584:49c8 CaptLeft

/* CaptLeft(MANTYPE*) */

void __cdecl16far CaptLeft(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 uVar5;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  *(undefined2 *)(iVar4 + 4) = 0;
  cVar1 = Inside(*(int *)(iVar4 + 6),*(int *)(iVar4 + 6) >> 0xf,9,0,10,0);
  if ((cVar1 != '\0') && (*(int *)(iVar4 + 0xc) == -1)) {
    *(undefined2 *)(iVar4 + 6) = 10;
    iVar2 = *(int *)(iVar4 + 0xe) + -1;
    uVar3 = Max(iVar2,iVar2 >> 0xf,0xffff,0xffff);
    *(undefined2 *)(iVar4 + 0xe) = uVar3;
  }
  return;
}


// ==== 1584:4a25 CaptRight

/* CaptRight(MANTYPE*) */

void __cdecl16far CaptRight(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 uVar5;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  *(undefined2 *)(iVar4 + 4) = 0x137;
  cVar1 = Inside(*(int *)(iVar4 + 6),*(int *)(iVar4 + 6) >> 0xf,9,0,10,0);
  if ((cVar1 != '\0') && (*(int *)(iVar4 + 0xc) == -1)) {
    *(undefined2 *)(iVar4 + 6) = 9;
    iVar2 = *(int *)(iVar4 + 0xe) + -1;
    uVar3 = Max(iVar2,iVar2 >> 0xf,0xffff,0xffff);
    *(undefined2 *)(iVar4 + 0xe) = uVar3;
  }
  return;
}


// ==== 1584:4a82 CaptDigBuild

/* CaptDigBuild(MANTYPE*) */

void __cdecl16far CaptDigBuild(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 uVar5;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  cVar1 = Inside(*(int *)(iVar4 + 6),*(int *)(iVar4 + 6) >> 0xf,9,0,10,0);
  if (cVar1 != '\0') {
    iVar2 = *(int *)(iVar4 + 0xe) + 1;
    uVar3 = Min(iVar2,iVar2 >> 0xf,1,0);
    *(undefined2 *)(iVar4 + 0xe) = uVar3;
  }
  cVar1 = Inside(*(int *)(iVar4 + 6),*(int *)(iVar4 + 6) >> 0xf,0,0,1,0);
  if (cVar1 != '\0') {
    *(int *)(iVar4 + 6) = *(int *)(iVar4 + 6) + 9;
    *(undefined2 *)(iVar4 + 8) = 0;
    *(undefined2 *)(iVar4 + 0xe) = 1;
    *(undefined2 *)(iVar4 + 0xc) = 0xffff;
    if (*(int *)(iVar4 + 0x10) == 5) {
      *(undefined2 *)(iVar4 + 0x10) = 0xffff;
      *(undefined2 *)(iVar4 + 0xc) = 0;
    }
  }
  return;
}


// ==== 1584:4b20 AllMenTo

/* AllMenTo(MANTYPE*, int) */

void __cdecl16far AllMenTo(uint param_1,undefined2 param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  long *plVar3;
  int iVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  uint local_6;
  
  uVar2 = param_1;
  while (uVar1 = uVar2, local_6 = uVar1 + 0x13, local_6 < param_1 + 399) {
    uVar2 = local_6;
    if (-1 < *(int *)(uVar1 + 0x19)) {
      uVar8 = 0;
      uVar7 = 0x137;
      uVar6 = 0;
      uVar5 = 0;
      plVar3 = random((long *)&DAT_2729_000a);
      iVar4 = (int)plVar3 + param_3 + -5;
      uVar5 = BoundBy(iVar4,iVar4 >> 0xf,uVar5,uVar6,uVar7,uVar8);
      *(undefined2 *)(uVar1 + 0x17) = uVar5;
      uVar2 = local_6;
    }
  }
  return;
}


// ==== 1584:4b81 AllMenStop

/* AllMenStop(MANTYPE*) */

void __cdecl16far AllMenStop(int param_1,undefined2 param_2)

{
  char cVar1;
  undefined2 uVar2;
  undefined4 local_a;
  int local_6;
  int local_4;
  
  local_4 = 0;
  local_6 = 0;
  local_a = (int *)CONCAT22(param_2,(int *)(param_1 + 0x13));
  while ((int *)local_a < (int *)(param_1 + 399)) {
    uVar2 = (undefined2)((ulong)local_a >> 0x10);
    cVar1 = Inside(((int *)local_a)[3],((int *)local_a)[3] >> 0xf,0,0,10,0);
    if (cVar1 != '\0') {
      local_4 = local_4 + 1;
      local_6 = local_6 + *local_a;
    }
    local_a = (int *)CONCAT22(uVar2,(int *)((int)(int *)local_a + 0x13));
  }
  if (0 < local_4) {
    AllMenTo(param_1,param_2,local_6 / local_4);
  }
  return;
}


// ==== 1584:4bf8 AllMenThrow

/* AllMenThrow(MANTYPE*) */

void __cdecl16far AllMenThrow(int *param_1,undefined2 param_2)

{
  char cVar1;
  long *plVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 local_8;
  undefined4 local_6;
  
  local_6 = (int *)CONCAT22(param_2,param_1);
  while ((int *)local_6 < (int *)((int)param_1 + 399)) {
    uVar3 = (undefined2)((ulong)local_6 >> 0x10);
    cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,1,0);
    if ((cVar1 != '\0') && (-1 < ((int *)local_6)[8])) {
      ((int *)local_6)[3] = ((int *)local_6)[3] + 4;
      ((int *)local_6)[4] = 0;
      local_8 = 0xffff;
      if (((int *)local_6)[3] == 4) {
        local_8 = 1;
      }
      uVar4 = 0;
      plVar2 = random((long *)0x4);
      NewRockOut(((int *)local_6)[8],0,*local_6 + 4,((int *)local_6)[1] + -2,plVar2,uVar4,local_8);
      ((int *)local_6)[8] = -1;
    }
    local_6 = (int *)CONCAT22(uVar3,(int *)((int)(int *)local_6 + 0x13));
  }
  return;
}


// ==== 1584:4cac AllMenJump

/* AllMenJump(MANTYPE*) */

void __cdecl16far AllMenJump(int *param_1,undefined2 param_2)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined4 local_6;
  
  LPage(3);
  local_6 = (int *)CONCAT22(param_2,param_1);
  while ((int *)local_6 < (int *)((int)param_1 + 399)) {
    uVar3 = (undefined2)((ulong)local_6 >> 0x10);
    cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,1,0);
    if (cVar1 != '\0') {
      uVar2 = GPixA(*local_6 + 4,((int *)local_6)[1] + 0x12,0x7e,0,0x86,0);
      cVar1 = Inside(uVar2,0);
      if (cVar1 == '\0') {
        ((int *)local_6)[7] = ((int *)local_6)[3] * -2 + 1;
        ((int *)local_6)[6] = -7;
        ((int *)local_6)[3] = 6;
        ((int *)local_6)[4] = 0;
      }
    }
    local_6 = (int *)CONCAT22(uVar3,(int *)((int)(int *)local_6 + 0x13));
  }
  return;
}


// ==== 1584:4d66 CheckFight

/* CheckFight() */

void __cdecl16far CheckFight(void)

{
  int iVar1;
  char cVar2;
  long *plVar3;
  undefined2 uVar4;
  undefined4 local_a;
  undefined4 local_6;
  
  local_6 = &Men1;
  while ((int *)local_6 < (int *)&Men2) {
    local_a = &Men2;
    while( true ) {
      if ((int *)&Trees <= (int *)local_a) break;
      uVar4 = (undefined2)((ulong)local_a >> 0x10);
      cVar2 = Inside(((int *)local_a)[3],((int *)local_a)[3] >> 0xf,0,0,1,0);
      if ((((cVar2 != '\0') ||
           (cVar2 = Inside(((int *)local_a)[3],((int *)local_a)[3] >> 0xf,9,0,10,0), cVar2 != '\0'))
          && ((cVar2 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,1,0), cVar2 != '\0'
              || (cVar2 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,9,0,10,0),
                 cVar2 != '\0')))) &&
         ((cVar2 = Inside(*local_a,*local_a >> 0xf,*local_6 + 1,*local_6 + 1 >> 0xf,*local_6 + 5,
                          *local_6 + 5 >> 0xf), cVar2 != '\0' &&
          (cVar2 = Inside(((int *)local_a)[1],((int *)local_a)[1] >> 0xf,((int *)local_6)[1] + -5,
                          ((int *)local_6)[1] + -5 >> 0xf,((int *)local_6)[1] + 7,
                          ((int *)local_6)[1] + 7 >> 0xf), cVar2 != '\0')))) {
        ((int *)local_6)[3] = 2;
        ((int *)local_a)[3] = 3;
        if (((int *)local_6)[2] < ((int *)local_a)[2]) {
          ((int *)local_6)[3] = 3;
          ((int *)local_a)[3] = 2;
        }
        if ((char)((int *)local_6)[9] != '\0') {
          *(undefined1 *)((int *)local_a + 9) = 1;
        }
        if ((char)((int *)local_a)[9] != '\0') {
          *(undefined1 *)((int *)local_6 + 9) = 1;
        }
        if (((int *)local_a)[5] < ((int *)local_6)[5]) {
          iVar1 = ((int *)local_a)[5];
          ((int *)local_a)[6] = iVar1 / 5;
          ((int *)local_6)[6] = iVar1 / 5;
          ((int *)local_6)[7] = 1;
          ((int *)local_a)[7] = 0;
        }
        if (((int *)local_6)[5] < ((int *)local_a)[5]) {
          iVar1 = ((int *)local_6)[5];
          ((int *)local_a)[6] = iVar1 / 5;
          ((int *)local_6)[6] = iVar1 / 5;
          ((int *)local_6)[7] = 0;
          ((int *)local_a)[7] = 1;
        }
        if (((int *)local_6)[5] == ((int *)local_a)[5]) {
          iVar1 = ((int *)local_6)[5];
          ((int *)local_a)[6] = iVar1 / 5;
          ((int *)local_6)[6] = iVar1 / 5;
          ((int *)local_6)[7] = 0;
          ((int *)local_a)[7] = 0;
        }
        plVar3 = random((long *)0x3);
        STP = (int)plVar3 + 7;
      }
      local_a = (int *)CONCAT22(uVar4,(int *)((int)(int *)local_a + 0x13));
    }
    local_6 = (int *)CONCAT22(local_6._2_2_,(int *)((int)(int *)local_6 + 0x13));
  }
  return;
}


// ==== 1584:4f9e CheckRocks

/* CheckRocks(MANTYPE*) */

void __cdecl16far CheckRocks(int *param_1,undefined2 param_2)

{
  char cVar1;
  long *plVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined4 local_a;
  undefined4 local_6;
  
  local_6 = (int *)CONCAT22(param_2,param_1);
  while ((int *)local_6 < (int *)((int)param_1 + 399)) {
    uVar3 = (undefined2)((ulong)local_6 >> 0x10);
    cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,1,0);
    if ((cVar1 != '\0') ||
       (cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,7,0,10,0), cVar1 != '\0')) {
      local_a = &Rocks;
      while ((int *)local_a < (int *)&Expln) {
        uVar4 = (undefined2)((ulong)local_a >> 0x10);
        if ((((((int *)local_a)[2] == 2) && (*local_a == *local_6 + 2)) &&
            (cVar1 = Inside(((int *)local_a)[1],((int *)local_a)[1] >> 0xf,((int *)local_6)[1],
                            ((int *)local_6)[1] >> 0xf,((int *)local_6)[1] + 8,
                            ((int *)local_6)[1] + 8 >> 0xf), cVar1 != '\0')) &&
           (((int *)local_6)[8] == -1)) {
          ((int *)local_6)[8] = ((int *)local_a)[6];
          ((int *)local_a)[2] = -1;
        }
        cVar1 = Inside(((int *)local_a)[2],((int *)local_a)[2] >> 0xf,0,0,1,0);
        if (((cVar1 != '\0') &&
            (cVar1 = Inside(*local_a,*local_a >> 0xf,*local_6 + 1,*local_6 + 1 >> 0xf,*local_6 + 3,
                            *local_6 + 3 >> 0xf), cVar1 != '\0')) &&
           (cVar1 = Inside(((int *)local_a)[1],((int *)local_a)[1] >> 0xf,((int *)local_6)[1],
                           ((int *)local_6)[1] >> 0xf,((int *)local_6)[1] + 6,
                           ((int *)local_6)[1] + 6 >> 0xf), cVar1 != '\0')) {
          ((int *)local_6)[5] = ((int *)local_6)[5] + -5;
          if (((int *)local_6)[5] < 1) {
            ((int *)local_6)[5] = 0;
          }
          if (((int *)local_6)[3] % 2 == 0) {
            ((int *)local_6)[7] = -1;
          }
          else {
            ((int *)local_6)[7] = 1;
          }
          ((int *)local_6)[3] = 6;
          ((int *)local_6)[4] = 0;
          ((int *)local_6)[6] = 0;
          if (((int *)local_a)[6] != 2) {
            plVar2 = random((long *)0x3);
            STP = (int)plVar2 + 7;
          }
        }
        local_a = (int *)CONCAT22(uVar4,(int *)local_a + 7);
      }
    }
    local_6 = (int *)CONCAT22(uVar3,(int *)((int)(int *)local_6 + 0x13));
  }
  return;
}


// ==== 1584:517d CheckMonster

/* WARNING: Instruction at (ram,0x00010724) overlaps instruction at (ram,0x00010723)
    */
/* CheckMonster(int, MANTYPE*) */

int * __cdecl16near CheckMonster(undefined2 param_1,long param_2,uint *param_3,undefined4 param_4)

{
  byte *pbVar1;
  code *pcVar2;
  undefined1 uVar3;
  char cVar4;
  byte bVar5;
  char cVar6;
  char cVar7;
  int *piVar8;
  int *piVar9;
  uint uVar10;
  int *piVar11;
  long *plVar12;
  int iVar13;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined2 in_CX;
  undefined2 extraout_DX;
  uint *puVar14;
  int iVar15;
  int unaff_SI;
  int unaff_DI;
  undefined2 uVar16;
  uint *puVar17;
  undefined2 unaff_SS;
  byte in_AF;
  bool bVar18;
  uint in_FPUStatusWord;
  int *piVar19;
  byte abStackY_7ffe [32748];
  uint uStackY_12;
  undefined2 uStackY_c;
  int *local_8;
  uint *puStack_6;
  undefined2 local_4;
  
  cVar4 = Inside();
  if ((cVar4 == '\0') && (piVar11 = (int *)Inside(), (char)piVar11 == '\0')) {
    return piVar11;
  }
  local_8 = param_2._2_2_;
  puStack_6 = (uint *)param_3;
  while( true ) {
    piVar11 = (int *)((int)param_2._2_2_ + 399);
    if (piVar11 <= local_8) {
      for (local_4 = 0; local_4 < 0xfa; local_4 = local_4 + 1) {
        piVar11 = (int *)(local_4 * 0xe);
        if (((*(int *)((int)piVar11 + 0x279b) == 0) &&
            (piVar11 = (int *)Inside(), (char)piVar11 != '\0')) &&
           (piVar11 = (int *)Inside(), (char)piVar11 != '\0')) {
          piVar19 = (int *)((uint)param_2 * 0x13 + 0x35fd);
          *piVar19 = *piVar19 + -5;
          if ((int)((undefined2 *)&DAT_2729_27a1)[local_4 * 7] < 0) {
            plVar12 = random((long *)(*(int *)((undefined *)&Mons + (uint)param_2 * 0x13) + -6));
            *(int *)((uint)param_2 * 0x13 + 0x35f7) = (int)plVar12 + 6;
          }
          else {
            plVar12 = random((long *)(0x130 - *(int *)((undefined *)&Mons + (uint)param_2 * 0x13)));
            *(int *)((uint)param_2 * 0x13 + 0x35f7) =
                 (int)plVar12 + *(int *)((undefined *)&Mons + (uint)param_2 * 0x13);
          }
          ((undefined2 *)&DAT_2729_279b)[local_4 * 7] = 1;
          piVar11 = (int *)(local_4 * 0xe);
          if (*(int *)((int)piVar11 + 0x27a3) == 2) {
            Explode();
            ((undefined2 *)&DAT_2729_279b)[local_4 * 7] = 0xffff;
            piVar11 = (int *)((uint)param_2 * 0x13);
            *(int *)((int)piVar11 + 0x35fd) = *(int *)((int)piVar11 + 0x35fd) + -0xf;
          }
        }
      }
      return piVar11;
    }
    cVar4 = Inside();
    if (((cVar4 != '\0') || (cVar4 = Inside(), cVar4 != '\0')) &&
       ((cVar4 = Inside(), cVar4 != '\0' && (cVar4 = Inside(), cVar4 != '\0')))) break;
LAB_1584_52fd:
    local_8 = (int *)((int)local_8 + 0x13);
  }
  local_8[5] = local_8[5] + -5;
  piVar19 = (int *)((long)(int)(uint)param_2 * 0x13);
  piVar11 = (int *)piVar19;
  uVar10 = *(uint *)((int)piVar11 + 0x35f9);
  if (8 < uVar10) {
    local_8[3] = 6;
    local_8[4] = 0;
    local_8[6] = 0;
    plVar12 = random((long *)0x3);
    STP = (int)plVar12 + 7;
    goto LAB_1584_52fd;
  }
  iVar15 = uVar10 * 2;
  bVar5 = (byte)piVar19;
  cVar4 = (char)((ulong)piVar19 >> 8);
  cVar7 = (char)((ulong)piVar19 >> 0x18);
  switch(uVar10) {
  case 0:
    ((char *)s_Left_Player_2729_5078 + 7)[iVar15 + unaff_SI] =
         ((char *)s_Left_Player_2729_5078 + 7)[iVar15 + unaff_SI] + bVar5;
    break;
  default:
    *(int *)((int)register0x00000010 + unaff_DI + 0x854) =
         *(int *)((int)register0x00000010 + unaff_DI + 0x854) + (int)piVar11;
    piVar9 = (int *)(CONCAT11(cVar4 + bVar5 | bRam00027a87,bVar5) + local_8[uVar10]);
    piVar11 = piVar9;
    goto code_r0x000146d4;
  case 2:
    *(byte *)((int)register0x00000010 + unaff_DI + 0x654) =
         *(byte *)((int)register0x00000010 + unaff_DI + 0x654) | (byte)in_CX;
    *(int *)(iVar15 + -0x72c8) = (int)piVar11;
    *(undefined2 *)(iVar15 + -0x72ca) = (int)((ulong)piVar19 >> 0x10);
    iRam0002fb34 = iRam0002fb34 + 1;
    return (int *)0x0;
  case 3:
    *(int *)(iVar15 + 6) = *(int *)(iVar15 + 6) + 7;
    *(undefined2 *)((uint)param_2 + 8) = 0;
    *(undefined2 *)((uint)param_2 + 0xc) = 200;
    return piVar11;
  case 4:
    in_AF = 9 < (bVar5 & 0xf) | in_AF;
    bVar5 = bVar5 + in_AF * -6 & 0xf;
    if ((int)uVar10 < 0 != iVar15 < 0) {
      iVar15 = *(int *)(unaff_DI + 0x19);
      iVar13 = 0x14;
      do {
        iVar13 = iVar13 + -1;
      } while (iVar13 != 0);
      if ((in_FPUStatusWord & 0xb8bf) == 0) {
        bVar5 = bVar5 + 1;
      }
      iRam0002f950 = (int)(char)bVar5;
      *(byte *)0x6 = bVar5;
      piVar11 = (int *)0x2729;
      iVar13 = 10;
      do {
        pcVar2 = (code *)swi(0x21);
        (*pcVar2)();
        iVar13 = iVar13 + -1;
      } while (iVar13 != 0);
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
      piVar9 = piVar11;
      if ((*(int *)0x86c0 != 0) &&
         (CONCAT11((char)*(undefined2 *)0x7d,(char)((uint)*(undefined2 *)0x7d >> 8)) == 0x1403)) {
        pcVar2 = (code *)swi(0x21);
        (*pcVar2)();
        piVar9 = (int *)0x1000;
      }
      while( true ) {
        pcVar2 = (code *)swi(0x37);
        piVar8 = (int *)(*pcVar2)();
        if (iVar13 != 0) {
          *(undefined2 *)&LAB_2729_0020 = 0;
          *(undefined2 *)0x22 = 0;
          uStackY_12 = *(uint *)0x86d4;
          if (2 < *(int *)0x86c0) {
            uStackY_12 = uStackY_12 | 2;
          }
          pcVar2 = (code *)swi(0x35);
          (*pcVar2)();
          out(*(undefined1 *)(unaff_SI + iVar15),extraout_DX);
          *(uint *)0x2 = *(uint *)0x2 & uStackY_12;
          return (int *)0x0;
        }
        *piVar11 = *piVar11 - (int)&puStack_6;
        if (*(int *)0x86c0 < 0) break;
        pcVar2 = (code *)swi(0x37);
        (*pcVar2)();
        if (iVar13 != 0) {
          iVar15 = 0xb;
          do {
            pcVar2 = (code *)swi(0x21);
            (*pcVar2)();
            iVar15 = iVar15 + -1;
          } while (iVar15 != 0);
          pcVar2 = (code *)swi(0x21);
          (*pcVar2)();
          pcVar2 = (code *)swi(0x21);
          piVar11 = (int *)(*pcVar2)();
          return piVar11;
        }
        iVar13 = 0;
        piVar9 = piVar8;
      }
      return piVar8;
    }
    pbVar1 = (byte *)(iVar15 + unaff_SI + -0x3c);
    bVar5 = *pbVar1;
    *pbVar1 = bVar5 << 3 | (byte)(CONCAT11(in_AF,bVar5) >> 6);
    _ISDST();
    local_4 = 0;
    uVar3 = N_LMOD_();
    *(undefined1 *)((int)param_4 + 1) = uVar3;
    piVar19 = (int *)N_LDIV_();
    piVar9 = (int *)piVar19;
    param_2 = (long)piVar19 + 1;
    piVar11 = (int *)(*param_3 & 3);
code_r0x000146d4:
    uVar16 = (undefined2)((ulong)param_3 >> 0x10);
    if (piVar11 == (int *)0x0) {
      if ((param_2 < 0) || (((int)param_2._2_2_ < 1 && ((uint)param_2 < 0x3d)))) {
        if ((param_2._2_2_ == (int *)0x0) && ((uint)param_2 == 0x3c)) {
          *(undefined1 *)((int)(uint *)param_3 + 3) = 2;
          *(undefined1 *)((uint *)param_3 + 1) = 0x1d;
          return piVar9;
        }
      }
      else {
        param_2 = CONCAT22((int)param_2._2_2_ - (uint)((uint)param_2 == 0),(uint)param_2 - 1);
      }
    }
    *(undefined1 *)((int)(uint *)param_3 + 3) = 0;
    while( true ) {
      cVar4 = *(char *)(*(char *)((int)(uint *)param_3 + 3) + -0x7356);
      iVar15 = (int)cVar4 >> 0xf;
      if (((int)param_2._2_2_ <= iVar15) &&
         (((int *)iVar15 != param_2._2_2_ || ((uint)param_2 <= (uint)(int)cVar4)))) break;
      uVar10 = (uint)*(char *)(*(char *)((int)(uint *)param_3 + 3) + -0x7356);
      param_2 = CONCAT22(((int)param_2._2_2_ - ((int)uVar10 >> 0xf)) -
                         (uint)((uint)param_2 < uVar10),(uint)param_2 - uVar10);
      *(char *)((int)(uint *)param_3 + 3) = *(char *)((int)(uint *)param_3 + 3) + '\x01';
    }
    *(char *)((int)(uint *)param_3 + 3) = *(char *)((int)(uint *)param_3 + 3) + '\x01';
    *(undefined1 *)((uint *)param_3 + 1) = (undefined1)param_2;
    return (int *)CONCAT11(cVar4 >> 7,(undefined1)param_2);
  case 5:
    *(char *)(unaff_SI + 0x3f) = *(char *)(unaff_SI + 0x3f) + cVar7;
    if (DAT_2729_37c4 != '\0') {
      CatS1 = 0;
    }
    if (DAT_2729_37c6 != '\0') {
      CarS1 = 0;
    }
    SetUpMen();
    if (*DAT_2729_3792 == '\0') {
      DAT_2729_37c9 = 0;
    }
    else {
      if (DAT_2729_37c5 != '\0') {
        CatS2 = 0;
      }
      if (DAT_2729_37c7 != '\0') {
        CarS2 = 0;
      }
      SetUpMen();
    }
    SetUpIngr();
    SetUpTrees();
    SetUpMonsters();
    SetUpWipfs();
    SetUpWeather();
    SetDAC();
    bVar5 = RTCTime();
    iVar15 = (uint)bVar5 * 0xe10;
    bVar5 = RTCTime();
    iVar15 = iVar15 + (uint)bVar5 * 0x3c;
    bVar5 = RTCTime();
    local_4 = iVar15 + (uint)bVar5;
    puStack_6 = (uint *)0x0;
    TimeSpeed();
    Tick3 = '\0';
    Tick2 = '\0';
    do {
      Toggle();
      DrawScr();
      PPage();
      ExecPXS();
      cVar4 = MoveMen();
      if (cVar4 != '\0') {
        TitleBars();
      }
      MoveRocks();
      MoveTrees();
      if (DAT_2729_37ac != 0) {
        MoveComet();
      }
      MoveMonsters();
      MoveWipfs();
      CheckRocks();
      CheckRocks();
      if ((DAT_2729_37c4 != '\0') && (CatS1 != 0)) {
        MoveCat();
      }
      if ((DAT_2729_37c5 != '\0') && (CatS2 != 0)) {
        MoveCat();
      }
      if (DAT_2729_37c6 != '\0') {
        CheckCar();
      }
      if (DAT_2729_37c7 != '\0') {
        CheckCar();
      }
      if (DAT_2729_37aa != 0) {
        MoveLight();
      }
      if (-1 < Expln) {
        Expln = Expln + -1;
      }
      FPhase = FPhase + 1;
      if (7 < FPhase) {
        FPhase = 0;
      }
      if (((LowFPS == '\0') || ((LowFPS != '\0' && (Tick2 == '\0')))) && (BSA == 1)) {
        CheckFight();
      }
      if (Tick2 != '\0') {
        MoveWeather();
        if (DAT_2729_37ae != 0) {
          CheckTrees();
          CheckTrees();
          CheckTrees();
        }
        if ((((DAT_2729_37c4 != '\0') && (CatS1 == 0)) && (CheckCat(), CatS1 == 0)) && (1 < BSA)) {
          CheckCat();
        }
        if (((DAT_2729_37c5 != '\0') && (CatS2 == 0)) && ((CheckCat(), CatS2 == 0 && (1 < BSA)))) {
          CheckCat();
        }
      }
      Toggle();
      Tick3 = Tick3 + '\x01';
      if (Tick3 == '\x03') {
        Tick3 = '\0';
      }
      bVar5 = RTCTime();
      iVar15 = (uint)bVar5 * 0xe10;
      bVar5 = RTCTime();
      iVar15 = iVar15 + (uint)bVar5 * 0x3c;
      cVar7 = '2';
      cVar4 = '\x1d';
      bVar5 = RTCTime();
      puVar14 = (uint *)((iVar15 + (uint)bVar5) - local_4);
      if (puVar14 != puStack_6) {
        TimeSpeed();
        puStack_6 = puVar14;
      }
      if (DAT_2729_4b96 != 10) {
        cVar7 = '\0';
        cVar4 = '\x10';
        delay();
      }
      if (SNDLoaded != '\0') {
        cVar7 = '2';
        cVar4 = '\x1d';
        cVar6 = Inside();
        if (cVar6 != '\0') {
          if (DAT_2729_4da5 == '\x01') {
            cVar7 = -0x33;
            cVar4 = '\x14';
            cVar6 = CTVSoundCheck();
            if (cVar6 == '\0') {
              cVar7 = -0x33;
              cVar4 = '\x14';
              CTVPlaySound();
            }
          }
          else {
            cVar7 = 'K';
            cVar4 = '\x15';
            cVar6 = DSPSoundCheck();
            if (cVar6 == '\0') {
              cVar7 = 'K';
              cVar4 = '\x15';
              DSPPlaySound();
            }
          }
        }
      }
      STP = -1;
      if ((SNDLoaded != '\0') && (DAT_2729_4da5 == '\x02')) {
        cVar7 = 'K';
        cVar4 = '\x15';
        DSPSoundCheck();
      }
      iVar13 = kbhit();
      iVar15 = 0;
      if (iVar13 != 0) {
        cVar7 = '\0';
        cVar4 = getch();
        iVar15 = (int)cVar4;
        if (iVar15 == 0) {
          cVar4 = '\x10';
          iVar15 = getch();
          cVar7 = (char)iVar15;
        }
      }
      uVar3 = (undefined1)((uint)iVar15 >> 8);
      puVar17 = (uint *)0x1000;
      if (cVar4 == '\x1b') {
        WaitSoundOff();
        SeqOptions();
        cVar7 = '\x03';
        TitleBars();
        uVar3 = extraout_AH;
      }
      if (cVar7 == ';') {
        uRam0002f3b4 = 0x2729;
        pcRam0002f3b2 = (char *)s__THE_BATTLE_SEQUENCE_2729_43db;
        LPage();
        WaitSoundOff();
        puVar17 = (uint *)0x1e7a;
        Help();
        uVar3 = extraout_AH_00;
      }
      cVar4 = GameControl();
      uStackY_c = (uint *)CONCAT11(uVar3,cVar4);
      if (cVar4 == '\x01') {
        TimeSpeed();
        uStackY_c = puVar14;
      }
      bVar18 = (char)uStackY_c == '\x02';
      if (bVar18) {
        TitleBars();
        uStackY_c = puVar17;
      }
    } while (uStackY_c._1_1_ == '\0');
    WaitSoundOff();
    while (iVar15 = kbhit(), iVar15 != 0) {
      getch();
    }
    SetDAC();
    LPage();
    PPage();
    DeInitPXS();
    DAT_2729_378c = puStack_6;
    return (int *)puStack_6;
  case 6:
    break;
  case 8:
    *(char *)(unaff_SI + 5) = *(char *)(unaff_SI + 5) + cVar7;
    return (int *)CONCAT11(cVar4,local_4._1_1_);
  }
  out(0xf0,0);
  out(0xa0,0x20);
  out(0x20,0x20);
  pcVar2 = (code *)swi(2);
  piVar11 = (int *)(*pcVar2)();
  return piVar11;
}


// ==== 1584:540a FUN_1584_540a

void __cdecl16far FUN_1584_540a(void)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  long *plVar5;
  int unaff_BP;
  undefined2 unaff_SS;
  
  do {
    plVar5 = random((long *)(0x130 - *(int *)((undefined *)&Mons + *(int *)(unaff_BP + 6) * 0x13)));
    *(int *)(*(int *)(unaff_BP + 6) * 0x13 + 0x35f7) =
         (int)plVar5 + *(int *)((undefined *)&Mons + *(int *)(unaff_BP + 6) * 0x13);
    while( true ) {
      ((undefined2 *)&DAT_2729_279b)[*(int *)(unaff_BP + -2) * 7] = 1;
      if (((undefined2 *)&DAT_2729_27a3)[*(int *)(unaff_BP + -2) * 7] == 2) {
        Explode(((undefined2 *)&Rocks)[*(int *)(unaff_BP + -2) * 7] + 2,
                ((undefined2 *)&DAT_2729_2799)[*(int *)(unaff_BP + -2) * 7] + 2);
        ((undefined2 *)&DAT_2729_279b)[*(int *)(unaff_BP + -2) * 7] = 0xffff;
        piVar1 = (int *)(*(int *)(unaff_BP + 6) * 0x13 + 0x35fd);
        *piVar1 = *piVar1 + -0xf;
      }
      do {
        *(int *)(unaff_BP + -2) = *(int *)(unaff_BP + -2) + 1;
        if (0xf9 < *(int *)(unaff_BP + -2)) {
          return;
        }
      } while (((((undefined2 *)&DAT_2729_279b)[*(int *)(unaff_BP + -2) * 7] != 0) ||
               (iVar3 = *(int *)((undefined *)&Mons + *(int *)(unaff_BP + 6) * 0x13) + 10,
               iVar4 = *(int *)((undefined *)&Mons + *(int *)(unaff_BP + 6) * 0x13) + -6,
               cVar2 = Inside(((undefined2 *)&Rocks)[*(int *)(unaff_BP + -2) * 7],
                              (int)((undefined2 *)&Rocks)[*(int *)(unaff_BP + -2) * 7] >> 0xf,iVar4,
                              iVar4 >> 0xf,iVar3,iVar3 >> 0xf), cVar2 == '\0')) ||
              (iVar3 = *(int *)(*(int *)(unaff_BP + 6) * 0x13 + 0x35f5) + 4,
              iVar4 = *(int *)(*(int *)(unaff_BP + 6) * 0x13 + 0x35f5) + -2,
              cVar2 = Inside(((undefined2 *)&DAT_2729_2799)[*(int *)(unaff_BP + -2) * 7],
                             (int)((undefined2 *)&DAT_2729_2799)[*(int *)(unaff_BP + -2) * 7] >> 0xf
                             ,iVar4,iVar4 >> 0xf,iVar3,iVar3 >> 0xf), cVar2 == '\0'));
      piVar1 = (int *)(*(int *)(unaff_BP + 6) * 0x13 + 0x35fd);
      *piVar1 = *piVar1 + -5;
      if (-1 < (int)((undefined2 *)&DAT_2729_27a1)[*(int *)(unaff_BP + -2) * 7]) break;
      plVar5 = random((long *)(*(int *)((undefined *)&Mons + *(int *)(unaff_BP + 6) * 0x13) + -6));
      *(int *)(*(int *)(unaff_BP + 6) * 0x13 + 0x35f7) = (int)plVar5 + 6;
    }
  } while( true );
}


// ==== 1584:54d0 MoveMonsters

/* MoveMonsters() */

void __cdecl16far MoveMonsters(void)

{
  int iVar1;
  char cVar2;
  int local_4;
  
  DAT_2729_37be = 0;
  for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
    if (-1 < *(int *)(local_4 * 0x13 + 0x35f9)) {
      MoveMonster(local_4);
      iVar1 = *(int *)(local_4 * 0x13 + 0x35f9);
      cVar2 = Inside(iVar1,iVar1 >> 0xf,0,0,10,0);
      if (cVar2 != '\0') {
        CheckMonster(0x1d32,local_4,(undefined2 *)&Men1,0x2729);
        CheckMonster(0x1d32,local_4,(undefined2 *)&Men2,0x2729);
        DAT_2729_37be = DAT_2729_37be + 1;
      }
    }
  }
  return;
}


// ==== 1584:554e CheckWipf

/* CheckWipf(MANTYPE*) */

void __cdecl16far CheckWipf(int *param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined4 local_6;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  piVar3 = (int *)param_1;
  if (((char)piVar3[9] != '\0') &&
     (cVar1 = Inside(piVar3[3],piVar3[3] >> 0xf,0,0,1,0), cVar1 != '\0')) {
    local_6 = &Men1;
    while ((int *)local_6 < (int *)&Men2) {
      uVar5 = (undefined2)((ulong)local_6 >> 0x10);
      cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,1,0);
      if ((((cVar1 != '\0') ||
           (cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,7,0,10,0), cVar1 != '\0'))
          && (iVar2 = (*local_6 + 4) - *param_1, cVar1 = Inside(iVar2,iVar2 >> 0xf,0,0,8,0),
             cVar1 != '\0')) &&
         (iVar2 = (((int *)local_6)[1] + 4) - piVar3[1], cVar1 = Inside(iVar2,iVar2 >> 0xf,0,0,7,0),
         cVar1 != '\0')) {
        *(undefined1 *)((int *)local_6 + 9) = 1;
      }
      local_6 = (int *)CONCAT22(uVar5,(int *)((int)(int *)local_6 + 0x13));
    }
    local_6 = &Men2;
    while ((int *)local_6 < (int *)&Trees) {
      uVar5 = (undefined2)((ulong)local_6 >> 0x10);
      cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,1,0);
      if (((cVar1 != '\0') ||
          (cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,7,0,10,0), cVar1 != '\0'))
         && ((iVar2 = (*local_6 + 4) - *param_1, cVar1 = Inside(iVar2,iVar2 >> 0xf,0,0,8,0),
             cVar1 != '\0' &&
             (iVar2 = (((int *)local_6)[1] + 4) - piVar3[1],
             cVar1 = Inside(iVar2,iVar2 >> 0xf,0,0,7,0), cVar1 != '\0')))) {
        *(undefined1 *)((int *)local_6 + 9) = 1;
      }
      local_6 = (int *)CONCAT22(uVar5,(int *)((int)(int *)local_6 + 0x13));
    }
  }
  return;
}


// ==== 1584:56da MoveWipfs

/* MoveWipfs() */

void __cdecl16far MoveWipfs(void)

{
  int iVar1;
  undefined1 uVar2;
  char cVar3;
  long *plVar4;
  undefined2 uVar5;
  undefined4 local_6;
  
  DAT_2729_37c0 = 0;
  local_6 = &Wipf;
  while ((int *)local_6 < (int *)&Wind) {
    uVar5 = (undefined2)((ulong)local_6 >> 0x10);
    if ((uint)((int *)local_6)[3] < 0x8000) {
      iVar1 = *local_6;
      MoveMan((int *)local_6,uVar5,0,2);
      if (((int *)local_6)[3] < 0xb) {
        if (((int *)local_6)[2] == *local_6) {
          cVar3 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,7,0,8,0);
          if (cVar3 == '\0') {
            if (((int *)local_6)[8] < 1) {
              plVar4 = random((long *)0x28);
              ((int *)local_6)[8] = (int)plVar4 + 0x1e;
              if (Tick3 == '\0') {
                STP = 0xc;
              }
            }
            ((int *)local_6)[4] = ((int *)local_6)[4] + 1;
            if (7 < ((int *)local_6)[4]) {
              ((int *)local_6)[4] = 0;
            }
            ((int *)local_6)[8] = ((int *)local_6)[8] + -1;
            if (((int *)local_6)[8] < 1) {
              plVar4 = random((long *)0x138);
              ((int *)local_6)[2] = (int)plVar4;
            }
          }
          else {
            plVar4 = random((long *)0x138);
            ((int *)local_6)[2] = (int)plVar4;
          }
        }
        else if (*local_6 == iVar1) {
          plVar4 = random((long *)0x2);
          if (plVar4 == (long *)0x0) {
            plVar4 = random((long *)0x138);
            ((int *)local_6)[2] = (int)plVar4;
          }
          else {
            plVar4 = random((long *)0x2);
            ((int *)local_6)[2] = (int)plVar4 * 0x137;
          }
        }
        else if ((((int *)local_6)[3] < 2) &&
                (plVar4 = random(DAT_2729_4b90), plVar4 == (long *)0x0)) {
          uVar2 = GPixA(*local_6 + 4,((int *)local_6)[1] + 0x12,0x7e,0,0x86,0);
          cVar3 = Inside(uVar2,0);
          if (cVar3 == '\0') {
            ((int *)local_6)[7] = ((int *)local_6)[3] * -2 + 1;
            ((int *)local_6)[6] = -2;
            uVar2 = GPixA(*local_6 + 4,((int *)local_6)[1] + 0x19,0x90,0,0x94,0);
            cVar3 = Inside(uVar2,0);
            if (cVar3 != '\0') {
              ((int *)local_6)[6] = -7;
            }
            ((int *)local_6)[3] = 6;
            ((int *)local_6)[4] = 0;
          }
        }
        if (((CarS1 == 0xf) &&
            (cVar3 = Inside(((int *)local_6)[1] + 0x15,((int *)local_6)[1] + 0x15 >> 0xf,
                            DAT_2729_37a4 + 10,DAT_2729_37a4 + 10 >> 0xf,DAT_2729_37a4 + 0x13,
                            DAT_2729_37a4 + 0x13 >> 0xf), cVar3 != '\0')) && (*local_6 < 9)) {
          ((int *)local_6)[3] = -1;
          DAT_2729_37a0 = DAT_2729_37a0 + 1;
          CarS1 = CarS1 + 1;
          STP = 0xd;
        }
        if (((CarS2 == 0xf) &&
            (cVar3 = Inside(((int *)local_6)[1] + 0x15,((int *)local_6)[1] + 0x15 >> 0xf,
                            DAT_2729_37a6 + 10,DAT_2729_37a6 + 10 >> 0xf,DAT_2729_37a6 + 0x13,
                            DAT_2729_37a6 + 0x13 >> 0xf), cVar3 != '\0')) && (0x12e < *local_6)) {
          ((int *)local_6)[3] = -1;
          DAT_2729_37a2 = DAT_2729_37a2 + 1;
          CarS2 = CarS2 + 1;
          STP = 0xd;
        }
        if (Tick3 == '\0') {
          CheckWipf((int *)local_6,uVar5);
        }
        DAT_2729_37c0 = DAT_2729_37c0 + 1;
      }
    }
    local_6 = (int *)CONCAT22(uVar5,(int *)((int)(int *)local_6 + 0x13));
  }
  return;
}


// ==== 1584:59c6 MoveWeather

/* MoveWeather() */

void __cdecl16far MoveWeather(void)

{
  long *plVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  int local_4;
  
  uVar6 = 0;
  uVar5 = 0x32;
  uVar4 = 0xffff;
  uVar3 = 0xffce;
  plVar1 = random((long *)&LAB_2729_000b);
  iVar2 = (int)plVar1 + Wind + -5;
  Wind = BoundBy(iVar2,iVar2 >> 0xf,uVar3,uVar4,uVar5,uVar6);
  for (local_4 = 0; local_4 < 2; local_4 = local_4 + 1) {
    if (0 < DAT_2729_37a8) {
      if (Temp < 0) {
        uVar4 = 0;
        uVar3 = 0;
        plVar1 = random((long *)0x140);
        PXSOut(4,plVar1,uVar3,uVar4);
      }
      else {
        uVar4 = 0;
        uVar3 = 0;
        plVar1 = random((long *)0x140);
        PXSOut(1,plVar1,uVar3,uVar4);
      }
      DAT_2729_37a8 = DAT_2729_37a8 + -1;
    }
  }
  return;
}


// ==== 1584:5a4f MoveCat

/* MoveCat(unsigned char, unsigned char, int&, int, int) */

void __cdecl16far MoveCat(byte param_1,char param_2,int *param_3,int param_4,int param_5)

{
  long *plVar1;
  int iVar2;
  int iVar3;
  int local_4;
  
  for (local_4 = 0; local_4 < (int)((uint)(param_2 == '\x02') * 3 + 1); local_4 = local_4 + 1) {
    *param_3 = *param_3 + 1;
    if ((*param_3 == 0x3f) && (-1 < param_4)) {
      STP = 5;
    }
    if ((*param_3 == 0x41) && (-1 < param_4)) {
      iVar3 = (uint)param_1 * -8 + 4;
      plVar1 = random((long *)0x32);
      iVar2 = (int)plVar1 + -0x46;
      plVar1 = random((long *)0x4);
      NewRockOut(param_4,0,(uint)param_1 * 0x12a + 10,param_5 + -0xe,plVar1,iVar2,iVar3);
    }
  }
  if (0x41 < *param_3) {
    *param_3 = 0;
  }
  return;
}


// ==== 1584:5ab8 FUN_1584_5ab8

/* WARNING: Instruction at (ram,0x0001b2f9) overlaps instruction at (ram,0x0001b2f8)
    */

void __cdecl16far FUN_1584_5ab8(void)

{
  char *pcVar1;
  uint in_AX;
  int in_DX;
  int *in_BX;
  int unaff_BP;
  int unaff_SI;
  undefined2 unaff_SS;
  
  do {
    pcVar1 = (char *)(unaff_BP + unaff_SI + 0x12a);
    *pcVar1 = *pcVar1 + (char)((uint)in_BX >> 8);
    NewRockOut(*(undefined2 *)(unaff_BP + 0xe),0,in_AX * in_DX + 10);
    do {
      *(int *)(unaff_BP + -2) = *(int *)(unaff_BP + -2) + 1;
      if ((int)((uint)(*(char *)(unaff_BP + 8) == '\x02') * 3 + 1) <= *(int *)(unaff_BP + -2)) {
        if (0x41 < *(int *)*(undefined4 *)(unaff_BP + 10)) {
          *(undefined2 *)*(undefined4 *)(unaff_BP + 10) = 0;
        }
        return;
      }
      *(int *)*(undefined4 *)(unaff_BP + 10) = *(int *)*(undefined4 *)(unaff_BP + 10) + 1;
      if ((*(int *)*(undefined4 *)(unaff_BP + 10) == 0x3f) && (-1 < *(int *)(unaff_BP + 0xe))) {
        STP = 5;
      }
      in_BX = (int *)(int *)*(undefined4 *)(unaff_BP + 10);
    } while ((*(int *)*(undefined4 *)(unaff_BP + 10) != 0x41) || (*(int *)(unaff_BP + 0xe) < 0));
    random((long *)0x32);
    random((long *)0x4);
    in_AX = (uint)*(byte *)(unaff_BP + 6);
    in_DX = 0x12a;
  } while( true );
}


// ==== 1584:5b00 CheckCat

/* CheckCat(unsigned char, unsigned char, MANTYPE*, int&, int&, int) */

void __cdecl16far
CheckCat(byte param_1,char param_2,int *param_3,int param_4,int *param_5,int *param_6,int param_7)

{
  char cVar1;
  int iVar2;
  long *plVar3;
  int iVar4;
  undefined4 local_6;
  
  local_6 = (int *)CONCAT22(param_4,param_3);
  while (((int *)local_6 < (int *)((int)param_3 + 399) && (*param_5 == 0))) {
    iVar4 = (int)((ulong)local_6 >> 0x10);
    if (((((uint)((int *)local_6)[8] < 0x8000) &&
         (cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,0,0,1,0), cVar1 != '\0')) &&
        (iVar2 = (uint)param_1 * 0x12f + 0x10,
        cVar1 = Inside(*local_6,*local_6 >> 0xf,(uint)param_1 * 0x12f,
                       (int)((uint)param_1 * 0x12f) >> 0xf,iVar2,iVar2 >> 0xf), cVar1 != '\0')) &&
       (iVar2 = (((int *)local_6)[1] + 0x14) - param_7,
       cVar1 = Inside(iVar2,iVar2 >> 0xf,0,0,0x14,0), cVar1 != '\0')) {
      plVar3 = random((long *)0xf);
      if ((plVar3 == (long *)0x0) && ((iVar4 != param_4 || ((int *)local_6 != param_3)))) {
        ((int *)local_6)[3] = 0xc;
        ((int *)local_6)[4] = 0x3e;
        if (param_2 == '\x02') {
          ((int *)local_6)[4] = 0x10;
        }
        *local_6 = (uint)param_1 * 0x12a + 10;
        ((int *)local_6)[1] = param_7 + -0xe;
        plVar3 = random((long *)0x14);
        ((int *)local_6)[6] = (int)plVar3 + -0x1e;
        ((int *)local_6)[7] = (uint)param_1 * -8 + 4;
        *param_6 = -1;
      }
      else {
        *param_6 = ((int *)local_6)[8];
        ((int *)local_6)[8] = -1;
      }
      *param_5 = 1;
    }
    local_6 = (int *)CONCAT22(iVar4,(int *)((int)(int *)local_6 + 0x13));
  }
  return;
}


// ==== 1584:5c6e NewManOut

/* NewManOut(MANTYPE*, int, int, int, int, int, int, int, int, int, int) */

bool __cdecl16far
NewManOut(undefined2 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
         undefined2 param_5,undefined2 param_6,undefined2 param_7,undefined2 param_8,
         undefined2 param_9,undefined2 param_10,undefined2 param_11,undefined1 param_12)

{
  bool bVar1;
  undefined2 uVar2;
  undefined4 local_6;
  
  local_6 = (undefined2 *)CONCAT22(param_2,param_1);
  while (((undefined2 *)local_6 < (undefined2 *)((int)param_1 + 399U) &&
         (uVar2 = (undefined2)((ulong)local_6 >> 0x10), (uint)((undefined2 *)local_6)[3] < 0x8000)))
  {
    local_6 = (undefined2 *)CONCAT22(uVar2,(undefined2 *)((int)(undefined2 *)local_6 + 0x13));
  }
  if ((undefined2 *)((int)param_1 + 399U) <= (undefined2 *)local_6) {
    local_6 = (undefined2 *)CONCAT22(param_2,param_1);
    while (((undefined2 *)local_6 < (undefined2 *)((int)param_1 + 399U) &&
           (uVar2 = (undefined2)((ulong)local_6 >> 0x10), ((undefined2 *)local_6)[3] != 0xb))) {
      local_6 = (undefined2 *)CONCAT22(uVar2,(undefined2 *)((int)(undefined2 *)local_6 + 0x13));
    }
  }
  bVar1 = (undefined2 *)local_6 < (undefined2 *)((int)param_1 + 399U);
  if (bVar1) {
    *local_6 = param_3;
    uVar2 = (undefined2)((ulong)local_6 >> 0x10);
    ((undefined2 *)local_6)[1] = param_4;
    ((undefined2 *)local_6)[2] = param_5;
    ((undefined2 *)local_6)[4] = param_6;
    ((undefined2 *)local_6)[5] = param_7;
    ((undefined2 *)local_6)[3] = param_8;
    ((undefined2 *)local_6)[6] = param_9;
    ((undefined2 *)local_6)[7] = param_10;
    ((undefined2 *)local_6)[8] = param_11;
    *(undefined1 *)((undefined2 *)local_6 + 9) = param_12;
  }
  return bVar1;
}


// ==== 1584:5d43 CheckCar

/* CheckCar(int*, int*, MANTYPE*, int, unsigned char) */

void __cdecl16far
CheckCar(int *param_1,int *param_2,undefined2 param_3,undefined2 param_4,int param_5,byte param_6)

{
  char cVar1;
  
  cVar1 = Inside(*param_1,*param_1 >> 0xf,0,0,0xe,0);
  if (cVar1 != '\0') {
    *param_1 = *param_1 + 1;
  }
  if ((*param_1 == 0xf) && (4 < *param_2)) {
    *param_1 = 0x10;
  }
  cVar1 = Inside(*param_1,*param_1 >> 0xf,0x10,0,0x1f,0);
  if (cVar1 != '\0') {
    *param_1 = *param_1 + 1;
  }
  if (*param_1 == 0x20) {
    if (*param_2 < 5) {
      *param_1 = *param_1 + 1;
    }
    else {
      cVar1 = NewManOut(param_3,param_4,(uint)param_6 * 0x132 + 3,param_5 + -0xd,
                        (uint)param_6 * 0xef + 0x28,0x3f,0x5f,0xc,0xfffd,(uint)param_6 * -2 + 1,
                        0xffff,0);
      if (cVar1 == '\0') {
        *param_2 = 0;
      }
      else {
        *param_2 = *param_2 + -5;
      }
      *param_1 = *param_1 + 1;
      if (param_6 == 0) {
        DAT_2729_37a0 = DAT_2729_37a0 + 1;
      }
      else {
        DAT_2729_37a2 = DAT_2729_37a2 + 1;
      }
    }
  }
  cVar1 = Inside(*param_1,*param_1 >> 0xf,0x20,0,0x50,0);
  if (cVar1 != '\0') {
    *param_1 = *param_1 + 1;
  }
  if (*param_1 == 0x51) {
    *param_1 = 0;
  }
  return;
}


// ==== 1584:5e71 CheckTrees

/* CheckTrees(MANTYPE*, int) */

void __cdecl16far CheckTrees(int *param_1,undefined2 param_2,int param_3)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined4 local_a;
  undefined4 local_6;
  
  local_a = (int *)CONCAT22(param_2,param_1);
  while ((int *)local_a < (int *)((int)param_1 + param_3 * 0x13)) {
    uVar2 = (undefined2)((ulong)local_a >> 0x10);
    cVar1 = Inside(((int *)local_a)[3],((int *)local_a)[3] >> 0xf,0,0,1,0);
    if (cVar1 != '\0') {
      local_6 = &Trees;
      while ((int *)local_6 < (int *)&Rocks) {
        uVar3 = (undefined2)((ulong)local_6 >> 0x10);
        if (((((uint)((int *)local_6)[2] < 0x8000) &&
             (cVar1 = Inside(((int *)local_6)[3],((int *)local_6)[3] >> 0xf,3,0,5,0), cVar1 != '\0')
             ) && (cVar1 = Inside(*local_a,*local_a >> 0xf,*local_6 + -2,*local_6 + -2 >> 0xf,
                                  *local_6 + 10,*local_6 + 10 >> 0xf), cVar1 != '\0')) &&
           (cVar1 = Inside(((int *)local_a)[1],((int *)local_a)[1] >> 0xf,((int *)local_6)[1],
                           ((int *)local_6)[1] >> 0xf,((int *)local_6)[1] + 0x10,
                           ((int *)local_6)[1] + 0x10 >> 0xf), cVar1 != '\0')) {
          *(undefined1 *)((int *)local_a + 9) = 1;
        }
        local_6 = (int *)CONCAT22(uVar3,(int *)local_6 + 5);
      }
    }
    local_a = (int *)CONCAT22(uVar2,(int *)((int)(int *)local_a + 0x13));
  }
  return;
}


// ==== 1584:5f68 SetUpMen

/* SetUpMen(MANTYPE*, int, int, int, int, int, int, unsigned char) */

void __cdecl16far
SetUpMen(int *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
        char param_8)

{
  long *plVar1;
  undefined2 uVar2;
  undefined4 local_6;
  
  local_6 = param_1;
  while ((int *)local_6 < (int *)((int)(int *)param_1 + param_2 * 0x13)) {
    plVar1 = random((long *)(param_5 - param_4));
    *local_6 = param_4 + (int)plVar1;
    uVar2 = (undefined2)((ulong)local_6 >> 0x10);
    ((int *)local_6)[1] = param_6;
    ((int *)local_6)[2] = *local_6;
    plVar1 = random((long *)0x8);
    ((int *)local_6)[4] = (int)plVar1;
    ((int *)local_6)[3] = param_7;
    plVar1 = random((long *)&DAT_2729_000a);
    ((int *)local_6)[5] = (int)(plVar1 + 0x14);
    ((int *)local_6)[7] = 0;
    ((int *)local_6)[6] = 0;
    if (param_8 == '\0') {
      ((int *)local_6)[8] = -1;
    }
    else {
      ((int *)local_6)[8] = 0;
    }
    *(undefined1 *)((int *)local_6 + 9) = 0;
    local_6 = (int *)CONCAT22(uVar2,(int *)((int)(int *)local_6 + 0x13));
  }
  ((int *)param_1)[5] = param_3;
  return;
}


// ==== 1584:6038 PlaceRock

/* PlaceRock(int, int) */

void __cdecl16far PlaceRock(undefined2 param_1,undefined2 param_2)

{
  undefined1 uVar1;
  char cVar2;
  long *plVar3;
  long *plVar4;
  int local_6;
  
  LPage(3);
  plVar3 = random((long *)0x136);
  local_6 = 0;
  while( true ) {
    uVar1 = GPixA((int)plVar3 + 3,local_6 + 0x14,0x7e,0,0x84,0);
    cVar2 = Inside(uVar1,0);
    if (cVar2 != '\0') break;
    local_6 = local_6 + 1;
  }
  plVar4 = random((long *)(0x96 - local_6));
  NewRockOut(param_1,2,(int)plVar3 + 3,(int)plVar4 + local_6 + 5,param_2,0,0);
  return;
}


// ==== 1584:60c1 SetUpIngr

/* SetUpIngr() */

void __cdecl16far SetUpIngr(void)

{
  long *plVar1;
  int local_a;
  int local_8;
  undefined2 *local_6;
  
  for (local_6 = (undefined2 *)&Rocks; local_6 < (undefined2 *)&Expln; local_6 = local_6 + 7) {
    local_6[2] = 0xffff;
  }
  for (local_8 = 0; local_8 < 6; local_8 = local_8 + 1) {
    for (local_a = 0; local_a < *(int *)(local_8 * 2 + 0x37b0); local_a = local_a + 1) {
      plVar1 = random((long *)0x4);
      PlaceRock(local_8,plVar1);
    }
  }
  return;
}


// ==== 1584:6124 SetUpTrees

/* SetUpTrees(int, unsigned char) */

void __cdecl16far SetUpTrees(int param_1,char param_2)

{
  undefined1 uVar1;
  char cVar2;
  long *plVar3;
  int iVar4;
  int local_8;
  int local_4;
  
  for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
    ((undefined2 *)&DAT_2729_26d3)[local_4 * 5] = 0xffff;
  }
  for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
    ((undefined2 *)&DAT_2729_26d3)[local_4 * 5] = 0;
    plVar3 = random((long *)0x2);
    ((undefined2 *)&DAT_2729_26d5)[local_4 * 5] = plVar3;
    plVar3 = random((long *)((uint)(param_2 != '\0') * -0x21 + 0x42));
    iVar4 = ((int)plVar3 + (uint)(param_2 == '\x02') * 0x21) * 4;
    local_8 = 0;
    LPage(3);
    while( true ) {
      uVar1 = GPixA(iVar4 + 0x1b,local_8 + 0x23,0x7e,0,0x86,0);
      cVar2 = Inside(uVar1,0);
      if (cVar2 != '\0') break;
      local_8 = local_8 + 1;
    }
    ((undefined2 *)&Trees)[local_4 * 5] = iVar4 + 0x14;
    ((undefined2 *)&DAT_2729_26d1)[local_4 * 5] = local_8;
    ((undefined2 *)&DAT_2729_26d7)[local_4 * 5] = 0;
  }
  return;
}


// ==== 1584:6243 SetUpMonsters

/* SetUpMonsters(unsigned char) */

void __cdecl16far SetUpMonsters(byte param_1)

{
  long *plVar1;
  int local_4;
  
  for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
    *(undefined2 *)(local_4 * 0x13 + 0x35f9) = 0xffff;
  }
  for (local_4 = 0; local_4 < (int)(uint)param_1; local_4 = local_4 + 1) {
    *(undefined2 *)(local_4 * 0x13 + 0x35f9) = 6;
    plVar1 = random((long *)0x32);
    *(int *)((undefined *)&Mons + local_4 * 0x13) = (int)plVar1 * 4 + 0x30;
    *(undefined2 *)(local_4 * 0x13 + 0x35f5) = 0xfff1;
    *(undefined2 *)(local_4 * 0x13 + 0x35fb) = 0;
    *(int *)(local_4 * 0x13 + 0x35f7) = *(int *)((undefined *)&Mons + local_4 * 0x13) + 1;
    *(undefined2 *)(local_4 * 0x13 + 0x35ff) = 0xffe2;
    *(undefined2 *)(local_4 * 0x13 + 0x3601) = 0;
    *(undefined2 *)(local_4 * 0x13 + 0x35fd) = 100;
    *(undefined2 *)(local_4 * 0x13 + 0x3603) = 0xfff8;
    *(undefined1 *)(local_4 * 0x13 + 0x3605) = 0;
  }
  return;
}


// ==== 1584:6341 SetUpWipfs

/* SetUpWipfs(unsigned char, unsigned char) */

void __cdecl16far SetUpWipfs(byte param_1,char param_2)

{
  int *piVar1;
  undefined1 uVar2;
  char cVar3;
  long *plVar4;
  int iVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  int local_6;
  int local_4;
  
  LPage(3);
  for (local_4 = 0; local_4 < 0xf; local_4 = local_4 + 1) {
    *(undefined2 *)((int)(undefined2 *)&DAT_2729_3658 + local_4 * 0x13) = 0xffff;
  }
  for (local_4 = 0; local_4 < (int)(uint)param_1; local_4 = local_4 + 1) {
    *(undefined2 *)((int)(undefined2 *)&DAT_2729_3658 + local_4 * 0x13) = 0;
    plVar4 = random((long *)0x124);
    *(int *)((int)(undefined2 *)&Wipf + local_4 * 0x13) = (int)plVar4 + 10;
    *(undefined2 *)((int)(undefined2 *)&DAT_2729_3654 + local_4 * 0x13) = 0x96;
    while( true ) {
      uVar2 = GPixA(*(int *)((int)(undefined2 *)&Wipf + local_4 * 0x13) + 3,
                    *(int *)((int)(undefined2 *)&DAT_2729_3654 + local_4 * 0x13) + 0x1d,0x7e,0,0x84,
                    0);
      cVar3 = Inside(uVar2,0);
      if (cVar3 == '\0') break;
      piVar1 = (int *)((int)(undefined2 *)&DAT_2729_3654 + local_4 * 0x13);
      *piVar1 = *piVar1 + -1;
    }
    if (param_2 != '\0') {
      uVar7 = 0;
      uVar6 = 0x91;
      plVar4 = random((long *)(0x8c - *(int *)((int)(undefined2 *)&DAT_2729_3654 + local_4 * 0x13)))
      ;
      iVar5 = (int)plVar4 + *(int *)((int)(undefined2 *)&DAT_2729_3654 + local_4 * 0x13) + 0x14;
      uVar6 = Min(iVar5,iVar5 >> 0xf,uVar6,uVar7);
      *(undefined2 *)((int)(undefined2 *)&DAT_2729_3654 + local_4 * 0x13) = uVar6;
      for (local_6 = -5; local_6 < 5; local_6 = local_6 + 1) {
        DigFree(0x1d32,*(int *)((int)(undefined2 *)&Wipf + local_4 * 0x13) + local_6 + 4,
                *(int *)((int)(undefined2 *)&DAT_2729_3654 + local_4 * 0x13) + 4,5);
      }
    }
    *(undefined2 *)((int)(undefined2 *)&DAT_2729_365a + local_4 * 0x13) = 0;
    *(undefined2 *)((int)(undefined2 *)&DAT_2729_3656 + local_4 * 0x13) =
         *(undefined2 *)((int)(undefined2 *)&Wipf + local_4 * 0x13);
    *(undefined2 *)((int)(undefined2 *)&DAT_2729_365e + local_4 * 0x13) = 0;
    *(undefined2 *)((int)(undefined2 *)&DAT_2729_3660 + local_4 * 0x13) = 0;
    *(undefined2 *)(local_4 * 0x13 + 0x365c) = 0x32;
    *(undefined1 *)(local_4 * 0x13 + 0x3664) = 0;
    plVar4 = random((long *)0x1e);
    *(int *)((int)(undefined2 *)&DAT_2729_3662 + local_4 * 0x13) = (int)plVar4 + 0x1e;
  }
  return;
}


// ==== 1584:6541 SetUpWeather

/* SetUpWeather() */

void __cdecl16far SetUpWeather(void)

{
  long *plVar1;
  
  plVar1 = random((long *)0x64);
  Wind = (int)plVar1 + -0x32;
  Temp = (uint)DAT_2729_37c2 * -0x14 + 10;
  return;
}


// ==== 1584:6569 GameControl

/* GameControl(char, char) */

undefined2 __cdecl16far GameControl(char param_1,char param_2)

{
  int iVar1;
  undefined1 local_3;
  
  local_3 = 0;
  if (DAT_2729_4d91 == param_1) {
    CaptLeft((undefined2 *)&Men1,0x2729);
  }
  if (DAT_2729_4d92 == param_1) {
    CaptStop((undefined2 *)&Men1,0x2729);
  }
  if (DAT_2729_4d93 == param_1) {
    CaptRight((undefined2 *)&Men1,0x2729);
  }
  if (DAT_2729_4d94 == param_1) {
    AllMenTo((undefined2 *)&Men1,0x2729,0xfff6);
  }
  if (DAT_2729_4d95 == param_1) {
    AllMenStop((undefined2 *)&Men1,0x2729);
  }
  if (DAT_2729_4d96 == param_1) {
    AllMenTo((undefined2 *)&Men1,0x2729,0x140);
  }
  if (DAT_2729_4d97 == param_1) {
    AllMenJump((undefined2 *)&Men1,0x2729);
  }
  if (DAT_2729_4d98 == param_1) {
    AllMenThrow((undefined2 *)&Men1,0x2729);
  }
  if (DAT_2729_4d99 == param_1) {
    CaptDigBuild((undefined2 *)&Men1,0x2729);
  }
  if (DAT_2729_4d9b == param_1) {
    CaptLeft((undefined2 *)&Men2,0x2729);
  }
  if (DAT_2729_4d9c == param_1) {
    CaptStop((undefined2 *)&Men2,0x2729);
  }
  if (DAT_2729_4d9d == param_1) {
    CaptRight((undefined2 *)&Men2,0x2729);
  }
  if (DAT_2729_4d9e == param_1) {
    AllMenTo((undefined2 *)&Men2,0x2729,0xfff6);
  }
  if (DAT_2729_4d9f == param_1) {
    AllMenStop((undefined2 *)&Men2,0x2729);
  }
  if (DAT_2729_4da0 == param_1) {
    AllMenTo((undefined2 *)&Men2,0x2729,0x140);
  }
  if (DAT_2729_4da1 == param_1) {
    AllMenJump((undefined2 *)&Men2,0x2729);
  }
  if (DAT_2729_4da2 == param_1) {
    AllMenThrow((undefined2 *)&Men2,0x2729);
  }
  if (DAT_2729_4da3 == param_1) {
    CaptDigBuild((undefined2 *)&Men2,0x2729);
  }
  iVar1 = (int)param_2;
  if (iVar1 == 0x3f) {
    if (DAT_2729_4b96 < 10) {
      DAT_2729_4b96 = DAT_2729_4b96 + 1;
    }
    iVar1 = 0x2729;
    local_3 = 1;
  }
  else if (iVar1 == 0x40) {
    if (1 < DAT_2729_4b96) {
      DAT_2729_4b96 = DAT_2729_4b96 + -1;
    }
    iVar1 = 0x2729;
    local_3 = 1;
  }
  return CONCAT11((char)((uint)iVar1 >> 8),local_3);
}


// ==== 1584:678c SeqOptions

/* WARNING: Instruction at (ram,0x00018b28) overlaps instruction at (ram,0x00018b27)
    */
/* WARNING: Removing unreachable block (ram,0x0001c27e) */
/* WARNING: Removing unreachable block (ram,0x0001c284) */
/* WARNING: Removing unreachable block (ram,0x0001c294) */
/* WARNING: Removing unreachable block (ram,0x0001c29d) */
/* WARNING: Removing unreachable block (ram,0x0001c29f) */
/* WARNING: Type propagation algorithm not settling */
/* SeqOptions(unsigned char) */

uint __cdecl16far
SeqOptions(undefined1 param_1,byte param_2,uint param_3,undefined2 *param_4,uint param_5,int param_6
          ,byte param_7,char param_8,int param_9,byte *param_10)

{
  uint *puVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  code *pcVar4;
  byte bVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int in_CX;
  byte bVar11;
  int iVar10;
  byte bVar12;
  undefined1 *puVar13;
  uint *unaff_SI;
  undefined1 *puVar14;
  undefined2 unaff_SS;
  bool bVar15;
  undefined4 uVar16;
  undefined2 uVar17;
  uint uStack_6;
  uint uVar18;
  
  uStack_6 = (uint)(byte)uStack_6;
  uRam0002f3b4 = 0x2729;
  pcRam0002f3b2 = (char *)s_____BATTLE_SEQUENCE_OPTIONS_2729_4307 + 3;
  LPage(CONCAT11(0x27,param_1));
  do {
    DrawWindowT(0x32,0x2d,0x10e,0xa7,(char *)s_Control_2729_4323,0x2729);
    SOut((char *)s_Command_Left_Player_Right_Player_2729_432b,0x2729,0x6e,0x3c,CONCAT11(0x27,WT1),
         0xffff,0);
    for (uVar18 = 0; (int)uVar18 < 9; uVar18 = uVar18 + 1) {
      SOut(*(undefined2 *)((undefined *)&KCDef + uVar18 * 4),*(undefined2 *)(uVar18 * 4 + 0x456a),
           0x8c,uVar18 * 6 + 0x46,CONCAT11(0x27,WT1),0xffff,2);
      cVar6 = COut(CONCAT11(0x27,((undefined1 *)&DAT_2729_4d91)[uVar18]),0xaa,uVar18 * 6 + 0x46,
                   CONCAT11(0x27,WT1),0xffff);
      if (cVar6 == '\0') {
        sprintf((char *)&OSTR,(char *)0x2729,(char *)s_CHR__d_2729_434e,0x2729,
                (int)(char)((undefined1 *)&DAT_2729_4d91)[uVar18]);
        SOut((undefined1 *)&OSTR,0x2729,0xac,uVar18 * 6 + 0x46,CONCAT11(0x27,WT1),0xffff,1);
      }
      cVar6 = COut(CONCAT11(0x27,((undefined1 *)&DAT_2729_4d9b)[uVar18]),0xde,uVar18 * 6 + 0x46,
                   CONCAT11(0x27,WT1),0xffff);
      if (cVar6 == '\0') {
        sprintf((char *)&OSTR,(char *)0x2729,(char *)s_CHR__d_2729_4355,0x2729,
                (int)(char)((undefined1 *)&DAT_2729_4d9b)[uVar18]);
        SOut((undefined1 *)&OSTR,0x2729,0xe0,uVar18 * 6 + 0x46,CONCAT11(0x27,WT1),0xffff,1);
      }
    }
    SOut((char *)s_F5__Faster_F6__Slower_2729_435c,0x2729,0xa0,0x81,CONCAT11(0x27,WT1),0xffff,1);
    SOut((char *)s_Press_F1_for_help_at_any_time_2729_4373,0x2729,0xa0,0x88,CONCAT11(0x27,WT1),
         0xffff,1);
    uVar16 = stub_Difficulty(0x1da8,(undefined1 *)&BSA,0x2729);
    iVar10 = (int)((ulong)uVar16 >> 0x10);
    sprintf((char *)&OSTR,(char *)0x2729,(char *)s_Current_level_of_difficulty___d__2729_4391,0x2729
            ,(int)uVar16);
    SOut((undefined1 *)&OSTR,0x2729,0xa0,0x8f,CONCAT11(0x27,WT1),0xffff,1);
    ClearIcons();
    CreateIcon(0,0x55,0x9b,0x2d,(char *)s_Continue_2729_43b3,0x2729);
    CreateIcon(1,0x8c,0x9b,0x2d,(char *)s_Abort_2729_43bc,0x2729);
    CreateIcon(2,0xc3,0x9b,0x2d,(char *)s_Prefs_2729_43c2,0x2729);
    uVar17 = 0;
    iVar7 = EIcIncom(0,0,0);
    uVar8 = iVar7 + 1;
  } while (3 < uVar8);
  bVar15 = (uVar8 & 0x7fff) == 0;
  switch(uVar8) {
  case 0:
    while( true ) {
      unaff_SI = (uint *)((int)unaff_SI + 1);
      ((char *)((int)&param_6 + 1))[(int)unaff_SI] =
           ((char *)((int)&param_6 + 1))[(int)unaff_SI] + '\x01';
      if (-1 < *(int *)((int)(undefined2 *)&DAT_2729_23b7 + uVar8 * iVar10)) {
        uVar17 = 0;
        MoveMan((int)(undefined2 *)&Men1 + uVar18 * 0x13,0x2729,1);
        if ((*(int *)((int)(undefined2 *)&DAT_2729_23b7 + uVar18 * 0x13) != 0xb) && (uVar18 != 0)) {
          uStack_6 = uStack_6 + 1;
        }
      }
      uVar8 = uVar18 + 1;
      if (0x14 < (int)uVar8) break;
      iVar10 = 0x13;
      uVar18 = uVar8;
    }
    if (Tick3 == '\0') {
      if (uStack_6 != DAT_2729_379c) {
        DAT_2729_379c = uStack_6;
        uVar17 = 0x100;
      }
      if (DAT_2729_23bb != DAT_2729_3798) {
        DAT_2729_3798 = DAT_2729_23bb;
        uVar17 = 0x100;
      }
      if ((DAT_2729_4b95 != '\0') && (DAT_2729_23c1 != caphas1)) {
        caphas1 = DAT_2729_23c1;
        uVar17 = 0x100;
      }
    }
    uStack_6 = 0;
    for (iVar7 = 0; bVar11 = (byte)((uint)uVar17 >> 8), iVar7 < 0x15; iVar7 = iVar7 + 1) {
      if (-1 < *(int *)((int)(undefined2 *)&DAT_2729_2546 + iVar7 * 0x13)) {
        uVar17 = 0;
        MoveMan((int)(undefined2 *)&Men2 + iVar7 * 0x13,0x2729,2);
        if ((*(int *)((int)(undefined2 *)&DAT_2729_2546 + iVar7 * 0x13) != 0xb) && (iVar7 != 0)) {
          uStack_6 = uStack_6 + 1;
        }
      }
    }
    if (Tick3 == '\0') {
      if (uStack_6 != DAT_2729_379e) {
        DAT_2729_379e = uStack_6;
        bVar11 = 1;
      }
      if (DAT_2729_254a != DAT_2729_379a) {
        DAT_2729_379a = DAT_2729_254a;
        bVar11 = 1;
      }
      if ((DAT_2729_4b95 != '\0') && (DAT_2729_2550 != caphas2)) {
        caphas2 = DAT_2729_2550;
        bVar11 = 1;
      }
    }
    return (uint)bVar11;
  case 2:
    while (in_CX = in_CX + -1, in_CX != 0 && bVar15) {
      puVar1 = (uint *)((int)register0x00000010 + -2 + (int)unaff_SI);
      *puVar1 = *puVar1 << 5 | *puVar1 >> 0xb;
      unaff_SI[iVar7 + -0x4fe] = unaff_SI[iVar7 + -0x4fe] | (uint)unaff_SI;
      puVar1 = unaff_SI;
      *puVar1 = *puVar1 << 5 | *puVar1 >> 0xb;
      bVar11 = (char)((uint)iVar10 >> 8) + (char)unaff_SI[iVar7 + -0x3fff];
      iVar10 = (uint)bVar11 << 8;
      bVar15 = bVar11 == 0;
    }
    bVar15 = false;
    pcVar4 = (code *)swi(0x21);
    uVar17 = (*pcVar4)();
    if (bVar15) {
      uVar18 = _DOSERROR(uVar17);
    }
    else {
      *param_4 = uVar17;
      uVar18 = 0;
    }
    return uVar18;
  case 3:
    if ((char)uVar8 == '\0') {
      cVar6 = InitCTVoice();
      if (cVar6 == '\0') {
        CTVoiceSetBase(param_3);
        CTVoiceSetInt((undefined2 *)param_4);
        CTVoiceSetStatusAdr(0x9e,0x2729);
        CTVoiceSpeaker(1);
        uVar8 = 0;
      }
      else {
        uVar8 = (uint)(byte)(cVar6 + 4);
      }
    }
    return uVar8;
  }
  out(0x3ce,5);
  bVar11 = in(0x3cf);
  out(0x3cf,bVar11 & 0xfc | 1);
  uVar18 = CONCAT11((char)((uint)param_2 * 4),(char)((uint)param_2 * 4 >> 8)) | 0xa000;
  uVar8 = CONCAT11((char)((uint)param_4._2_1_ * 4),(char)((uint)param_4._2_1_ * 4 >> 8)) | 0xa000;
  puVar13 = (undefined1 *)((param_3 >> 2) + (int)(undefined2 *)param_4 * 0x50);
  puVar14 = (undefined1 *)((param_5 >> 2) + param_6 * 0x50);
  param_7 = param_7 >> 2;
  bVar12 = 0x50 - param_7;
  iVar7 = 0;
  if (param_9 == 0) {
    out(0x3c4,0xf02);
    do {
      for (uVar9 = (uint)param_7; uVar9 != 0; uVar9 = uVar9 - 1) {
        puVar3 = puVar14;
        puVar14 = puVar14 + 1;
        puVar2 = puVar13;
        puVar13 = puVar13 + 1;
        *puVar3 = *puVar2;
      }
      puVar14 = puVar14 + bVar12;
      puVar13 = puVar13 + bVar12;
      param_8 = param_8 + -1;
    } while (param_8 != '\0');
  }
  else {
    out(0x3c4,2);
    bVar5 = *param_10;
    bVar15 = false;
    do {
      iVar10 = CONCAT11((char)((uint)iVar7 >> 8),param_7);
      do {
        while( true ) {
          iVar7 = iVar10;
          out(0x3c5,bVar5);
          puVar3 = puVar14;
          puVar14 = puVar14 + 1;
          puVar2 = puVar13;
          puVar13 = puVar13 + 1;
          *puVar3 = *puVar2;
          bVar15 = (bool)(bVar15 ^ 1);
          if (bVar15) break;
          param_10 = param_10 + 1;
          bVar5 = *param_10;
          iVar10 = iVar7 + -1;
          if (iVar7 + -1 == 0) goto LAB_1000_0403;
        }
        bVar5 = bVar5 >> 4;
        iVar10 = iVar7 + -1;
      } while (iVar7 + -1 != 0);
LAB_1000_0403:
      iVar7 = iVar7 + -1;
      puVar14 = puVar14 + bVar12;
      puVar13 = puVar13 + bVar12;
      param_8 = param_8 + -1;
    } while (param_8 != '\0');
  }
  out(0x3ce,CONCAT11(bVar11,5));
  return CONCAT11(bVar11,5);
}


// ==== 1584:6a69 WaitSoundOff

/* WaitSoundOff() */

void __cdecl16far WaitSoundOff(void)

{
  char cVar1;
  
  if (SNDLoaded != '\0') {
    if (DAT_2729_4da5 == '\x01') {
      do {
        cVar1 = CTVSoundCheck();
      } while (cVar1 != '\0');
    }
    else {
      do {
        cVar1 = DSPSoundCheck();
      } while (cVar1 != '\0');
    }
  }
  return;
}


// ==== 1584:6a96 PlayRound_1584

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* PlayRound() */

void __cdecl16far PlayRound_1584(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  int iVar4;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined1 uVar7;
  undefined1 extraout_AH_03;
  undefined1 extraout_AH_04;
  undefined1 extraout_AH_05;
  undefined1 extraout_AH_06;
  undefined1 extraout_AH_07;
  int iVar5;
  int iVar6;
  undefined1 extraout_AH_08;
  undefined1 extraout_AH_09;
  uint uVar8;
  undefined2 *local_10;
  char local_b;
  char local_a;
  char local_9;
  undefined2 local_8;
  uint local_6;
  
  local_b = '\0';
  Comet = 0xffff;
  Expln = -1;
  Lgtn = 0xffff;
  CarS2 = 0xffff;
  CarS1 = 0xffff;
  CatS2 = -1;
  CatS1 = -1;
  CarL2 = 0;
  CarL1 = 0;
  CatL2 = 0;
  CatL1 = 0;
  for (local_10 = (undefined2 *)&Men1; local_10 < (undefined2 *)&Men2;
      local_10 = (undefined2 *)((int)local_10 + 0x13)) {
    local_10[3] = 0xffff;
  }
  for (local_10 = (undefined2 *)&Men2; local_10 < (undefined2 *)&Trees;
      local_10 = (undefined2 *)((int)local_10 + 0x13)) {
    local_10[3] = 0xffff;
  }
  InitPXS();
  if (*DAT_2729_378e == '\0') {
    DAT_2729_37c8 = 0;
  }
  else {
    if (DAT_2729_37c4 != '\0') {
      CatS1 = 0;
    }
    if (DAT_2729_37c6 != '\0') {
      CarS1 = 0;
    }
    SetUpMen((undefined2 *)&Men1,0x2729,DAT_2729_379c + 1,DAT_2729_3798,1,0xc,DAT_2729_37a4 + -9,0,1
            );
  }
  if (*DAT_2729_3792 == '\0') {
    DAT_2729_37c9 = 0;
  }
  else {
    if (DAT_2729_37c5 != '\0') {
      CatS2 = 0;
    }
    if (DAT_2729_37c7 != '\0') {
      CarS2 = 0;
    }
    SetUpMen((undefined2 *)&Men2,0x2729,DAT_2729_379e + 1,DAT_2729_379a,0x12f,0x137,
             DAT_2729_37a6 + -9,1,1);
  }
  SetUpIngr();
  SetUpTrees(DAT_2729_37ae,0);
  SetUpMonsters(CONCAT11(extraout_AH,(undefined1)DAT_2729_37be));
  SetUpWipfs(CONCAT11(extraout_AH_00,(undefined1)DAT_2729_37c0),
             CONCAT11(extraout_AH_00,DAT_2729_37c3));
  SetUpWeather();
  SetDAC(0,0x100,(undefined *)&CPal,0x2729);
  bVar1 = RTCTime(4);
  iVar4 = (uint)bVar1 * 0xe10;
  bVar1 = RTCTime(2);
  iVar4 = iVar4 + (uint)bVar1 * 0x3c;
  bVar1 = RTCTime(0);
  local_6 = 0;
  TimeSpeed(local_8,CONCAT11(0x27,(undefined1)DAT_2729_4b96));
  Tick3 = '\0';
  Tick2 = '\0';
  do {
    Toggle((undefined1 *)&CPGE,0x2729);
    DrawScr();
    PPage(CONCAT11(0x27,CPGE));
    ExecPXS();
    cVar2 = MoveMen();
    if (cVar2 != '\0') {
      TitleBars(3);
    }
    MoveRocks();
    MoveTrees();
    if (DAT_2729_37ac != 0) {
      MoveComet();
    }
    MoveMonsters();
    MoveWipfs();
    CheckRocks((undefined2 *)&Men1,0x2729);
    CheckRocks((undefined2 *)&Men2,0x2729);
    uVar7 = extraout_AH_01;
    if ((DAT_2729_37c4 != '\0') && (CatS1 != 0)) {
      MoveCat(0,CONCAT11(extraout_AH_01,DAT_2729_37c4),(int *)&CatS1,0x2729,CatL1,DAT_2729_37a4);
      uVar7 = extraout_AH_02;
    }
    if ((DAT_2729_37c5 != '\0') && (CatS2 != 0)) {
      MoveCat(1,CONCAT11(uVar7,DAT_2729_37c5),(int *)&CatS2,0x2729,CatL2,DAT_2729_37a6);
    }
    if (DAT_2729_37c6 != '\0') {
      CheckCar((undefined2 *)&CarS1,0x2729,(undefined2 *)&CarL1,0x2729,(undefined2 *)&Men1,0x2729,
               DAT_2729_37a4,0);
    }
    if (DAT_2729_37c7 != '\0') {
      CheckCar((undefined2 *)&CarS2,0x2729,(undefined2 *)&CarL2,0x2729,(undefined2 *)&Men2,0x2729,
               DAT_2729_37a6,1);
    }
    if (DAT_2729_37aa != 0) {
      MoveLight();
    }
    if (-1 < Expln) {
      Expln = Expln + -1;
    }
    FPhase = FPhase + 1;
    if (7 < FPhase) {
      FPhase = 0;
    }
    if (((LowFPS == '\0') || ((LowFPS != '\0' && (Tick2 == '\0')))) && (BSA == 1)) {
      CheckFight();
    }
    if (Tick2 != '\0') {
      MoveWeather();
      uVar7 = extraout_AH_03;
      if (DAT_2729_37ae != 0) {
        CheckTrees((undefined2 *)&Men1,0x2729,0x15);
        CheckTrees((undefined2 *)&Men2,0x2729,0x15);
        CheckTrees((undefined2 *)&Wipf,0x2729,0xf);
        uVar7 = extraout_AH_04;
      }
      if ((((DAT_2729_37c4 != '\0') && (CatS1 == 0)) &&
          (CheckCat(0,CONCAT11(uVar7,DAT_2729_37c4),(undefined2 *)&Men1,0x2729,(int *)&CatS1,0x2729,
                    (undefined2 *)&CatL1,0x2729,DAT_2729_37a4), uVar7 = extraout_AH_05, CatS1 == 0))
         && (1 < BSA)) {
        CheckCat(0,CONCAT11(extraout_AH_05,DAT_2729_37c4),(undefined2 *)&Men2,0x2729,(int *)&CatS1,
                 0x2729,(undefined2 *)&CatL1,0x2729,DAT_2729_37a4);
        uVar7 = extraout_AH_06;
      }
      if (((DAT_2729_37c5 != '\0') && (CatS2 == 0)) &&
         ((CheckCat(1,CONCAT11(uVar7,DAT_2729_37c5),(undefined2 *)&Men2,0x2729,(int *)&CatS2,0x2729,
                    (undefined2 *)&CatL2,0x2729,DAT_2729_37a6), CatS2 == 0 && (1 < BSA)))) {
        CheckCat(1,CONCAT11(extraout_AH_07,DAT_2729_37c5),(undefined2 *)&Men1,0x2729,(int *)&CatS2,
                 0x2729,(undefined2 *)&CatL2,0x2729,DAT_2729_37a6);
      }
    }
    if ((*DAT_2729_378e != '\0') && (DAT_2729_23b7 == 0xb)) {
      local_b = '\x01';
    }
    if ((*DAT_2729_3792 != '\0') && (DAT_2729_2546 == 0xb)) {
      local_b = '\x01';
    }
    Toggle((char *)&Tick2,0x2729);
    Tick3 = Tick3 + '\x01';
    if (Tick3 == '\x03') {
      Tick3 = '\0';
    }
    bVar3 = RTCTime(4);
    iVar5 = (uint)bVar3 * 0xe10;
    bVar3 = RTCTime(2);
    iVar5 = iVar5 + (uint)bVar3 * 0x3c;
    bVar3 = RTCTime(0);
    uVar8 = (iVar5 + (uint)bVar3) - (iVar4 + (uint)bVar1);
    if (uVar8 != local_6) {
      TimeSpeed(uVar8,CONCAT11(0x27,(undefined1)DAT_2729_4b96));
      local_6 = uVar8;
      if (uVar8 % 5 == 0) {
        if (BSA == 2) {
          if (DAT_2729_37b2 == 0) {
            local_b = '\x01';
          }
        }
        else if (BSA == 3) {
          if (DAT_2729_37be == 0) {
            local_b = '\x01';
          }
        }
        else if ((BSA == 4) && (DAT_2729_37c0 == 0)) {
          local_b = '\x01';
        }
      }
    }
    if (DAT_2729_4b96 != 10) {
      delay((int)(200 / (long)DAT_2729_4b96));
    }
    if ((SNDLoaded != '\0') && (cVar2 = Inside(STP,STP >> 0xf,0,0,0xe,0), cVar2 != '\0')) {
      if (DAT_2729_4da5 == '\x01') {
        cVar2 = CTVSoundCheck();
        if (cVar2 == '\0') {
          CTVPlaySound(*(undefined2 *)((undefined *)&Sound + STP * 4),
                       *(undefined2 *)(STP * 4 + 0x3dd5));
        }
      }
      else {
        cVar2 = DSPSoundCheck();
        if (cVar2 == '\0') {
          DSPPlaySound(*(undefined2 *)((undefined *)&Sound + STP * 4),
                       *(undefined2 *)(STP * 4 + 0x3dd5));
        }
      }
    }
    STP = -1;
    if ((SNDLoaded != '\0') && (DAT_2729_4da5 == '\x02')) {
      DSPSoundCheck();
    }
    local_a = '\0';
    local_9 = '\0';
    iVar6 = kbhit();
    iVar5 = 0;
    if (iVar6 != 0) {
      local_9 = getch();
      iVar5 = (int)local_9;
      if (iVar5 == 0) {
        iVar5 = getch();
        local_a = (char)iVar5;
      }
    }
    uVar7 = (undefined1)((uint)iVar5 >> 8);
    if (local_9 == '\x1b') {
      WaitSoundOff();
      local_b = SeqOptions(CONCAT11(0x27,CPGE));
      TitleBars(3);
      uVar7 = extraout_AH_08;
    }
    if (local_a == ';') {
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__THE_BATTLE_SEQUENCE_2729_43db;
      LPage(CONCAT11(0x27,CPGE));
      WaitSoundOff();
      Help();
      uVar7 = extraout_AH_09;
    }
    cVar2 = GameControl(CONCAT11(uVar7,local_9),CONCAT11(uVar7,local_a));
    if (cVar2 == '\x01') {
      TimeSpeed(uVar8,CONCAT11(0x27,(undefined1)DAT_2729_4b96));
    }
    if (cVar2 == '\x02') {
      TitleBars(3);
    }
  } while (local_b == '\0');
  WaitSoundOff();
  while (iVar4 = kbhit(), iVar4 != 0) {
    getch();
  }
  SetDAC(0,0x100,(undefined *)&CPal,0x2729);
  LPage(CONCAT11(0x27,CPGE));
  PPage(CONCAT11(0x27,CPGE));
  DeInitPXS();
  DAT_2729_378c = local_6;
  return;
}


// ==== 1584:7137 InitBS

/* InitBS() */

uint __cdecl16far InitBS(void)

{
  char cVar1;
  uint uVar2;
  undefined1 extraout_AH;
  
  IMsgOut((char *)s_Init_game_graphics____2729_43f0,0x2729);
  uVar2 = LoadAGC2PageOld((char *)s_CLONK_BS_AGC_2729_4406,0x2729,2,0,0,0,0,0,0,0,0,
                          (char *)s_CLONK_APE_SCRAM_2729_4413,0x2729);
  if ((char)uVar2 == '\0') {
    cVar1 = LoadCPal((char *)s_CLONK_BS_PAL_2729_4423,0x2729,(undefined *)&CPal,0x2729,2);
    uVar2 = 0;
    if (cVar1 != '\0') {
      BatSeqSpriteGen();
      Randomize3();
      return CONCAT11(extraout_AH,1);
    }
  }
  return uVar2 & 0xff00;
}


// ==== 1584:7194 DeInitBS

/* DeInitBS() */

void __cdecl16far DeInitBS(void)

{
  if (SNDLoaded != '\0') {
    BatSeqSoundDeGen();
  }
  BatSeqSpriteDeGen();
  return;
}


// ==== 1584:71a8 BattleSequence

/* BattleSequence(BSSTATUS&) */

undefined2 __cdecl16far BattleSequence(undefined2 param_1,undefined2 param_2)

{
  char cVar1;
  byte bVar2;
  undefined2 uVar3;
  long *plVar4;
  undefined1 extraout_AH;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  int local_4;
  
  LowMem = '\0';
  DrawWindow(0x5f,0x5c,0xe1,0x6a);
  uVar8 = 1;
  uVar7 = 0xffff;
  uVar3 = CONCAT11(0x27,WT1);
  uVar6 = 0x61;
  uVar5 = 0xa0;
  plVar4 = random((long *)0x3);
  SOut(*(undefined2 *)((char *)s_0D___D__VD___SOUND_LOADING_ERROR_2729_41fa + (int)plVar4 * 4),
       *(undefined2 *)((char *)s_0D___D__VD___SOUND_LOADING_ERROR_2729_41fa + 2 + (int)plVar4 * 4),
       uVar5,uVar6,uVar3,uVar7,uVar8);
  SCOPY_(param_1,param_2,(undefined1 *)&BSA,0x2729);
  for (local_4 = 0; local_4 < 2; local_4 = local_4 + 1) {
    MemCopy(local_4 * 0x300 + (uint)DAT_2729_3796 * 0x18 + 0x382c,0x2729,local_4 * 0x300 + 0x388c,
            0x2729,0x18,0);
    MemCopy(local_4 * 0x300 + (uint)DAT_2729_3797 * 0x18 + 0x382c,0x2729,local_4 * 0x300 + 0x38a4,
            0x2729,0x18,0);
  }
  cVar1 = CreateBack(3);
  if (cVar1 == '\0') {
    uVar3 = 0;
  }
  else {
    if (DAT_2729_4da5 == '\x01') {
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__SOUND_CARD_INIT_ERROR_2729_4467;
      bVar2 = InitCTVSound(0x4daa,0x2729,DAT_2729_4da6,DAT_2729_4da8);
      if (bVar2 == 0) {
        if (SNDLoaded == '\0') {
          BatSeqSoundGen();
        }
      }
      else {
        SCopy(*(undefined2 *)((uint)bVar2 * 4 + 0xa0),*(undefined2 *)((uint)bVar2 * 4 + 0xa2),
              (undefined1 *)&OSTR,0x2729,100);
        if (bVar2 == 1) {
          sprintf((char *)&OSTR,(char *)0x2729,(char *)s__s_DRV_CT_VOICE_DRV_not_found__M_2729_447e,
                  0x2729,0x4daa,0x2729);
        }
        EmMessage((undefined1 *)&OSTR,0x2729);
      }
    }
    else if (DAT_2729_4da5 == '\x02') {
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__SOUND_CARD_INIT_ERROR_2729_44c8;
      cVar1 = InitDSPSound((undefined2 *)&DAT_2729_4da6,0x2729);
      if (cVar1 == '\0') {
        EmMessage((char *)s_Sound_init_error_2729_44df,0x2729);
      }
      else if (SNDLoaded == '\0') {
        BatSeqSoundGen();
      }
    }
    PlayRound_1584();
    if (DAT_2729_4da5 == '\x01') {
      DeInitCTVSound();
    }
    else if (DAT_2729_4da5 == '\x02') {
      DeInitDSPSound();
    }
    if (LowMem != '\0') {
      EmMessage((char *)s_Note__During_the_battle_sequence_2729_44f0,0x2729);
    }
    SCOPY_((undefined1 *)&BSA,0x2729,param_1,param_2);
    uVar3 = CONCAT11(extraout_AH,1);
  }
  return uVar3;
}


// ==== 1584:73ed random

/* random(int) */

long * __cdecl16far random(long *__return_storage_ptr__)

{
  long *plVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar4 = 0;
  uVar3 = 0x8000;
  rand();
  iVar2 = (int)__return_storage_ptr__ >> 0xf;
  uVar3 = LXMUL_(uVar3,uVar4);
  plVar1 = (long *)LDIV_(0x1000,uVar3,iVar2);
  return plVar1;
}


// ==== 1584:7411 DrawSkyPix

/* DrawSkyPix(int, int) */

void __cdecl16far DrawSkyPix(undefined2 param_1,int param_2)

{
  long *plVar1;
  int iVar2;
  
  plVar1 = random((long *)0x5);
  iVar2 = (param_2 + -0x14) / 5;
  SPixA(param_1,param_2,
        CONCAT11((char)((uint)iVar2 >> 8),
                 (char)iVar2 + ((int)plVar1 < (param_2 + -0x14) % 5) + -0x40));
  return;
}


// ==== 1584:745a DrawGroundPix

/* DrawGroundPix(int, int) */

void __cdecl16far DrawGroundPix(undefined2 param_1,undefined2 param_2)

{
  long *plVar1;
  
  plVar1 = random((long *)0x4);
  SPixA(param_1,param_2,(char)plVar1 + -0x7f);
  return;
}


// ==== 1584:747a PXSPixFree

/* PXSPixFree(int, int) */

bool __cdecl16far PXSPixFree(undefined2 param_1,int param_2)

{
  undefined1 uVar1;
  char cVar2;
  
  uVar1 = GPixA(param_1,param_2 + 0x14,0x7e,0,0x86,0);
  cVar2 = Inside(uVar1,0);
  return cVar2 == '\0';
}


// ==== 1584:74ae Rnd3

/* Rnd3() */

undefined2 __cdecl16far Rnd3(void)

{
  FRndPtr = FRndPtr + 1;
  if (FRndPtr == 500) {
    FRndPtr = 0;
  }
  return ((undefined2 *)&FRndBuf)[FRndPtr];
}


// ==== 1584:74cf DrawTree

/* DrawTree(TREETYPE*) */

void __cdecl16far DrawTree(undefined2 *param_1)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  BSprite(((undefined2 *)param_1)[3] * 0xd + 0x7b6,0x2729,CONCAT11(0x27,CPGE),*param_1,
          ((undefined2 *)param_1)[1] + 0x14);
  return;
}


// ==== 1584:7508 DrawComet

/* DrawComet() */

void __cdecl16far DrawComet(void)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  long *plVar4;
  
  if (-1 < Comet) {
    iVar1 = DAT_2729_354d + 0xe;
    iVar2 = DAT_2729_354b + -2;
    uVar3 = CONCAT11(0x27,CPGE);
    plVar4 = random((long *)0x4);
    ASprite((undefined *)&FireSpr + (int)plVar4 * 0x34,0x2729,uVar3,iVar2,iVar1);
    ASprite(0x1ed1,0x2729,CONCAT11(0x27,CPGE),DAT_2729_354b,DAT_2729_354d + 0x14);
  }
  return;
}


// ==== 1584:7569 DrawMan

/* DrawMan(MANTYPE*, unsigned char) */

void __cdecl16far DrawMan(int *param_1,byte param_2)

{
  int iVar1;
  undefined2 uVar2;
  long *plVar3;
  int iVar4;
  int *piVar5;
  undefined2 uVar6;
  
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  piVar5 = (int *)param_1;
  if ((char)piVar5[9] != '\0') {
    iVar1 = piVar5[1] + 0x12;
    iVar4 = *param_1 + (uint)Tick2;
    uVar2 = CONCAT11(0x27,CPGE);
    plVar3 = random((long *)0x4);
    ASprite((undefined *)&FireSpr + (int)plVar3 * 0x34,0x2729,uVar2,iVar4,iVar1);
  }
  ASprite((piVar5[3] * 8 + (uint)param_2 * 4 + (piVar5[4] >> 1)) * 0x34 + 0x8e1,0x2729,
          CONCAT11(0x27,CPGE),*param_1,piVar5[1] + 0x14);
  return;
}


// ==== 1584:7605 DrawRock

/* DrawRock(ROCKTYPE*) */

void __cdecl16far DrawRock(undefined2 *param_1)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  int local_6;
  int local_4;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  puVar1 = (undefined2 *)param_1;
  local_4 = puVar1[6];
  local_6 = puVar1[3];
  if (2 < local_4) {
    local_6 = local_4 + -3;
    local_4 = 3;
  }
  ASprite((undefined *)&RckSpr + (local_6 + local_4 * 4) * 0x34,0x2729,CONCAT11(0x27,CPGE),*param_1,
          puVar1[1] + 0x14);
  return;
}


// ==== 1584:766f DrawMonster

/* DrawMonster(int) */

void __cdecl16far DrawMonster(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int local_4;
  
  iVar2 = *(int *)(param_1 * 0x13 + 0x35f9);
  cVar1 = Inside(iVar2,iVar2 >> 0xf,0,0,10,0);
  if (cVar1 != '\0') {
    if (*(int *)(param_1 * 0x13 + 0x3603) < 0) {
      BSprite((*(int *)(param_1 * 0x13 + 0x3603) + 8 >> 1) * 0xd + 0x8ad,0x2729,CONCAT11(0x27,CPGE),
              *(int *)((undefined *)&Mons + param_1 * 0x13) + 2,
              *(int *)(param_1 * 0x13 + 0x35f5) + 0x14);
    }
    else {
      local_4 = *(int *)(param_1 * 0x13 + 0x35f9);
      if (6 < local_4) {
        local_4 = local_4 + 1;
      }
      if ((local_4 == 6) &&
         (*(int *)(param_1 * 0x13 + 0x35f7) < *(int *)((undefined *)&Mons + param_1 * 0x13))) {
        local_4 = 7;
      }
      iVar3 = (local_4 + 1) % 2;
      iVar2 = *(int *)(param_1 * 0x13 + 0x35fb) >> 2;
      if (iVar2 == 3) {
        iVar2 = 1;
      }
      iVar2 = iVar2 + -1;
      if (iVar3 != 0) {
        iVar2 = -iVar2;
      }
      ASprite(iVar3 * 0x9c + 0x20a5,0x2729,CONCAT11(0x27,CPGE),
              *(int *)((undefined *)&Mons + param_1 * 0x13) + iVar3 * -8 + 2,
              *(int *)(param_1 * 0x13 + 0x35f5) + 0x16,iVar2);
      ASprite((undefined *)&MonSpr + iVar3 * 0x9c,0x2729,CONCAT11(0x27,CPGE),
              *(int *)((undefined *)&Mons + param_1 * 0x13) + iVar3 * 8 + -6,
              *(int *)(param_1 * 0x13 + 0x35f5) + *(int *)(param_1 * 0x13 + 0x35fb) / 4 + 0x11);
      if (*(int *)(param_1 * 0x13 + 0x35f9) == 6) {
        ASprite(iVar3 * 0x9c + 0x20d9,0x2729,CONCAT11(0x27,CPGE),
                *(undefined2 *)((undefined *)&Mons + param_1 * 0x13),
                *(int *)(param_1 * 0x13 + 0x35f5) + 0x18);
      }
      else {
        ASprite(iVar3 * 0x9c + 0x20d9,0x2729,CONCAT11(0x27,CPGE),
                *(int *)((undefined *)&Mons + param_1 * 0x13) + iVar2,
                (*(int *)(param_1 * 0x13 + 0x35f5) - *(int *)(param_1 * 0x13 + 0x35fb) / 4) + 0x1b);
      }
    }
  }
  if (*(int *)(param_1 * 0x13 + 0x35f9) == 0xb) {
    ASprite(0x21a9,0x2729,CONCAT11(0x27,CPGE),*(undefined2 *)((undefined *)&Mons + param_1 * 0x13),
            *(int *)(param_1 * 0x13 + 0x35f5) + 0x18);
  }
  return;
}


// ==== 1584:7935 DrawCat

/* DrawCat(unsigned char, int, int, int) */

void __cdecl16far DrawCat(byte param_1,int param_2,undefined2 param_3,undefined2 param_4)

{
  char cVar1;
  byte local_3;
  
  local_3 = 0;
  cVar1 = Inside(param_2,param_2 >> 0xf,0,0,0x3b,0);
  if (cVar1 == '\0') {
    cVar1 = Inside(param_2,param_2 >> 0xf,0x3c,0,0x41,0);
    if (cVar1 != '\0') {
      local_3 = (char)param_2 - 0x3c;
    }
  }
  else {
    local_3 = 5 - (char)(param_2 / 10);
  }
  BSprite((uint)param_1 * 0x4e + (uint)local_3 * 0xd + 0x804,0x2729,CONCAT11(0x27,CPGE),param_3,
          param_4);
  return;
}


// ==== 1584:79c7 DrawCar

/* DrawCar(unsigned char, int, int) */

void __cdecl16far DrawCar(byte param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  
  cVar1 = Inside(param_2,param_2 >> 0xf,0,0,0xe,0);
  if (cVar1 != '\0') {
    if (param_1 == 0) {
      iVar2 = 1;
    }
    else {
      iVar2 = -1;
    }
    RWCopy(2,2,0x14,CONCAT11(0x27,CPGE),(param_2 + -0xd) * iVar2 + (uint)param_1 * 0x134,
           param_3 + 0xb,0xc,10,1);
  }
  if (param_2 == 0xf) {
    BSprite(0x8a0,0x2729,CONCAT11(0x27,CPGE),(uint)param_1 * 0x130,param_3 + 0xb);
  }
  cVar1 = Inside(param_2,param_2 >> 0xf,0x10,0,0x21,0);
  if (cVar1 != '\0') {
    if (param_1 == 0) {
      iVar2 = -1;
    }
    else {
      iVar2 = 1;
    }
    RWCopy(2,2,0x14,CONCAT11(0x27,CPGE),(param_2 + -0x12) * iVar2 + (uint)param_1 * 0x134,
           param_3 + 0xb,0xc,10,1);
  }
  return;
}


// ==== 1584:7ac6 DrawLoamPix

/* DrawLoamPix(int, int) */

void __cdecl16far DrawLoamPix(undefined2 param_1,undefined2 param_2)

{
  long *plVar1;
  
  plVar1 = random((long *)0x2);
  SPixA(param_1,param_2,(char)plVar1 + -0x7d);
  return;
}


