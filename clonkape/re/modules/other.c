// ==== 238d:0017 _OVRINIT

/* WARNING: Removing unreachable block (ram,0x00023995) */
/* WARNING: Removing unreachable block (ram,0x000239a4) */
/* WARNING: Removing unreachable block (ram,0x000239f5) */
/* WARNING: Removing unreachable block (ram,0x00023a02) */
/* WARNING: Removing unreachable block (ram,0x000239ef) */
/* WARNING: Removing unreachable block (ram,0x0002399c) */

undefined2 __stdcall16far _OVRINIT(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  bool bVar4;
  char *local_16;
  
  uVar3 = uRam0002000c;
  bVar4 = false;
  if (*(int *)0xa0 == 0) {
    uVar3 = 0;
  }
  else {
    uVar2 = FUN_238d_01c8();
    if (bVar4) {
      bVar4 = false;
      uVar2 = FUN_238d_01bc();
      if ((bVar4) && (uVar2 = FUN_238d_020d(), bVar4)) {
        return 0xfffe;
      }
    }
    bVar4 = false;
    *(undefined2 *)0xb8 = uVar2;
    FUN_238d_0292();
    if ((!bVar4) && (local_16 == (char *)s_Init_Test_CT_VOICE_2729_5a40 + 0xd)) {
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)();
      FUN_238d_0292();
    }
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    uVar3 = 0xffff;
  }
  return uVar3;
}


// ==== 238d:0147 FUN_238d_0147

void __cdecl16far FUN_238d_0147(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined2 in_BX;
  undefined2 unaff_ES;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)(in_BX);
  *(undefined2 *)0x2 = in_stack_00000000;
  *(undefined2 *)0x4 = in_stack_00000002;
  if (*(int *)0xb8 == 0) {
    pcVar1 = (code *)swi(0x21);
    uVar2 = (*pcVar1)();
    *(undefined2 *)0xb8 = uVar2;
  }
  else {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    *(undefined2 *)0xb8 = 0;
  }
  return;
}


// ==== 238d:019a _OVREXIT

void __cdecl16far _OVREXIT(void)

{
  undefined2 uVar1;
  
  uVar1 = uRam0002000c;
  if (*(int *)0xb8 != 0) {
    FUN_238d_0147(0x2729);
  }
  (*(code *)*(undefined2 *)0x14)(0x2000);
  (*(code *)*(undefined2 *)&LAB_2729_0010_2)(0x2000);
  return;
}


// ==== 238d:01bc FUN_238d_01bc

void __cdecl16near FUN_238d_01bc(void)

{
  FUN_238d_026a(0x2729);
  return;
}


// ==== 238d:01c8 FUN_238d_01c8

void __cdecl16near FUN_238d_01c8(void)

{
  char *pcVar1;
  char cVar2;
  code *pcVar3;
  undefined2 uVar4;
  byte bVar5;
  char *pcVar6;
  char *pcVar7;
  
  pcVar3 = (code *)swi(0x21);
  bVar5 = (*pcVar3)();
  uVar4 = uRam00027307;
  if (2 < bVar5) {
    uRam00027296 = 0x20;
    pcVar7 = (char *)0x0;
    do {
      do {
        pcVar6 = pcVar7;
        pcVar7 = pcVar6 + 1;
      } while (*pcVar6 != '\0');
      pcVar7 = pcVar6 + 2;
    } while (pcVar6[1] != '\0');
    pcVar6 = pcVar6 + 4;
    pcVar7 = (char *)&LAB_2729_001c;
    do {
      pcVar1 = pcVar6;
      pcVar6 = pcVar6 + 1;
      cVar2 = *pcVar1;
      pcVar1 = pcVar7;
      pcVar7 = pcVar7 + 1;
      *pcVar1 = cVar2;
    } while (cVar2 != '\0');
    FUN_238d_026a();
  }
  return;
}


// ==== 238d:020d FUN_238d_020d

void __cdecl16near FUN_238d_020d(void)

{
  byte *pbVar1;
  byte *pbVar2;
  byte bVar3;
  byte *pbVar4;
  byte bVar5;
  int iVar6;
  byte *pbVar7;
  byte *pbVar8;
  undefined2 uVar9;
  bool bVar10;
  undefined2 uVar11;
  
  uVar11 = 0x2729;
  pbVar7 = (byte *)0x0;
  bVar10 = true;
  do {
    pbVar8 = (byte *)&LAB_2729_0010;
    iVar6 = 5;
    do {
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      pbVar4 = pbVar8;
      pbVar8 = pbVar8 + 1;
      pbVar1 = pbVar7;
      pbVar7 = pbVar7 + 1;
      bVar10 = *pbVar1 == *pbVar4;
    } while (bVar10);
    uVar9 = uRam00027307;
    if (bVar10) {
      do {
        if (*pbVar7 == 0) {
          return;
        }
        pbVar8 = (byte *)&LAB_2729_001c;
        bVar5 = 0;
        while( true ) {
          pbVar2 = pbVar7 + 1;
          bVar3 = *pbVar7;
          if ((bVar3 == 0) || (pbVar7 = pbVar2, bVar3 == 0x3b)) break;
          pbVar1 = pbVar8;
          pbVar8 = pbVar8 + 1;
          *pbVar1 = bVar3;
          bVar5 = bVar3;
        }
        bVar10 = bVar5 < 0x3a;
        if ((bVar5 != 0x3a) && (bVar10 = bVar5 < 0x5c, bVar5 != 0x5c)) {
          *pbVar8 = 0x5c;
        }
        FUN_238d_026a(pbVar7,uVar9,uVar11);
      } while (bVar10);
      return;
    }
    pbVar7 = pbVar7 + -1;
    do {
      pbVar1 = pbVar7;
      pbVar7 = pbVar7 + 1;
    } while (*pbVar1 != 0);
    bVar10 = false;
    if (*pbVar7 == 0) {
      return;
    }
  } while( true );
}


// ==== 238d:026a FUN_238d_026a

void __cdecl16near FUN_238d_026a(void)

{
  char *pcVar1;
  char cVar2;
  code *pcVar3;
  int iVar4;
  int unaff_BP;
  char *pcVar5;
  char *unaff_DI;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  int iVar6;
  
  iVar6 = (int)((ulong)*(undefined4 *)(unaff_BP + 6) >> 0x10);
  pcVar5 = (char *)(char *)*(undefined4 *)(unaff_BP + 6);
  if (iVar6 != 0 || pcVar5 != (char *)0x0) {
    iVar4 = 0xc;
    do {
      pcVar1 = pcVar5;
      pcVar5 = pcVar5 + 1;
      cVar2 = *pcVar1;
      pcVar1 = unaff_DI;
      unaff_DI = unaff_DI + 1;
      *pcVar1 = cVar2;
      if (cVar2 == '\0') goto LAB_238d_0281;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    *unaff_DI = '\0';
  }
LAB_238d_0281:
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  return;
}


// ==== 238d:0292 FUN_238d_0292

void __cdecl16near FUN_238d_0292(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}


// ==== 238d:02a2 _InitModules

undefined2 __cdecl16near _InitModules(void)

{
  uint *puVar1;
  undefined2 uVar2;
  int iVar3;
  uint extraout_DX;
  uint uVar4;
  undefined2 *puVar5;
  undefined2 uVar6;
  bool bVar7;
  
  iRam00020015 = iRam0002730b + 0x10;
  uVar6 = 0x2701;
  uVar4 = 0;
  puVar5 = (undefined2 *)0xc0;
  do {
    if (((puVar5[2] & 2) != 0) && (puVar5[1] != 0)) {
      uVar2 = *puVar5;
      *(undefined2 *)&LAB_2729_0010_2 = uVar2;
      if (*(char *)&LAB_2729_0018_2 == -1) {
        *(undefined2 *)&LAB_2729_0010_2 = 0;
      }
      else {
        *(undefined2 *)0x18 = 0x4cd;
        iVar3 = iRam00027336;
        puVar1 = (uint *)0x4;
        bVar7 = CARRY2(*puVar1,uRam00027334);
        *puVar1 = *puVar1 + uRam00027334;
        *(int *)0x6 = *(int *)0x6 + iVar3 + (uint)bVar7;
        FUN_238d_07b4();
        uVar6 = uVar2;
        if (uVar4 < extraout_DX) {
          uVar4 = extraout_DX;
        }
      }
    }
    puVar5 = puVar5 + 4;
  } while (puVar5 < (undefined2 *)0x1e0);
  iRam0002733a = uVar4 + 2;
  return 0;
}


// ==== 238d:0322 FUN_238d_0322

void __cdecl16near FUN_238d_0322(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  undefined2 uVar7;
  
  uVar1 = uRam00027346;
  iRam0002734c = iRam00027342;
  iVar3 = iRam00027342;
  iVar5 = iRam00027342;
  uRam00027340 = uRam00027344;
  while ((iVar4 = iVar3, iVar3 = *(int *)&LAB_2729_0010_2, iVar3 != 0 &&
         (uVar2 = (int)(CONCAT22((*(int *)0x6 - *(int *)0x6) - (uint)(*(uint *)0x4 < *(uint *)0x4),
                                 *(uint *)0x4 - *(uint *)0x4) / 0x10) + uRam00027340, uVar2 <= uVar1
         ))) {
    *(uint *)&LAB_2729_0010 = uRam00027340;
    *(int *)&LAB_2729_001c = iVar3;
    iVar5 = iVar4;
    uRam00027340 = uVar2;
  }
  *(undefined2 *)&LAB_2729_001c = 0;
  if (uRam00027340 != uRam00027344) {
    bVar6 = false;
    FUN_238d_03ef();
    if (!bVar6) {
      uVar7 = 0x2729;
      iVar3 = iRam0002734c;
      do {
        if (*(int *)&DAT_2729_000a != 0) {
          FUN_238d_0428(uVar7);
        }
        if (*(int *)&LAB_2729_000b_1 != 0) {
          FUN_238d_069a();
        }
        *(int *)0xe = iVar3;
        (*(code *)*(undefined2 *)0x16)(0x2000);
        iVar3 = *(int *)&LAB_2729_001c;
      } while (iVar3 != 0);
    }
  }
  return;
}


// ==== 238d:03ef FUN_238d_03ef

void __cdecl16near FUN_238d_03ef(void)

{
  code *pcVar1;
  uint uVar2;
  uint uVar3;
  uint unaff_SI;
  int unaff_DI;
  bool bVar4;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  do {
    uVar3 = 0xfff0;
    if (unaff_DI == 0) {
      uVar3 = unaff_SI;
    }
    bVar4 = false;
    pcVar1 = (code *)swi(0x21);
    uVar2 = (*pcVar1)();
    if (bVar4) {
      return;
    }
    if (uVar2 < uVar3) {
      return;
    }
    bVar4 = unaff_SI < uVar2;
    unaff_SI = unaff_SI - uVar2;
    unaff_DI = unaff_DI - (uint)bVar4;
  } while (unaff_SI != 0 || unaff_DI != 0);
  return;
}


// ==== 238d:0428 FUN_238d_0428

void __cdecl16near FUN_238d_0428(void)

{
  uint uVar1;
  undefined2 *puVar2;
  int iVar3;
  uint uVar4;
  uint in_CX;
  uint uVar5;
  undefined2 *puVar6;
  undefined2 unaff_ES;
  
  uVar1 = *(uint *)0x8;
  puVar6 = (undefined2 *)(uVar1 & 0xf);
  iVar3 = *(int *)&LAB_2729_0010;
  uVar5 = in_CX >> 1;
  do {
    puVar2 = puVar6;
    puVar6 = puVar6 + 1;
    uVar4 = *(uint *)*puVar2;
    *(uint *)*puVar2 = *(uint *)(uVar4 & 0xfff8);
    if ((uVar4 & 1) != 0) {
      FUN_238d_046d();
    }
    uVar5 = uVar5 - 1;
  } while (uVar5 != 0);
  return;
}


// ==== 238d:046d FUN_238d_046d

void __cdecl16near FUN_238d_046d(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined2 in_DX;
  int in_BX;
  int iVar4;
  undefined2 unaff_ES;
  
  uVar1 = CONCAT11(*(undefined1 *)(in_BX + -1),*(undefined1 *)(in_BX + -1)) & 0xf807;
  if (((((char)(uVar1 >> 8) == -0x48) &&
       (uVar2 = CONCAT11(*(undefined1 *)(in_BX + 2),*(undefined1 *)(in_BX + 2)) & 0xf807,
       (char)(uVar2 >> 8) == 'P')) && ((char)uVar2 == (char)uVar1)) &&
     ((uVar1 == (CONCAT11(*(undefined1 *)(in_BX + 3),*(undefined1 *)(in_BX + 3)) & 0xf807) &&
      ((CONCAT11(*(undefined1 *)(in_BX + 6),*(undefined1 *)(in_BX + 6)) & 0xf807) == uVar2)))) {
    iVar4 = 0x20;
    iVar3 = *(int *)&LAB_2729_000b_1;
    while (*(int *)(in_BX + 4) != *(int *)(iVar4 + 2)) {
      iVar4 = iVar4 + 5;
      iVar3 = iVar3 + -1;
      if (iVar3 == 0) {
        return;
      }
    }
    *(int *)(in_BX + 4) = iVar4;
  }
  return;
}


// ==== 238d:04fb FUN_238d_04fb

/* WARNING: Removing unreachable block (ram,0x00023dd4) */

undefined4 FUN_238d_04fb(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  undefined2 *in_stack_00000000;
  
  if ((undefined2 *)in_stack_00000000 == (undefined2 *)0x2) {
    FUN_238d_05ab(*in_stack_00000000);
  }
  else {
    LOCK();
    UNLOCK();
    FUN_238d_05ab(*in_stack_00000000);
    LOCK();
    UNLOCK();
  }
  *(byte *)&LAB_2729_0018_2 = *(byte *)&LAB_2729_0018_2 & 0xf7;
  (*(code *)*(undefined2 *)0x16)(0x2000);
  return CONCAT22(in_DX,in_AX);
}


// ==== 238d:0561 FUN_238d_0561

void __cdecl16near FUN_238d_0561(void)

{
  char *pcVar1;
  uint uVar2;
  undefined2 unaff_ES;
  byte in_CF;
  undefined4 uVar3;
  
  iRam0002734a = iRam0002734a + 1;
  FUN_238d_07b4();
  while( true ) {
    uVar3 = FUN_238d_078c();
    uVar2 = (uint)((ulong)uVar3 >> 0x10);
    if (uVar2 <= (uint)uVar3) break;
    if ((in_CF & 1) != 0) {
      FUN_238d_063e(uVar2);
    }
    in_CF = 0;
    if (*(char *)0x1b == '\0') {
      uRam0002734c = *(undefined2 *)&LAB_2729_001c;
      FUN_238d_0626();
      FUN_238d_07a8();
    }
    else {
      pcVar1 = (char *)0x1b;
      uRam0002734c = *(undefined2 *)&LAB_2729_001c;
      *pcVar1 = *pcVar1 + -1;
      FUN_238d_06eb();
      FUN_238d_073c();
    }
  }
  *(undefined2 *)&LAB_2729_0010 = uRam00027340;
  return;
}


// ==== 238d:05ab FUN_238d_05ab

void __cdecl16near FUN_238d_05ab(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined2 unaff_ES;
  undefined1 uVar4;
  
  iRam0002733c = iRam0002733c + 1;
  if (*(int *)&LAB_2729_0010 == 0) {
    uVar4 = 0;
    *(byte *)&LAB_2729_0018_2 = *(byte *)&LAB_2729_0018_2 | 8;
    iVar3 = FUN_238d_0561();
    *(undefined2 *)0xe = unaff_ES;
    (*(code *)*(undefined2 *)0x18)();
    if ((bool)uVar4) {
      _OverlayHalt();
      return;
    }
    FUN_238d_073c();
  }
  else {
    *(undefined1 *)0x1b = 1;
    *(byte *)&LAB_2729_0018_2 = *(byte *)&LAB_2729_0018_2 | 4;
  }
  FUN_238d_0679();
  *(char *)0x1b = *(char *)0x1b + (*(byte *)&LAB_2729_0018_2 & 3);
  uVar2 = FUN_238d_078c();
  iVar3 = iRam0002734c;
  while ((iVar1 = *(int *)&LAB_2729_001c, iVar1 != 0 && (uVar2 < uRam00027338))) {
    if (*(char *)0x1b == '\0') {
      FUN_238d_06b8();
      iVar3 = FUN_238d_07a8();
    }
    else {
      iVar3 = 0;
    }
    uVar2 = iVar3 + uVar2;
    iVar3 = iVar1;
  }
  return;
}


// ==== 238d:0626 FUN_238d_0626

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_238d_0626(void)

{
  undefined2 unaff_ES;
  
  FUN_238d_06b8();
  if (*(int *)0x18 == 0x4cd) {
    (*_LAB_2729_0010)();
  }
  *(undefined2 *)&LAB_2729_0010 = 0;
  return;
}


// ==== 238d:063e FUN_238d_063e

void __cdecl16near FUN_238d_063e(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  do {
    iVar3 = iRam0002734c;
    iVar1 = iVar1 + 1;
    iRam0002734c = *(int *)&LAB_2729_001c;
  } while (iRam0002734c != 0);
  iRam00027340 = iRam00027346;
  do {
    iVar2 = iVar1;
    *(int *)&LAB_2729_001c = iRam0002734c;
    iRam0002734c = iVar3;
    iVar1 = FUN_238d_07a8();
    iRam00027340 = iRam00027340 - iVar1;
    FUN_238d_06eb();
    iVar1 = iVar2 + -1;
    iVar3 = iVar2;
  } while (iVar1 != 0);
  iRam00027340 = uRam00027344;
  return;
}


// ==== 238d:0679 FUN_238d_0679

void __cdecl16near FUN_238d_0679(void)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined2 unaff_ES;
  
  if (*(int *)&LAB_2729_000b_1 == 0) {
    return;
  }
  if (*(char *)&LAB_2729_0020 != -0x16) {
    if (*(int *)0x2 != 0) {
      FUN_238d_075a();
    }
    uVar2 = *(undefined2 *)&LAB_2729_0010;
    iVar4 = *(int *)&LAB_2729_000b_1;
    puVar5 = (undefined1 *)&LAB_2729_0020;
    do {
      uVar3 = *(undefined2 *)(puVar5 + 2);
      *puVar5 = 0xea;
      puVar1 = (undefined2 *)(puVar5 + 3);
      *(undefined2 *)(puVar5 + 1) = uVar3;
      puVar5 = puVar5 + 5;
      *puVar1 = uVar2;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return;
}


// ==== 238d:069a FUN_238d_069a

void __cdecl16near FUN_238d_069a(void)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined2 unaff_ES;
  
  uVar2 = *(undefined2 *)&LAB_2729_0010;
  iVar4 = *(int *)&LAB_2729_000b_1;
  puVar5 = (undefined1 *)&LAB_2729_0020;
  do {
    uVar3 = *(undefined2 *)(puVar5 + 2);
    *puVar5 = 0xea;
    puVar1 = (undefined2 *)(puVar5 + 3);
    *(undefined2 *)(puVar5 + 1) = uVar3;
    puVar5 = puVar5 + 5;
    *puVar1 = uVar2;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return;
}


// ==== 238d:06b8 FUN_238d_06b8

void __cdecl16near FUN_238d_06b8(void)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 unaff_ES;
  
  if (*(char *)&LAB_2729_0020 != -0x33) {
    uVar2 = 0;
    FUN_238d_075a();
    *(undefined2 *)0x2 = uVar2;
    iVar3 = *(int *)&LAB_2729_000b_1;
    puVar4 = (undefined2 *)&LAB_2729_0020;
    do {
      uVar2 = *(undefined2 *)((int)puVar4 + 1);
      *puVar4 = uRam00027330;
      puVar1 = puVar4 + 2;
      puVar4[1] = uVar2;
      puVar4 = (undefined2 *)((int)puVar4 + 5);
      *(undefined1 *)puVar1 = 0;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}


// ==== 238d:06eb FUN_238d_06eb

uint __cdecl16near FUN_238d_06eb(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined2 *puVar7;
  undefined2 *puVar8;
  uint *puVar9;
  undefined2 unaff_ES;
  bool bVar10;
  
  uVar4 = uRam00027340;
  uVar3 = *(uint *)&LAB_2729_0010;
  *(uint *)&LAB_2729_0010 = uRam00027340;
  uVar5 = *(int *)0x8 + 1U >> 1;
  puVar7 = (undefined2 *)0x0;
  bVar10 = uVar3 <= uVar4;
  if (bVar10) {
    puVar7 = (undefined2 *)((uVar5 - 1) * 2);
  }
  puVar8 = puVar7;
  for (; uVar5 != 0; uVar5 = uVar5 - 1) {
    puVar2 = puVar8;
    puVar8 = puVar8 + (uint)bVar10 * -2 + 1;
    puVar1 = puVar7;
    puVar7 = puVar7 + (uint)bVar10 * -2 + 1;
    *puVar2 = *puVar1;
  }
  *(undefined2 *)0xe = unaff_ES;
  if (*(char *)&LAB_2729_0020 != -0x33) {
    uVar4 = FUN_238d_0766();
    iVar6 = *(int *)&LAB_2729_000b_1;
    puVar9 = (uint *)0x23;
    do {
      *puVar9 = uVar4;
      puVar9 = (uint *)((int)puVar9 + 5);
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  return uVar4;
}


// ==== 238d:073c FUN_238d_073c

void __cdecl16near FUN_238d_073c(void)

{
  int iVar1;
  int iVar2;
  undefined2 unaff_ES;
  
  iVar1 = FUN_238d_07a8();
  iRam00027340 = iRam00027340 + iVar1;
  iVar1 = 0x2701;
  do {
    iVar2 = iVar1;
    iVar1 = *(int *)&LAB_2729_001c;
  } while (*(int *)&LAB_2729_001c != 0);
  *(undefined2 *)&LAB_2729_001c = unaff_ES;
  *(undefined2 *)&LAB_2729_001c = 0;
  return;
}


// ==== 238d:075a FUN_238d_075a

void __cdecl16near FUN_238d_075a(void)

{
  undefined2 in_CX;
  int in_BX;
  undefined2 unaff_SS;
  
  FUN_238d_0766();
  if (in_BX != 0) {
    LOCK();
    *(undefined2 *)(in_BX + 2) = in_CX;
    UNLOCK();
  }
  return;
}


// ==== 238d:0766 FUN_238d_0766

void __cdecl16near FUN_238d_0766(void)

{
  uint in_AX;
  uint uVar1;
  uint in_DX;
  uint *puVar2;
  uint *unaff_BP;
  undefined2 unaff_SS;
  
  puVar2 = (uint *)0x0;
  while( true ) {
    uVar1 = *unaff_BP >> 1;
    if (uVar1 == 0) break;
    if ((((*unaff_BP & 1) == 0) && (in_DX == unaff_BP[2])) &&
       (unaff_BP[2] = in_AX, puVar2 == (uint *)0x0)) {
      puVar2 = unaff_BP;
    }
    unaff_BP = (uint *)(uVar1 << 1);
  }
  return;
}


// ==== 238d:078c FUN_238d_078c

int __cdecl16near FUN_238d_078c(void)

{
  int iVar1;
  
  if ((iRam0002734c == 0) ||
     (iVar1 = *(uint *)&LAB_2729_0010 - uRam00027340, *(uint *)&LAB_2729_0010 < uRam00027340)) {
    iVar1 = iRam00027346 - uRam00027340;
  }
  return iVar1;
}


// ==== 238d:07a8 FUN_238d_07a8

uint __cdecl16near FUN_238d_07a8(void)

{
  undefined2 unaff_ES;
  
  return *(int *)0x8 + 0x11U >> 4;
}


// ==== 238d:07b4 FUN_238d_07b4

void __cdecl16near FUN_238d_07b4(void)

{
  return;
}


// ==== 238d:0802 _CHECKSTACK

void __cdecl16far _CHECKSTACK(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  uint *in_CX;
  uint *puVar6;
  uint uVar7;
  undefined2 unaff_SS;
  uint auStack_6 [2];
  
  bVar5 = false;
  iVar2 = *(int *)0xa0;
  uVar3 = *(uint *)0xb4;
  puVar6 = auStack_6 + 2;
  while (puVar6 < in_CX) {
    uVar7 = *puVar6 >> 1;
    if (uVar7 == 0) break;
    if (((((*puVar6 & 1) == 0) && (uVar4 = puVar6[2], uVar4 < uVar3)) && (puVar6[1] == 0)) &&
       (*(int *)0x0 == iVar2)) {
      bVar5 = true;
      *(undefined2 *)0x2 = 0;
    }
    puVar6 = (uint *)(uVar7 << 1);
  }
  if (bVar5) {
    while( true ) {
      uVar7 = *puVar6 >> 1;
      if (uVar7 == 0) break;
      if ((((*puVar6 & 1) == 0) && (uVar4 = puVar6[2], uVar4 < uVar3)) &&
         ((puVar6[1] != 0 && ((*(int *)0x0 == iVar2 && (*(int *)0x2 == 0)))))) {
        LOCK();
        uVar1 = *(uint *)0x2;
        *(uint *)0x2 = puVar6[1];
        UNLOCK();
        puVar6[1] = uVar1;
      }
      puVar6 = (uint *)(uVar7 << 1);
    }
  }
  return;
}


// ==== 238d:089a _CHECKOVERLAY

void __cdecl16far _CHECKOVERLAY(undefined2 param_1,undefined2 param_2)

{
  undefined2 uVar1;
  
  uVar1 = 0x2729;
  if ((*(int *)0xa0 == *(int *)0x0) &&
     ((*(int *)&LAB_2729_0010 == 0 || (*(char *)&LAB_2729_0020 == -0x33)))) {
    FUN_238d_05ab();
    *(byte *)&LAB_2729_0018_2 = *(byte *)&LAB_2729_0018_2 & 0xf7;
    (*(code *)*(undefined2 *)0x16)(0x2000,param_2,uVar1);
  }
  return;
}


// ==== 2422:0012 FUN_2422_0012

void __cdecl16near FUN_2422_0012(void)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  uint *in_BX;
  uint *unaff_SI;
  uint *unaff_DI;
  undefined2 unaff_ES;
  
  if ((((unaff_SI[3] & 0x7fff) == 0 && *unaff_SI == 0) && unaff_SI[1] == 0) && unaff_SI[2] == 0) {
    if (in_BX == (uint *)&DAT_3000_728f) {
      return;
    }
    if ((int)in_BX[4] < 0x4001) {
      return;
    }
    if ((((in_BX[3] & 0x7fff) == 0 && *in_BX == 0) && in_BX[1] == 0) && in_BX[2] == 0) {
      return;
    }
  }
  else if (((((in_BX == (uint *)&DAT_3000_728f) || ((int)in_BX[4] < 0x4001)) ||
            ((((in_BX[3] & 0x7fff) == 0 && *in_BX == 0) && in_BX[1] == 0) && in_BX[2] == 0)) ||
           (in_BX[3] < unaff_SI[3])) ||
          ((in_BX[3] <= unaff_SI[3] &&
           ((in_BX[2] < unaff_SI[2] ||
            ((in_BX[2] <= unaff_SI[2] &&
             ((in_BX[1] < unaff_SI[1] || ((in_BX[1] <= unaff_SI[1] && (*in_BX < *unaff_SI)))))))))))
          ) goto LAB_2422_0086;
  unaff_SI = in_BX;
LAB_2422_0086:
  FUN_2422_2714();
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = unaff_DI;
    unaff_DI = unaff_DI + 1;
    puVar1 = unaff_SI;
    unaff_SI = unaff_SI + 1;
    *puVar2 = *puVar1;
  }
  return;
}


// ==== 2422:00f3 FUN_2422_00f3

void FUN_2422_00f3(uint *param_1,uint *param_2,uint *param_3)

{
  ulong uVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint *puVar14;
  int iVar15;
  undefined2 unaff_ES;
  bool bVar16;
  byte local_7;
  uint local_6;
  char local_4;
  
  bVar2 = (byte)param_2[5] ^ (byte)param_3[5];
  uVar8 = param_3[4];
  uVar11 = param_2[4];
  bVar16 = uVar8 < 0x4001;
  puVar14 = param_3;
  if ((int)uVar8 < 0x4001) {
    if (0x4000 < (int)uVar11) {
      bVar16 = false;
      local_7 = FUN_2422_0012();
      puVar14 = param_2;
      if (bVar16) {
        return;
      }
      goto LAB_2422_0099;
    }
    if ((int)uVar8 < (int)uVar11) {
      bVar5 = (byte)param_2[5];
      uVar3 = uVar11;
      uVar11 = uVar8;
      puVar14 = param_2;
    }
    else {
      bVar5 = (byte)param_3[5];
      uVar3 = uVar8;
      param_3 = param_2;
    }
    local_6 = puVar14[4];
    local_7 = bVar5;
    if ((-0x3fff < (int)uVar11) && (uVar3 = uVar3 - uVar11, (int)uVar3 < 0x42)) {
      uVar8 = param_3[1];
      uVar11 = param_3[2];
      uVar9 = param_3[3];
      uVar13 = *param_3;
      local_4 = '\0';
      while (bVar16 = 7 < (int)uVar3, uVar3 = uVar3 - 8, bVar16) {
        local_4 = (char)uVar13;
        uVar13 = CONCAT11((char)uVar8,(char)(uVar13 >> 8));
        uVar8 = CONCAT11((char)uVar11,(char)(uVar8 >> 8));
        uVar11 = CONCAT11((char)uVar9,(char)(uVar11 >> 8));
        uVar9 = uVar9 >> 8;
      }
      for (uVar3 = uVar3 & 7; uVar3 != 0; uVar3 = uVar3 - 1) {
        uVar7 = uVar9 & 1;
        uVar9 = uVar9 >> 1;
        uVar4 = uVar11 & 1;
        local_4 = (char)(CONCAT11((uVar13 & 1) != 0,local_4) >> 1);
        uVar13 = (uint)(CONCAT12((uVar8 & 1) != 0,uVar13) >> 1);
        uVar11 = (uint)(CONCAT12(uVar7 != 0,uVar11) >> 1);
        uVar8 = (uint)(CONCAT12(uVar4 != 0,uVar8) >> 1);
      }
      if (bVar2 != 0) {
        uVar3 = uVar13 - *puVar14;
        uVar7 = (uint)(uVar13 < *puVar14);
        uVar4 = uVar8 - puVar14[1];
        uVar13 = uVar4 - uVar7;
        uVar7 = (uint)(uVar8 < puVar14[1] || uVar4 < uVar7);
        uVar4 = uVar11 - puVar14[2];
        uVar8 = uVar4 - uVar7;
        uVar7 = (uint)(uVar11 < puVar14[2] || uVar4 < uVar7);
        uVar4 = uVar9 - puVar14[3];
        uVar11 = uVar4 - uVar7;
        local_7 = bVar5 ^ 1;
        if (uVar9 < puVar14[3] || uVar4 < uVar7) {
          uVar7 = ~uVar8;
          uVar9 = ~uVar13;
          uVar8 = ~uVar3;
          bVar16 = local_4 == '\0';
          local_4 = -local_4;
          uVar3 = uVar8 + bVar16;
          uVar8 = (uint)CARRY2(uVar8,(uint)bVar16);
          uVar13 = uVar9 + uVar8;
          uVar9 = (uint)CARRY2(uVar9,uVar8);
          uVar8 = uVar7 + uVar9;
          uVar11 = ~uVar11 + (uint)CARRY2(uVar7,uVar9);
          local_7 = bVar5;
        }
        iVar15 = 8;
        do {
          if ((char)(uVar11 >> 8) != '\0') goto LAB_2422_020c;
          uVar11 = CONCAT11((char)uVar11,(char)(uVar8 >> 8));
          uVar8 = CONCAT11((char)uVar8,(char)(uVar13 >> 8));
          uVar13 = CONCAT11((char)uVar13,(char)(uVar3 >> 8));
          uVar3 = CONCAT11((char)uVar3,local_4);
          local_4 = '\0';
          local_6 = local_6 - 8;
          bVar16 = 0 < iVar15;
          iVar15 = iVar15 + -1;
        } while (bVar16);
        local_6 = 0xc001;
        local_7 = 0;
        goto LAB_2422_022e;
      }
      uVar4 = uVar13 + *puVar14;
      uVar3 = (uint)CARRY2(uVar13,*puVar14);
      uVar13 = uVar8 + puVar14[1];
      uVar12 = uVar13 + uVar3;
      uVar8 = (uint)(CARRY2(uVar8,puVar14[1]) || CARRY2(uVar13,uVar3));
      uVar3 = uVar11 + puVar14[2];
      uVar6 = uVar3 + uVar8;
      uVar7 = (uint)(CARRY2(uVar11,puVar14[2]) || CARRY2(uVar3,uVar8));
      bVar16 = CARRY2(uVar9,puVar14[3]);
      uVar9 = uVar9 + puVar14[3];
      uVar10 = uVar9 + uVar7;
      uVar3 = uVar4;
      uVar8 = uVar6;
      uVar11 = uVar10;
      uVar13 = uVar12;
      if (bVar16 || CARRY2(uVar9,uVar7)) {
        uVar11 = (uint)(CONCAT12(bVar16 || CARRY2(uVar9,uVar7),uVar10) >> 1);
        uVar8 = (uint)(CONCAT12((uVar10 & 1) != 0,uVar6) >> 1);
        uVar13 = (uint)(CONCAT12((uVar6 & 1) != 0,uVar12) >> 1);
        uVar3 = (uint)(CONCAT12((uVar12 & 1) != 0,uVar4) >> 1);
        local_4 = (char)(CONCAT11((uVar4 & 1) != 0,local_4) >> 1);
        local_6 = local_6 + 1;
      }
      goto LAB_2422_020e;
    }
  }
  else {
    FUN_2422_0012(param_2);
    if (bVar16) {
      return;
    }
    if ((0x4000 < (int)uVar11) && (bVar2 != 0)) {
      FUN_2422_0e53();
      return;
    }
    local_7 = (byte)param_3[5];
LAB_2422_0099:
    local_6 = 0x4001;
  }
  uVar3 = *puVar14;
  uVar13 = puVar14[1];
  uVar8 = puVar14[2];
  uVar11 = puVar14[3];
LAB_2422_022e:
  *param_1 = uVar3;
  param_1[1] = uVar13;
  param_1[2] = uVar8;
  param_1[3] = uVar11;
  param_1[4] = local_6;
  *(byte *)(param_1 + 5) = local_7;
  return;
LAB_2422_020c:
  for (; -1 < (int)uVar11; uVar11 = uVar11 * 2 + (uint)((uVar1 & 0x10000) != 0)) {
    local_6 = local_6 - 1;
    bVar16 = local_4 < '\0';
    local_4 = local_4 << 1;
    uVar1 = (ulong)CONCAT12(bVar16,uVar3) << 1;
    uVar3 = (uint)uVar1 | (uint)bVar16;
    bVar16 = (uVar1 & 0x10000) != 0;
    uVar1 = (ulong)CONCAT12(bVar16,uVar13) << 1;
    uVar13 = (uint)uVar1 | (uint)bVar16;
    bVar16 = (uVar1 & 0x10000) != 0;
    uVar1 = (ulong)CONCAT12(bVar16,uVar8) << 1;
    uVar8 = (uint)uVar1 | (uint)bVar16;
  }
LAB_2422_020e:
  bVar16 = CARRY2(uVar3,(uint)(local_4 < '\0'));
  uVar3 = uVar3 + (local_4 < '\0');
  uVar9 = (uint)bVar16;
  bVar16 = CARRY2(uVar13,uVar9);
  uVar13 = uVar13 + uVar9;
  uVar9 = (uint)bVar16;
  bVar16 = CARRY2(uVar8,uVar9);
  uVar8 = uVar8 + uVar9;
  uVar9 = (uint)bVar16;
  bVar16 = CARRY2(uVar11,uVar9);
  uVar11 = uVar11 + uVar9;
  if (bVar16) {
    uVar11 = (uint)(CONCAT12(1,uVar11) >> 1);
    local_6 = local_6 + 1;
  }
  if ((int)local_6 < 0x4001) {
    if (-0x3fff < (int)local_6) goto LAB_2422_022e;
    local_6 = 0xc001;
  }
  else {
    local_6 = 0x4001;
  }
  FUN_2422_2714();
  local_7 = 0;
  uVar3 = 0;
  uVar13 = 0;
  uVar8 = 0;
  uVar11 = 0;
  goto LAB_2422_022e;
}


// ==== 2422:02bd FUN_2422_02bd

byte FUN_2422_02bd(uint *param_1,undefined2 *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  ulong uVar4;
  ulong uVar5;
  uint uVar6;
  uint uVar7;
  byte bVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  undefined2 unaff_ES;
  bool bVar12;
  bool bVar13;
  long lVar14;
  
  bVar8 = *(byte *)(param_3 + 10) ^ *(byte *)(param_2 + 5);
  uVar11 = param_2[4];
  uVar9 = 0xc001;
  uVar6 = *(uint *)(param_3 + 8);
  bVar12 = uVar6 < 0x4001;
  if ((int)uVar6 < 0x4001) {
    bVar12 = uVar11 < 0x4001;
    if ((int)uVar11 < 0x4001) {
      if ((-0x3fff < (int)uVar6) && (-0x3fff < (int)uVar11)) {
        uVar6 = uVar6 + uVar11;
        if ((int)(uVar6 - 1) < 0x4001) {
          if (-0x3fff < (int)uVar6) {
            lVar14 = FUN_2422_0353(*param_2,param_2[1],param_2[2],param_2[3]);
            if (-1 < lVar14) {
              uVar6 = uVar6 - 1;
              bVar13 = param_3 < 0;
              param_3 = param_3 << 1;
              uVar4 = (ulong)CONCAT12(bVar13,(int)lVar14) << 1;
              bVar12 = (uVar4 & 0x10000) != 0;
              uVar5 = (ulong)CONCAT12(bVar12,uVar11) << 1;
              uVar11 = (uint)uVar5 | (uint)bVar12;
              bVar12 = (uVar5 & 0x10000) != 0;
              uVar5 = (ulong)CONCAT12(bVar12,uVar9) << 1;
              uVar9 = (uint)uVar5 | (uint)bVar12;
              lVar14 = CONCAT22((int)((ulong)lVar14 >> 0x10) << 1 | (uint)((uVar5 & 0x10000) != 0),
                                (uint)uVar4 | (uint)bVar13);
            }
            uVar10 = (uint)((ulong)lVar14 >> 0x10);
            uVar7 = (uint)lVar14 + (uint)(param_3 < 0);
            if (CARRY2((uint)lVar14,(uint)(param_3 < 0))) {
              bVar12 = CARRY2(uVar11,uVar7);
              uVar2 = uVar11 + uVar7;
              uVar11 = uVar2 + 1;
              uVar2 = (uint)(bVar12 || 0xfffe < uVar2);
              bVar12 = CARRY2(uVar9,uVar7);
              uVar3 = uVar9 + uVar7;
              uVar9 = uVar3 + uVar2;
              uVar2 = (uint)(bVar12 || CARRY2(uVar3,uVar2));
              bVar12 = CARRY2(uVar10,uVar7);
              uVar3 = uVar10 + uVar7;
              uVar10 = uVar3 + uVar2;
              if (bVar12 || CARRY2(uVar3,uVar2)) {
                uVar10 = (uint)(CONCAT12(bVar12 || CARRY2(uVar3,uVar2),uVar10) >> 1);
                uVar6 = uVar6 + 1;
              }
            }
            *param_1 = uVar7;
            param_1[1] = uVar11;
            param_1[2] = uVar9;
            param_1[3] = uVar10;
            param_1[4] = uVar6;
            *(byte *)(param_1 + 5) = bVar8;
            return bVar8;
          }
          FUN_2422_2714();
        }
        else {
          FUN_2422_2714();
        }
      }
      goto LAB_2422_026c;
    }
    FUN_2422_0012();
    if (bVar12) {
      return bVar8;
    }
    iVar1 = *(int *)(param_3 + 8);
  }
  else {
    FUN_2422_0012();
    if (bVar12) {
      return bVar8;
    }
    iVar1 = param_2[4];
  }
  if (iVar1 < -0x3ffe) {
    FUN_2422_0e53();
    return bVar8;
  }
LAB_2422_026c:
  FUN_2422_0e3d();
  return bVar8;
}


// ==== 2422:0353 FUN_2422_0353

undefined4 __cdecl16near FUN_2422_0353(void)

{
  long lVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_BP;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  undefined2 unaff_SS;
  bool bVar14;
  
  uVar10 = 0;
  uVar3 = 0;
  uVar7 = 0;
  if ((*(byte *)((int)unaff_BP + 0xf) & 0x80) != 0) {
    uVar3 = *unaff_BP;
    uVar7 = unaff_BP[1];
  }
  if ((*(byte *)((int)unaff_BP + 3) & 0x80) != 0) {
    bVar14 = CARRY2(uVar3,unaff_BP[6]);
    uVar3 = uVar3 + unaff_BP[6];
    uVar10 = (uint)bVar14;
    bVar14 = CARRY2(uVar7,unaff_BP[7]);
    uVar5 = uVar7 + unaff_BP[7];
    uVar7 = uVar5 + uVar10;
    uVar10 = (uint)(bVar14 || CARRY2(uVar5,uVar10));
    if ((*(byte *)((int)unaff_BP + 0xf) & 0x80) != 0) {
      uVar10 = uVar10 - 1;
    }
  }
  uVar6 = 0;
  uVar4 = (uint)((ulong)unaff_BP[6] * (ulong)unaff_BP[2] >> 0x10);
  uVar2 = (uint)((ulong)unaff_BP[6] * (ulong)unaff_BP[2]);
  uVar5 = (uint)CARRY2(uVar3,uVar2);
  uVar11 = uVar7 + uVar4;
  uVar8 = uVar11 + uVar5;
  uVar10 = uVar10 + (CARRY2(uVar7,uVar4) || CARRY2(uVar11,uVar5));
  if (unaff_BP[8] != 0) {
    lVar1 = (ulong)unaff_BP[8] * (ulong)*unaff_BP;
    uVar5 = (uint)((ulong)lVar1 >> 0x10);
    uVar3 = (uint)CARRY2(uVar3 + uVar2,(uint)lVar1);
    uVar7 = uVar8 + uVar5;
    uVar6 = uVar7 + uVar3;
    uVar11 = uVar10 + (CARRY2(uVar8,uVar5) || CARRY2(uVar7,uVar3));
    uVar5 = (uint)((ulong)unaff_BP[8] * (ulong)unaff_BP[1] >> 0x10);
    uVar3 = (uint)((ulong)unaff_BP[8] * (ulong)unaff_BP[1]);
    uVar8 = uVar6 + uVar3;
    uVar3 = (uint)CARRY2(uVar6,uVar3);
    uVar7 = uVar11 + uVar5;
    uVar10 = uVar7 + uVar3;
    uVar6 = (uint)(CARRY2(uVar11,uVar5) || CARRY2(uVar7,uVar3));
  }
  uVar4 = (uint)((ulong)unaff_BP[6] * (ulong)unaff_BP[3] >> 0x10);
  uVar3 = (uint)((ulong)unaff_BP[6] * (ulong)unaff_BP[3]);
  uVar9 = uVar8 + uVar3;
  uVar3 = (uint)CARRY2(uVar8,uVar3);
  uVar5 = uVar10 + uVar4;
  uVar12 = uVar5 + uVar3;
  uVar8 = (uint)((ulong)unaff_BP[7] * (ulong)unaff_BP[2] >> 0x10);
  uVar2 = (uint)((ulong)unaff_BP[7] * (ulong)unaff_BP[2]);
  uVar7 = (uint)CARRY2(uVar9,uVar2);
  uVar11 = uVar12 + uVar8;
  uVar13 = uVar11 + uVar7;
  uVar3 = uVar6 + (CARRY2(uVar10,uVar4) || CARRY2(uVar5,uVar3)) +
          (uint)(CARRY2(uVar12,uVar8) || CARRY2(uVar11,uVar7));
  if (unaff_BP[9] != 0) {
    lVar1 = (ulong)unaff_BP[9] * (ulong)*unaff_BP;
    uVar10 = (uint)((ulong)lVar1 >> 0x10);
    uVar7 = (uint)CARRY2(uVar9 + uVar2,(uint)lVar1);
    bVar14 = CARRY2(uVar13,uVar10);
    uVar10 = uVar13 + uVar10;
    uVar13 = uVar10 + uVar7;
    uVar3 = uVar3 + (bVar14 || CARRY2(uVar10,uVar7));
  }
  uVar10 = 0;
  uVar6 = (uint)((ulong)unaff_BP[7] * (ulong)unaff_BP[3] >> 0x10);
  uVar7 = (uint)((ulong)unaff_BP[7] * (ulong)unaff_BP[3]);
  uVar2 = uVar13 + uVar7;
  uVar7 = (uint)CARRY2(uVar13,uVar7);
  uVar5 = uVar3 + uVar6;
  uVar11 = uVar5 + uVar7;
  uVar3 = (uint)(CARRY2(uVar3,uVar6) || CARRY2(uVar5,uVar7));
  if (unaff_BP[8] != 0) {
    lVar1 = (ulong)unaff_BP[8] * (ulong)unaff_BP[2];
    uVar5 = (uint)((ulong)lVar1 >> 0x10);
    uVar7 = (uint)lVar1;
    bVar14 = CARRY2(uVar2,uVar7);
    uVar2 = uVar2 + uVar7;
    uVar7 = (uint)bVar14;
    uVar10 = uVar11 + uVar5;
    uVar4 = uVar10 + uVar7;
    uVar5 = uVar3 + (CARRY2(uVar11,uVar5) || CARRY2(uVar10,uVar7));
    uVar6 = (uint)((ulong)unaff_BP[8] * (ulong)unaff_BP[3] >> 0x10);
    uVar3 = (uint)((ulong)unaff_BP[8] * (ulong)unaff_BP[3]);
    uVar11 = uVar4 + uVar3;
    uVar7 = (uint)CARRY2(uVar4,uVar3);
    uVar10 = uVar5 + uVar6;
    uVar3 = uVar10 + uVar7;
    uVar10 = (uint)(CARRY2(uVar5,uVar6) || CARRY2(uVar10,uVar7));
  }
  if (unaff_BP[9] != 0) {
    lVar1 = (ulong)unaff_BP[9] * (ulong)unaff_BP[1];
    uVar5 = (uint)((ulong)lVar1 >> 0x10);
    uVar7 = (uint)lVar1;
    bVar14 = CARRY2(uVar2,uVar7);
    uVar2 = uVar2 + uVar7;
    uVar7 = (uint)bVar14;
    uVar6 = uVar11 + uVar5;
    uVar5 = (uint)(CARRY2(uVar11,uVar5) || CARRY2(uVar6,uVar7));
    uVar11 = uVar3 + uVar5;
    uVar4 = (uint)((ulong)unaff_BP[9] * (ulong)unaff_BP[2] >> 0x10);
    uVar7 = (uint)CARRY2(uVar6 + uVar7,(uint)((ulong)unaff_BP[9] * (ulong)unaff_BP[2]));
    uVar6 = uVar11 + uVar4;
    uVar10 = uVar10 + CARRY2(uVar3,uVar5) + (uint)(CARRY2(uVar11,uVar4) || CARRY2(uVar6,uVar7)) +
             (int)((ulong)unaff_BP[9] * (ulong)unaff_BP[3] >> 0x10) +
             (uint)CARRY2(uVar6 + uVar7,(uint)((ulong)unaff_BP[9] * (ulong)unaff_BP[3]));
  }
  return CONCAT22(uVar10,uVar2);
}


// ==== 2422:048a FUN_2422_048a

void FUN_2422_048a(uint *param_1,uint *param_2,uint *param_3)

{
  uint uVar1;
  ulong uVar2;
  long lVar3;
  long lVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  byte bVar15;
  uint uVar14;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  int iVar26;
  uint uVar27;
  uint uVar28;
  undefined2 unaff_ES;
  bool bVar29;
  bool bVar30;
  uint local_e;
  uint local_c;
  byte local_a;
  uint local_8;
  
  uVar5 = param_3[5];
  uVar6 = param_2[5];
  uVar1 = param_2[4];
  local_8 = param_3[4];
  bVar29 = uVar1 < 0x4001;
  if (0x4000 < (int)uVar1) {
    FUN_2422_0012();
    if (bVar29) {
      return;
    }
    if (0x4000 < (int)param_3[4]) {
      FUN_2422_0e53();
      return;
    }
    goto LAB_2422_0463;
  }
  bVar29 = local_8 < 0x4001;
  if (0x4000 < (int)local_8) {
    FUN_2422_0012();
    if (bVar29) {
      return;
    }
    goto LAB_2422_0463;
  }
  if ((int)uVar1 < -0x3ffe) {
LAB_2422_045d:
    FUN_2422_2714();
    goto LAB_2422_0463;
  }
  if ((int)local_8 < -0x3ffe) goto LAB_2422_0463;
  local_8 = local_8 - uVar1;
  if (0x4000 < (int)local_8) goto LAB_2422_045d;
  if ((int)local_8 < -0x3ffe) {
    FUN_2422_2714();
    goto LAB_2422_0463;
  }
  uVar1 = param_2[3];
  uVar7 = param_2[2];
  uVar14 = param_2[1];
  uVar13 = *param_2;
  local_a = 0;
  uVar25 = param_3[3];
  uVar20 = param_3[2];
  if ((uVar7 == 0) && (uVar14 == 0 && uVar13 == 0)) {
    local_a = uVar1 <= uVar25;
    if ((bool)local_a) {
      uVar25 = uVar25 - uVar1;
    }
    local_c = (uint)(CONCAT22(uVar25,uVar20) / (ulong)uVar1);
    uVar2 = CONCAT22(uVar25,uVar20) % (ulong)uVar1 << 0x10 | (ulong)param_3[1];
    local_e = (uint)(uVar2 / uVar1);
    uVar2 = uVar2 % (ulong)uVar1 << 0x10 | (ulong)*param_3;
    uVar13 = (uint)(uVar2 / uVar1);
    uVar2 = uVar2 % (ulong)uVar1 << 0x10;
    uVar7 = (uint)(uVar2 / uVar1);
    bVar15 = (byte)(uVar2 % (ulong)uVar1 >> 8);
  }
  else {
    uVar8 = param_3[1];
    uVar16 = *param_3;
    if (uVar25 < uVar1) {
LAB_2422_056a:
      uVar2 = CONCAT22(uVar25,uVar20) / (ulong)uVar1;
      local_c = (uint)uVar2;
      lVar3 = (uVar2 & 0xffff) * (ulong)uVar1;
      uVar22 = (uint)lVar3;
      uVar28 = uVar20 - uVar22;
      lVar4 = (ulong)uVar7 * (uVar2 & 0xffff);
      uVar18 = (uint)((ulong)lVar4 >> 0x10);
      uVar9 = (uint)lVar4;
      uVar10 = uVar8 - uVar9;
      uVar11 = (uint)(uVar8 < uVar9);
      uVar21 = uVar28 - uVar18;
      uVar23 = uVar21 - uVar11;
      lVar4 = (ulong)uVar14 * (uVar2 & 0xffff);
      uVar9 = (uint)((ulong)lVar4 >> 0x10);
      uVar8 = (uint)lVar4;
      uVar27 = uVar16 - uVar8;
      uVar8 = (uint)(uVar16 < uVar8);
      uVar16 = uVar10 - uVar9;
      uVar17 = uVar16 - uVar8;
      uVar12 = (uint)(uVar10 < uVar9 || uVar16 < uVar8);
      uVar24 = uVar23 - uVar12;
      lVar4 = (ulong)uVar13 * (uVar2 & 0xffff);
      uVar19 = (uint)((ulong)lVar4 >> 0x10);
      iVar26 = (int)lVar4;
      uVar8 = -iVar26;
      uVar16 = (uint)(iVar26 != 0);
      uVar10 = uVar27 - uVar19;
      uVar9 = uVar10 - uVar16;
      uVar10 = (uint)(uVar27 < uVar19 || uVar10 < uVar16);
      uVar16 = uVar17 - uVar10;
      uVar17 = (uint)(uVar17 < uVar10);
      uVar10 = uVar24 - uVar17;
      if ((int)(uint)(uVar24 < uVar17) <=
          (int)((((uVar25 - (int)((ulong)lVar3 >> 0x10)) - (uint)(uVar20 < uVar22)) -
                (uint)(uVar28 < uVar18 || uVar21 < uVar11)) - (uint)(uVar23 < uVar12)))
      goto LAB_2422_0636;
      if (uVar1 <= -uVar10) {
        bVar29 = local_c == 0;
        local_c = local_c - 1;
        local_a = local_a - bVar29;
        bVar29 = CARRY2(uVar8,uVar13);
        uVar8 = uVar8 + uVar13;
        bVar30 = CARRY2(uVar9,uVar14);
        uVar25 = uVar9 + uVar14;
        uVar9 = uVar25 + bVar29;
        uVar25 = (uint)(bVar30 || CARRY2(uVar25,(uint)bVar29));
        bVar29 = CARRY2(uVar16,uVar7);
        uVar20 = uVar16 + uVar7;
        uVar16 = uVar20 + uVar25;
        uVar25 = (uint)(bVar29 || CARRY2(uVar20,uVar25));
        bVar29 = SCARRY2(uVar10,uVar1);
        iVar26 = uVar10 + uVar1;
        uVar10 = iVar26 + uVar25;
        if ((bVar29 != SCARRY2(iVar26,uVar25)) == (int)uVar10 < 0) goto LAB_2422_0636;
      }
LAB_2422_05cd:
      uVar2 = CONCAT22(-(uint)(uVar16 != 0) - uVar10,-uVar16) / (ulong)uVar1;
      lVar4 = (uVar2 & 0xffff) * (ulong)uVar1 + CONCAT22(uVar10,uVar16);
      uVar10 = (uint)lVar4;
      lVar3 = (ulong)uVar7 * (uVar2 & 0xffff);
      uVar11 = (uint)((ulong)lVar3 >> 0x10);
      uVar25 = (uint)lVar3;
      uVar17 = uVar9 + uVar25;
      uVar25 = (uint)CARRY2(uVar9,uVar25);
      uVar16 = uVar10 + uVar11;
      uVar9 = uVar16 + uVar25;
      lVar3 = (ulong)uVar14 * (uVar2 & 0xffff);
      uVar12 = (uint)((ulong)lVar3 >> 0x10);
      uVar20 = (uint)lVar3;
      uVar22 = uVar8 + uVar20;
      uVar20 = (uint)CARRY2(uVar8,uVar20);
      uVar8 = uVar17 + uVar12;
      uVar21 = uVar8 + uVar20;
      uVar20 = (uint)(CARRY2(uVar17,uVar12) || CARRY2(uVar8,uVar20));
      uVar8 = uVar9 + uVar20;
      iVar26 = (int)((ulong)lVar4 >> 0x10) + (uint)(CARRY2(uVar10,uVar11) || CARRY2(uVar16,uVar25))
               + (uint)CARRY2(uVar9,uVar20);
      uVar25 = (uint)((ulong)uVar13 * (uVar2 & 0xffff) >> 0x10);
      local_e = -(int)uVar2;
      uVar13 = (uint)((int)uVar2 != 0);
      bVar29 = local_c < uVar13;
      local_c = local_c - uVar13;
      local_a = local_a - bVar29;
      uVar28 = uVar22 + uVar25;
      uVar13 = (uint)CARRY2(uVar22,uVar25);
      uVar18 = uVar21 + uVar13;
      uVar13 = (uint)CARRY2(uVar21,uVar13);
      uVar21 = uVar8 + uVar13;
      uVar13 = (uint)CARRY2(uVar8,uVar13);
      if (SCARRY2(iVar26,uVar13) != (int)(iVar26 + uVar13) < 0) goto LAB_2422_0694;
      if (uVar1 <= uVar21) {
        bVar30 = 0xfffe < local_e;
        local_e = local_e + 1;
        bVar29 = CARRY2(local_c,(uint)bVar30);
        local_c = local_c + bVar30;
        local_a = local_a + bVar29;
        bVar29 = uVar28 < uVar14;
        uVar28 = uVar28 - uVar14;
        bVar30 = uVar18 < uVar7;
        uVar13 = uVar18 - uVar7;
        uVar18 = uVar13 - bVar29;
        uVar13 = (uint)(bVar30 || uVar13 < bVar29);
        bVar29 = SBORROW2(uVar21,uVar1);
        iVar26 = uVar21 - uVar1;
        uVar21 = iVar26 - uVar13;
        if ((bVar29 != SBORROW2(iVar26,uVar13)) != (int)uVar21 < 0) goto LAB_2422_0694;
      }
LAB_2422_06e9:
      uVar2 = CONCAT22(uVar21,uVar18) / (ulong)uVar1;
      uVar13 = (uint)uVar2;
      lVar3 = (uVar2 & 0xffff) * (ulong)uVar1;
      uVar9 = (uint)lVar3;
      uVar11 = uVar18 - uVar9;
      lVar4 = (ulong)uVar7 * (uVar2 & 0xffff);
      uVar10 = (uint)((ulong)lVar4 >> 0x10);
      uVar25 = (uint)lVar4;
      uVar17 = uVar28 - uVar25;
      uVar8 = (uint)(uVar28 < uVar25);
      uVar16 = uVar11 - uVar10;
      uVar12 = uVar16 - uVar8;
      uVar14 = (uint)((ulong)uVar14 * (uVar2 & 0xffff) >> 0x10);
      uVar20 = uVar17 - uVar14;
      uVar14 = (uint)(uVar17 < uVar14);
      uVar25 = uVar12 - uVar14;
      if ((int)(((uVar21 - (int)((ulong)lVar3 >> 0x10)) - (uint)(uVar18 < uVar9)) -
               (uint)(uVar11 < uVar10 || uVar16 < uVar8)) < (int)(uint)(uVar12 < uVar14)) {
        if (uVar1 <= -uVar25) {
          bVar30 = uVar13 == 0;
          uVar13 = uVar13 - 1;
          bVar29 = local_e < bVar30;
          local_e = local_e - bVar30;
          uVar14 = (uint)bVar29;
          bVar29 = local_c < uVar14;
          local_c = local_c - uVar14;
          local_a = local_a - bVar29;
          bVar29 = CARRY2(uVar20,uVar7);
          uVar20 = uVar20 + uVar7;
          bVar30 = SCARRY2(uVar25,uVar1);
          iVar26 = uVar25 + uVar1;
          uVar25 = iVar26 + (uint)bVar29;
          if ((bVar30 != SCARRY2(iVar26,(uint)bVar29)) == (int)uVar25 < 0) goto LAB_2422_0773;
        }
LAB_2422_0731:
        uVar7 = uVar1 - (uVar7 >> 1);
        uVar25 = -(uint)(uVar7 < uVar20) - uVar25;
        if (uVar25 < uVar1) {
          uVar2 = CONCAT22(uVar25,uVar7 - uVar20);
          iVar26 = (int)(uVar2 / uVar1);
          bVar15 = (byte)(-((int)(uVar2 % (ulong)uVar1) - uVar1) >> 8);
          bVar29 = iVar26 != 0;
          uVar7 = -iVar26;
        }
        else {
          uVar7 = 0;
          bVar15 = 0;
          bVar29 = true;
        }
        bVar30 = uVar13 < bVar29;
        uVar13 = uVar13 - bVar29;
        if (bVar30) {
          bVar29 = local_e == 0;
          local_e = local_e - 1;
          bVar30 = local_c < bVar29;
          local_c = local_c - bVar29;
          local_a = local_a - bVar30;
        }
        goto LAB_2422_0791;
      }
    }
    else {
      local_a = 1;
      bVar29 = uVar16 < uVar13;
      uVar16 = uVar16 - uVar13;
      bVar30 = uVar8 < uVar14;
      uVar9 = uVar8 - uVar14;
      uVar8 = uVar9 - bVar29;
      uVar9 = (uint)(bVar30 || uVar9 < bVar29);
      bVar29 = uVar20 < uVar7;
      uVar10 = uVar20 - uVar7;
      uVar20 = uVar10 - uVar9;
      uVar9 = (uint)(bVar29 || uVar10 < uVar9);
      bVar29 = uVar1 <= uVar25;
      uVar10 = uVar25 - uVar1;
      uVar25 = uVar10 - uVar9;
      if (bVar29 && uVar9 <= uVar10) goto LAB_2422_056a;
      uVar2 = CONCAT22(-(uint)(uVar20 != 0) - uVar25,-uVar20) / (ulong)uVar1;
      lVar4 = (uVar2 & 0xffff) * (ulong)uVar1 + CONCAT22(uVar25,uVar20);
      uVar21 = (uint)lVar4;
      lVar3 = (ulong)uVar7 * (uVar2 & 0xffff);
      uVar11 = (uint)((ulong)lVar3 >> 0x10);
      uVar25 = (uint)lVar3;
      uVar9 = uVar8 + uVar25;
      uVar25 = (uint)CARRY2(uVar8,uVar25);
      uVar8 = uVar21 + uVar11;
      uVar22 = uVar8 + uVar25;
      lVar3 = (ulong)uVar14 * (uVar2 & 0xffff);
      uVar12 = (uint)((ulong)lVar3 >> 0x10);
      uVar20 = (uint)lVar3;
      uVar17 = uVar16 + uVar20;
      uVar20 = (uint)CARRY2(uVar16,uVar20);
      uVar16 = uVar9 + uVar12;
      uVar10 = uVar16 + uVar20;
      uVar20 = (uint)(CARRY2(uVar9,uVar12) || CARRY2(uVar16,uVar20));
      uVar12 = uVar22 + uVar20;
      iVar26 = (int)((ulong)lVar4 >> 0x10) + (uint)(CARRY2(uVar21,uVar11) || CARRY2(uVar8,uVar25)) +
               (uint)CARRY2(uVar22,uVar20);
      lVar3 = (ulong)uVar13 * (uVar2 & 0xffff);
      uVar25 = (uint)((ulong)lVar3 >> 0x10);
      uVar8 = (uint)lVar3;
      local_c = -(int)uVar2;
      local_a = 1 - ((int)uVar2 != 0);
      uVar9 = uVar17 + uVar25;
      uVar25 = (uint)CARRY2(uVar17,uVar25);
      uVar16 = uVar10 + uVar25;
      uVar25 = (uint)CARRY2(uVar10,uVar25);
      uVar10 = uVar12 + uVar25;
      uVar25 = (uint)CARRY2(uVar12,uVar25);
      bVar29 = SCARRY2(iVar26,uVar25);
      bVar30 = (int)(iVar26 + uVar25) < 0;
      if (bVar29 != bVar30) {
LAB_2422_0565:
        if (bVar29 == bVar30) goto LAB_2422_0636;
        goto LAB_2422_05cd;
      }
      if (uVar1 <= uVar10) {
        bVar29 = 0xfffe < local_c;
        local_c = local_c + 1;
        local_a = local_a + bVar29;
        bVar29 = uVar8 < uVar13;
        uVar8 = uVar8 - uVar13;
        bVar30 = uVar9 < uVar14;
        uVar25 = uVar9 - uVar14;
        uVar9 = uVar25 - bVar29;
        uVar25 = (uint)(bVar30 || uVar25 < bVar29);
        bVar29 = uVar16 < uVar7;
        uVar20 = uVar16 - uVar7;
        uVar16 = uVar20 - uVar25;
        uVar25 = (uint)(bVar29 || uVar20 < uVar25);
        bVar29 = SBORROW2(uVar10,uVar1) != SBORROW2(uVar10 - uVar1,uVar25);
        uVar10 = (uVar10 - uVar1) - uVar25;
        bVar30 = (int)uVar10 < 0;
        goto LAB_2422_0565;
      }
LAB_2422_0636:
      uVar2 = CONCAT22(uVar10,uVar16) / (ulong)uVar1;
      local_e = (uint)uVar2;
      lVar3 = (uVar2 & 0xffff) * (ulong)uVar1;
      uVar11 = (uint)lVar3;
      uVar12 = uVar16 - uVar11;
      lVar4 = (ulong)uVar7 * (uVar2 & 0xffff);
      uVar22 = (uint)((ulong)lVar4 >> 0x10);
      uVar25 = (uint)lVar4;
      uVar18 = uVar9 - uVar25;
      uVar25 = (uint)(uVar9 < uVar25);
      uVar9 = uVar12 - uVar22;
      uVar17 = uVar9 - uVar25;
      lVar4 = (ulong)uVar14 * (uVar2 & 0xffff);
      uVar21 = (uint)((ulong)lVar4 >> 0x10);
      uVar20 = (uint)lVar4;
      uVar27 = uVar8 - uVar20;
      uVar20 = (uint)(uVar8 < uVar20);
      uVar8 = uVar18 - uVar21;
      uVar19 = uVar8 - uVar20;
      uVar20 = (uint)(uVar18 < uVar21 || uVar8 < uVar20);
      uVar8 = uVar17 - uVar20;
      uVar13 = (uint)((ulong)uVar13 * (uVar2 & 0xffff) >> 0x10);
      uVar28 = uVar27 - uVar13;
      uVar13 = (uint)(uVar27 < uVar13);
      uVar18 = uVar19 - uVar13;
      uVar13 = (uint)(uVar19 < uVar13);
      uVar21 = uVar8 - uVar13;
      if ((int)(uint)(uVar8 < uVar13) <=
          (int)((((uVar10 - (int)((ulong)lVar3 >> 0x10)) - (uint)(uVar16 < uVar11)) -
                (uint)(uVar12 < uVar22 || uVar9 < uVar25)) - (uint)(uVar17 < uVar20)))
      goto LAB_2422_06e9;
      if (uVar1 <= -uVar21) {
        bVar30 = local_e == 0;
        local_e = local_e - 1;
        bVar29 = local_c < bVar30;
        local_c = local_c - bVar30;
        local_a = local_a - bVar29;
        bVar29 = CARRY2(uVar28,uVar14);
        uVar28 = uVar28 + uVar14;
        bVar30 = CARRY2(uVar18,uVar7);
        uVar13 = uVar18 + uVar7;
        uVar18 = uVar13 + bVar29;
        uVar13 = (uint)(bVar30 || CARRY2(uVar13,(uint)bVar29));
        bVar29 = SCARRY2(uVar21,uVar1);
        iVar26 = uVar21 + uVar1;
        uVar21 = iVar26 + uVar13;
        if ((bVar29 != SCARRY2(iVar26,uVar13)) == (int)uVar21 < 0) goto LAB_2422_06e9;
      }
LAB_2422_0694:
      uVar2 = CONCAT22(-(uint)(uVar18 != 0) - uVar21,-uVar18) / (ulong)uVar1;
      lVar4 = (uVar2 & 0xffff) * (ulong)uVar1 + CONCAT22(uVar21,uVar18);
      uVar8 = (uint)lVar4;
      lVar3 = (ulong)uVar7 * (uVar2 & 0xffff);
      uVar20 = (uint)((ulong)lVar3 >> 0x10);
      uVar13 = (uint)lVar3;
      uVar9 = uVar28 + uVar13;
      uVar13 = (uint)CARRY2(uVar28,uVar13);
      uVar25 = uVar8 + uVar20;
      uVar16 = uVar25 + uVar13;
      iVar26 = (int)((ulong)lVar4 >> 0x10) + (uint)(CARRY2(uVar8,uVar20) || CARRY2(uVar25,uVar13));
      uVar25 = (uint)((ulong)uVar14 * (uVar2 & 0xffff) >> 0x10);
      uVar13 = -(int)uVar2;
      uVar14 = (uint)((int)uVar2 != 0);
      bVar29 = local_e < uVar14;
      local_e = local_e - uVar14;
      uVar14 = (uint)bVar29;
      bVar29 = local_c < uVar14;
      local_c = local_c - uVar14;
      local_a = local_a - bVar29;
      uVar20 = uVar9 + uVar25;
      uVar14 = (uint)CARRY2(uVar9,uVar25);
      uVar25 = uVar16 + uVar14;
      uVar14 = (uint)CARRY2(uVar16,uVar14);
      if (SCARRY2(iVar26,uVar14) != (int)(iVar26 + uVar14) < 0) goto LAB_2422_0731;
      if (uVar1 <= uVar25) {
        bVar30 = 0xfffe < uVar13;
        uVar13 = uVar13 + 1;
        bVar29 = CARRY2(local_e,(uint)bVar30);
        local_e = local_e + bVar30;
        uVar14 = (uint)bVar29;
        bVar29 = CARRY2(local_c,uVar14);
        local_c = local_c + uVar14;
        local_a = local_a + bVar29;
        bVar29 = uVar20 < uVar7;
        uVar20 = uVar20 - uVar7;
        bVar30 = SBORROW2(uVar25,uVar1);
        iVar26 = uVar25 - uVar1;
        uVar25 = iVar26 - (uint)bVar29;
        if ((bVar30 != SBORROW2(iVar26,(uint)bVar29)) != (int)uVar25 < 0) goto LAB_2422_0731;
      }
    }
LAB_2422_0773:
    uVar7 = -(uVar7 >> 1);
    uVar14 = ((int)uVar7 >> 0xf) + uVar25 + (uint)CARRY2(uVar7,uVar20);
    if (uVar14 < uVar1) {
      uVar2 = CONCAT22(uVar14,uVar7 + uVar20);
      uVar7 = (uint)(uVar2 / uVar1);
      bVar15 = (byte)(uVar2 % (ulong)uVar1 >> 8);
    }
    else {
      uVar7 = 0;
      bVar15 = 0;
    }
  }
LAB_2422_0791:
  uVar8 = uVar7;
  uVar25 = local_e;
  uVar20 = uVar13;
  uVar14 = local_c;
  if ((bool)(local_a & 1)) {
    uVar14 = (uint)((CONCAT12(local_a,local_c) & 0x1ffff) >> 1);
    uVar25 = (uint)(CONCAT12((local_c & 1) != 0,local_e) >> 1);
    uVar20 = (uint)(CONCAT12((local_e & 1) != 0,uVar13) >> 1);
    uVar8 = (uint)(CONCAT12((uVar13 & 1) != 0,uVar7) >> 1);
    bVar15 = (byte)(((uint)((uVar7 & 1) != 0) << 8 | bVar15 & 0xfe) >> 1);
    local_8 = local_8 + 1;
  }
  uVar1 = (uint)((byte)(uVar1 >> 9) < bVar15);
  uVar7 = uVar8 + uVar1;
  if (CARRY2(uVar8,uVar1)) {
    bVar29 = CARRY2(uVar20,uVar7);
    uVar1 = uVar20 + uVar7;
    uVar20 = uVar1 + 1;
    uVar1 = (uint)(bVar29 || 0xfffe < uVar1);
    bVar29 = CARRY2(uVar25,uVar7);
    uVar13 = uVar25 + uVar7;
    uVar25 = uVar13 + uVar1;
    uVar1 = (uint)(bVar29 || CARRY2(uVar13,uVar1));
    bVar29 = CARRY2(uVar14,uVar7);
    uVar13 = uVar14 + uVar7;
    uVar14 = uVar13 + uVar1;
    if (bVar29 || CARRY2(uVar13,uVar1)) {
      uVar14 = (uint)(CONCAT12(bVar29 || CARRY2(uVar13,uVar1),uVar14) >> 1);
      local_8 = local_8 + 1;
    }
  }
  if ((int)local_8 < 0x4001) {
    *param_1 = uVar7;
    param_1[1] = uVar20;
    param_1[2] = uVar25;
    param_1[3] = uVar14;
    param_1[4] = local_8;
    *(byte *)(param_1 + 5) = (byte)uVar5 ^ (byte)uVar6;
    return;
  }
LAB_2422_0463:
  FUN_2422_0e3d();
  return;
}


// ==== 2422:0dc1 FUN_2422_0dc1

undefined1 * __cdecl16near FUN_2422_0dc1(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 *unaff_DI;
  undefined2 unaff_ES;
  
  puVar4 = (undefined2 *)0xdb5;
  for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = unaff_DI;
    unaff_DI = unaff_DI + 1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar2 = *puVar1;
  }
  *(undefined1 *)unaff_DI = *(undefined1 *)puVar4;
  return (undefined1 *)((int)puVar4 + 1);
}


// ==== 2422:0e3d FUN_2422_0e3d

void __cdecl16near FUN_2422_0e3d(void)

{
  uint in_AX;
  undefined1 in_CL;
  undefined2 *unaff_DI;
  undefined2 unaff_ES;
  
  *unaff_DI = 0;
  unaff_DI[1] = 0;
  unaff_DI[2] = 0;
  unaff_DI[3] = (uint)(in_AX < 0xc001) << 0xf;
  unaff_DI[4] = in_AX;
  *(undefined1 *)(unaff_DI + 5) = in_CL;
  return;
}


// ==== 2422:0e53 FUN_2422_0e53

void __cdecl16near FUN_2422_0e53(void)

{
  undefined2 *unaff_DI;
  undefined2 unaff_ES;
  
  FUN_2422_2714();
  *unaff_DI = 0;
  unaff_DI[1] = 0;
  unaff_DI[2] = 0;
  unaff_DI[3] = 0xc000;
  unaff_DI[4] = 0x4001;
  *(undefined1 *)(unaff_DI + 5) = 1;
  return;
}


// ==== 2422:0e6b FUN_2422_0e6b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_2422_0e6b(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *unaff_SI;
  undefined2 *puVar4;
  undefined2 unaff_SS;
  
  puVar4 = (undefined2 *)((int)_LAB_2729_000b_1 + -0xc);
  _LAB_2729_000b_1 = puVar4;
  for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = unaff_SI;
    unaff_SI = unaff_SI + 1;
    *puVar2 = *puVar1;
  }
  *(undefined1 *)puVar4 = *(undefined1 *)unaff_SI;
  return;
}


// ==== 2422:0e87 FUN_2422_0e87

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_2422_0e87(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *unaff_SI;
  undefined2 *puVar4;
  
  puVar4 = (undefined2 *)((int)_LAB_2729_000b_1 + -0xc);
  _LAB_2729_000b_1 = puVar4;
  for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = unaff_SI;
    unaff_SI = unaff_SI + 1;
    *puVar2 = *puVar1;
  }
  *(undefined1 *)puVar4 = *(undefined1 *)unaff_SI;
  return;
}


// ==== 2422:0eba FUN_2422_0eba

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_2422_0eba(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined2 unaff_SS;
  
  puVar5 = _LAB_2729_000b_1 + -6;
  puVar4 = _LAB_2729_000b_1;
  _LAB_2729_000b_1 = puVar5;
  for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar2 = *puVar1;
  }
  *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
  return;
}


// ==== 2422:1446 FUN_2422_1446

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_2422_1446(void)

{
  long lVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  undefined2 unaff_SS;
  
  puVar2 = _LAB_2729_000b_1;
  uVar4 = *_LAB_2729_000b_1;
  uVar14 = _LAB_2729_000b_1[1];
  uVar15 = _LAB_2729_000b_1[2];
  uVar16 = _LAB_2729_000b_1[3];
  uVar19 = 0;
  uVar3 = _LAB_2729_000b_1[4];
  uVar5 = uVar4;
  uVar11 = uVar15;
  uVar10 = uVar16;
  if (uVar3 != 0xc001) {
    if ((int)uVar3 < -0xf) {
      uVar10 = 0;
      uVar5 = uVar14;
      uVar11 = uVar16;
      uVar14 = uVar15;
      uVar3 = uVar3 + 0x10;
      uVar19 = uVar4;
    }
    while (uVar3 + 1 == 0 || (int)uVar3 < -1) {
      uVar4 = uVar10 & 1;
      uVar10 = uVar10 >> 1;
      uVar15 = uVar11 & 1;
      uVar19 = (uint)(CONCAT12((uVar5 & 1) != 0,uVar19) >> 1);
      uVar5 = (uint)(CONCAT12((uVar14 & 1) != 0,uVar5) >> 1);
      uVar11 = (uint)(CONCAT12(uVar4 != 0,uVar11) >> 1);
      uVar14 = (uint)(CONCAT12(uVar15 != 0,uVar14) >> 1);
      uVar3 = uVar3 + 1;
    }
  }
  uVar4 = (uint)CARRY2(uVar5,(uint)((int)uVar19 < 0));
  uVar15 = (uint)CARRY2(uVar14,uVar4);
  *_LAB_2729_000b_1 = uVar5 + ((int)uVar19 < 0);
  puVar2[1] = uVar14 + uVar4;
  puVar2[2] = uVar11 + uVar15;
  puVar2[3] = uVar10 + CARRY2(uVar11,uVar15);
  uVar14 = 0;
  uVar4 = 0;
  if ((*(byte *)((int)puVar2 + 3) & 0x80) != 0) {
    uVar14 = *puVar2 << 1;
    uVar4 = puVar2[1] << 1 | (uint)((int)*puVar2 < 0);
  }
  uVar11 = (uint)((ulong)*puVar2 * (ulong)puVar2[2] >> 0x10);
  uVar3 = (uint)((ulong)*puVar2 * (ulong)puVar2[2]);
  uVar19 = uVar4 + uVar11 + (uint)CARRY2(uVar14,uVar3);
  uVar15 = (uint)CARRY2(uVar14 + uVar3,uVar3);
  uVar16 = uVar19 + uVar11;
  uVar5 = uVar16 + uVar15;
  uVar18 = (uint)(CARRY2(uVar4,uVar11) || CARRY2(uVar4 + uVar11,(uint)CARRY2(uVar14,uVar3))) +
           (uint)(CARRY2(uVar19,uVar11) || CARRY2(uVar16,uVar15));
  uVar12 = (uint)((ulong)puVar2[1] * (ulong)puVar2[2] >> 0x10);
  uVar14 = (uint)((ulong)puVar2[1] * (ulong)puVar2[2]);
  uVar15 = uVar5 + uVar14;
  uVar4 = (uint)CARRY2(uVar5,uVar14);
  uVar19 = uVar18 + uVar12;
  uVar6 = uVar19 + uVar4;
  uVar16 = uVar15 + uVar14;
  uVar14 = (uint)CARRY2(uVar15,uVar14);
  uVar5 = uVar6 + uVar12;
  uVar7 = uVar5 + uVar14;
  uVar13 = (uint)((ulong)*puVar2 * (ulong)puVar2[3] >> 0x10);
  uVar3 = (uint)((ulong)*puVar2 * (ulong)puVar2[3]);
  uVar17 = uVar16 + uVar3;
  uVar15 = (uint)CARRY2(uVar16,uVar3);
  uVar11 = uVar7 + uVar13;
  uVar8 = uVar11 + uVar15;
  uVar16 = (uint)CARRY2(uVar17,uVar3);
  uVar10 = uVar8 + uVar13;
  uVar9 = uVar10 + uVar16;
  uVar3 = (uint)((int)(uVar17 + uVar3) < 0);
  uVar17 = uVar9 + uVar3;
  uVar12 = (uint)(CARRY2(uVar18,uVar12) || CARRY2(uVar19,uVar4)) +
           (uint)(CARRY2(uVar6,uVar12) || CARRY2(uVar5,uVar14)) +
           (uint)(CARRY2(uVar7,uVar13) || CARRY2(uVar11,uVar15)) +
           (uint)(CARRY2(uVar8,uVar13) || CARRY2(uVar10,uVar16)) + (uint)CARRY2(uVar9,uVar3);
  lVar1 = (ulong)puVar2[2] * (ulong)puVar2[2];
  uVar7 = (uint)((ulong)lVar1 >> 0x10);
  uVar4 = (uint)lVar1;
  uVar14 = uVar17 + uVar4;
  uVar4 = (uint)CARRY2(uVar17,uVar4);
  uVar16 = uVar12 + uVar7;
  uVar11 = uVar16 + uVar4;
  uVar8 = (uint)((ulong)puVar2[3] * (ulong)puVar2[1] >> 0x10);
  uVar5 = (uint)((ulong)puVar2[3] * (ulong)puVar2[1]);
  uVar9 = uVar14 + uVar5;
  uVar14 = (uint)CARRY2(uVar14,uVar5);
  uVar3 = uVar11 + uVar8;
  uVar10 = uVar3 + uVar14;
  uVar15 = (uint)CARRY2(uVar9,uVar5);
  uVar19 = uVar10 + uVar8;
  uVar6 = uVar19 + uVar15;
  uVar10 = (uint)(CARRY2(uVar12,uVar7) || CARRY2(uVar16,uVar4)) +
           (uint)(CARRY2(uVar11,uVar8) || CARRY2(uVar3,uVar14)) +
           (uint)(CARRY2(uVar10,uVar8) || CARRY2(uVar19,uVar15));
  uVar11 = (uint)((ulong)puVar2[3] * (ulong)puVar2[2] >> 0x10);
  uVar3 = (uint)((ulong)puVar2[3] * (ulong)puVar2[2]);
  uVar19 = uVar6 + uVar3;
  uVar4 = (uint)CARRY2(uVar6,uVar3);
  uVar15 = uVar10 + uVar11;
  uVar6 = uVar15 + uVar4;
  uVar14 = (uint)CARRY2(uVar19,uVar3);
  uVar16 = uVar6 + uVar11;
  lVar1 = (ulong)puVar2[3] * (ulong)puVar2[3] +
          CONCAT22((uint)(CARRY2(uVar10,uVar11) || CARRY2(uVar15,uVar4)) +
                   (uint)(CARRY2(uVar6,uVar11) || CARRY2(uVar16,uVar14)),uVar16 + uVar14);
  *puVar2 = uVar9 + uVar5;
  puVar2[1] = uVar19 + uVar3;
  puVar2[2] = (uint)lVar1;
  puVar2[3] = (uint)((ulong)lVar1 >> 0x10);
  *(undefined1 *)(puVar2 + 5) = 0;
  puVar2[4] = 0;
  return;
}


// ==== 2422:154e FUN_2422_154e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_2422_154e(int param_1,byte param_2)

{
  uint *puVar1;
  byte bVar2;
  uint uVar3;
  uint *puVar4;
  byte bVar5;
  uint in_CX;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint in_BX;
  uint uVar10;
  uint uVar11;
  uint *puVar12;
  uint *puVar13;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  bool bVar14;
  undefined4 uVar15;
  
  FUN_2422_0e87();
  puVar12 = (uint *)((uint)param_2 * 0xc + -0xc + param_1);
  while( true ) {
    puVar4 = _LAB_2729_000b_1;
    bVar2 = param_2 - 1;
    if (bVar2 == 0 || (char)param_2 < '\x01') break;
    *(byte *)(_LAB_2729_000b_1 + 5) = (byte)_LAB_2729_000b_1[5] ^ (byte)_LAB_2729_000b_1[0xb];
    uVar15 = FUN_2422_0353();
    *puVar4 = (uint)uVar15;
    puVar4[1] = in_BX;
    puVar4[2] = in_CX;
    puVar4[3] = (uint)((ulong)uVar15 >> 0x10);
    puVar13 = puVar12 + -6;
    in_BX = *puVar13;
    in_CX = puVar12[-5];
    uVar6 = puVar12[-4];
    uVar9 = puVar12[-3];
    bVar5 = (byte)puVar12[-1];
    puVar12 = puVar13;
    param_2 = bVar2;
    if (bVar5 == (byte)puVar4[5]) {
      puVar1 = puVar4;
      uVar3 = *puVar1;
      *puVar1 = *puVar1 + in_BX;
      puVar1 = puVar4 + 1;
      uVar8 = *puVar1;
      uVar11 = *puVar1;
      *puVar1 = uVar11 + in_CX + (uint)CARRY2(uVar3,in_BX);
      puVar1 = puVar4 + 2;
      uVar8 = (uint)(CARRY2(uVar8,in_CX) || CARRY2(uVar11 + in_CX,(uint)CARRY2(uVar3,in_BX)));
      uVar11 = *puVar1;
      uVar3 = *puVar1;
      *puVar1 = uVar3 + uVar6 + uVar8;
      puVar4[3] = puVar4[3] + uVar9 + (uint)(CARRY2(uVar11,uVar6) || CARRY2(uVar3 + uVar6,uVar8));
    }
    else {
      bVar14 = in_BX < *puVar4;
      in_BX = in_BX - *puVar4;
      uVar3 = (uint)bVar14;
      bVar14 = in_CX < puVar4[1];
      uVar11 = in_CX - puVar4[1];
      in_CX = uVar11 - uVar3;
      uVar3 = (uint)(bVar14 || uVar11 < uVar3);
      uVar11 = uVar6 - puVar4[2];
      uVar8 = uVar11 - uVar3;
      uVar6 = (uint)(uVar6 < puVar4[2] || uVar11 < uVar3);
      uVar3 = uVar9 - puVar4[3];
      uVar11 = uVar3 - uVar6;
      if (uVar9 < puVar4[3] || uVar3 < uVar6) {
        uVar9 = ~uVar8;
        uVar6 = ~in_CX;
        bVar14 = in_BX == 0;
        in_BX = -in_BX;
        in_CX = uVar6 + bVar14;
        uVar6 = (uint)CARRY2(uVar6,(uint)bVar14);
        uVar8 = uVar9 + uVar6;
        uVar11 = ~uVar11 + (uint)CARRY2(uVar9,uVar6);
        bVar5 = bVar5 ^ 1;
      }
      *puVar4 = in_BX;
      puVar4[1] = in_CX;
      puVar4[2] = uVar8;
      puVar4[3] = uVar11;
      *(byte *)(puVar4 + 5) = bVar5;
    }
  }
  uVar6 = *_LAB_2729_000b_1;
  uVar9 = _LAB_2729_000b_1[1];
  uVar3 = _LAB_2729_000b_1[2];
  uVar11 = _LAB_2729_000b_1[3];
  puVar12 = _LAB_2729_000b_1 + 6;
  bVar14 = (char)_LAB_2729_000b_1[5] != '\x01';
  if (bVar14) {
    uVar8 = (uint)(CONCAT12((uVar11 & 1) != 0,uVar3) >> 1);
    uVar3 = (uint)(CONCAT12((uVar3 & 1) != 0,uVar9) >> 1);
    uVar9 = (uint)(CONCAT12((uVar9 & 1) != 0,uVar6) >> 1);
    uVar6 = (uint)((uVar6 & 1) != 0);
    uVar10 = uVar9 + uVar6;
    uVar6 = (uint)CARRY2(uVar9,uVar6);
    uVar7 = uVar3 + uVar6;
    uVar6 = (uint)CARRY2(uVar3,uVar6);
    uVar9 = uVar8 + uVar6;
    uVar6 = (int)(((ulong)uVar11 | 0x10000) >> 1) + (uint)CARRY2(uVar8,uVar6);
  }
  else {
    uVar10 = -uVar6;
    uVar7 = ~uVar9 + (uint)(uVar6 == 0);
    uVar6 = (uint)CARRY2(~uVar9,(uint)(uVar6 == 0));
    uVar9 = ~uVar3 + uVar6;
    uVar6 = ~uVar11 + (uint)CARRY2(~uVar3,uVar6);
  }
  puVar13 = _LAB_2729_000b_1 + 7;
  _LAB_2729_000b_1 = puVar12;
  *puVar12 = uVar10;
  *puVar13 = uVar7;
  puVar4[8] = uVar9;
  puVar4[9] = uVar6;
  puVar4[10] = (uint)bVar14;
  *(undefined1 *)(puVar4 + 0xb) = 0;
  return;
}


// ==== 2422:1b5d FUN_2422_1b5d

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_2422_1b5d(void)

{
  int iVar1;
  undefined2 unaff_SI;
  
  FUN_2422_0e6b();
  FUN_2422_1b96();
  FUN_2422_0e87();
  iVar1 = _LAB_2729_000b_1 + 0xc;
  FUN_2422_02bd(iVar1,iVar1,_LAB_2729_000b_1);
  FUN_2422_02bd(unaff_SI,unaff_SI,iVar1);
  _LAB_2729_000b_1 = _LAB_2729_000b_1 + 0x18;
  return;
}


// ==== 2422:1b96 FUN_2422_1b96

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_2422_1b96(void)

{
  int iVar1;
  int iVar2;
  int unaff_SI;
  
  iVar2 = _LAB_2729_000b_1;
  if (-0x40 < *(int *)(unaff_SI + 8)) {
    iVar1 = _LAB_2729_000b_1 + -0xc;
    _LAB_2729_000b_1 = iVar1;
    FUN_2422_0dc1();
    *(int *)(iVar2 + -4) = *(int *)(iVar2 + -4) + 1;
    FUN_2422_00f3(iVar1,iVar1,unaff_SI);
    FUN_2422_048a(iVar1,iVar1,unaff_SI);
    FUN_2422_0eba();
    *(int *)(_LAB_2729_000b_1 + 8) = *(int *)(_LAB_2729_000b_1 + 8) + 2;
    FUN_2422_1446();
    FUN_2422_154e(0x1a3a,uRam00021a38);
    FUN_2422_02bd(unaff_SI,iVar1,_LAB_2729_000b_1);
    *(int *)(unaff_SI + 8) = *(int *)(unaff_SI + 8) + 1;
    _LAB_2729_000b_1 = _LAB_2729_000b_1 + 0x18;
  }
  return;
}


// ==== 2422:1eb8 FUN_2422_1eb8

undefined4 __cdecl16near FUN_2422_1eb8(void)

{
  uint uVar1;
  undefined2 in_DX;
  byte bVar2;
  uint *unaff_SI;
  undefined2 unaff_ES;
  
  uVar1 = *unaff_SI;
  bVar2 = (byte)(uVar1 >> 8);
  return CONCAT22(in_DX,((uint)(byte)((bVar2 >> 4) * '\n' + (bVar2 & 0xf)) * 10 + (uVar1 >> 4 & 0xf)
                        ) * 10 + (uVar1 & 0xf));
}


// ==== 2422:1ee7 FUN_2422_1ee7

void __cdecl16near FUN_2422_1ee7(void)

{
  long lVar1;
  ulong uVar2;
  long lVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  char cVar10;
  uint uVar11;
  int unaff_SI;
  uint *unaff_DI;
  uint uVar12;
  undefined2 unaff_ES;
  bool bVar13;
  undefined4 uVar14;
  
  *(bool *)(unaff_DI + 5) = *(char *)(unaff_SI + 9) < '\0';
  iVar5 = (uint)*(byte *)(unaff_SI + 8) << 4;
  uVar6 = (uint)(byte)(((byte)iVar5 >> 4) + (char)((uint)iVar5 >> 8) * '\n') * 10000;
  uVar14 = FUN_2422_1eb8();
  cVar10 = (char)((ulong)uVar14 >> 0x18);
  lVar1 = (ulong)((uint)uVar14 + uVar6) * 10000;
  uVar7 = (uint)lVar1;
  uVar9 = (int)((ulong)lVar1 >> 0x10) +
          CONCAT11(cVar10,(char)((ulong)uVar14 >> 0x10) + cVar10 + CARRY2((uint)uVar14,uVar6)) *
          10000;
  uVar14 = FUN_2422_1eb8();
  uVar6 = (uint)CARRY2((uint)uVar14,uVar7);
  cVar10 = (char)((ulong)uVar14 >> 0x18);
  lVar1 = (ulong)((uint)uVar14 + uVar7) * 10000;
  uVar7 = (uint)lVar1;
  lVar3 = (ulong)(uVar9 + uVar6) * 10000 +
          CONCAT22(CONCAT11(cVar10,(char)((ulong)uVar14 >> 0x10) + cVar10 + CARRY2(uVar9,uVar6)) *
                   10000,(int)((ulong)lVar1 >> 0x10));
  uVar11 = (uint)lVar3;
  uVar14 = FUN_2422_1eb8();
  uVar9 = (uint)((ulong)uVar14 >> 0x10);
  uVar6 = (uint)CARRY2((uint)uVar14,uVar7);
  lVar1 = (ulong)((uint)uVar14 + uVar7) * 10000;
  uVar8 = (uint)lVar1;
  lVar1 = (ulong)(uVar11 + uVar9 + uVar6) * 10000 +
          CONCAT22(((int)((ulong)lVar3 >> 0x10) + uVar9 +
                   (uint)(CARRY2(uVar11,uVar9) || CARRY2(uVar11 + uVar9,uVar6))) * 10000,
                   (int)((ulong)lVar1 >> 0x10));
  uVar11 = (uint)lVar1;
  uVar12 = (uint)((ulong)lVar1 >> 0x10);
  uVar14 = FUN_2422_1eb8();
  uVar6 = (uint)CARRY2(uVar8,(uint)uVar14);
  uVar7 = (uint)CARRY2(uVar11,uVar6);
  uVar9 = 0x40;
  uVar11 = uVar11 + uVar6;
  uVar4 = (int)((ulong)uVar14 >> 0x10) + (uint)CARRY2(uVar12,uVar7);
  uVar6 = uVar8 + (uint)uVar14;
  uVar7 = uVar12 + uVar7;
  do {
    uVar12 = uVar4;
    uVar8 = uVar11;
    if (uVar12 != 0) {
      for (; -1 < (int)uVar12; uVar12 = uVar12 * 2 + (uint)((uVar2 & 0x10000) != 0)) {
        uVar9 = uVar9 - 1;
        bVar13 = (int)uVar6 < 0;
        uVar6 = uVar6 << 1;
        uVar2 = (ulong)CONCAT12(bVar13,uVar8) << 1;
        uVar8 = (uint)uVar2 | (uint)bVar13;
        bVar13 = (uVar2 & 0x10000) != 0;
        uVar2 = (ulong)CONCAT12(bVar13,uVar7) << 1;
        uVar7 = (uint)uVar2 | (uint)bVar13;
      }
LAB_2422_1f96:
      *unaff_DI = uVar6;
      unaff_DI[1] = uVar8;
      unaff_DI[2] = uVar7;
      unaff_DI[3] = uVar12;
      unaff_DI[4] = uVar9;
      return;
    }
    uVar9 = uVar9 - 0x10;
    if (uVar9 == 0) {
      uVar9 = 0xc001;
      goto LAB_2422_1f96;
    }
    uVar11 = uVar6;
    uVar4 = uVar7;
    uVar6 = uVar12;
    uVar7 = uVar8;
  } while( true );
}


// ==== 2422:1fb2 FUN_2422_1fb2

undefined4 __cdecl16near FUN_2422_1fb2(void)

{
  byte bVar1;
  undefined2 in_AX;
  byte bVar2;
  byte bVar3;
  uint in_DX;
  undefined2 *unaff_DI;
  undefined2 unaff_ES;
  
  bVar3 = (byte)(in_DX / 100);
  bVar2 = (byte)(in_DX % 100);
  bVar1 = bVar3 % 10;
  bVar3 = bVar3 / 10 << 4 | bVar1;
  *unaff_DI = CONCAT11(bVar3,bVar2 % 10 | bVar2 / 10 << 4);
  return CONCAT22(CONCAT11(bVar3,bVar1),in_AX);
}


// ==== 2422:1fd0 FUN_2422_1fd0

void __cdecl16near FUN_2422_1fd0(void)

{
  byte *pbVar1;
  uint uVar2;
  bool bVar3;
  char cVar5;
  char cVar4;
  byte bVar6;
  int iVar7;
  uint *unaff_SI;
  byte *unaff_DI;
  undefined2 unaff_ES;
  
  uVar2 = unaff_SI[4];
  if ((int)uVar2 < 0) {
    bVar6 = 0;
  }
  else {
    if (((int)uVar2 < 0x3c) ||
       ((uVar2 - 0x3c == 0 || (int)uVar2 < 0x3c &&
        ((unaff_SI[3] < 0xde0b ||
         ((unaff_SI[3] < 0xde0c &&
          ((unaff_SI[2] < 0x6b3a ||
           ((unaff_SI[2] < 0x6b3b &&
            ((unaff_SI[1] < 0x763f || ((unaff_SI[1] < 0x7640 && (*unaff_SI < 0xfff1))))))))))))))))
    {
      cVar5 = (char)(uVar2 - 0x3c) + -4;
      while (cVar4 = cVar5 + '\x10', cVar4 == '\0' || cVar5 < -0x10) {
        cVar5 = cVar4;
      }
      if (cVar4 < '\x10') {
        do {
          bVar3 = cVar5 < -1;
          cVar5 = cVar5 + '\x01';
        } while (bVar3);
      }
      FUN_2422_1fb2();
      FUN_2422_1fb2();
      FUN_2422_1fb2();
      bVar6 = FUN_2422_1fb2();
      pbVar1 = unaff_DI;
      unaff_DI = unaff_DI + 1;
      *pbVar1 = bVar6 % 10 | bVar6 / 10 << 4;
      goto LAB_2422_207d;
    }
    FUN_2422_2714();
    bVar6 = 0x99;
  }
  for (iVar7 = 9; iVar7 != 0; iVar7 = iVar7 + -1) {
    pbVar1 = unaff_DI;
    unaff_DI = unaff_DI + 1;
    *pbVar1 = bVar6;
  }
LAB_2422_207d:
  *unaff_DI = (byte)unaff_SI[5] >> 1 | (byte)unaff_SI[5] << 7;
  return;
}


// ==== 2422:2714 FUN_2422_2714

/* WARNING: Unable to track spacebase fully for stack */

undefined2 __cdecl16near FUN_2422_2714(void)

{
  code *pcVar1;
  byte bVar2;
  undefined2 in_AX;
  undefined2 uVar3;
  byte bVar4;
  undefined2 in_CX;
  uint uVar5;
  undefined2 in_BX;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  
  uVar5 = CONCAT11((char)((uint)in_CX >> 8),*(undefined1 *)0x2) & 0xff7f;
  bVar4 = (byte)uVar5 ^ 0x7f;
  bVar2 = *(byte *)0x0 | (byte)(uVar5 >> 8);
  if (((bVar2 & bVar4 ^ bVar2) & 8) != 0) {
    bVar2 = bVar2 | 0x20;
  }
  if ((bVar4 & bVar2) == 0) {
    *(byte *)0x0 = bVar2 & 0x7f;
    return in_AX;
  }
  *(byte *)0x0 = bVar2 | 0x80;
  if ((bVar2 & bVar4) == 0x20) {
    return in_AX;
  }
  _fpuint(0x2729);
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  *(undefined2 *)0x40 = in_BX;
  *(undefined2 *)0x42 = unaff_ES;
                    /* WARNING: Could not recover jumptable at 0x00026992. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar3 = (*(code *)(ulong)*(uint *)0x40)();
  return uVar3;
}


// ==== 269a:02f0 FUN_269a_02f0

void __cdecl16near FUN_269a_02f0(void)

{
  undefined2 unaff_SS;
  
  *(byte *)0x272d = *(byte *)0x272d ^ *(byte *)0x7;
  return;
}


// ==== 269a:0306 e087_Entry

undefined2 e087_Entry(void)

{
  code *pcVar1;
  byte bVar2;
  undefined2 in_AX;
  undefined1 uVar4;
  uint uVar3;
  int iVar5;
  undefined2 unaff_SS;
  undefined2 uVar6;
  undefined2 in_FPUStatusWord;
  undefined4 in_stack_00000000;
  undefined2 uVar7;
  undefined2 local_4;
  
  uVar7 = 0x2729;
  uVar6 = (undefined2)((ulong)in_stack_00000000 >> 0x10);
  iVar5 = (int)in_stack_00000000;
  FUN_269a_02f0(0x2729);
  uVar3 = *(uint *)(iVar5 + -1);
  uVar4 = (undefined1)(uVar3 >> 8);
  bVar2 = (char)uVar3 - 0x34;
  local_4 = in_AX;
  if (bVar2 < 8) {
    if (CONCAT11(uVar4,bVar2) == -0x1cfd) {
      *(undefined2 *)0x0 = 0x4100;
      *(undefined2 *)0x2 = 0x3f;
      *(undefined2 *)0x24 = 0;
      *(undefined2 *)&LAB_2729_000b_1 = *(undefined2 *)&LAB_2729_0010;
      *(undefined2 *)0x4 = 0;
    }
    else if ((CONCAT11(uVar4,bVar2) == -0x1ff9) &&
            (*"rland C++ - Copyright 1991 Borland Intl." < '\x02')) {
      local_4 = in_FPUStatusWord;
    }
    else {
      *(undefined1 *)(iVar5 + -2) = 0x9b;
      *(char *)(iVar5 + -1) = *(char *)(iVar5 + -1) + -0x5c;
    }
  }
  else if (bVar2 < 9) {
    if ((uVar3 & 0x2000) != 0) goto LAB_269a_03af;
    *(undefined1 *)(iVar5 + -2) = 0x9b;
    uVar3 = CONCAT11(uVar4,uVar4) & 0x7c0;
    *(int *)(iVar5 + -1) = (CONCAT11((char)(uVar3 >> 8),(byte)uVar3 >> 3) ^ 0x18) + 0xd826;
  }
  else {
    if (9 < bVar2) {
LAB_269a_03af:
      pcVar1 = (code *)swi(3);
      uVar6 = (*pcVar1)();
      return uVar6;
    }
    *(undefined2 *)(iVar5 + -2) = 0x9b90;
  }
  FUN_269a_02f0(uVar7);
  return local_4;
}


// ==== 2716:0020 stub_FlashOutline

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: This function may have set the stack pointer */
/* FlashOutline() */

void stub_FlashOutline(void)

{
  byte *pbVar1;
  code *pcVar2;
  int iVar3;
  char cVar4;
  byte bVar5;
  int in_BX;
  undefined1 *puVar6;
  undefined1 *puVar7;
  int *piVar8;
  int unaff_BP;
  int unaff_SI;
  byte *unaff_DI;
  undefined2 unaff_SS;
  
  pcVar2 = (code *)swi(0x3f);
  cVar4 = (*pcVar2)();
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar4;
  puVar6 = (undefined1 *)0x1;
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  puVar7 = puVar6 + -2;
  *(undefined2 *)(puVar6 + -2) = 0x2729;
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  piVar8 = (int *)(puVar7 + -2);
  *(undefined1 **)(puVar7 + -2) = puVar7;
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  iVar3 = *piVar8;
  pcVar2 = (code *)swi(0x3f);
  uRam00027294 = (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  bVar5 = (*pcVar2)();
  bVar5 = bVar5 ^ (byte)*(undefined2 *)unaff_DI;
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  pcVar2 = (code *)swi(0x3f);
  bVar5 = (*pcVar2)();
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  pbVar1 = unaff_DI;
  *pbVar1 = *pbVar1 << 1 | (char)*pbVar1 < '\0';
  *(char *)(in_BX + iVar3) = *(char *)(in_BX + iVar3) + bVar5;
  iVar3 = iVar3 + 1;
  LOCK();
  unaff_DI[unaff_BP + 1] = bVar5;
  UNLOCK();
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  *(undefined1 *)(in_BX + iVar3) = *(undefined1 *)(in_BX + iVar3);
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 2716:002a stub_Wait

/* WARNING: Control flow encountered bad instruction data */
/* Wait(unsigned long) */

void stub_Wait(void)

{
  byte *pbVar1;
  code *pcVar2;
  byte bVar3;
  int in_BX;
  int unaff_BP;
  byte *unaff_DI;
  undefined2 unaff_SS;
  int in_stack_00000008;
  
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  uRam00027294 = (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  bVar3 = (*pcVar2)();
  bVar3 = bVar3 ^ (byte)*(undefined2 *)unaff_DI;
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  pcVar2 = (code *)swi(0x3f);
  bVar3 = (*pcVar2)();
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  pbVar1 = unaff_DI;
  *pbVar1 = *pbVar1 << 1 | (char)*pbVar1 < '\0';
  *(char *)(in_BX + in_stack_00000008) = *(char *)(in_BX + in_stack_00000008) + bVar3;
  in_stack_00000008 = in_stack_00000008 + 1;
  LOCK();
  unaff_DI[unaff_BP + 1] = bVar3;
  UNLOCK();
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  *(undefined1 *)(in_BX + in_stack_00000008) = *(undefined1 *)(in_BX + in_stack_00000008);
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 2716:002f stub_RWDLogo

/* WARNING: Control flow encountered bad instruction data */
/* RWDLogo() */

void stub_RWDLogo(undefined2 param_1,undefined2 param_2,int param_3)

{
  byte *pbVar1;
  code *pcVar2;
  byte bVar3;
  int in_BX;
  int unaff_BP;
  byte *unaff_DI;
  undefined2 unaff_SS;
  
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  uRam00027294 = (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  bVar3 = (*pcVar2)();
  bVar3 = bVar3 ^ (byte)*(undefined2 *)unaff_DI;
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  pcVar2 = (code *)swi(0x3f);
  bVar3 = (*pcVar2)();
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  pbVar1 = unaff_DI;
  *pbVar1 = *pbVar1 << 1 | (char)*pbVar1 < '\0';
  *(char *)(in_BX + param_3) = *(char *)(in_BX + param_3) + bVar3;
  param_3 = param_3 + 1;
  LOCK();
  unaff_DI[unaff_BP + 1] = bVar3;
  UNLOCK();
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  *(undefined1 *)(in_BX + param_3) = *(undefined1 *)(in_BX + param_3);
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 2716:0034 stub_TitleCross

/* WARNING: Control flow encountered bad instruction data */
/* TitleCross() */

void stub_TitleCross(undefined2 param_1,int param_2)

{
  byte *pbVar1;
  code *pcVar2;
  byte bVar3;
  int in_BX;
  int unaff_BP;
  byte *unaff_DI;
  undefined2 unaff_SS;
  
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  uRam00027294 = (*pcVar2)();
  pcVar2 = (code *)swi(0x3f);
  bVar3 = (*pcVar2)();
  bVar3 = bVar3 ^ (byte)*(undefined2 *)unaff_DI;
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  pcVar2 = (code *)swi(0x3f);
  bVar3 = (*pcVar2)();
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  pbVar1 = unaff_DI;
  *pbVar1 = *pbVar1 << 1 | (char)*pbVar1 < '\0';
  *(char *)(in_BX + param_2) = *(char *)(in_BX + param_2) + bVar3;
  param_2 = param_2 + 1;
  LOCK();
  unaff_DI[unaff_BP + 1] = bVar3;
  UNLOCK();
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  *(undefined1 *)(in_BX + param_2) = *(undefined1 *)(in_BX + param_2);
  pcVar2 = (code *)swi(0x3f);
  (*pcVar2)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 2716:0039 stub_APEIntro

/* WARNING: Control flow encountered bad instruction data */
/* APEIntro() */

void stub_APEIntro(void)

{
  byte *pbVar1;
  int iVar2;
  code *pcVar3;
  byte bVar4;
  int in_BX;
  int unaff_BP;
  int unaff_SI;
  byte *unaff_DI;
  undefined2 unaff_SS;
  
  pcVar3 = (code *)swi(0x3f);
  uRam00027294 = (*pcVar3)();
  pcVar3 = (code *)swi(0x3f);
  bVar4 = (*pcVar3)();
  bVar4 = bVar4 ^ (byte)*(undefined2 *)unaff_DI;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  pcVar3 = (code *)swi(0x3f);
  bVar4 = (*pcVar3)();
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  pbVar1 = unaff_DI;
  *pbVar1 = *pbVar1 << 1 | (char)*pbVar1 < '\0';
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  iVar2 = unaff_SI + 1;
  LOCK();
  unaff_DI[unaff_BP + 1] = bVar4;
  UNLOCK();
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  pcVar3 = (code *)swi(0x3f);
  (*pcVar3)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 2716:003e stub_Intro

/* WARNING: Control flow encountered bad instruction data */
/* Intro() */

void stub_Intro(void)

{
  byte *pbVar1;
  int iVar2;
  code *pcVar3;
  byte bVar4;
  int in_BX;
  int unaff_BP;
  int unaff_SI;
  byte *unaff_DI;
  undefined2 unaff_SS;
  
  pcVar3 = (code *)swi(0x3f);
  bVar4 = (*pcVar3)();
  bVar4 = bVar4 ^ (byte)*(undefined2 *)unaff_DI;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  pcVar3 = (code *)swi(0x3f);
  bVar4 = (*pcVar3)();
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  pbVar1 = unaff_DI;
  *pbVar1 = *pbVar1 << 1 | (char)*pbVar1 < '\0';
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar4;
  iVar2 = unaff_SI + 1;
  LOCK();
  unaff_DI[unaff_BP + 1] = bVar4;
  UNLOCK();
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  *(undefined1 *)(in_BX + iVar2) = *(undefined1 *)(in_BX + iVar2);
  pcVar3 = (code *)swi(0x3f);
  (*pcVar3)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 271b:0020 stub_randomize

/* WARNING: Control flow encountered bad instruction data */
/* randomize() */

void stub_randomize(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x3f);
  (*pcVar1)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 271b:0025 stub_DefConfig

/* DefConfig(unsigned char) */

void stub_DefConfig(void)

{
  code *pcVar1;
  char cVar2;
  int in_BX;
  int unaff_SI;
  
  pcVar1 = (code *)swi(0x3f);
  cVar2 = (*pcVar1)();
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar2;
  stub_SaveConfig();
  return;
}


// ==== 271b:002f stub_SaveConfig

/* SaveConfig() */

void stub_SaveConfig(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x3f);
  (*pcVar1)();
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


// ==== 271b:0034 stub_SetCon
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:0039 stub_RedefKeys
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:003e stub_Registered
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:0052 stub_NewPlayer
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:0057 stub_DeletePlayer
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:005c stub_EditPlayer
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:0061 stub_InitPLog
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:0070 stub_Difficulty
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:007a stub_RoundEval
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:008e stub_RandomRoundSetting
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:0093 stub_TutorialRoundSetting
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:0098 stub_PlayRound
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:00a7 stub_PlaySession
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:00b1 stub_GameInfo
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:00b6 stub_InitTestDSPMethod
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 271b:00ca stub_MainPrg
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00027443) overlaps instruction at (ram,0x00027441)

// ==== 2729:751d FUN_2729_751d
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:7555 FUN_2729_7555
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:7584 FUN_2729_7584
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:75b5 FUN_2729_75b5
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:75e4 FUN_2729_75e4
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:769f FUN_2729_769f
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:7c41 FUN_2729_7c41
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:7cf2 FUN_2729_7cf2
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:8097 FUN_2729_8097
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:80cc FUN_2729_80cc
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:80fe FUN_2729_80fe
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:8146 FUN_2729_8146
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:83ca FUN_2729_83ca
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb52) overlaps instruction at (ram,0x0002fb51)

// ==== 2729:8831 FUN_2729_8831

/* WARNING: Control flow encountered bad instruction data */

void FUN_2729_8831(void)

{
  int *piVar1;
  byte *pbVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  byte bVar7;
  int in_AX;
  int iVar8;
  char cVar9;
  byte bVar10;
  int iVar11;
  byte bVar12;
  int in_BX;
  int unaff_BP;
  int unaff_SI;
  undefined1 *unaff_DI;
  undefined1 *puVar13;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  uint in_GS;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  uint in_stack_00000000;
  
  iVar11 = (in_GS | 0x47) + 1;
  bVar16 = (in_stack_00000000 & 0x400) != 0;
  bVar4 = (byte)((uint)in_AX >> 8);
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) & bVar4;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) & bVar4;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) & bVar4;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) & bVar4;
  piVar1 = (int *)(in_BX + unaff_SI + 0x40);
  *piVar1 = *piVar1 + in_AX;
  bVar4 = (char)(in_AX + 0xd) + *(char *)(unaff_BP + unaff_SI) + *(char *)(unaff_BP + unaff_SI) +
          *(char *)(unaff_BP + unaff_SI) + *(char *)(unaff_BP + unaff_SI);
  bVar14 = CARRY1(bVar4,*(byte *)(unaff_BP + unaff_SI));
  iVar8 = CONCAT11((char)((uint)(in_AX + 0xd) >> 8),bVar4 + *(byte *)(unaff_BP + unaff_SI)) + 7;
  bVar5 = (byte)iVar8;
  bVar4 = bVar5 + 0x14;
  bVar15 = 0xeb < bVar5 || CARRY1(bVar4,bVar14);
  bVar4 = bVar4 + bVar14;
  bVar5 = bVar4 + 0x14;
  cVar6 = bVar5 + bVar15 + '\x14' + (0xeb < bVar4 || CARRY1(bVar5,bVar15));
  bVar14 = 0xfb < (byte)(cVar6 + 0x24U);
  pbVar2 = (byte *)(in_BX + unaff_SI);
  bVar12 = (byte)in_BX;
  bVar15 = *pbVar2 < bVar12 || (byte)(*pbVar2 - bVar12) < bVar14;
  *pbVar2 = (*pbVar2 - bVar12) - bVar14;
  pbVar2 = (byte *)(in_BX + unaff_SI);
  bVar4 = *pbVar2;
  bVar5 = *pbVar2;
  *pbVar2 = (bVar5 - bVar12) - bVar15;
  *(char *)(in_BX + unaff_SI) =
       (*(char *)(in_BX + unaff_SI) - bVar12) - (bVar4 < bVar12 || (byte)(bVar5 - bVar12) < bVar15);
  bVar10 = (byte)iVar11;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) | bVar10;
  iVar8 = CONCAT11((char)((uint)iVar8 >> 8),cVar6 + '(') + 10;
  bVar5 = (byte)iVar8;
  *(byte *)(in_BX + unaff_SI) = *(byte *)(in_BX + unaff_SI) & bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + bVar5;
  pbVar2 = (byte *)(in_BX + unaff_SI);
  bVar4 = *pbVar2;
  *pbVar2 = *pbVar2 + bVar5;
  puVar13 = unaff_DI + (uint)bVar16 * -2 + 1;
  uVar3 = in(0xa893);
  *unaff_DI = uVar3;
  cVar9 = (char)((uint)iVar8 >> 8);
  bVar7 = bVar5 + CARRY1(bVar4,bVar5);
  *(char *)(unaff_SI + 0x14) =
       *(char *)(unaff_SI + 0x14) + (char)((uint)iVar11 >> 8) + CARRY1(bVar5,CARRY1(bVar4,bVar5));
  pbVar2 = (byte *)(in_BX + unaff_SI);
  bVar4 = *pbVar2;
  *pbVar2 = *pbVar2 + 0x93;
  iVar8 = (uint)bVar16 * -2 + 1;
  uVar3 = in(0xa893);
  *puVar13 = uVar3;
  cVar6 = bVar7 + (0x6c < bVar4);
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6 + CARRY1(bVar7,0x6c < bVar4);
  puVar13[in_BX + iVar8] = puVar13[in_BX + iVar8] + bVar10;
  cVar6 = cVar6 + *(char *)(in_BX + unaff_SI);
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(unaff_SI + 0x89) = *(char *)(unaff_SI + 0x89) + -0x58;
  *(char *)(unaff_BP + unaff_SI) = *(char *)(unaff_BP + unaff_SI) + bVar10;
  cVar6 = cVar6 + puVar13[in_BX + iVar8];
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  cVar6 = cVar6 + bVar10;
  *(undefined2 *)(in_BX + unaff_SI) = CONCAT11(cVar9,cVar6);
  *(char *)(unaff_BP + unaff_SI) = *(char *)(unaff_BP + unaff_SI) + cVar6;
  cVar6 = cVar6 + *(char *)(unaff_BP + unaff_SI);
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(undefined2 *)(in_BX + unaff_SI) = CONCAT11(cVar9 + bVar12,cVar6);
  puVar13[unaff_BP + iVar8 + 2] = puVar13[unaff_BP + iVar8 + 2] + cVar6;
  cVar6 = cVar6 + (char)*(undefined2 *)(in_BX + unaff_SI);
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar6;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 2729:886d FUN_2729_886d
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0002fb83) overlaps instruction at (ram,0x0002fb82)

// ==== 2729:8aa9 FUN_2729_8aa9

/* WARNING: Control flow encountered bad instruction data */

void FUN_2729_8aa9(void)

{
  char in_AL;
  char cVar1;
  byte in_CL;
  char in_DL;
  int in_BX;
  char *unaff_SI;
  int unaff_DI;
  
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  unaff_SI[in_BX] = unaff_SI[in_BX] + in_AL;
  *unaff_SI = *unaff_SI + in_DL;
  *(char *)(in_BX + unaff_DI) = *(char *)(in_BX + unaff_DI) + in_AL;
  cVar1 = in_AL + -0x60;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX + -1] = unaff_SI[in_BX + -1] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] + cVar1;
  unaff_SI[in_BX] = unaff_SI[in_BX] | in_CL;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 2729:8c4d FUN_2729_8c4d

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0002ff8e) overlaps instruction at (ram,0x0002ff8d)
    */
/* WARNING: Unable to track spacebase fully for stack */

void FUN_2729_8c4d(undefined2 param_1,byte *param_2,undefined2 *param_3,int param_4,
                  undefined2 param_5,char *param_6,undefined1 *param_7,int param_8,
                  undefined2 param_9,byte *param_10,undefined2 *param_11,int param_12,
                  undefined2 *param_13,undefined2 param_14)

{
  byte *pbVar1;
  char *pcVar2;
  uint *puVar3;
  undefined2 uVar4;
  long lVar5;
  code *pcVar6;
  byte bVar7;
  char cVar8;
  undefined1 *puVar9;
  uint uVar10;
  undefined2 *puVar11;
  undefined1 *in_EAX;
  ulong uVar12;
  int in_CX;
  char *pcVar13;
  undefined2 in_DX;
  byte bVar14;
  int in_BX;
  int iVar15;
  int unaff_BP;
  undefined2 *unaff_SI;
  int unaff_DI;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  char cVar16;
  int in_stack_00000000;
  
  puVar11 = param_13;
  cVar8 = (char)in_EAX;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  *(char *)(in_BX + (int)unaff_SI) = *(char *)(in_BX + (int)unaff_SI) + cVar8;
  puVar9 = (undefined1 *)in_EAX;
  *(int *)(in_BX + (int)unaff_SI) = (int)(puVar9 + *(int *)(in_BX + (int)unaff_SI));
  pcVar13 = (char *)(in_CX + 1);
  pcVar2 = (char *)((int)unaff_SI + in_BX + 0x73);
  *pcVar2 = *pcVar2 + (char)((uint)in_DX >> 8);
  iVar15 = *(int *)(unaff_BP + 0x73);
  puVar3 = (uint *)(in_BX + 1 + unaff_DI + 0x6d);
  *puVar3 = *puVar3 + (uint)(0 < (int)-(*puVar3 & 3)) * -(*puVar3 & 3);
  *(byte *)(unaff_SI + iVar15 * 0x3990) =
       *(byte *)(unaff_SI + iVar15 * 0x3990) & (byte)((uint)(in_BX + 1) >> 8);
  pbVar1 = (byte *)(iVar15 * 0x7320 + 0x6c);
  *pbVar1 = *pbVar1 & (byte)((ulong)in_EAX >> 8);
  out(*unaff_SI,in_DX);
  uVar12 = CONCAT22((int)((ulong)in_EAX >> 0x10),param_5);
  if (*pbVar1 == 0) {
    *(char *)(in_CX + 0x45) = *(char *)(in_CX + 0x45) + (char)param_5;
    param_2[(int)puVar9] = param_2[(int)puVar9] + (char)param_5;
    (param_2 + (int)puVar9)[0x24] = (param_2 + (int)puVar9)[0x24] | (byte)param_4;
    uVar10 = in(param_3);
    *(uint *)(param_2 + (int)puVar9) = *(uint *)(param_2 + (int)puVar9) | uVar10;
    uVar12 = (ulong)(uVar10 | 0xcf8);
  }
  else {
    out(*puVar9,param_3);
    pbVar1 = (byte *)(uVar12 + 0x6f);
    *pbVar1 = *pbVar1 & (byte)((uint)param_3 >> 8);
    lVar5 = (long)*(int *)(in_stack_00000000 + 0x74) * 0x6620;
    in_stack_00000000 = (int)lVar5;
    out(*(undefined2 *)(puVar9 + 1),param_3);
    puVar9 = puVar9 + 3;
    if (in_stack_00000000 == lVar5) {
      pcVar13 = param_6;
      if (*pbVar1 != 0) {
        pbVar1 = (byte *)(param_8 + 0x6f);
        *pbVar1 = *pbVar1 & (byte)((uint)param_12 >> 8);
        bVar14 = (byte)param_10;
        if (*pbVar1 != 0) {
          pcVar2 = param_6;
          param_6 = param_6 + 1;
          cVar8 = in(param_11);
          *pcVar2 = cVar8;
          param_8 = *(int *)(param_8 + 0x6b) * 0x6465;
          uVar10 = (uint)param_13 | 10;
          param_13 = param_11;
          *(uint *)(param_10 + (int)param_7) = *(uint *)(param_10 + (int)param_7) | uVar10;
          cVar8 = (char)uVar10;
          param_10[(int)param_7] = param_10[(int)param_7] + cVar8;
          param_10[(int)param_7] = param_10[(int)param_7] + cVar8;
          param_10[(int)param_7] = param_10[(int)param_7] + cVar8;
          param_10[(int)param_7] = param_10[(int)param_7] + cVar8;
          *param_6 = *param_6 + (char)param_12;
          param_10[(int)param_7] = param_10[(int)param_7] + cVar8;
          param_10[(int)param_7] = param_10[(int)param_7] + cVar8;
          pbVar1 = param_10;
          bVar7 = *pbVar1;
          *pbVar1 = *pbVar1 + bVar14;
          puVar11 = (undefined2 *)
                    CONCAT11((char)((uint)puVar11 >> 8),(cVar8 + -0x1f) - CARRY1(bVar7,bVar14));
        }
        param_10[(int)param_7] = param_10[(int)param_7] + (char)puVar11;
        cVar16 = (char)((uint)param_10 >> 8);
        param_6[param_8] = param_6[param_8] + cVar16;
        param_7[param_8] = param_7[param_8] + bVar14;
        cVar8 = (char)((uint)param_11 >> 8);
        *(char *)(puVar11 + -0x1600) = *(char *)(puVar11 + -0x1600) + cVar8;
        iVar15 = CONCAT11(cVar16,bVar14 + cVar8);
        pcVar2 = (char *)(iVar15 + (int)puVar11);
        *pcVar2 = *pcVar2 + (char)param_11;
        *(undefined1 **)(param_7 + iVar15) = param_7 + *(int *)(param_7 + iVar15);
        *(int *)(param_8 + 1) = *(int *)(param_8 + 1) + param_12;
        uVar4 = in(param_11);
        *puVar11 = uVar4;
        pcVar6 = (code *)swi(3);
        (*pcVar6)();
        return;
      }
      goto LAB_2ff8_000b_2;
    }
  }
  param_7 = puVar9;
  param_8 = in_stack_00000000 + -1;
  param_13 = (undefined2 *)((uint)uVar12 & 0xff01);
  *(byte *)(in_CX + 0xd) = *(byte *)(in_CX + 0xd) & (byte)param_3;
  *(int *)(param_2 + (int)pcVar13) = *(int *)(param_2 + (int)pcVar13) + (int)param_13;
  param_12 = param_4;
  param_11 = param_3;
  param_10 = param_2;
LAB_2ff8_000b_2:
  uVar10 = ((uint)param_13 | 0xa8) - 0x101;
  pcVar13[0x23] = pcVar13[0x23] | (byte)param_12;
  (param_10 + (int)pcVar13)[5] = (param_10 + (int)pcVar13)[5] + (char)(uVar10 >> 8);
  bVar7 = (byte)uVar10;
  param_10[(int)param_7] = param_10[(int)param_7] + bVar7;
  cVar8 = (char)((uint)param_10 >> 8);
  iVar15 = CONCAT11(cVar8,(char)param_10 + LAB_2729_0018_2);
  pbVar1 = param_7 + iVar15;
  bVar14 = *pbVar1;
  *pbVar1 = *pbVar1 + bVar7;
  param_7[iVar15 + 0x23] = param_7[iVar15 + 0x23] + (char)param_11 + CARRY1(bVar14,bVar7);
  param_7[iVar15] = param_7[iVar15] + bVar7;
  *(int *)(param_7 + iVar15) = *(int *)(param_7 + iVar15) + (int)param_11;
  *param_7 = 0;
  pbVar1 = param_7 + iVar15;
  bVar14 = *pbVar1;
  *pbVar1 = *pbVar1 + bVar7;
  param_7[iVar15] = param_7[iVar15] + cVar8 + CARRY1(bVar14,bVar7);
  *(uint *)(param_7 + iVar15) = *(uint *)(param_7 + iVar15) ^ uVar10;
  pcVar13[iVar15] = pcVar13[iVar15] + bVar7;
  param_7[iVar15] = param_7[iVar15] + (char)param_11;
  puVar3 = (uint *)(pcVar13 + iVar15 + 1);
  cVar16 = CARRY2(*puVar3,uVar10);
  *puVar3 = *puVar3 + uVar10;
  *(undefined2 *)0x2727 = 0x2729;
  *(undefined2 *)0x2725 = 0xffc1;
  cVar8 = func_0x00008f31();
  pcVar13[param_8 + 8] = pcVar13[param_8 + 8] + (char)iVar15 + cVar16;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
  param_7[iVar15] = param_7[iVar15] + cVar8;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


