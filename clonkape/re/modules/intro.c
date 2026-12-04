// ==== 3200:0000 FlashOutline

/* WARNING: Removing unreachable block (ram,0x000321b8) */
/* FlashOutline() */

uint __cdecl16far FlashOutline(double *param_1)

{
  byte *pbVar1;
  code *pcVar2;
  char cVar3;
  uint uVar4;
  undefined2 extraout_DX;
  int in_BX;
  int unaff_DI;
  undefined2 in_stack_0000000c;
  undefined2 in_stack_0000000e;
  undefined4 in_stack_00000010;
  int local_6;
  
  for (local_6 = 0; local_6 < 0x19; local_6 = local_6 + 1) {
    cVar3 = GPixF(0x117,local_6 + 0x47);
    if (cVar3 == '\x05') {
      SPixF(0x117,local_6 + 0x47,0xeb);
    }
  }
  for (local_6 = 0; local_6 < 0x1e; local_6 = local_6 + 1) {
    cVar3 = GPixF(0x82,local_6 + 0x60);
    if (cVar3 == '\x05') {
      SPixF(0x82,local_6 + 0x60,0xeb);
    }
  }
  pcVar2 = (code *)swi(0x3b);
  (*pcVar2)(0xffd8);
  pcVar2 = (code *)swi(0x38);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x34);
  (*pcVar2)();
  in(extraout_DX);
  pcVar2 = (code *)swi(0x3d);
  (*pcVar2)();
  sin(param_1,(double)CONCAT44(in_stack_00000010,CONCAT22(in_stack_0000000e,in_stack_0000000c)));
  pcVar2 = (code *)swi(0x34);
  uVar4 = (*pcVar2)();
  pbVar1 = (byte *)(in_BX + unaff_DI);
  *pbVar1 = *pbVar1 << 2 | *pbVar1 >> 6;
  return uVar4 ^ 0x2e;
}


// ==== 3200:01bc FlashLight

/* FlashLight(COLORTYPE*) */

undefined2 __cdecl16far FlashLight(undefined2 param_1,undefined2 param_2)

{
  char cVar1;
  undefined2 uVar2;
  undefined1 local_302 [768];
  
  FillMem(local_302);
  ZeroMem(local_302);
  cVar1 = FadeDAC(local_302);
  if (cVar1 == '\0') {
    cVar1 = FadeDAC(param_1,param_2,10);
    if (cVar1 == '\0') {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== 3200:021e Wait

/* Wait(unsigned long) */

undefined2 __cdecl16far Wait(int param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  
  while ((param_2 != 0 || (param_1 != 0))) {
    delay(10);
    bVar2 = param_1 == 0;
    param_1 = param_1 + -1;
    param_2 = param_2 - (uint)bVar2;
    iVar1 = kbhit();
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}


// ==== 3200:0254 RWDLogo

/* RWDLogo() */

undefined2 __cdecl16far RWDLogo(void)

{
  char cVar1;
  undefined2 uVar2;
  int iVar3;
  undefined1 local_602 [6];
  undefined2 uStack_5fc;
  undefined2 uStack_5fa;
  undefined1 *puStack_5f8;
  undefined1 local_341 [63];
  undefined1 local_302 [768];
  
  ZeroMem(local_602);
  FillMem(local_341);
  SetDAC(0,0x100,local_602);
  LPage(0);
  PPage(0);
  ClPage();
  cVar1 = LoadAGC2PageOld(0x1cc,0x2729,1,0x23,0x3c,0,0,0,0,local_302);
  if (cVar1 == '\0') {
    CPage(1,0);
    LPage(0);
    cVar1 = FlashOutline();
    if (cVar1 == '\0') {
      puStack_5f8 = (undefined1 *)0x2305;
      cVar1 = FlashLight();
      if (cVar1 == '\0') {
        puStack_5f8 = (undefined1 *)0x2316;
        cVar1 = Wait();
        if (cVar1 == '\0') {
          puStack_5f8 = local_602;
          uStack_5fa = 0x1000;
          uStack_5fc = 0x232f;
          ZeroMem();
          puStack_5f8 = (undefined1 *)0x1d32;
          uStack_5fa = 0x233f;
          cVar1 = FadeDAC();
          if (cVar1 == '\0') {
            return 0;
          }
        }
      }
    }
    iVar3 = getch();
    if (iVar3 == 0x1b) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== 3200:035e TitleCross

/* TitleCross() */

undefined2 __cdecl16far TitleCross(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint local_6;
  int local_4;
  
  local_4 = 0;
  do {
    if (0x207 < local_4) {
      return 0;
    }
    local_6 = 0;
    while( true ) {
      iVar6 = (int)local_6 >> 0xf;
      iVar7 = local_4 + 1 >> 0xf;
      uVar8 = local_6;
      uVar5 = Min(local_4 + 1,iVar7,200,0);
      if ((iVar7 <= iVar6) && ((iVar7 < iVar6 || (uVar5 < uVar8)))) break;
      LPage(1);
      uVar1 = GPixF(local_4 - local_6,local_6);
      uVar2 = GPixF((0x140 - local_4) + local_6,199 - local_6);
      uVar3 = GPixF((local_4 - local_6) + 1,local_6);
      uVar4 = GPixF((local_6 - local_4) + 0x13f,199 - local_6);
      LPage(0,uVar4);
      SPixF(local_4 - local_6,local_6,CONCAT11(extraout_AH,uVar1));
      SPixF((0x140 - local_4) + local_6,199 - local_6,CONCAT11(extraout_AH_00,uVar2));
      SPixF((local_4 - local_6) + 1,local_6,CONCAT11(extraout_AH_01,uVar3));
      SPixF((local_6 - local_4) + 0x13f,199 - local_6,CONCAT11(extraout_AH_02,uVar4));
      iVar6 = kbhit();
      if (iVar6 != 0) {
        return 1;
      }
      local_6 = local_6 + 1;
    }
    local_4 = local_4 + 4;
  } while( true );
}


// ==== 3200:04a2 APEIntro

/* APEIntro() */

undefined2 __cdecl16far APEIntro(void)

{
  char cVar1;
  undefined2 uVar2;
  int iVar3;
  undefined1 local_302 [768];
  
  ZeroMem(local_302);
  ClPage();
  cVar1 = LoadAGC2PageOld(0x1e8,0x2729,1,0,0,0,0,0,0,0,0,0x1f2,0x2729);
  if (cVar1 == '\0') {
    cVar1 = TitleCross();
    if (((cVar1 == '\0') && (cVar1 = Wait(500,0), cVar1 == '\0')) &&
       (cVar1 = FadeDAC(local_302), cVar1 == '\0')) {
      return 0;
    }
    iVar3 = getch();
    if (iVar3 == 0x1b) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== 3200:0533 Intro

/* Intro() */

undefined2 __cdecl16far Intro(void)

{
  int iVar1;
  undefined2 uVar2;
  
  iVar1 = kbhit();
  if ((iVar1 != 0) && (iVar1 = getch(), iVar1 == 0x1b)) {
    return 0x1b;
  }
  uVar2 = RWDLogo();
  if ((char)uVar2 == '\0') {
    uVar2 = APEIntro();
  }
  return uVar2;
}


