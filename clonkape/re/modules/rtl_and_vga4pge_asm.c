// ==== 1000:0006 caseD_0

/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void switchD_1000:7df4::caseD_0(void)

{
  uint *puVar1;
  char *pcVar2;
  undefined1 *puVar3;
  code *pcVar4;
  char cVar5;
  int iVar6;
  byte bVar7;
  uint in_CX;
  uint uVar8;
  int iVar9;
  undefined2 extraout_DX;
  undefined2 extraout_DX_00;
  undefined2 in_BX;
  undefined1 *puVar10;
  int unaff_BP;
  int unaff_SI;
  int unaff_DI;
  char *pcVar11;
  char *pcVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  undefined2 unaff_ES;
  undefined2 uVar15;
  int unaff_SS;
  bool bVar16;
  
  puVar1 = (uint *)(unaff_BP + unaff_DI + 0x22e);
  *puVar1 = *puVar1 & in_CX;
  pcVar2 = (char *)(unaff_BP + unaff_DI + 0x2c1e);
  *pcVar2 = *pcVar2 + (char)in_CX;
  *(char *)(unaff_BP + -0x5c26) = *(char *)(unaff_BP + -0x5c26) + (char)in_CX;
  pcRam00027305 = (char *)CONCAT22(in_BX,(char *)pcRam00027305);
  uRam0002730b = unaff_ES;
  iRam00027321 = unaff_BP;
  FUN_1000_017a();
  uVar15 = (undefined2)((ulong)pcRam00027305 >> 0x10);
  pcVar11 = (char *)pcRam00027305;
  uVar8 = 0x7fff;
  pcVar12 = pcVar11;
LAB_1000_0034:
  do {
    if (uVar8 != 0) {
      uVar8 = uVar8 - 1;
      pcVar2 = pcVar12;
      pcVar12 = pcVar12 + 1;
      if ((char)pcRam00027305 != *pcVar2) goto LAB_1000_0034;
    }
    if (uVar8 == 0) goto LAB_1000_007b;
    pcVar11 = pcVar11 + 1;
  } while (*pcVar12 != (char)pcRam00027305);
  pcRam00027305 = (char *)CONCAT22(uVar15,(char *)-(uVar8 | 0x8000));
  uRam00027309 = (int)pcVar11 * 4 + 0x10U & 0xfff0;
  if (_stklen < 0x200) {
    _stklen = (undefined1 *)0x200;
  }
  bVar7 = 4;
  uVar8 = ((uint)_stklen >> 4) + 1;
  if ((uint)(unaff_BP - unaff_SS) < uVar8) {
LAB_1000_007b:
    abort();
    return;
  }
  iRam00027319 = uVar8 + unaff_SS;
  pcVar4 = (code *)swi(0x21);
  iRam0002731d = iRam00027319;
  (*pcVar4)();
  uVar15 = uRam00010260;
  puVar13 = (undefined1 *)(unaff_SI << (bVar7 & 0x1f));
  puVar14 = (undefined1 *)0x8d36;
  _stklen = puVar13;
  for (iVar9 = 0x9e; iVar9 != 0; iVar9 = iVar9 + -1) {
    puVar3 = puVar14;
    puVar14 = puVar14 + 1;
    *puVar3 = 0;
  }
  if (((_nfile < 0x15) || (bVar16 = bRam0002730d < 3, bVar16)) ||
     ((bRam0002730d < 4 && (bVar16 = _osminor < 0x1e, bVar16)))) {
LAB_1000_0109:
    pcVar4 = (code *)swi(0x1a);
    cVar5 = (*pcVar4)();
    if (cVar5 != '\0') {
      DAT_0000_0470 = 1;
    }
    uRam00027311 = extraout_DX_00;
    iRam00027313 = iVar9;
    *(undefined2 *)(puVar13 + -2) = 0x135;
    FUN_1000_01ea();
    *(undefined2 *)(puVar13 + -2) = _LAB_2729_0072_1;
    *(undefined2 *)(puVar13 + -4) = __C0environ;
    *(undefined2 *)(puVar13 + -6) = _LAB_2729_006e_1;
    *(undefined2 *)(puVar13 + -8) = __C0argv;
    *(undefined2 *)(puVar13 + -10) = __C0argc;
    *(undefined2 *)(puVar13 + -0xc) = 0x1000;
    puVar10 = puVar13 + -0xe;
    *(undefined2 *)(puVar13 + -0xe) = 0x14e;
    uVar15 = func_0x0002727f();
    *(undefined2 *)(puVar10 + -2) = uVar15;
    *(undefined2 *)(puVar10 + -4) = 0x271b;
    *(undefined2 *)(puVar10 + -6) = 0x154;
    exit(*(int *)(puVar10 + -2));
    *(undefined2 *)(puVar10 + -4) = 0x8cfa;
    *(undefined2 *)(puVar10 + -6) = 0x8d2a;
    *(undefined2 *)(puVar10 + -8) = 0x164;
    FUN_1000_01ea();
    return;
  }
  pcVar4 = (code *)swi(0x21);
  (*pcVar4)();
  if (!bVar16) {
    pcVar4 = (code *)swi(0x21);
    (*pcVar4)();
    if (!bVar16) {
      pcVar4 = (code *)swi(0x21);
      iVar6 = (*pcVar4)();
      if (!bVar16) {
        iRam00027321 = iVar6 + 1;
        pcVar4 = (code *)swi(0x21);
        (*pcVar4)();
        if (!bVar16) {
          pcVar4 = (code *)swi(0x21);
          (*pcVar4)();
          if (!bVar16) goto LAB_1000_0109;
        }
      }
    }
  }
  abort();
  return;
}


// ==== 1000:0154 _cleanup

void __cdecl16far _cleanup(EVP_PKEY_CTX *ctx)

{
  FUN_1000_01ea();
  return;
}


// ==== 1000:0167 _checknull

void __cdecl16far _checknull(void)

{
  return;
}


// ==== 1000:0168 _terminate

byte _terminate(void)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  code *pcVar3;
  char cVar4;
  byte bVar5;
  int iVar6;
  int in_BX;
  int unaff_SI;
  undefined2 *puVar7;
  
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  uVar1 = uRam00010260;
  FUN_1000_0241();
  cVar4 = '\x03';
  _exit(3);
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar4;
  pcVar3 = (code *)swi(0x10);
  (*pcVar3)();
  out(0x3ce,5);
  bVar5 = in(0x3cf);
  out(0x3cf,bVar5 & 0xef);
  out(0x3ce,6);
  bVar5 = in(0x3cf);
  out(0x3cf,bVar5 & 0xfd);
  out(0x3c4,4);
  bVar5 = in(0x3c5);
  out(0x3c5,bVar5 & 0xf7 | 4);
  uVar1 = *(undefined2 *)0x94;
  puVar7 = (undefined2 *)0x0;
  for (iVar6 = -0x8000; iVar6 != 0; iVar6 = iVar6 + -1) {
    puVar2 = puVar7;
    puVar7 = puVar7 + 1;
    *puVar2 = 0;
  }
  out(0x3d4,0x14);
  bVar5 = in(0x3d5);
  out(0x3d5,bVar5 & 0xbf);
  out(0x3d4,0x17);
  bVar5 = in(0x3d5);
  out(0x3d5,bVar5 | 0x40);
  return bVar5 | 0x40;
}


// ==== 1000:017a FUN_1000_017a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_1000_017a(void)

{
  code *pcVar1;
  undefined2 in_BX;
  undefined2 unaff_ES;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  __Int0Vector = in_BX;
  _LAB_2729_005c_1 = unaff_ES;
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  __Int4Vector = in_BX;
  _LAB_2729_0060_1 = unaff_ES;
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  __Int5Vector = in_BX;
  _LAB_2729_0064_1 = unaff_ES;
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  __Int6Vector = in_BX;
  _LAB_2729_0068_1 = unaff_ES;
  (*pcVar1)();
  return;
}


// ==== 1000:01bd _restorezero

void __cdecl16far _restorezero(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}


// ==== 1000:01ea FUN_1000_01ea

void __cdecl16near FUN_1000_01ea(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  char *pcVar4;
  char *pcVar5;
  char *unaff_SI;
  char *unaff_DI;
  undefined2 unaff_ES;
  bool bVar6;
  
  while( true ) {
    if (unaff_SI == (char *)0x8cfa) {
      bVar3 = 0xff;
    }
    else {
      bVar3 = 0;
    }
    pcVar4 = unaff_DI;
    for (pcVar5 = unaff_SI; pcVar5 != unaff_DI; pcVar5 = pcVar5 + 6) {
      if (*pcVar5 != -1) {
        if (unaff_SI == (char *)0x8cfa) {
          bVar1 = pcVar5[1];
          bVar6 = bVar1 < bVar3;
        }
        else {
          bVar1 = pcVar5[1];
          bVar6 = bVar3 < bVar1;
        }
        if (bVar6 || bVar3 == bVar1) {
          bVar3 = pcVar5[1];
          pcVar4 = pcVar5;
        }
      }
    }
    if (pcVar4 == unaff_DI) break;
    cVar2 = *pcVar4;
    *pcVar4 = -1;
    if (cVar2 == '\0') {
      (**(code **)(pcVar4 + 2))();
    }
    else {
      (**(code **)(pcVar4 + 2))(0x1000);
    }
  }
  return;
}


// ==== 1000:0241 FUN_1000_0241

void __cdecl16near FUN_1000_0241(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}


// ==== 1000:0249 abort

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void abort(void)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  code *pcVar3;
  char cVar4;
  byte bVar5;
  int iVar6;
  int in_BX;
  int unaff_SI;
  undefined2 *puVar7;
  
  uVar1 = uRam00010260;
  FUN_1000_0241();
  cVar4 = '\x03';
  _exit(3);
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar4;
  pcVar3 = (code *)swi(0x10);
  (*pcVar3)();
  out(0x3ce,5);
  bVar5 = in(0x3cf);
  out(0x3cf,bVar5 & 0xef);
  out(0x3ce,6);
  bVar5 = in(0x3cf);
  out(0x3cf,bVar5 & 0xfd);
  out(0x3c4,4);
  bVar5 = in(0x3c5);
  out(0x3c5,bVar5 & 0xf7 | 4);
  uVar1 = *(undefined2 *)0x94;
  puVar7 = (undefined2 *)0x0;
  for (iVar6 = -0x8000; iVar6 != 0; iVar6 = iVar6 + -1) {
    puVar2 = puVar7;
    puVar7 = puVar7 + 1;
    *puVar2 = 0;
  }
  out(0x3d4,0x14);
  bVar5 = in(0x3d5);
  out(0x3d5,bVar5 & 0xbf);
  out(0x3d4,0x17);
  bVar5 = in(0x3d5);
  out(0x3d5,bVar5 | 0x40);
  return;
}


// ==== 1000:0264 InitVGA

byte __cdecl16far InitVGA(void)

{
  undefined2 *puVar1;
  code *pcVar2;
  undefined2 uVar3;
  byte bVar4;
  int iVar5;
  undefined2 *puVar6;
  
  pcVar2 = (code *)swi(0x10);
  (*pcVar2)();
  uVar3 = uRam00027324;
  out(0x3ce,5);
  bVar4 = in(0x3cf);
  out(0x3cf,bVar4 & 0xef);
  out(0x3ce,6);
  bVar4 = in(0x3cf);
  out(0x3cf,bVar4 & 0xfd);
  out(0x3c4,4);
  bVar4 = in(0x3c5);
  out(0x3c5,bVar4 & 0xf7 | 4);
  puVar6 = (undefined2 *)0x0;
  for (iVar5 = -0x8000; iVar5 != 0; iVar5 = iVar5 + -1) {
    puVar1 = puVar6;
    puVar6 = puVar6 + 1;
    *puVar1 = 0;
  }
  out(0x3d4,0x14);
  bVar4 = in(0x3d5);
  out(0x3d5,bVar4 & 0xbf);
  out(0x3d4,0x17);
  bVar4 = in(0x3d5);
  out(0x3d5,bVar4 | 0x40);
  return bVar4 | 0x40;
}


// ==== 1000:02ad SPixA

void __cdecl16far SPixA(uint param_1,int param_2,undefined1 param_3)

{
  out(0x3c4,CONCAT11('\x01' << ((byte)param_1 & 3),2));
  *(undefined1 *)(param_2 * 0x50 + (param_1 >> 2)) = param_3;
  return;
}


// ==== 1000:02dd GPixA

undefined2 __cdecl16far GPixA(uint param_1,int param_2)

{
  out(0x3ce,CONCAT11((byte)param_1 & 3,4));
  return CONCAT11((char)((uint)uRam00027324 >> 8),*(undefined1 *)((param_1 >> 2) + param_2 * 0x50));
}


// ==== 1000:0308 LPage

void __cdecl16far LPage(char param_1)

{
  bRam00027325 = param_1 * '\x04' | 0xa0;
  return;
}


// ==== 1000:0317 PPage

void __cdecl16far PPage(char param_1)

{
  byte bVar1;
  
  out(0x3d4,CONCAT11(param_1 * '@',0xc));
  do {
    bVar1 = in(0x3da);
  } while ((bVar1 & 8) != 0);
  do {
    bVar1 = in(0x3da);
  } while ((bVar1 & 8) == 0);
  return;
}


// ==== 1000:0344 BMove

undefined2 __cdecl16far
BMove(byte param_1,uint param_2,int param_3,byte param_4,uint param_5,int param_6,byte param_7,
     char param_8,int param_9,byte *param_10)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  byte bVar4;
  byte bVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  int iVar9;
  uint uVar10;
  byte bVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  char local_6;
  
  out(0x3ce,5);
  bVar4 = in(0x3cf);
  out(0x3cf,bVar4 & 0xfc | 1);
  uVar6 = CONCAT11((char)((uint)param_1 * 4),(char)((uint)param_1 * 4 >> 8)) | 0xa000;
  uVar7 = CONCAT11((char)((uint)param_4 * 4),(char)((uint)param_4 * 4 >> 8)) | 0xa000;
  puVar12 = (undefined1 *)((param_2 >> 2) + param_3 * 0x50);
  puVar13 = (undefined1 *)((param_5 >> 2) + param_6 * 0x50);
  param_7 = param_7 >> 2;
  bVar11 = 0x50 - param_7;
  iVar9 = 0;
  if (param_9 == 0) {
    out(0x3c4,0xf02);
    do {
      for (uVar10 = (uint)param_7; uVar10 != 0; uVar10 = uVar10 - 1) {
        puVar2 = puVar13;
        puVar13 = puVar13 + 1;
        puVar1 = puVar12;
        puVar12 = puVar12 + 1;
        *puVar2 = *puVar1;
      }
      puVar13 = puVar13 + bVar11;
      puVar12 = puVar12 + bVar11;
      param_8 = param_8 + -1;
    } while (param_8 != '\0');
  }
  else {
    local_6 = param_8;
    out(0x3c4,2);
    bVar5 = *param_10;
    bVar8 = false;
    do {
      iVar3 = CONCAT11((char)((uint)iVar9 >> 8),param_7);
      do {
        while( true ) {
          iVar9 = iVar3;
          out(0x3c5,bVar5);
          puVar2 = puVar13;
          puVar13 = puVar13 + 1;
          puVar1 = puVar12;
          puVar12 = puVar12 + 1;
          *puVar2 = *puVar1;
          bVar8 = (bool)(bVar8 ^ 1);
          if (bVar8) break;
          param_10 = param_10 + 1;
          bVar5 = *param_10;
          iVar3 = iVar9 + -1;
          if (iVar9 + -1 == 0) goto LAB_1000_0403;
        }
        bVar5 = bVar5 >> 4;
        iVar3 = iVar9 + -1;
      } while (iVar9 + -1 != 0);
LAB_1000_0403:
      iVar9 = iVar9 + -1;
      puVar13 = puVar13 + bVar11;
      puVar12 = puVar12 + bVar11;
      local_6 = local_6 + -1;
    } while (local_6 != '\0');
  }
  out(0x3ce,CONCAT11(bVar4,5));
  return CONCAT11(bVar4,5);
}


// ==== 1000:041f B4Move

undefined2 __cdecl16far
B4Move(byte param_1,int param_2,int param_3,byte param_4,int param_5,int param_6,byte param_7,
      char param_8)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  byte bVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  
  out(0x3ce,5);
  bVar3 = in(0x3cf);
  out(0x3cf,bVar3 & 0xfc | 1);
  puVar5 = (undefined1 *)(param_2 + param_3 * 0x50);
  puVar6 = (undefined1 *)(param_5 + param_6 * 0x50);
  out(0x3c4,0xf02);
  do {
    for (uVar4 = (uint)param_7; uVar4 != 0; uVar4 = uVar4 - 1) {
      puVar2 = puVar6;
      puVar6 = puVar6 + 1;
      puVar1 = puVar5;
      puVar5 = puVar5 + 1;
      *puVar2 = *puVar1;
    }
    puVar6 = puVar6 + (byte)(0x50 - param_7);
    puVar5 = puVar5 + (byte)(0x50 - param_7);
    param_8 = param_8 + -1;
  } while (param_8 != '\0');
  out(0x3ce,CONCAT11(bVar3,5));
  return CONCAT11(bVar3,5);
}


// ==== 1000:049d CPage

undefined2 __cdecl16far CPage(byte param_1,byte param_2)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  byte bVar3;
  int iVar4;
  char cVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  
  out(0x3ce,5);
  bVar3 = in(0x3cf);
  out(0x3cf,bVar3 & 0xfc | 1);
  puVar6 = (undefined1 *)0x0;
  puVar7 = (undefined1 *)0x0;
  out(0x3c4,0xf02);
  cVar5 = -0x38;
  do {
    for (iVar4 = 0x50; iVar4 != 0; iVar4 = iVar4 + -1) {
      puVar2 = puVar7;
      puVar7 = puVar7 + 1;
      puVar1 = puVar6;
      puVar6 = puVar6 + 1;
      *puVar2 = *puVar1;
    }
    cVar5 = cVar5 + -1;
  } while (cVar5 != '\0');
  out(0x3ce,CONCAT11(bVar3,5));
  return CONCAT11(bVar3,5);
}


// ==== 1000:0520 _OverlayHalt

void __cdecl16far _OverlayHalt(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  _exit(4);
  return;
}


// ==== 1000:0792 _fpuint

undefined2 __cdecl16far _fpuint(void)

{
  return 2;
}


// ==== 1000:0796 _LDTRUNC
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x0001082b) overlaps instruction at (ram,0x0001082a)

// ==== 1000:0830 FUN_1000_0830

void __cdecl16near FUN_1000_0830(void)

{
  uint in_CX;
  byte in_DL;
  uint in_BX;
  undefined2 unaff_ES;
  
  if ((in_DL & 0x5f) == 0x47) {
    do {
      if (*(char *)(in_BX - 1) != '0') {
        return;
      }
      in_BX = in_BX - 1;
    } while (in_CX < in_BX);
  }
  return;
}


// ==== 1000:0853 FUN_1000_0853

void FUN_1000_0853(undefined2 param_1,char param_2,byte param_3,byte *param_4,uint param_5)

{
  byte *pbVar1;
  ulong uVar2;
  int iVar3;
  undefined2 uVar4;
  char *pcVar5;
  uint uVar6;
  byte bVar7;
  int iVar8;
  int iVar9;
  byte *pbVar10;
  byte *pbVar11;
  byte *pbVar12;
  byte *pbVar13;
  undefined2 uVar14;
  undefined2 unaff_SS;
  byte local_32 [2];
  byte abStack_30 [42];
  uint local_6;
  int local_4;
  
  if (0x28 < param_5) {
    param_5 = 0x28;
  }
  local_6 = param_5;
  if ((param_3 & 0xdf) == 0x46) {
    if (0x7fff < param_5) {
      param_5 = 0;
    }
LAB_1000_088c:
    if ((param_3 & 0xdf) == 0x45) {
      param_5 = param_5 + 1;
    }
  }
  else if (0 < (int)param_5) goto LAB_1000_088c;
  pbVar11 = local_32;
  iVar3 = _XCVT(param_1,pbVar11);
  uVar14 = (undefined2)((ulong)param_4 >> 0x10);
  pbVar12 = (byte *)param_4;
  if (iVar3 == 0x7fff) {
    uVar4 = 0x492b;
    if (local_4 != 0) {
      uVar4 = 0x492d;
    }
    *(undefined2 *)param_4 = uVar4;
    pbVar10 = pbVar12 + 4;
    (pbVar12 + 2)[0] = 0x4e;
    (pbVar12 + 2)[1] = 0x46;
    goto LAB_1000_09dc;
  }
  if (iVar3 == 0x7ffe) {
    pcVar5 = (char *)s_WORLD_2729_4e26 + 5;
    if (local_4 != 0) {
      pcVar5 = (char *)0x4e2d;
    }
    *(char **)param_4 = pcVar5;
    pbVar10 = pbVar12 + 4;
    *(uint *)(pbVar12 + 2) = CONCAT11((char)((uint)pcVar5 >> 8),0x41);
    goto LAB_1000_09dc;
  }
  pbVar13 = pbVar12;
  if ((char)local_4 != '\0') {
    pbVar13 = pbVar12 + 1;
    *param_4 = 0x2d;
  }
  if ((param_3 & 0x5f) == 0x46) {
LAB_1000_090f:
    if (iVar3 < 0x29) {
      if (iVar3 < 1) {
        pbVar1 = pbVar13;
        pbVar13 = pbVar13 + 2;
        pbVar1[0] = 0x30;
        pbVar1[1] = 0x2e;
        iVar8 = 1;
        iVar9 = iVar3;
        if (iVar3 != 0) {
          do {
            pbVar1 = pbVar13;
            pbVar13 = pbVar13 + 1;
            *pbVar1 = 0x30;
            iVar9 = iVar9 + 1;
            iVar3 = 0;
          } while (iVar9 != 0);
          goto LAB_1000_0927;
        }
      }
      else {
LAB_1000_0927:
        iVar8 = 0;
      }
      while( true ) {
        pbVar10 = pbVar13;
        pbVar1 = pbVar11;
        pbVar11 = pbVar11 + 1;
        if (*pbVar1 == 0) break;
        *pbVar10 = *pbVar1;
        iVar3 = iVar3 + -1;
        pbVar13 = pbVar10 + 1;
        if (iVar3 == 0) {
          pbVar10[1] = 0x2e;
          iVar8 = iVar8 + 1;
          pbVar13 = pbVar10 + 2;
        }
      }
      if (iVar8 + local_6 < param_5) {
        iVar9 = param_5 - (iVar8 + local_6);
        iVar3 = iVar3 + iVar9;
        for (; iVar9 != 0; iVar9 = iVar9 + -1) {
          pbVar1 = pbVar10;
          pbVar10 = pbVar10 + 1;
          *pbVar1 = 0x30;
        }
        iVar3 = iVar3 + -1;
        if (iVar3 != 0) goto LAB_1000_0951;
      }
      else {
LAB_1000_0951:
        if ((iVar3 != 1) && (param_2 == '\0')) {
          FUN_1000_0830();
        }
      }
      if (pbVar10 == pbVar12) {
        pbVar1 = pbVar10;
        pbVar10 = pbVar10 + 1;
        *pbVar1 = 0x30;
      }
      goto LAB_1000_09dc;
    }
  }
  else if (((param_3 & 0x5f) != 0x45) && (-4 < iVar3)) {
    uVar6 = param_5;
    if (param_5 == 0) {
      uVar6 = 1;
    }
    if (iVar3 <= (int)uVar6) goto LAB_1000_090f;
  }
  pbVar11 = abStack_30;
  pbVar12 = pbVar13 + 1;
  *pbVar13 = local_32[0];
  bVar7 = local_32[1];
  if (bVar7 == 0) {
    if (param_2 != '\0') {
      pbVar1 = pbVar12;
      pbVar12 = pbVar13 + 2;
      *pbVar1 = 0x2e;
    }
  }
  else {
    pbVar1 = pbVar12;
    pbVar12 = pbVar13 + 2;
    *pbVar1 = 0x2e;
    do {
      pbVar1 = pbVar12;
      pbVar12 = pbVar12 + 1;
      *pbVar1 = bVar7;
      pbVar1 = pbVar11;
      pbVar11 = pbVar11 + 1;
      bVar7 = *pbVar1;
    } while (bVar7 != 0);
    if (param_2 == '\0') {
      FUN_1000_0830();
    }
  }
  *pbVar12 = param_3 & 0x20 | 0x45;
  bVar7 = 0x2b;
  uVar6 = iVar3 - 1;
  if (iVar3 < 1) {
    bVar7 = 0x2d;
    uVar6 = -uVar6;
  }
  pbVar11 = pbVar12 + 2;
  pbVar12[1] = bVar7;
  if (99 < uVar6) {
    if (999 < uVar6) {
      uVar2 = (ulong)(int)uVar6;
      uVar6 = (uint)(uVar2 % 1000);
      pbVar1 = pbVar11;
      pbVar11 = pbVar12 + 3;
      *pbVar1 = (char)(uVar2 / 1000) + 0x30;
    }
    pbVar1 = pbVar11;
    pbVar11 = pbVar11 + 1;
    *pbVar1 = (char)(uVar6 / 100) + 0x30;
    uVar6 = (uint)(char)(uVar6 % 100);
  }
  pbVar10 = pbVar11 + 2;
  *(int *)pbVar11 = CONCAT11((char)(uVar6 % 10),(char)(uVar6 / 10)) + 0x3030;
LAB_1000_09dc:
  *pbVar10 = 0;
  return;
}


// ==== 1000:09e8 FUN_1000_09e8

void __cdecl16near FUN_1000_09e8(void)

{
  return;
}


// ==== 1000:09ed FUN_1000_09ed
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00010c1a) overlaps instruction at (ram,0x00010c19)

// ==== 1000:0cf8 FUN_1000_0cf8
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00010d08) overlaps instruction at (ram,0x00010d07)

// ==== 1000:0d00 FUN_1000_0d00
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00010d08) overlaps instruction at (ram,0x00010d07)

// ==== 1000:0d7d FUN_1000_0d7d

void __cdecl16far FUN_1000_0d7d(void)

{
  return;
}


// ==== 1000:0d82 _XCVT

void _XCVT(uint param_1)

{
  uint *puVar1;
  undefined4 in_stack_0000000e;
  
  puVar1 = (uint *)(param_1 + (int)in_stack_0000000e);
  *puVar1 = *puVar1 & 0x7fff;
                    /* WARNING: Could not recover jumptable at 0x00010dad. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*(undefined2 *)((param_1 >> 2) * 2 + 0xdb2))();
  return;
}


// ==== 1000:0f8a _fperror

void __cdecl16near _fperror(void)

{
  code *pcVar1;
  int *in_BX;
  undefined2 unaff_SS;
  code *pcVar2;
  int local_8;
  int *local_6;
  
  _local_6 = (int *)CONCAT22(unaff_SS,in_BX);
  if (__SignalPtr != (code *)0x0 || DAT_2ffc_0096 != 0) {
    pcVar2 = (code *)(*__SignalPtr)(0x1000,8,0,0);
    local_8 = (int)((ulong)pcVar2 >> 0x10);
    pcVar1 = (code *)pcVar2;
    (*__SignalPtr)(0x1000,8,pcVar2);
    if ((local_8 == 0) && (pcVar1 == (code *)0x1)) {
      return;
    }
    if (pcVar1 != (code *)0x0 || local_8 != 0) {
      (*__SignalPtr)(0x1000,8,0,0);
      (*pcVar1)(0x1000,8,*(undefined2 *)(*_local_6 * 6 + -0x78b0));
      return;
    }
  }
  fprintf((FILE *)0x89dc,(char *)0x2729,0x87d5,0x2729,*(undefined2 *)(*_local_6 * 6 + -0x78ae),
          *(undefined2 *)(*_local_6 * 6 + -0x78ac));
  abort();
  return;
}


// ==== 1000:1039 _POW10
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00011062) overlaps instruction at (ram,0x00011061)

// ==== 1000:1102 pow10

double * __cdecl16far pow10(double *__return_storage_ptr__,double __x)

{
  double *pdVar1;
  
  pdVar1 = (double *)_POW10(__return_storage_ptr__);
  return pdVar1;
}


// ==== 1000:110d matherr

int __cdecl16far matherr(exception *__exc)

{
  code *pcVar1;
  undefined1 uVar2;
  undefined2 extraout_DX;
  longdouble in_ST0;
  undefined2 in_stack_00000006;
  
  if (___exc->type == 4) {
    pcVar1 = (code *)swi(0x35);
    uVar2 = (*pcVar1)();
    out(extraout_DX,uVar2);
    pcVar1 = (code *)swi(0x3c);
    (*pcVar1)();
    *(double *)((int)&__exc->arg2 + 6) = (double)in_ST0;
    pcVar1 = (code *)swi(0x3d);
    (*pcVar1)();
  }
  else if (___exc->type != 5) {
    return 0;
  }
  return 1;
}


// ==== 1000:1137 sqrt

double * __cdecl16far sqrt(double *__return_storage_ptr__,double __x)

{
  code *pcVar1;
  double *pdVar2;
  uint in_stack_0000000a;
  
  pcVar1 = (code *)swi(0x39);
  (*pcVar1)();
  pdVar2 = (double *)0x0;
  if ((in_stack_0000000a & 0x7fff) != 0) {
    if ((int)in_stack_0000000a < 0) {
      pcVar1 = (code *)swi(0x39);
      (*pcVar1)();
      pcVar1 = (code *)swi(0x39);
      (*pcVar1)();
      pcVar1 = (code *)swi(0x3d);
      (*pcVar1)(0);
      pdVar2 = (double *)_matherr(0x1000,1,0x8878,0x2729,&__return_storage_ptr__);
    }
    else {
      pcVar1 = (code *)swi(0x35);
      pdVar2 = (double *)(*pcVar1)();
    }
  }
  return pdVar2;
}


// ==== 1000:1179 sin

double * __cdecl16far sin(double *__return_storage_ptr__,double __x)

{
  code *pcVar1;
  undefined1 uVar2;
  double *pdVar3;
  undefined1 extraout_AH;
  undefined2 extraout_DX;
  unkbyte10 in_ST0;
  uint in_stack_0000000a;
  
  pcVar1 = (code *)swi(0x39);
  (*pcVar1)();
  pdVar3 = (double *)(in_stack_0000000a & 0x7ff0);
  if ((char *)s_Command_Left_Player_Right_Player_2729_432b + 0x14 < pdVar3) {
    pcVar1 = (code *)swi(0x39);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x39);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x3d);
    (*pcVar1)(0);
    pdVar3 = (double *)_matherr(0x1000,5,0x8886,0x2729,&__return_storage_ptr__);
  }
  else if (iRam0002f950 < 3) {
    pcVar1 = (code *)swi(0x3e);
    (*pcVar1)();
    uVar2 = in(extraout_DX);
    pdVar3 = (double *)CONCAT11(extraout_AH,uVar2);
  }
  else {
    fsin(in_ST0);
  }
  return pdVar3;
}


// ==== 1000:11c9 _matherr

/* WARNING: Control flow encountered bad instruction data */

void _matherr(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
             int param_5,int param_6,int param_7,int param_8)

{
  code *pcVar1;
  undefined1 uVar2;
  undefined2 extraout_DX;
  undefined2 extraout_DX_00;
  
  if (param_5 == 0 && param_6 == 0) {
    pcVar1 = (code *)swi(0x35);
    uVar2 = (*pcVar1)();
    out(extraout_DX,uVar2);
  }
  else {
    pcVar1 = (code *)swi(0x3c);
    (*pcVar1)(param_2,param_3,param_4);
  }
  pcVar1 = (code *)swi(0x39);
  (*pcVar1)();
  func_0x00014fc9();
  if (param_7 == 0 && param_8 == 0) {
    pcVar1 = (code *)swi(0x35);
    uVar2 = (*pcVar1)();
    out(extraout_DX_00,uVar2);
  }
  else {
    pcVar1 = (code *)swi(0x3c);
    (*pcVar1)();
  }
  pcVar1 = (code *)swi(0x39);
  (*pcVar1)();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ==== 1000:1272 cos

double * __cdecl16far cos(double *__return_storage_ptr__,double __x)

{
  code *pcVar1;
  double *pdVar2;
  unkbyte10 in_ST0;
  double *pdVar3;
  uint in_stack_0000000a;
  
  pcVar1 = (code *)swi(0x39);
  (*pcVar1)();
  pdVar2 = (double *)(in_stack_0000000a & 0x7ff0);
  if ((char *)s_Command_Left_Player_Right_Player_2729_432b + 0x14 < pdVar2) {
    pcVar1 = (code *)swi(0x39);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x39);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x3d);
    (*pcVar1)(0);
    pdVar2 = (double *)_matherr(0x1000,5,0x88a0,0x2729,&__return_storage_ptr__);
  }
  else if (iRam0002f950 < 3) {
    pcVar1 = (code *)swi(0x3e);
    pdVar3 = (double *)(*pcVar1)();
    pdVar2 = (double *)pdVar3;
    out((int)((ulong)pdVar3 >> 0x10),(char)pdVar3);
  }
  else {
    fcos(in_ST0);
  }
  return pdVar2;
}


// ==== 1000:12c2 FTOL@

void __cdecl16far FTOL_(void)

{
  code *pcVar1;
  undefined2 extraout_DX;
  undefined2 extraout_DX_00;
  undefined1 *unaff_SI;
  int unaff_DI;
  undefined2 unaff_SS;
  bool bVar2;
  char cVar3;
  char cVar4;
  undefined1 uStack0000;
  char acStack_9bc [2480];
  undefined1 local_c [9];
  byte local_3;
  
  cVar4 = SBORROW2((int)(local_c + 10),10);
  cVar3 = (int)local_c < 0;
  bVar2 = &uStack0000 == (undefined1 *)&LAB_2729_000b_1;
  pcVar1 = (code *)swi(0x35);
  (*pcVar1)();
  do {
  } while (bVar2 || cVar4 != cVar3);
  pcVar1 = (code *)swi(0x3d);
  (*pcVar1)();
  local_3 = local_3 | 0xc;
  pcVar1 = (code *)swi(0x35);
  local_3 = (*pcVar1)();
  out(*unaff_SI,extraout_DX);
  pcVar1 = (code *)swi(0x35);
  (*pcVar1)();
  out(unaff_SI[1],extraout_DX_00);
  acStack_9bc[unaff_DI] = acStack_9bc[unaff_DI] + -1;
  return;
}


// ==== 1000:12ee atexit

int __cdecl16far atexit(__func *__func)

{
  int iVar1;
  bool bVar2;
  undefined2 in_stack_00000006;
  
  bVar2 = iRam0002fb34 != 0x20;
  if (bVar2) {
    iVar1 = iRam0002fb34 * 4;
    *(undefined2 *)(iVar1 + -0x72c8) = in_stack_00000006;
    *(undefined2 *)(iVar1 + -0x72ca) = __func;
    iRam0002fb34 = iRam0002fb34 + 1;
  }
  return (uint)!bVar2;
}


// ==== 1000:131b _bdele_qnv

void __cdecl16far _bdele_qnv(void *param_1)

{
  farfree(param_1);
  return;
}


// ==== 1000:132d _dos_close

undefined2 __cdecl16far _dos_close(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if ((bool)in_CF) {
    uVar2 = _DOSERROR();
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:1343 FUN_1000_1343

undefined2 FUN_1000_1343(undefined2 param_1,undefined2 *param_2)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)();
  if ((bool)in_CF) {
    uVar2 = _DOSERROR();
  }
  else {
    *param_2 = uVar2;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:1367 _dos_creat

void __cdecl16far
_dos_creat(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
          undefined2 param_5)

{
  FUN_1000_1343(0x3c,param_4,param_5,param_3,param_1,param_2);
  return;
}


// ==== 1000:1381 _dos_creatnew

void __cdecl16far
_dos_creatnew(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
             undefined2 param_5)

{
  FUN_1000_1343(0x5b,param_4,param_5,param_3,param_1,param_2);
  return;
}


// ==== 1000:139b _dos_getfileattr

undefined2 __cdecl16far _dos_getfileattr(undefined2 param_1,undefined2 param_2,undefined2 *param_3)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined2 in_CX;
  bool bVar3;
  
  bVar3 = false;
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if (bVar3) {
    uVar2 = _DOSERROR();
  }
  else {
    *param_3 = in_CX;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:13bb _dos_setfileattr

undefined2 __cdecl16far _dos_setfileattr(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if ((bool)in_CF) {
    uVar2 = _DOSERROR();
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:13d8 _dos_freemem

undefined2 __cdecl16far _dos_freemem(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if ((bool)in_CF) {
    uVar2 = _DOSERROR();
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:13ee _dos_open

undefined2 __cdecl16far _dos_open(void)

{
  code *pcVar1;
  undefined2 uVar2;
  bool bVar3;
  undefined2 *in_stack_0000000a;
  
  bVar3 = false;
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)();
  if (bVar3) {
    uVar2 = _DOSERROR();
  }
  else {
    *in_stack_0000000a = uVar2;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:1424 _dos_read

undefined2 __cdecl16far _dos_read(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  undefined2 *in_stack_0000000c;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)();
  if ((bool)in_CF) {
    uVar2 = _DOSERROR();
  }
  else {
    *in_stack_0000000c = uVar2;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:1448 _dos_write

undefined2 __cdecl16far _dos_write(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  undefined2 *in_stack_0000000c;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)();
  if ((bool)in_CF) {
    uVar2 = _DOSERROR();
  }
  else {
    *in_stack_0000000c = uVar2;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:146c FUN_1000_146c

void __cdecl16far FUN_1000_146c(void)

{
  return;
}


// ==== 1000:146d FUN_1000_146d

void FUN_1000_146d(undefined2 param_1,int param_2,int param_3)

{
  undefined2 *puVar1;
  EVP_PKEY_CTX *unaff_SI;
  
  if (param_3 == 0) {
    while (iRam0002fb34 != 0) {
      iRam0002fb34 = iRam0002fb34 + -1;
      puVar1 = (undefined2 *)(iRam0002fb34 * 4 + -0x72ca);
      (*(code *)*puVar1)(0x1000);
    }
    _cleanup(unaff_SI);
    (*_exitbuf)(0x1000);
  }
  _restorezero();
  _checknull();
  if (param_2 == 0) {
    if (param_3 == 0) {
      (*_exitfopen)(0x1000);
      (*_exitopen)(0x1000);
    }
    _terminate(0x1000,param_1);
  }
  return;
}


// ==== 1000:14c4 exit

void __cdecl16far exit(int __status)

{
  FUN_1000_146d(__status,0,0);
  return;
}


// ==== 1000:14d3 _exit

void __cdecl16far _exit(int __status)

{
  FUN_1000_146d(__status,0,1);
  return;
}


// ==== 1000:14ff LXMUL@

int __cdecl16far LXMUL_(void)

{
  int in_AX;
  int in_BX;
  
  return in_AX * in_BX;
}


// ==== 1000:1516 SCOPY@

void __stdcall16far SCOPY_(undefined2 *param_1,undefined2 *param_2)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint in_CX;
  uint uVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  
  uVar7 = (undefined2)((ulong)param_1 >> 0x10);
  puVar4 = (undefined2 *)param_1;
  uVar6 = (undefined2)((ulong)param_2 >> 0x10);
  puVar5 = (undefined2 *)param_2;
  for (uVar3 = in_CX >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
    puVar2 = puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar2 = *puVar1;
  }
  for (uVar3 = (uint)((in_CX & 1) != 0); uVar3 != 0; uVar3 = uVar3 - 1) {
    puVar2 = puVar5;
    puVar5 = (undefined2 *)((int)puVar5 + 1);
    puVar1 = puVar4;
    puVar4 = (undefined2 *)((int)puVar4 + 1);
    *(undefined1 *)puVar2 = *(undefined1 *)puVar1;
  }
  return;
}


// ==== 1000:1532 getdate

tm * __cdecl16far getdate(char *__string)

{
  code *pcVar1;
  undefined2 in_CX;
  tm *ptVar2;
  undefined2 in_stack_00000006;
  
  pcVar1 = (code *)swi(0x21);
  ptVar2 = (tm *)(*pcVar1)();
  *(undefined2 *)___string = in_CX;
  *(int *)(__string + 2) = (int)((ulong)ptVar2 >> 0x10);
  return (tm *)ptVar2;
}


// ==== 1000:1545 gettime

void __cdecl16far gettime(undefined2 *param_1)

{
  code *pcVar1;
  undefined2 in_CX;
  undefined2 extraout_DX;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  *param_1 = in_CX;
  ((undefined2 *)param_1)[1] = extraout_DX;
  return;
}


// ==== 1000:1558 getvect

undefined2 __cdecl16far getvect(void)

{
  code *pcVar1;
  undefined2 in_BX;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return in_BX;
}


// ==== 1000:1567 setvect

void __cdecl16far setvect(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}


// ==== 1000:1578 N_LDIV@

void N_LDIV_(void)

{
  FUN_1000_1595();
  return;
}


// ==== 1000:157b LDIV@

void LDIV_(void)

{
  FUN_1000_1595();
  return;
}


// ==== 1000:1587 N_LMOD@

void N_LMOD_(void)

{
  FUN_1000_1595();
  return;
}


// ==== 1000:1595 FUN_1000_1595

undefined4 __stdcall16far FUN_1000_1595(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulong uVar1;
  uint uVar2;
  uint in_CX;
  int iVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  
  if ((param_4 == 0) && ((param_2 == 0 || (param_3 == 0)))) {
    uVar2 = (uint)(CONCAT22(param_2,param_1) / (ulong)param_3);
    if ((in_CX & 2) != 0) {
      uVar2 = (uint)(CONCAT22(param_2,param_1) % (ulong)param_3);
    }
    param_2 = 0;
  }
  else {
    if ((in_CX & 1) == 0) {
      if ((int)param_2 < 0) {
        bVar6 = param_1 != 0;
        param_1 = -param_1;
        param_2 = -(uint)bVar6 - param_2;
        in_CX = in_CX | 0xc;
      }
      if ((int)param_4 < 0) {
        bVar6 = param_3 != 0;
        param_3 = -param_3;
        param_4 = -(uint)bVar6 - param_4;
        in_CX = in_CX ^ 4;
      }
    }
    iVar3 = 0x20;
    uVar5 = 0;
    uVar4 = 0;
    do {
      bVar6 = (int)param_1 < 0;
      param_1 = param_1 * 2;
      uVar1 = (ulong)CONCAT12(bVar6,param_2) << 1;
      param_2 = (uint)uVar1 | (uint)bVar6;
      bVar6 = (uVar1 & 0x10000) != 0;
      uVar1 = (ulong)CONCAT12(bVar6,uVar4) << 1;
      uVar4 = (uint)uVar1 | (uint)bVar6;
      uVar5 = uVar5 << 1 | (uint)((uVar1 & 0x10000) != 0);
      if ((param_4 <= uVar5) && ((param_4 < uVar5 || (param_3 <= uVar4)))) {
        bVar6 = uVar4 < param_3;
        uVar4 = uVar4 - param_3;
        uVar5 = (uVar5 - param_4) - (uint)bVar6;
        param_1 = param_1 + 1;
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    uVar2 = param_1;
    if ((in_CX & 2) != 0) {
      in_CX = in_CX >> 1;
      uVar2 = uVar4;
      param_2 = uVar5;
    }
    if ((in_CX & 4) != 0) {
      bVar6 = uVar2 != 0;
      uVar2 = -uVar2;
      param_2 = -(uint)bVar6 - param_2;
    }
  }
  return CONCAT22(param_2,uVar2);
}


// ==== 1000:1626 N_LXLSH@

int __cdecl16far N_LXLSH_(void)

{
  int in_AX;
  byte in_CL;
  
  if (in_CL < 0x10) {
    return in_AX << (in_CL & 0x1f);
  }
  return 0;
}


// ==== 1000:164a LXURSH@

uint __cdecl16far LXURSH_(void)

{
  uint in_AX;
  byte in_CL;
  uint in_DX;
  
  if (in_CL < 0x10) {
    return in_AX >> (in_CL & 0x1f) | in_DX << (0x10 - in_CL & 0x1f);
  }
  return in_DX >> (in_CL - 0x10 & 0x1f);
}


// ==== 1000:1668 N_PADD@

byte __cdecl16far N_PADD_(void)

{
  char in_AL;
  int in_CX;
  byte in_BL;
  
  if (in_CX < 0) {
    return in_AL - (~in_BL + 1) & 0xf;
  }
  return in_AL + in_BL & 0xf;
}


// ==== 1000:16ce SPUSH@

/* WARNING: Unable to track spacebase fully for stack */

undefined2 * __cdecl16far SPUSH_(undefined1 param_1)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *in_AX;
  uint in_CX;
  uint uVar4;
  undefined2 in_DX;
  undefined2 unaff_DI;
  undefined2 *puVar5;
  undefined2 unaff_SS;
  undefined2 in_stack_00000000;
  undefined2 in_stack_00000002;
  undefined2 auStack_7ffe [16381];
  undefined2 auStack_4 [2];
  
  iVar3 = -in_CX;
  *(undefined2 *)((int)register0x00000010 + iVar3 + 2) = in_stack_00000002;
  *(undefined2 *)((int)register0x00000010 + iVar3) = in_stack_00000000;
  *(undefined2 *)((int)auStack_4 + iVar3 + 2) = unaff_DI;
  *(undefined2 *)((int)auStack_4 + iVar3) = 0x2729;
  puVar5 = (undefined2 *)(&param_1 + iVar3);
  for (uVar4 = in_CX >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
    puVar2 = puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = in_AX;
    in_AX = in_AX + 1;
    *puVar2 = *puVar1;
  }
  for (uVar4 = (uint)((in_CX & 1) != 0); uVar4 != 0; uVar4 = uVar4 - 1) {
    puVar2 = puVar5;
    puVar5 = (undefined2 *)((int)puVar5 + 1);
    puVar1 = in_AX;
    in_AX = (undefined2 *)((int)in_AX + 1);
    *(undefined1 *)puVar2 = *(undefined1 *)puVar1;
  }
  return in_AX;
}


// ==== 1000:16ef _IOERROR

undefined2 _IOERROR(int param_1)

{
  if (param_1 < 0) {
    if (param_1 == -0x23 || -param_1 < 0x23) {
      errno = -param_1;
      _doserrno = 0xffff;
      return 0xffff;
    }
  }
  else if (param_1 < 0x59) goto LAB_1000_1702;
  param_1 = 0x57;
LAB_1000_1702:
  _doserrno = param_1;
  errno = (int)(char)((undefined *)&_dosErrorToSV)[param_1];
  return 0xffff;
}


// ==== 1000:1728 _DOSERROR

undefined2 _DOSERROR(undefined2 param_1)

{
  _IOERROR(param_1);
  return param_1;
}


// ==== 1000:173a isatty

int __cdecl16far isatty(int __fd)

{
  code *pcVar1;
  uint extraout_DX;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return extraout_DX & 0x80;
}


// ==== 1000:174b _LONGTOA

char * _LONGTOA(char param_1,char param_2,uint param_3,char *param_4,uint param_5,uint param_6)

{
  char *pcVar1;
  byte bVar2;
  ulong uVar3;
  char cVar4;
  int iVar5;
  byte *pbVar6;
  char *pcVar7;
  undefined2 uVar8;
  undefined2 unaff_SS;
  bool bVar9;
  byte local_24 [34];
  
  uVar8 = (undefined2)((ulong)param_4 >> 0x10);
  pcVar7 = (char *)param_4;
  if ((param_3 < 0x25) && (1 < (byte)param_3)) {
    if (((int)param_6 < 0) && (param_2 != '\0')) {
      *param_4 = '-';
      pcVar7 = pcVar7 + 1;
      bVar9 = param_5 != 0;
      param_5 = -param_5;
      param_6 = -(uint)bVar9 - param_6;
    }
    pbVar6 = local_24;
    if (param_6 == 0) goto LAB_1000_1795;
    do {
      uVar3 = (ulong)param_6;
      param_6 = param_6 / param_3;
      uVar3 = uVar3 % (ulong)param_3 << 0x10 | (ulong)param_5;
      param_5 = (uint)(uVar3 / param_3);
      *pbVar6 = (byte)(uVar3 % (ulong)param_3);
      pbVar6 = pbVar6 + 1;
    } while (param_6 != 0);
    while (param_5 != 0) {
LAB_1000_1795:
      *pbVar6 = (byte)(param_5 % param_3);
      pbVar6 = pbVar6 + 1;
      param_5 = param_5 / param_3;
    }
    iVar5 = (int)pbVar6 - (int)local_24;
    do {
      pbVar6 = pbVar6 + -1;
      bVar2 = *pbVar6;
      if (bVar2 < 10) {
        cVar4 = bVar2 + 0x30;
      }
      else {
        cVar4 = (bVar2 - 10) + param_1;
      }
      pcVar1 = pcVar7;
      pcVar7 = pcVar7 + 1;
      *pcVar1 = cVar4;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *pcVar7 = '\0';
  return param_4;
}


// ==== 1000:17cd _UTOA

void _UTOA(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  _LONGTOA(0x61,0,10,param_1,param_2,param_3,0);
  return;
}


// ==== 1000:17ed lseek

__off_t * __cdecl16far lseek(__off_t *__return_storage_ptr__,int __fd,__off_t __offset,int __whence)

{
  code *pcVar1;
  __off_t *p_Var2;
  bool bVar3;
  
  bVar3 = false;
  *(uint *)((undefined *)&_openfd + (int)__return_storage_ptr__ * 2) =
       *(uint *)((undefined *)&_openfd + (int)__return_storage_ptr__ * 2) & 0xfdff;
  pcVar1 = (code *)swi(0x21);
  p_Var2 = (__off_t *)(*pcVar1)();
  if (bVar3) {
    p_Var2 = (__off_t *)_IOERROR();
  }
  return p_Var2;
}


// ==== 1000:1816 _MKNAME

char * _MKNAME(undefined2 param_1,int param_2,int param_3,char *param_4,char *param_5)

{
  char *pcVar1;
  
  if (param_4 == (char *)0x0 && param_5 == (char *)0x0) {
    param_5 = (char *)0x2729;
    param_4 = (char *)0x8db6;
  }
  if (param_2 == 0 && param_3 == 0) {
    param_3 = 0x2729;
  }
  pcVar1 = _stpcpy(param_4,param_5);
  _UTOA(pcVar1,param_3,param_1);
  strcat(param_4,param_5);
  return (char *)CONCAT22(param_5,param_4);
}


// ==== 1000:1873 _TMPNAM

undefined4 _TMPNAM(int *param_1,undefined2 param_2,undefined2 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 local_4 [2];
  
  uVar2 = CONCAT22(param_3,param_2);
  do {
    if (*param_1 == -1) {
      iVar1 = 2;
    }
    else {
      iVar1 = 1;
    }
    *param_1 = *param_1 + iVar1;
    uVar2 = _MKNAME(*param_1,0,0,uVar2);
    iVar1 = _dos_getfileattr(uVar2,local_4);
  } while (iVar1 == 0);
  return uVar2;
}


// ==== 1000:18ca set_new_handler

/* set_new_handler(void(*)(void)*) */

undefined2 __cdecl16far set_new_handler(undefined2 param_1,undefined2 param_2)

{
  undefined2 uVar1;
  
  uVar1 = _new_handler;
  DAT_2729_8bdc = param_2;
  _new_handler = param_1;
  return uVar1;
}


// ==== 1000:18f4 _bnew_qui

void * __cdecl16far _bnew_qui(int param_1)

{
  void *pvVar1;
  int in_DX;
  int extraout_DX;
  uint unaff_SI;
  undefined2 uVar3;
  long lVar2;
  size_t __size;
  
  lVar2 = (ulong)unaff_SI << 0x10;
  if (param_1 == 0) {
    param_1 = 1;
  }
  while( true ) {
    __size = CONCAT22((int)((ulong)lVar2 >> 0x10),param_1);
    pvVar1 = malloc(__size);
    if ((pvVar1 != (void *)0x0 || in_DX != 0) || (_new_handler == (code *)0x0 && DAT_2729_8bdc == 0)
       ) break;
    uVar3 = (undefined2)(__size >> 0x10);
    lVar2 = CONCAT22(uVar3,0x1000);
    (*_new_handler)(0x1000,uVar3,pvVar1,in_DX);
    in_DX = extraout_DX;
  }
  return pvVar1;
}


// ==== 1000:1936 N_LXMUL@

undefined4 __cdecl16near N_LXMUL_(void)

{
  uint in_AX;
  int iVar1;
  int in_CX;
  int in_DX;
  uint in_BX;
  
  iVar1 = 0;
  if (in_DX != 0) {
    iVar1 = in_DX * in_BX;
  }
  if (in_CX != 0) {
    iVar1 = in_CX * in_AX + iVar1;
  }
  return CONCAT22((int)((ulong)in_AX * (ulong)in_BX >> 0x10) + iVar1,
                  (int)((ulong)in_AX * (ulong)in_BX));
}


// ==== 1000:194d N_PCMP@

uint __cdecl16near N_PCMP_(void)

{
  uint in_AX;
  
  return in_AX & 0xf;
}


// ==== 1000:196e srand

void __cdecl16far srand(uint __seed)

{
  DAT_2729_8be0 = 0;
  DAT_2729_8bde = __seed;
  return;
}


// ==== 1000:197f rand

int __cdecl16far rand(void)

{
  long lVar1;
  
  lVar1 = N_LXMUL_();
  DAT_2729_8be0 = (uint)((ulong)(lVar1 + 1) >> 0x10);
  DAT_2729_8bde = (int)(lVar1 + 1);
  return DAT_2729_8be0 & 0x7fff;
}


// ==== 1000:19a5 _read

ssize_t __cdecl16far _read(int __fd,void *__buf,size_t __nbytes)

{
  code *pcVar1;
  bool bVar2;
  ssize_t sVar3;
  
  bVar2 = false;
  if ((*(uint *)((undefined *)&_openfd + __fd * 2) & 2) == 0) {
    pcVar1 = (code *)swi(0x21);
    sVar3 = (*pcVar1)();
    if (!bVar2) {
      return sVar3;
    }
  }
  else {
    sVar3 = 5;
  }
  sVar3 = _IOERROR(sVar3);
  return sVar3;
}


// ==== 1000:19d4 segread

void __cdecl16far segread(undefined2 *param_1)

{
  undefined2 *puVar1;
  undefined2 unaff_ES;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined2 in_stack_00000002;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  puVar1 = (undefined2 *)param_1;
  *param_1 = unaff_ES;
  puVar1[1] = in_stack_00000002;
  puVar1[2] = unaff_SS;
  puVar1[3] = 0x2729;
  return;
}


// ==== 1000:19f4 setdate

void __cdecl16far setdate(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}


// ==== 1000:1a09 settime

void __cdecl16far settime(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}


// ==== 1000:1ad4 stime

int __cdecl16far stime(time_t *__when)

{
  undefined2 in_stack_00000006;
  undefined1 local_a [4];
  undefined1 local_6 [4];
  
  unixtodos((int)*___when,*(undefined2 *)((int)__when + 2),local_6);
  setdate(local_6);
  settime(local_a);
  return 0;
}


// ==== 1000:1b14 time

time_t * __cdecl16far time(time_t *__return_storage_ptr__,time_t *__timer)

{
  time_t *ptVar1;
  undefined2 in_DX;
  undefined1 local_a [4];
  char local_6 [4];
  
  getdate(local_6);
  gettime(local_a);
  ptVar1 = (time_t *)dostounix(local_6);
  if (__return_storage_ptr__ != (time_t *)0x0 || __timer != (time_t *)0x0) {
    *(undefined2 *)((int)__return_storage_ptr__ + 2) = in_DX;
    *(time_t **)___return_storage_ptr__ = ptVar1;
  }
  return ptVar1;
}


// ==== 1000:1b6c tell

void __cdecl16far tell(__off_t *param_1)

{
  int unaff_BP;
  
  lseek(param_1,0,0x10000,unaff_BP);
  return;
}


// ==== 1000:1b84 unlink

int __cdecl16far unlink(char *__name)

{
  code *pcVar1;
  int iVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if ((bool)in_CF) {
    iVar2 = _IOERROR();
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}


// ==== 1000:1b9c FUN_1000_1b9c

void FUN_1000_1b9c(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte extraout_AH;
  char *unaff_DI;
  undefined2 unaff_ES;
  byte in_AF;
  
  FUN_1000_1ba3();
  FUN_1000_1bac();
  bVar2 = extraout_AH + 0x90;
  in_AF = 9 < (bVar2 & 0xf) | in_AF;
  bVar1 = 0x99 < bVar2 || 0x6f < extraout_AH;
  bVar3 = bVar2 + in_AF * '\x06' + bVar1 * '`';
  bVar2 = bVar3 + 0x40;
  bVar4 = bVar2 + bVar1;
  *unaff_DI = bVar4 + (9 < (bVar4 & 0xf) | in_AF) * '\x06' +
              (0x99 < bVar4 || (0xbf < bVar3 || CARRY1(bVar2,bVar1))) * '`';
  return;
}


// ==== 1000:1ba3 FUN_1000_1ba3

void FUN_1000_1ba3(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte extraout_AH;
  char *unaff_DI;
  undefined2 unaff_ES;
  byte in_AF;
  
  FUN_1000_1bac();
  bVar2 = extraout_AH + 0x90;
  in_AF = 9 < (bVar2 & 0xf) | in_AF;
  bVar1 = 0x99 < bVar2 || 0x6f < extraout_AH;
  bVar3 = bVar2 + in_AF * '\x06' + bVar1 * '`';
  bVar2 = bVar3 + 0x40;
  bVar4 = bVar2 + bVar1;
  *unaff_DI = bVar4 + (9 < (bVar4 & 0xf) | in_AF) * '\x06' +
              (0x99 < bVar4 || (0xbf < bVar3 || CARRY1(bVar2,bVar1))) * '`';
  return;
}


// ==== 1000:1bac FUN_1000_1bac

void __cdecl16near FUN_1000_1bac(void)

{
  bool bVar2;
  byte bVar1;
  byte in_AL;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  char *unaff_DI;
  undefined2 unaff_ES;
  byte in_AF;
  
  bVar3 = in_AL + 0x90;
  bVar1 = 9 < (bVar3 & 0xf) | in_AF;
  bVar2 = 0x99 < bVar3 || 0x6f < in_AL;
  bVar4 = bVar3 + bVar1 * '\x06' + bVar2 * '`';
  bVar3 = bVar4 + 0x40;
  bVar5 = bVar3 + bVar2;
  *unaff_DI = bVar5 + (9 < (bVar5 & 0xf) | bVar1) * '\x06' +
              (0x99 < bVar5 || (0xbf < bVar4 || CARRY1(bVar3,bVar2))) * '`';
  return;
}


// ==== 1000:1bb4 _VPRINTER

void _VPRINTER(void)

{
  undefined2 unaff_SI;
  
  FUN_1000_1c18(unaff_SI);
  return;
}


// ==== 1000:1bce FUN_1000_1bce

void __cdecl16near FUN_1000_1bce(void)

{
  char *pcVar1;
  int iVar2;
  char *unaff_DI;
  undefined2 unaff_ES;
  
  iVar2 = -1;
  do {
    if (iVar2 == 0) {
      return;
    }
    iVar2 = iVar2 + -1;
    pcVar1 = unaff_DI;
    unaff_DI = unaff_DI + 1;
  } while (*pcVar1 != '\0');
  return;
}


// ==== 1000:1bdb FUN_1000_1bdb

void __cdecl16near FUN_1000_1bdb(void)

{
  char *pcVar1;
  undefined1 in_AL;
  int iVar2;
  int unaff_BP;
  undefined1 *unaff_DI;
  undefined2 unaff_SS;
  
  *unaff_DI = in_AL;
  pcVar1 = (char *)(unaff_BP + -0x14);
  *pcVar1 = *pcVar1 + -1;
  if (*pcVar1 == '\0') {
    iVar2 = (*(code *)*(undefined2 *)(unaff_BP + 0xe))
                      (*(undefined2 *)(unaff_BP + 10),*(undefined2 *)(unaff_BP + 0xc),
                       unaff_DI + (1 - (unaff_BP + -0x96)),unaff_BP + -0x96);
    if (iVar2 == 0) {
      *(undefined2 *)(unaff_BP + -0x16) = 1;
    }
    *(undefined2 *)(unaff_BP + -0x14) = 0x50;
    *(int *)(unaff_BP + -0x12) =
         (int)(unaff_DI + (1 - (unaff_BP + -0x96)) + *(int *)(unaff_BP + -0x12));
  }
  return;
}


// ==== 1000:1be4 FUN_1000_1be4

void __cdecl16near FUN_1000_1be4(void)

{
  int iVar1;
  int unaff_BP;
  int unaff_DI;
  int iVar2;
  undefined2 unaff_SS;
  
  iVar2 = unaff_DI - (unaff_BP + -0x96);
  iVar1 = (*(code *)*(undefined2 *)(unaff_BP + 0xe))
                    (*(undefined2 *)(unaff_BP + 10),*(undefined2 *)(unaff_BP + 0xc),iVar2,
                     unaff_BP + -0x96);
  if (iVar1 == 0) {
    *(undefined2 *)(unaff_BP + -0x16) = 1;
  }
  *(undefined2 *)(unaff_BP + -0x14) = 0x50;
  *(int *)(unaff_BP + -0x12) = *(int *)(unaff_BP + -0x12) + iVar2;
  return;
}


// ==== 1000:1c18 FUN_1000_1c18

/* WARNING (jumptable): Unable to track spacebase fully for stack */

undefined2 FUN_1000_1c18(void)

{
  char *pcVar1;
  uint *puVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined2 *puVar5;
  uint uVar6;
  int *piVar7;
  char cVar8;
  undefined2 uVar9;
  uint uVar10;
  byte bVar13;
  int iVar11;
  int iVar12;
  int extraout_DX;
  int extraout_DX_00;
  int extraout_DX_01;
  char cVar14;
  int iVar15;
  int unaff_BP;
  char *pcVar16;
  char *pcVar17;
  char *pcVar18;
  int *piVar19;
  undefined1 *puVar20;
  uint *puVar21;
  int *piVar22;
  undefined2 uVar23;
  int iVar24;
  int unaff_SS;
  bool bVar25;
  
  *(int *)(unaff_BP + -4) = unaff_BP + -0x96;
LAB_1000_1c21:
  pcVar18 = (char *)*(undefined2 *)(unaff_BP + -4);
LAB_1000_1c24:
  uVar23 = (undefined2)((ulong)*(undefined4 *)(unaff_BP + 6) >> 0x10);
  pcVar16 = (char *)(char *)*(undefined4 *)(unaff_BP + 6);
LAB_1000_1c27:
  pcVar17 = pcVar16 + 1;
  cVar8 = *pcVar16;
  if (cVar8 == '\0') goto LAB_1000_2022;
  if (cVar8 == '%') {
    *(int *)(unaff_BP + -0x10) = (int)pcVar17;
    pcVar1 = pcVar17;
    pcVar17 = pcVar16 + 2;
    cVar8 = *pcVar1;
    if (cVar8 != '%') goto code_r0x00011c4b;
  }
  *pcVar18 = cVar8;
  pcVar18 = pcVar18 + 1;
  pcVar1 = (char *)(unaff_BP + -0x14);
  cVar8 = *pcVar1;
  *pcVar1 = *pcVar1 + -1;
  pcVar16 = pcVar17;
  if (*pcVar1 == '\0' || SBORROW1(cVar8,'\x01') != *pcVar1 < '\0') {
    FUN_1000_1be4();
  }
  goto LAB_1000_1c27;
code_r0x00011c4b:
  *(undefined2 *)(unaff_BP + -4) = pcVar18;
  uVar10 = 0;
  *(undefined2 *)(unaff_BP + -0xe) = 0;
  *(undefined2 *)(unaff_BP + -2) = 0x20;
  *(undefined1 *)(unaff_BP + -0xb) = 0;
  *(undefined2 *)(unaff_BP + -8) = 0xffff;
  *(undefined2 *)(unaff_BP + -10) = 0xffff;
  do {
    if (0x5f < (byte)(cVar8 - 0x20U)) goto switchD_1000_1c85_caseD_13;
    cVar4 = *(char *)((byte)(cVar8 - 0x20U) + 0x8beb);
    cVar14 = cVar4 * '\x02';
    bVar13 = (byte)(uVar10 >> 8);
    iVar24 = unaff_SS;
    switch(cVar4) {
    case '\0':
      if (bVar13 != 0) goto switchD_1000_1c85_caseD_13;
      if (*(char *)(unaff_BP + -0xb) != '+') {
        *(char *)(unaff_BP + -0xb) = cVar8;
      }
      break;
    case '\x01':
      if (bVar13 != 0) goto switchD_1000_1c85_caseD_13;
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 1;
      break;
    case '\x02':
      iVar24 = *(int *)*(undefined2 *)(unaff_BP + 4);
      *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 2;
      if (bVar13 < 2) {
        if (iVar24 < 0) {
          iVar24 = -iVar24;
          *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 2;
        }
        *(int *)(unaff_BP + -8) = iVar24;
        uVar10 = 0x300;
      }
      else {
        if (bVar13 != 4) goto switchD_1000_1c85_caseD_13;
        *(int *)(unaff_BP + -10) = iVar24;
        uVar10 = 0x500;
      }
      break;
    case '\x03':
      if (bVar13 != 0) goto switchD_1000_1c85_caseD_13;
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 2;
      break;
    case '\x04':
      if (3 < bVar13) goto switchD_1000_1c85_caseD_13;
      uVar10 = 0x400;
      *(int *)(unaff_BP + -10) = *(int *)(unaff_BP + -10) + 1;
      break;
    case '\x05':
switchD_1000_1c85_caseD_5:
      if (bVar13 < 3) {
        uVar10 = 0x200;
        LOCK();
        iVar24 = *(int *)(unaff_BP + -8);
        *(int *)(unaff_BP + -8) = (int)(char)(cVar8 + -0x30);
        UNLOCK();
        if (-1 < iVar24) {
          *(int *)(unaff_BP + -8) = *(int *)(unaff_BP + -8) + iVar24 * 10;
        }
      }
      else {
        if (bVar13 != 4) {
switchD_1000_1c85_caseD_13:
          pcVar18 = (char *)*(undefined2 *)(unaff_BP + -0x10);
          uVar23 = *(undefined2 *)(unaff_BP + 8);
          do {
            FUN_1000_1bdb();
            pcVar1 = pcVar18;
            pcVar18 = pcVar18 + 1;
          } while (*pcVar1 != '\0');
LAB_1000_2022:
          if (*(char *)(unaff_BP + -0x14) < 'P') {
            FUN_1000_1be4();
          }
          if (*(int *)(unaff_BP + -0x16) == 0) {
            uVar23 = *(undefined2 *)(unaff_BP + -0x12);
          }
          else {
            uVar23 = 0xffff;
          }
          return uVar23;
        }
        LOCK();
        iVar24 = *(int *)(unaff_BP + -10);
        *(int *)(unaff_BP + -10) = (int)(char)(cVar8 + -0x30);
        UNLOCK();
        if (iVar24 != 0) {
          *(int *)(unaff_BP + -10) = *(int *)(unaff_BP + -10) + iVar24 * 10;
        }
      }
      break;
    case '\x06':
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 0x10;
      goto LAB_1000_1cbd;
    case '\a':
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 0x100;
    case '\b':
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) & 0xffef;
      goto LAB_1000_1cbd;
    case '\t':
      if (bVar13 != 0) goto switchD_1000_1c85_caseD_5;
      if ((*(uint *)(unaff_BP + -2) & 2) == 0) {
        *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 8;
        uVar10 = 0x100;
      }
      break;
    case '\n':
      goto switchD_1000_1c85_caseD_a;
    case '\v':
      uVar23 = CONCAT11(8,cVar14);
      goto LAB_1000_1d72;
    case '\f':
      uVar23 = CONCAT11(10,cVar14);
      goto LAB_1000_1d76;
    case '\r':
      uVar23 = CONCAT11(0x10,cVar8 + -0x17);
LAB_1000_1d72:
      *(undefined1 *)(unaff_BP + -0xb) = 0;
LAB_1000_1d76:
      *(char *)(unaff_BP + -5) = cVar8;
      iVar11 = 0;
      *(undefined1 *)(unaff_BP + -6) = 0;
      piVar22 = (int *)*(undefined2 *)(unaff_BP + 4);
      iVar15 = *piVar22;
      goto LAB_1000_1d96;
    case '\x0e':
      *(char *)(unaff_BP + -5) = cVar8;
      *(undefined2 *)(unaff_BP + 6) = pcVar17;
      puVar20 = (undefined1 *)(unaff_BP + -0x46);
      puVar5 = (undefined2 *)*(int *)(unaff_BP + 4);
      uVar23 = *puVar5;
      *(undefined2 *)(unaff_BP + 4) = puVar5 + 1;
      if ((*(uint *)(unaff_BP + -2) & 0x20) != 0) {
        *(undefined2 *)(unaff_BP + 4) = puVar5 + 2;
        FUN_1000_1b9c(uVar23);
        puVar3 = puVar20;
        puVar20 = (undefined1 *)(unaff_BP + -0x45);
        *puVar3 = 0x3a;
      }
      FUN_1000_1b9c();
      *puVar20 = 0;
      *(undefined1 *)(unaff_BP + -6) = 0;
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) & 0xfffb;
      puVar21 = (uint *)(unaff_BP + -0x46);
      uVar10 = (int)puVar20 - (int)puVar21;
      goto LAB_1000_1ed2;
    case '\x0f':
      *(undefined2 *)(unaff_BP + 6) = pcVar17;
      *(char *)(unaff_BP + -5) = cVar8;
      uVar23 = *(undefined2 *)(unaff_BP + 4);
      uVar10 = *(uint *)(unaff_BP + -10);
      if ((int)uVar10 < 0) {
        uVar10 = 6;
      }
      uVar6 = *(uint *)(unaff_BP + -2);
      if ((*(uint *)(unaff_BP + -2) & 0x100) == 0) {
        *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 8;
        uVar9 = 6;
      }
      else {
        uVar9 = 8;
        *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 10;
      }
      _REALCVT(uVar9,uVar6 & 1,cVar8,unaff_BP + -0x45,unaff_SS,uVar10,uVar23,unaff_SS);
      puVar21 = (uint *)(unaff_BP + -0x45);
      goto LAB_1000_1ed2;
    case '\x10':
      *(undefined2 *)(unaff_BP + 6) = pcVar17;
      *(char *)(unaff_BP + -5) = cVar8;
      uVar10 = *(uint *)*(undefined2 *)(unaff_BP + 4);
      *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 2;
      puVar21 = (uint *)(unaff_BP + -0x45);
      *puVar21 = uVar10 & 0xff;
      uVar10 = 1;
      goto LAB_1000_1f15;
    case '\x11':
      *(undefined2 *)(unaff_BP + 6) = pcVar17;
      *(char *)(unaff_BP + -5) = cVar8;
      if ((*(uint *)(unaff_BP + -2) & 0x20) == 0) {
        puVar21 = *(uint **)(undefined4 *)*(undefined2 *)(unaff_BP + 4);
        *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 2;
        iVar24 = 0x2729;
        bVar25 = puVar21 == (uint *)0x0;
      }
      else {
        puVar2 = (uint *)*(undefined4 *)*(undefined2 *)(unaff_BP + 4);
        iVar24 = (int)((ulong)puVar2 >> 0x10);
        puVar21 = (uint *)puVar2;
        *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 4;
        bVar25 = iVar24 == 0 && puVar21 == (uint *)0x0;
      }
      if (bVar25) {
        iVar24 = 0x2729;
        puVar21 = (uint *)&DAT_2729_8be4;
      }
      FUN_1000_1bce();
      if (*(uint *)(unaff_BP + -10) < uVar10) {
        uVar10 = *(uint *)(unaff_BP + -10);
      }
      goto LAB_1000_1f15;
    case '\x12':
      *(undefined2 *)(unaff_BP + 6) = pcVar17;
      if ((*(uint *)(unaff_BP + -2) & 0x20) == 0) {
        piVar22 = *(int **)(undefined4 *)*(undefined2 *)(unaff_BP + 4);
        *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 2;
        uVar23 = 0x2729;
      }
      else {
        piVar7 = (int *)*(undefined4 *)*(undefined2 *)(unaff_BP + 4);
        uVar23 = (undefined2)((ulong)piVar7 >> 0x10);
        piVar22 = (int *)piVar7;
        *(int *)(unaff_BP + 4) = *(int *)(unaff_BP + 4) + 4;
      }
      *piVar22 = (uint)(byte)(0x50 - *(char *)(unaff_BP + -0x14)) + *(int *)(unaff_BP + -0x12);
      if ((*(uint *)(unaff_BP + -2) & 0x10) != 0) {
        piVar22[1] = 0;
      }
      goto LAB_1000_1c21;
    default:
      goto switchD_1000_1c85_caseD_13;
    case '\x16':
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) & 0xffdf;
      goto LAB_1000_1cbd;
    case '\x17':
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 0x20;
LAB_1000_1cbd:
      uVar10 = 0x500;
    }
    pcVar1 = pcVar17;
    pcVar17 = pcVar17 + 1;
    cVar8 = *pcVar1;
  } while( true );
switchD_1000_1c85_caseD_a:
  uVar23 = CONCAT11(10,cVar14);
  *(undefined1 *)(unaff_BP + -6) = 1;
  *(char *)(unaff_BP + -5) = cVar8;
  piVar22 = (int *)*(undefined2 *)(unaff_BP + 4);
  iVar15 = *piVar22;
  iVar11 = iVar15 >> 0xf;
LAB_1000_1d96:
  piVar19 = piVar22 + 1;
  *(undefined2 *)(unaff_BP + 6) = pcVar17;
  if ((*(uint *)(unaff_BP + -2) & 0x10) != 0) {
    iVar11 = *piVar19;
    piVar19 = piVar22 + 2;
  }
  *(undefined2 *)(unaff_BP + 4) = piVar19;
  puVar21 = (uint *)(unaff_BP + -0x45);
  if ((iVar15 == 0) && (iVar11 == 0)) {
    if (*(int *)(unaff_BP + -10) == 0) goto LAB_1000_1c21;
  }
  else {
    *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 4;
  }
  _LONGTOA(uVar23,*(undefined1 *)(unaff_BP + -6),(char)((uint)uVar23 >> 8),puVar21,unaff_SS,iVar15,
           iVar11);
  if (*(int *)(unaff_BP + -10) < 0) {
LAB_1000_1ed2:
    if (((*(uint *)(unaff_BP + -2) & 8) != 0) && (0 < *(int *)(unaff_BP + -8))) goto LAB_1000_1ee0;
  }
  else {
LAB_1000_1ee0:
    FUN_1000_1bce();
    if ((char)*puVar21 == '-') {
      uVar10 = uVar10 - 1;
    }
    if (extraout_DX - uVar10 != 0 && (int)uVar10 <= extraout_DX) {
      *(int *)(unaff_BP + -0xe) = extraout_DX - uVar10;
    }
  }
  if ((char)*puVar21 != '-') {
    if (*(char *)(unaff_BP + -0xb) == '\0') goto LAB_1000_1f12;
    puVar21 = (uint *)((int)puVar21 + -1);
    *(char *)puVar21 = *(char *)(unaff_BP + -0xb);
  }
  if ((0 < *(int *)(unaff_BP + -0xe)) && (uVar10 = *(uint *)(unaff_BP + -10), (int)uVar10 < 0)) {
    *(int *)(unaff_BP + -0xe) = *(int *)(unaff_BP + -0xe) + -1;
  }
LAB_1000_1f12:
  FUN_1000_1bce();
LAB_1000_1f15:
  pcVar18 = (char *)*(undefined2 *)(unaff_BP + -4);
  iVar15 = *(int *)(unaff_BP + -8);
  if ((*(uint *)(unaff_BP + -2) & 5) == 5) {
    cVar8 = *(char *)(unaff_BP + -5);
    if (cVar8 == 'o') {
      if (*(int *)(unaff_BP + -0xe) < 1) {
        *(undefined2 *)(unaff_BP + -0xe) = 1;
      }
    }
    else if ((cVar8 == 'x') || (cVar8 == 'X')) {
      *(uint *)(unaff_BP + -2) = *(uint *)(unaff_BP + -2) | 0x40;
      iVar15 = iVar15 + -2;
      piVar7 = (int *)(unaff_BP + -0xe);
      iVar11 = *piVar7;
      *piVar7 = *piVar7 + -2;
      if (SBORROW2(iVar11,2) != *piVar7 < 0) {
        *(undefined2 *)(unaff_BP + -0xe) = 0;
      }
    }
  }
  iVar11 = uVar10 + *(int *)(unaff_BP + -0xe);
  if ((*(uint *)(unaff_BP + -2) & 2) == 0) {
    for (; iVar11 < iVar15; iVar15 = iVar15 + -1) {
      FUN_1000_1bdb();
    }
  }
  if ((*(uint *)(unaff_BP + -2) & 0x40) != 0) {
    FUN_1000_1bdb();
    FUN_1000_1bdb();
  }
  iVar12 = *(int *)(unaff_BP + -0xe);
  if (0 < iVar12) {
    iVar11 = iVar11 - iVar12;
    iVar15 = iVar15 - iVar12;
    cVar8 = (char)*puVar21;
    if (((cVar8 == '-') || (cVar8 == ' ')) || (cVar8 == '+')) {
      puVar21 = (uint *)((int)puVar21 + 1);
      FUN_1000_1bdb();
      iVar11 = iVar11 + -1;
      iVar15 = iVar15 + -1;
      iVar12 = extraout_DX_00;
    }
    for (; iVar12 != 0; iVar12 = iVar12 + -1) {
      FUN_1000_1bdb();
      iVar11 = extraout_DX_01;
    }
  }
  if (iVar11 != 0) {
    iVar15 = iVar15 - iVar11;
    do {
      puVar2 = puVar21;
      puVar21 = (uint *)((int)puVar21 + 1);
      *pcVar18 = (char)*puVar2;
      pcVar18 = pcVar18 + 1;
      pcVar1 = (char *)(unaff_BP + -0x14);
      cVar8 = *pcVar1;
      *pcVar1 = *pcVar1 + -1;
      if (*pcVar1 == '\0' || SBORROW1(cVar8,'\x01') != *pcVar1 < '\0') {
        FUN_1000_1be4();
      }
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
  }
  if (0 < iVar15) {
    do {
      FUN_1000_1bdb();
      iVar15 = iVar15 + -1;
    } while (iVar15 != 0);
  }
  goto LAB_1000_1c24;
}


// ==== 1000:2072 _VPTR

undefined4 _VPTR(int param_1,int param_2)

{
  return CONCAT22(uRam0002feeb,
                  (iRam0002fee9 + (uint)bRam0002fee6 * (param_1 + -1) + param_2 + -1) * 2);
}


// ==== 1000:2097 _VRAM

uint _VRAM(int param_1,uint *param_2,uint *param_3)

{
  uint *puVar1;
  uint *puVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  
  uVar4 = (uint)bRam0002fee8;
  uVar6 = uVar4;
  if (param_1 != 0) {
    uVar9 = (uint)((ulong)param_3 >> 0x10);
    puVar8 = (uint *)param_3;
    uVar10 = (uint)((ulong)param_2 >> 0x10);
    puVar7 = (uint *)param_2;
    bVar11 = puVar7 < puVar8;
    if (bVar11) {
      iVar5 = param_1 + -1;
      uVar6 = iVar5 * 2;
      puVar7 = puVar7 + iVar5;
      puVar8 = puVar8 + iVar5;
    }
    if (uVar4 == 0) {
      for (; param_1 != 0; param_1 = param_1 + -1) {
        puVar2 = puVar8;
        puVar8 = puVar8 + (uint)bVar11 * -2 + 1;
        puVar1 = puVar7;
        puVar7 = puVar7 + (uint)bVar11 * -2 + 1;
        *puVar2 = *puVar1;
      }
    }
    else {
      uVar6 = uVar9;
      if (uVar9 == uVar10) {
        do {
          do {
            bVar3 = in(0x3da);
          } while ((bool)(bVar3 & 1));
          do {
            bVar3 = in(0x3da);
          } while (!(bool)(bVar3 & 1));
          puVar1 = puVar7;
          puVar7 = puVar7 + (uint)bVar11 * -2 + 1;
          uVar6 = *puVar1;
          do {
            bVar3 = in(0x3da);
          } while ((bool)(bVar3 & 1));
          do {
            bVar3 = in(0x3da);
          } while (!(bool)(bVar3 & 1));
          puVar1 = puVar8;
          puVar8 = puVar8 + (uint)bVar11 * -2 + 1;
          *puVar1 = uVar6;
          param_1 = param_1 + -1;
        } while (param_1 != 0);
      }
      else {
        do {
          do {
            bVar3 = in(0x3da);
            uVar6 = uVar6 & 0xff00;
          } while ((bool)(bVar3 & 1));
          do {
            bVar3 = in(0x3da);
            uVar6 = CONCAT11((char)(uVar6 >> 8),bVar3 >> 1 | bVar3 << 7);
          } while (!(bool)(bVar3 & 1));
          puVar2 = puVar8;
          puVar8 = puVar8 + (uint)bVar11 * -2 + 1;
          puVar1 = puVar7;
          puVar7 = puVar7 + (uint)bVar11 * -2 + 1;
          *puVar2 = *puVar1;
          param_1 = param_1 + -1;
        } while (param_1 != 0);
      }
    }
  }
  return uVar6;
}


// ==== 1000:2111 _stpcpy

char * __cdecl16far _stpcpy(char *__dest,char *__src)

{
  size_t *psVar1;
  size_t *in_stack_00000008;
  char *in_stack_0000000a;
  
  psVar1 = strlen(in_stack_00000008,in_stack_0000000a);
  memcpy(__dest,__src,(size_t)CONCAT22(in_stack_0000000a,in_stack_00000008));
  return __dest + (int)psVar1;
}


// ==== 1000:2145 _CPUTN

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 _CPUTN(undefined2 param_1,undefined2 param_2,int param_3,undefined1 *param_4)

{
  undefined1 *puVar1;
  byte bVar2;
  int iVar3;
  undefined2 unaff_SS;
  undefined4 uVar4;
  undefined2 local_a;
  undefined1 local_7;
  uint local_6;
  uint local_4;
  
  local_7 = 0;
  bVar2 = _wherexy();
  local_4 = (uint)bVar2;
  local_6 = _wherexy();
  local_6 = local_6 >> 8;
  while (puVar1 = param_4, iVar3 = param_3 + -1, param_3 != 0) {
    param_4 = (undefined1 *)CONCAT22(param_4._2_2_,(undefined1 *)param_4 + 1);
    local_7 = *puVar1;
    switch(local_7) {
    case 7:
      _VideoInt();
      break;
    case 8:
      if ((int)(uint)FUN_2729_8c4d < (int)local_4) {
        local_4 = local_4 - 1;
      }
      break;
    default:
      if ((cRam0002fee7 == '\0') && (iRam0002feed != 0)) {
        local_a = CONCAT11(FUN_2729_8c4d,local_7);
        uVar4 = _VPTR(local_6 + 1,local_4 + 1);
        _VRAM(1,&local_a,unaff_SS,uVar4);
      }
      else {
        _VideoInt();
        _VideoInt();
      }
      local_4 = local_4 + 1;
      break;
    case 10:
      local_6 = local_6 + 1;
      break;
    case 0xd:
      local_4 = (uint)FUN_2729_8c4d;
    }
    if ((int)(uint)FUN_2729_8c4d < (int)local_4) {
      local_4 = (uint)FUN_2729_8c4d;
      local_6 = local_6 + __wscroll;
    }
    param_3 = iVar3;
    if ((int)(uint)FUN_2729_8c4d < (int)local_6) {
      _SCROLL(1,FUN_2729_8c4d,FUN_2729_8c4d,FUN_2729_8c4d,FUN_2729_8c4d,6);
      local_6 = local_6 - 1;
    }
  }
  _VideoInt();
  return local_7;
}


// ==== 1000:2277 cprintf

void __cdecl16far cprintf(undefined2 param_1,undefined2 param_2,undefined1 param_3)

{
  _VPRINTER(&param_3,param_1,param_2,0,0,0x2145);
  return;
}


// ==== 1000:2291 FUN_1000_2291

undefined2 FUN_1000_2291(char *param_1,char *param_2)

{
  char *pcVar1;
  char *pcVar2;
  
  do {
    pcVar2 = param_2;
    pcVar1 = param_1;
    if (*param_1 == '\0') {
      return 1;
    }
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
    param_2 = (char *)CONCAT22(param_2._2_2_,(char *)param_2 + 1);
  } while (*pcVar1 == *pcVar2);
  return 0;
}


// ==== 1000:22be FUN_1000_22be

char __cdecl16near FUN_1000_22be(void)

{
  char cVar1;
  
  cVar1 = '\x10';
  _VideoInt();
  return cVar1 + -0x10;
}


// ==== 1000:22cc _VideoInt

char __cdecl16near _VideoInt(void)

{
  code *pcVar1;
  char cVar2;
  undefined2 in_AX;
  char cVar3;
  
  cVar2 = (char)((uint)in_AX >> 8);
  if (cVar2 == '\0') {
    if ((char)in_AX == '\x03') {
      pcVar1 = (code *)swi(0x10);
      cVar2 = (*pcVar1)();
      if (cVar2 != '\x1a') {
        DAT_0000_0487 = DAT_0000_0487 & 0xfe;
      }
      pcVar1 = (code *)swi(0x10);
      (*pcVar1)();
    }
    else if ((char)in_AX == '@') {
      cVar3 = '\x10';
      pcVar1 = (code *)swi(0x10);
      cVar2 = (*pcVar1)();
      if (cVar3 == '\x10') {
        return cVar2;
      }
      pcVar1 = (code *)swi(0x10);
      (*pcVar1)();
      pcVar1 = (code *)swi(0x10);
      (*pcVar1)();
      pcVar1 = (code *)swi(0x10);
      cVar2 = (*pcVar1)();
      if (cVar2 == '\x1a') {
        return '\x1a';
      }
      DAT_0000_0487 = DAT_0000_0487 | 1;
      pcVar1 = (code *)swi(0x10);
      cVar2 = (*pcVar1)();
      return cVar2;
    }
  }
  else if (cVar2 == '\x0f') {
    pcVar1 = (code *)swi(0x10);
    cVar2 = (*pcVar1)();
    if (cVar2 != '\x03') {
      return cVar2;
    }
    cVar2 = FUN_1000_22be();
    if (cVar2 == '\0') {
      return '\x03';
    }
    if (DAT_0000_0484 == '\x18') {
      return '\x03';
    }
    return '@';
  }
  pcVar1 = (code *)swi(0x10);
  cVar2 = (*pcVar1)();
  return cVar2;
}


// ==== 1000:236d _crtinit

void __cdecl16near _crtinit(byte param_1)

{
  undefined2 uVar1;
  int iVar2;
  
  FUN_2729_8c4d = param_1;
  uVar1 = _VideoInt();
  cRam0002fee6 = (char)((uint)uVar1 >> 8);
  if ((byte)uVar1 != FUN_2729_8c4d) {
    _VideoInt();
    uVar1 = _VideoInt();
    FUN_2729_8c4d = (byte)uVar1;
    cRam0002fee6 = (char)((uint)uVar1 >> 8);
    if ((FUN_2729_8c4d == 3) && ('\x18' < DAT_0000_0484)) {
      FUN_2729_8c4d = 0x40;
    }
  }
  if (((FUN_2729_8c4d < 4) || (0x3f < FUN_2729_8c4d)) || (FUN_2729_8c4d == 7)) {
    uRam0002fee7 = 0;
  }
  else {
    uRam0002fee7 = 1;
  }
  if (FUN_2729_8c4d == 0x40) {
    cRam0002fee5 = DAT_0000_0484 + '\x01';
  }
  else {
    cRam0002fee5 = '\x19';
  }
  if (FUN_2729_8c4d != 7) {
    iVar2 = FUN_1000_2291(0x8c5f,0x2729,0xffea,0xf000);
    if (iVar2 == 0) {
      iVar2 = FUN_1000_22be();
      if (iVar2 == 0) {
        uRam0002fee8 = 1;
        goto LAB_1000_2413;
      }
    }
  }
  uRam0002fee8 = 0;
LAB_1000_2413:
  if (FUN_2729_8c4d == 7) {
    uRam0002feeb = 0xb000;
  }
  else {
    uRam0002feeb = 0xb800;
  }
  uRam0002fee9 = 0;
  FUN_2729_8c4d = 0;
  FUN_2729_8c4d = 0;
  FUN_2729_8c4d = cRam0002fee6 + -1;
  FUN_2729_8c4d = cRam0002fee5 + -1;
  return;
}


// ==== 1000:2467 FUN_1000_2467

void __cdecl16near FUN_1000_2467(void)

{
  return;
}


// ==== 1000:2468 FUN_1000_2468

uint __cdecl16near FUN_1000_2468(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte in_CF;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_IF;
  byte in_OF;
  byte in_NT;
  
  out(0x43,0);
  FUN_1000_2467((uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
                (uint)(in_TF & 1) * 0x100 | (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 |
                (uint)(in_AF & 1) * 0x10 | (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1));
  uVar1 = in(0x40);
  FUN_1000_2467();
  uVar2 = in(0x40);
  return ~CONCAT11(uVar2,uVar1);
}


// ==== 1000:24a3 delay

void __cdecl16far delay(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  long lVar4;
  uint local_4;
  
  uVar1 = FUN_1000_2468();
  lVar4 = N_LXMUL_();
  local_4 = (uint)(lVar4 + (ulong)uVar1 >> 0x10);
  uVar3 = uVar1;
  do {
    uVar2 = FUN_1000_2468();
    if ((local_4 == 0) && ((uint)(lVar4 + (ulong)uVar1) <= uVar2)) {
      return;
    }
    if (uVar2 < uVar3) {
      if ((local_4 < 2) && (local_4 == 0)) {
        return;
      }
      local_4 = local_4 - 1;
    }
    uVar3 = uVar2;
  } while( true );
}


// ==== 1000:2504 _dos_allocmem

undefined2 __cdecl16far _dos_allocmem(undefined2 param_1,undefined2 *param_2)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)();
  if ((bool)in_CF) {
    *param_2 = (undefined2 *)param_2;
    uVar2 = _DOSERROR();
  }
  else {
    *param_2 = uVar2;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:2532 FUN_1000_2532

void __cdecl16near FUN_1000_2532(void)

{
  int iVar1;
  int in_DX;
  void *__addr;
  
  if (in_DX == __first) {
LAB_1000_2570:
    __first = 0;
    __last = 0;
    __rover = 0;
  }
  else {
    iVar1 = *(int *)0x2;
    if (*(int *)0x2 == 0) {
      if (iVar1 != __first) {
        __last = *(int *)0x8;
        __addr = (void *)0x0;
        FUN_1000_2606(0,iVar1);
        goto LAB_1000_258e;
      }
      goto LAB_1000_2570;
    }
    __last = iVar1;
  }
  __addr = (void *)0x0;
LAB_1000_258e:
  _brk(__addr);
  return;
}


// ==== 1000:2595 FUN_1000_2595

void __cdecl16near FUN_1000_2595(void)

{
  undefined2 uVar1;
  int in_DX;
  int iVar2;
  int iStack_2;
  
  iStack_2 = *(int *)0x2;
  *(undefined2 *)0x2 = 0;
  *(int *)0x8 = iStack_2;
  if ((in_DX == __first) || (*(int *)0x2 != 0)) {
    FUN_1000_262f();
    iStack_2 = in_DX;
  }
  else {
    iVar2 = *(int *)0x0;
    *(int *)0x0 = *(int *)0x0 + iVar2;
    iVar2 = in_DX + iVar2;
    if (*(int *)0x2 == 0) {
      *(int *)0x8 = iStack_2;
    }
    else {
      *(int *)0x2 = iStack_2;
    }
  }
  iVar2 = iStack_2 + *(int *)0x0;
  if (*(int *)0x2 != 0) {
    return;
  }
  *(int *)0x0 = *(int *)0x0 + *(int *)0x0;
  *(int *)0x2 = iStack_2;
  if (iVar2 == *(int *)0x6) {
    __rover = 0;
    return;
  }
  uVar1 = *(undefined2 *)0x6;
  __rover = *(undefined2 *)0x4;
  *(undefined2 *)0x6 = uVar1;
  *(undefined2 *)0x4 = __rover;
  return;
}


// ==== 1000:2606 FUN_1000_2606

void __cdecl16near FUN_1000_2606(void)

{
  int iVar1;
  
  iVar1 = iRam00027296;
  __rover = uRam00027294;
  if (iRam00027296 == 0x2729) {
    __rover = 0;
    return;
  }
  *(int *)0x6 = iRam00027296;
  *(undefined2 *)0x4 = __rover;
  return;
}


// ==== 1000:262f FUN_1000_262f

void __cdecl16near FUN_1000_262f(void)

{
  iRam00027294 = __rover;
  if (__rover == 0) {
    __rover = 0x2729;
    iRam00027294 = 0x2729;
    uRam00027296 = 0x2729;
    return;
  }
  uRam00027296 = *(undefined2 *)0x6;
  *(undefined2 *)0x6 = 0x2729;
  *(undefined2 *)0x4 = 0x2729;
  return;
}


// ==== 1000:2666 farfree

void __cdecl16far farfree(void *__ptr)

{
  int in_stack_00000006;
  
  DAT_1000_252c = 0x2729;
  if (in_stack_00000006 != 0) {
    if (in_stack_00000006 == __last) {
      FUN_1000_2532();
    }
    else {
      FUN_1000_2595();
    }
  }
  return;
}


// ==== 1000:268f FUN_1000_268f

undefined4 __cdecl16near FUN_1000_268f(void)

{
  int in_AX;
  void *pvVar1;
  undefined1 *puVar2;
  int in_DX;
  
  pvVar1 = _sbrk(0);
  if (((uint)pvVar1 & 0xf) != 0) {
    in_DX = 0x10 - ((uint)pvVar1 & 0xf);
    _sbrk(in_DX);
  }
  puVar2 = _sbrk(in_AX << 4);
  if (puVar2 == (undefined1 *)&DAT_3000_728f) {
    return 0;
  }
  __first = in_DX;
  __last = in_DX;
  *(int *)0x0 = in_AX;
  *(int *)0x2 = in_DX;
  return CONCAT22(in_DX,4);
}


// ==== 1000:26f3 FUN_1000_26f3

undefined4 __cdecl16near FUN_1000_26f3(void)

{
  undefined2 uVar1;
  int in_AX;
  undefined1 *puVar2;
  int in_DX;
  
  puVar2 = _sbrk(in_AX << 4);
  if (puVar2 == (undefined1 *)&DAT_3000_728f) {
    return 0;
  }
  if (((uint)puVar2 & 0xf) != 0) {
    puVar2 = _sbrk(0x10 - ((uint)puVar2 & 0xf));
    if (puVar2 == (undefined1 *)&DAT_3000_728f) {
      return 0;
    }
    in_DX = in_DX + 1;
  }
  uVar1 = __last;
  __last = in_DX;
  *(int *)0x0 = in_AX;
  *(undefined2 *)0x2 = uVar1;
  return CONCAT22(in_DX,4);
}


// ==== 1000:274d FUN_1000_274d

undefined2 __cdecl16near FUN_1000_274d(void)

{
  int in_AX;
  int in_DX;
  int iVar1;
  
  iRam00027290 = iRam00027290 - in_AX;
  iVar1 = in_DX + iRam00027290;
  *(int *)0x0 = in_AX;
  *(int *)0x2 = in_DX;
  *(int *)0x2 = iVar1;
  return 4;
}


// ==== 1000:2770 malloc

/* WARNING: Removing unreachable block (ram,0x000127d9) */

void * __cdecl16far malloc(size_t __size)

{
  int *piVar1;
  uint uVar2;
  void *pvVar3;
  int iVar4;
  
  DAT_1000_252c = 0x2729;
  pvVar3 = (void *)0x0;
  if ((uint)__size != 0) {
    uVar2 = CONCAT11((byte)((uint)__size + 0x13 >> 0xc) | (0xffec < (uint)__size) << 4,
                     (char)((uint)__size + 0x13 >> 4));
    if (__first == 0) {
      pvVar3 = (void *)FUN_1000_268f();
    }
    else {
      iVar4 = __rover;
      if (__rover != 0) {
        do {
          if (uVar2 <= *(uint *)0x0) {
            if (uVar2 < *(uint *)0x0) {
              pvVar3 = (void *)FUN_1000_274d();
              return pvVar3;
            }
            FUN_1000_2606();
            *(undefined2 *)0x2 = *(undefined2 *)0x8;
            return (void *)0x4;
          }
          piVar1 = (int *)0x6;
          iVar4 = *piVar1;
        } while (*piVar1 != __rover);
      }
      pvVar3 = (void *)FUN_1000_26f3();
    }
  }
  return pvVar3;
}


// ==== 1000:277a farmalloc

uint __cdecl16far farmalloc(uint param_1,uint param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  DAT_1000_252c = 0x2729;
  if (param_1 != 0 || param_2 != 0) {
    uVar2 = param_2 + (0xffec < param_1);
    if ((CARRY2(param_2,(uint)(0xffec < param_1))) || ((uVar2 & 0xfff0) != 0)) {
      param_1 = 0;
    }
    else {
      uVar2 = CONCAT11((byte)(param_1 + 0x13 >> 0xc) | (char)uVar2 * '\x10',
                       (char)(param_1 + 0x13 >> 4));
      if (__first == 0) {
        param_1 = FUN_1000_268f();
      }
      else {
        iVar3 = __rover;
        if (__rover != 0) {
          do {
            if (uVar2 <= *(uint *)0x0) {
              if (uVar2 < *(uint *)0x0) {
                uVar2 = FUN_1000_274d();
                return uVar2;
              }
              FUN_1000_2606();
              *(undefined2 *)0x2 = *(undefined2 *)0x8;
              return 4;
            }
            piVar1 = (int *)0x6;
            iVar3 = *piVar1;
          } while (*piVar1 != __rover);
        }
        param_1 = FUN_1000_26f3();
      }
    }
  }
  return param_1;
}


// ==== 1000:27f7 FUN_1000_27f7

ulong __cdecl16near FUN_1000_27f7(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int in_DX;
  void *in_BX;
  void *__ptr;
  undefined2 *puVar8;
  undefined2 *puVar9;
  bool bVar10;
  
  __ptr = in_BX;
  uVar3 = farmalloc(DAT_1000_2530,DAT_1000_252e);
  if (in_DX == 0) {
    return (ulong)uVar3;
  }
  uVar3 = *(int *)0x0 - 1;
  puVar9 = (undefined2 *)0x4;
  puVar8 = (undefined2 *)0x4;
  for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
    puVar2 = puVar9;
    puVar9 = puVar9 + 1;
    puVar1 = puVar8;
    puVar8 = puVar8 + 1;
    *puVar2 = *puVar1;
  }
  if (uVar3 != 0) {
    iVar5 = in_DX + 1;
    iVar4 = (int)in_BX + 1;
    while( true ) {
      puVar9 = (undefined2 *)0x0;
      puVar8 = (undefined2 *)0x0;
      uVar6 = uVar3;
      if (0x1000 < uVar3) {
        uVar6 = 0x1000;
      }
      for (iVar7 = uVar6 << 3; iVar7 != 0; iVar7 = iVar7 + -1) {
        puVar2 = puVar9;
        puVar9 = puVar9 + 1;
        puVar1 = puVar8;
        puVar8 = puVar8 + 1;
        *puVar2 = *puVar1;
      }
      bVar10 = uVar3 < 0x1000;
      uVar3 = uVar3 - 0x1000;
      if (bVar10 || uVar3 == 0) break;
      iVar5 = iVar5 + 0x1000;
      iVar4 = iVar4 + 0x1000;
    }
  }
  farfree(__ptr);
  return CONCAT22(in_DX,4);
}


// ==== 1000:2873 FUN_1000_2873

undefined4 __cdecl16near FUN_1000_2873(void)

{
  void *in_AX;
  int in_CX;
  int iVar1;
  int in_BX;
  int iVar2;
  
  if (in_BX == __last) {
    *(undefined2 *)0x0 = in_AX;
    _brk((void *)0x0);
    return CONCAT22(in_BX,4);
  }
  iVar2 = in_BX + (int)in_AX;
  *(int *)0x0 = in_CX - (int)in_AX;
  *(int *)0x2 = in_BX;
  *(undefined2 *)0x0 = in_AX;
  iVar1 = in_BX + in_CX;
  if (*(int *)0x2 == 0) {
    *(int *)0x8 = iVar2;
  }
  else {
    *(int *)0x2 = iVar2;
  }
  farfree(in_AX);
  return CONCAT22(in_BX,4);
}


// ==== 1000:28d7 realloc

void * __cdecl16far realloc(void *__ptr,size_t __size)

{
  uint uVar1;
  void *pvVar2;
  int in_stack_00000006;
  
  DAT_1000_252c = 0x2729;
  DAT_1000_252e = 0;
  DAT_1000_2530 = (uint)__size;
  if (in_stack_00000006 == 0) {
    pvVar2 = (void *)farmalloc((uint)__size,0);
  }
  else if ((uint)__size == 0) {
    farfree((void *)0x0);
    pvVar2 = (void *)0x0;
  }
  else {
    uVar1 = CONCAT11((byte)((uint)__size + 0x13 >> 0xc) | (0xffec < (uint)__size) << 4,
                     (char)((uint)__size + 0x13 >> 4));
    if (*(uint *)0x0 < uVar1) {
      pvVar2 = (void *)FUN_1000_27f7();
    }
    else if (uVar1 < *(uint *)0x0) {
      pvVar2 = (void *)FUN_1000_2873();
    }
    else {
      pvVar2 = (void *)0x4;
    }
  }
  return pvVar2;
}


// ==== 1000:2958 FUN_1000_2958

undefined2 FUN_1000_2958(undefined2 param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (param_2 - iRam0002730b) + 0x40U >> 6;
  if (uVar2 != uRam0002ff2c) {
    uVar2 = uVar2 * 0x40;
    if (uRam00027321 < uVar2 + iRam0002730b) {
      uVar2 = uRam00027321 - iRam0002730b;
    }
    iVar1 = setblock(iRam0002730b,uVar2);
    if (iVar1 != -1) {
      uRam0002731f = 0;
      uRam00027321 = iRam0002730b + iVar1;
      return 0;
    }
    uRam0002ff2c = uVar2 >> 6;
  }
  iRam0002731d = param_2;
  uRam0002731b = param_1;
  return 1;
}


// ==== 1000:29ce _brk

int __cdecl16near _brk(void *__addr)

{
  int iVar1;
  undefined1 in_CF;
  undefined1 in_ZF;
  undefined2 in_stack_00000004;
  
  N_PCMP_();
  if (((!(bool)in_CF) && (N_PCMP_(), (bool)in_CF || (bool)in_ZF)) &&
     (iVar1 = FUN_1000_2958(__addr,in_stack_00000004), iVar1 != 0)) {
    return 0;
  }
  return -1;
}


// ==== 1000:2a0d _sbrk

void * __cdecl16near _sbrk(intptr_t __delta)

{
  uint uVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  undefined2 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  int in_stack_00000004;
  
  iVar4 = 0;
  uVar1 = N_LXLSH_();
  iVar2 = uVar1 + uRam0002731b + __delta;
  uVar1 = iVar4 + (uint)CARRY2(uVar1,uRam0002731b) + in_stack_00000004 +
          (uint)CARRY2(uVar1 + uRam0002731b,__delta);
  uVar6 = uVar1 < 0xf;
  uVar7 = uVar1 == 0xf;
  if (0xe < (int)uVar1) {
    if (0xf < (int)uVar1) goto LAB_1000_2a36;
    uVar6 = iVar2 != -1;
    uVar7 = iVar2 == -1;
  }
  uVar5 = uRam0002731d;
  pvVar3 = (void *)N_PADD_();
  N_PCMP_(pvVar3,uVar5);
  if (((!(bool)uVar6) && (N_PCMP_(), (bool)uVar6 || (bool)uVar7)) &&
     (iVar2 = FUN_1000_2958(pvVar3,uVar5), iVar2 != 0)) {
    return pvVar3;
  }
LAB_1000_2a36:
  return (undefined1 *)&DAT_3000_728f;
}


// ==== 1000:2a9b getch

undefined1 __cdecl16far getch(void)

{
  code *pcVar1;
  undefined1 uVar2;
  
  if (cRam0002ff2e == '\0') {
    pcVar1 = (code *)swi(0x21);
    uVar2 = (*pcVar1)();
  }
  else {
    cRam0002ff2e = '\0';
    uVar2 = uRam0002ff2f;
  }
  return uVar2;
}


// ==== 1000:2af7 gettext

undefined2 __cdecl16far
gettext(int param_1,int param_2,int param_3,int param_4,int param_5,undefined2 param_6)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = _VALIDATEXY(param_4,param_3,param_2,param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = (param_3 - param_1) + 1;
    for (; param_2 <= param_4; param_2 = param_2 + 1) {
      iVar4 = param_5;
      uVar2 = param_6;
      uVar3 = _VPTR(param_2,param_1);
      _SCREENIO(iVar1,uVar3,iVar4,uVar2);
      param_5 = param_5 + iVar1 * 2;
    }
    uVar2 = 1;
  }
  return uVar2;
}


// ==== 1000:2b4d puttext

undefined2 __cdecl16far
puttext(int param_1,int param_2,int param_3,int param_4,int param_5,undefined2 param_6)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (param_3 - param_1) + 1;
  for (; param_2 <= param_4; param_2 = param_2 + 1) {
    uVar2 = _VPTR(param_2,param_1);
    _SCREENIO(iVar1,param_5,param_6,uVar2);
    param_5 = param_5 + iVar1 * 2;
  }
  return 1;
}


// ==== 1000:2b90 int86

void __cdecl16far
int86(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5
     )

{
  undefined1 local_a [8];
  
  segread(local_a);
  int86x(param_1,param_2,param_3,param_4,param_5,local_a);
  return;
}


// ==== 1000:2bc1 int86x

undefined2 __cdecl16far
int86x(byte param_1,undefined4 param_2,undefined2 *param_3,undefined2 *param_4)

{
  uint *puVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  char cVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  int iVar9;
  undefined2 *puVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  undefined2 uVar13;
  byte bVar14;
  byte bVar15;
  byte in_AF;
  byte bVar16;
  byte bVar17;
  byte in_TF;
  byte in_IF;
  byte bVar18;
  byte in_NT;
  undefined4 uVar19;
  undefined1 local_10;
  undefined1 local_f;
  byte local_e;
  undefined3 local_d;
  code *local_a;
  undefined2 local_8;
  code *local_6;
  
  local_6 = (code *)&local_10;
  local_10 = (code)0x55;
  local_f = 0xcd;
  local_e = param_1;
  local_d = CONCAT12(local_d._2_1_,0xcb5d);
  bVar14 = param_1 < 0x25;
  bVar18 = SBORROW1(param_1,'%');
  cVar5 = param_1 - 0x25;
  bVar17 = cVar5 < '\0';
  bVar16 = cVar5 == '\0';
  bVar15 = (POPCOUNT(cVar5) & 1U) == 0;
  if (!(bool)bVar14) {
    bVar14 = param_1 < 0x26;
    bVar18 = SBORROW1(param_1,'&');
    cVar5 = param_1 - 0x26;
    bVar17 = cVar5 < '\0';
    bVar16 = cVar5 == '\0';
    bVar15 = (POPCOUNT(cVar5) & 1U) == 0;
    if ((bool)bVar14 || (bool)bVar16) {
      local_d = 0x68f36;
      local_8 = 0xcb5d;
      local_a = local_6;
    }
  }
  uVar11 = (undefined2)((ulong)param_4 >> 0x10);
  uVar13 = *param_4;
  uVar3 = ((undefined2 *)param_4)[3];
  uVar12 = (undefined2)((ulong)param_2 >> 0x10);
  iVar9 = (int)param_2;
  uVar8 = *(undefined2 *)(iVar9 + 2);
  uVar7 = *(undefined2 *)(iVar9 + 4);
  uVar4 = *(undefined2 *)(iVar9 + 10);
  uVar12 = *(undefined2 *)(iVar9 + 8);
  uVar19 = (*local_6)(0x1000,0x2729);
  uVar6 = (undefined2)uVar19;
  *param_4 = uVar13;
  ((undefined2 *)param_4)[3] = uVar3;
  uVar13 = (undefined2)((ulong)param_3 >> 0x10);
  puVar10 = (undefined2 *)param_3;
  puVar10[4] = uVar12;
  puVar10[7] = (uint)(in_NT & 1) * 0x4000 | (uint)(bVar18 & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
               (uint)(in_TF & 1) * 0x100 | (uint)(bVar17 & 1) * 0x80 | (uint)(bVar16 & 1) * 0x40 |
               (uint)(in_AF & 1) * 0x10 | (uint)(bVar15 & 1) * 4 | (uint)(bVar14 & 1);
  puVar10[6] = (uint)(in_NT & 1) * 0x4000 | (uint)(bVar18 & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
               (uint)(in_TF & 1) * 0x100 | (uint)(bVar17 & 1) * 0x80 | (uint)(bVar16 & 1) * 0x40 |
               (uint)(in_AF & 1) * 0x10 | (uint)(bVar15 & 1) * 4 | (uint)(bVar14 & 1);
  puVar1 = puVar10 + 6;
  *puVar1 = *puVar1 & 1;
  uVar2 = *puVar1;
  puVar10[5] = uVar4;
  puVar10[3] = (int)((ulong)uVar19 >> 0x10);
  puVar10[2] = uVar7;
  puVar10[1] = uVar8;
  *param_3 = uVar6;
  if (uVar2 != 0) {
    _IOERROR(uVar6);
  }
  return uVar6;
}


// ==== 1000:2c5a intdos

void __cdecl16far
intdos(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  undefined1 local_a [8];
  
  segread(local_a);
  intdosx(param_1,param_2,param_3,param_4,local_a);
  return;
}


// ==== 1000:2c88 intdosx

undefined2 __cdecl16far
intdosx(undefined4 param_1,undefined2 param_2,undefined2 param_3,undefined2 *param_4)

{
  uint *puVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  code *pcVar5;
  undefined2 *puVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  int iVar10;
  undefined2 *puVar11;
  int unaff_DI;
  undefined2 unaff_SS;
  undefined2 uVar12;
  undefined2 uVar13;
  byte in_CF;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_IF;
  byte in_OF;
  byte in_NT;
  undefined4 uVar14;
  
  uVar13 = *param_4;
  uVar3 = ((undefined2 *)param_4)[3];
  uVar12 = (undefined2)((ulong)param_1 >> 0x10);
  iVar10 = (int)param_1;
  uVar9 = *(undefined2 *)(iVar10 + 2);
  uVar8 = *(undefined2 *)(iVar10 + 4);
  uVar4 = *(undefined2 *)(iVar10 + 10);
  uVar12 = *(undefined2 *)(iVar10 + 8);
  pcVar5 = (code *)swi(0x21);
  uVar14 = (*pcVar5)(0x2729);
  uVar7 = (undefined2)uVar14;
  puVar6 = (undefined2 *)*(undefined4 *)(unaff_DI + 0xe);
  *puVar6 = uVar13;
  ((undefined2 *)puVar6)[3] = uVar3;
  puVar6 = (undefined2 *)*(undefined4 *)(unaff_DI + 10);
  uVar13 = (undefined2)((ulong)puVar6 >> 0x10);
  puVar11 = (undefined2 *)puVar6;
  puVar11[4] = uVar12;
  puVar11[7] = (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
               (uint)(in_TF & 1) * 0x100 | (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 |
               (uint)(in_AF & 1) * 0x10 | (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1);
  puVar11[6] = (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
               (uint)(in_TF & 1) * 0x100 | (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 |
               (uint)(in_AF & 1) * 0x10 | (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1);
  puVar1 = puVar11 + 6;
  *puVar1 = *puVar1 & 1;
  uVar2 = *puVar1;
  puVar11[5] = uVar4;
  puVar11[3] = (int)((ulong)uVar14 >> 0x10);
  puVar11[2] = uVar8;
  puVar11[1] = uVar9;
  *puVar6 = uVar7;
  if (uVar2 != 0) {
    _IOERROR(uVar7);
  }
  return uVar7;
}


// ==== 1000:2ce8 ioctl

int __cdecl16far ioctl(int __fd,ulong __request,...)

{
  code *pcVar1;
  int iVar2;
  undefined1 in_CF;
  undefined4 uVar3;
  int in_stack_00000006;
  
  pcVar1 = (code *)swi(0x21);
  uVar3 = (*pcVar1)();
  iVar2 = (int)uVar3;
  if ((bool)in_CF) {
    iVar2 = _IOERROR();
  }
  else if (in_stack_00000006 == 0) {
    iVar2 = (int)((ulong)uVar3 >> 0x10);
  }
  return iVar2;
}


// ==== 1000:2d11 kbhit

int __cdecl16far kbhit(void)

{
  code *pcVar1;
  char cVar2;
  int iVar3;
  
  if (cRam0002ff2e == '\0') {
    pcVar1 = (code *)swi(0x21);
    cVar2 = (*pcVar1)();
    iVar3 = (int)cVar2;
  }
  else {
    iVar3 = 1;
  }
  return iVar3;
}


// ==== 1000:2d23 movetext

undefined2 __cdecl16far
movetext(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int local_6;
  int local_4;
  
  iVar1 = _VALIDATEXY(param_4,param_3,param_2,param_1);
  if ((iVar1 == 0) ||
     (iVar1 = _VALIDATEXY(param_6 + (param_4 - param_2),param_5 + (param_3 - param_1),param_6,
                          param_5), iVar1 == 0)) {
    return 0;
  }
  local_4 = param_4;
  local_6 = 1;
  iVar1 = param_2;
  if (param_2 < param_6) {
    local_4 = param_2;
    local_6 = -1;
    iVar1 = param_4;
  }
  for (; local_4 + local_6 != iVar1; iVar1 = iVar1 + local_6) {
    uVar2 = _VPTR(param_6 + (iVar1 - param_2),param_5);
    uVar3 = _VPTR(iVar1,param_1);
    _SCREENIO((param_3 - param_1) + 1,uVar3,uVar2);
  }
  return 1;
}


// ==== 1000:2dc0 putch

void __cdecl16far putch(undefined1 param_1)

{
  undefined2 unaff_SS;
  
  _CPUTN(0,0,1,&param_1,unaff_SS);
  return;
}


// ==== 1000:2dd5 _REALCVT

void _REALCVT(void)

{
                    /* WARNING: Could not recover jumptable at 0x00012dd5. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*pcRam0002ff7a)();
  return;
}


// ==== 1000:2dd9 FUN_1000_2dd9

undefined2 FUN_1000_2dd9(uint param_1)

{
  char cVar1;
  
  cVar1 = (char)((param_1 >> 1) / (uint)bRam0002fee6);
  return CONCAT11(cVar1,(char)(param_1 >> 1) - cVar1 * bRam0002fee6);
}


// ==== 1000:2e11 FUN_1000_2e11

void FUN_1000_2e11(int *param_1,int *param_2)

{
  byte bVar1;
  int extraout_DX;
  char cVar3;
  int iVar2;
  
  iVar2 = *param_2;
  if (iVar2 != *param_1) {
    _VideoInt();
    *param_1 = extraout_DX;
    iVar2 = extraout_DX;
  }
  cVar3 = (char)((uint)iVar2 >> 8);
  bVar1 = (char)iVar2 + 1;
  iVar2 = CONCAT11(cVar3,bVar1);
  if (bRam0002fee6 <= bVar1) {
    iVar2 = (uint)(byte)(cVar3 + 1) << 8;
  }
  *param_2 = iVar2;
  return;
}


// ==== 1000:2e45 FUN_1000_2e45

void FUN_1000_2e45(int param_1,undefined2 *param_2,undefined2 *param_3)

{
  undefined2 uVar1;
  undefined2 unaff_SS;
  bool bVar2;
  bool bVar3;
  undefined2 local_8;
  undefined2 local_6;
  undefined2 local_4;
  
  local_8 = _wherexy();
  bVar2 = param_3._2_2_ == iRam0002feeb;
  if (bVar2) {
    local_4 = FUN_1000_2dd9((undefined2 *)param_3,param_3._2_2_);
  }
  bVar3 = param_2._2_2_ == iRam0002feeb;
  if (bVar3) {
    local_6 = FUN_1000_2dd9((undefined2 *)param_2,param_2._2_2_);
  }
  while (param_1 != 0) {
    if (bVar3) {
      FUN_1000_2e11(&local_8,unaff_SS,&local_6,unaff_SS);
      uVar1 = _VideoInt();
    }
    else {
      uVar1 = *param_2;
      param_2 = (undefined2 *)CONCAT22(param_2._2_2_,(undefined2 *)param_2 + 1);
    }
    if (bVar2) {
      FUN_1000_2e11(&local_8,unaff_SS,&local_4,unaff_SS);
      _VideoInt();
      param_1 = param_1 + -1;
    }
    else {
      *param_3 = uVar1;
      param_3 = (undefined2 *)CONCAT22(param_3._2_2_,(undefined2 *)param_3 + 1);
      param_1 = param_1 + -1;
    }
  }
  _VideoInt();
  return;
}


// ==== 1000:2f0f _SCREENIO

void _SCREENIO(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
              undefined2 param_5)

{
  if ((cRam0002fee7 == '\0') && (iRam0002feed != 0)) {
    _VRAM(param_1,param_2,param_3,param_4,param_5);
  }
  else {
    FUN_1000_2e45(param_1,param_2,param_3,param_4,param_5);
  }
  return;
}


// ==== 1000:2f4b _VALIDATEXY

undefined2 _VALIDATEXY(uint param_1,uint param_2,uint param_3,uint param_4)

{
  undefined2 uVar1;
  
  if ((((bRam0002fee6 < param_4) || (bRam0002fee6 < param_2)) || ((int)param_2 < (int)param_4)) ||
     (((bRam0002fee5 < param_3 || (bRam0002fee5 < param_1)) || ((int)param_1 < (int)param_3)))) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}


// ==== 1000:2f8e FUN_1000_2f8e

void FUN_1000_2f8e(int param_1,int param_2,undefined2 *param_3)

{
  undefined2 uVar1;
  
  uVar1 = CONCAT11(FUN_2729_8c4d,0x20);
  for (; param_2 <= param_1; param_2 = param_2 + 1) {
    *param_3 = uVar1;
    param_3 = (undefined2 *)CONCAT22(param_3._2_2_,(undefined2 *)param_3 + 1);
  }
  return;
}


// ==== 1000:2fb0 _SCROLL

void _SCROLL(char param_1,char param_2,char param_3,char param_4,char param_5,char param_6)

{
  byte bVar1;
  byte bVar2;
  undefined2 unaff_SS;
  undefined1 local_a2 [160];
  
  if (((cRam0002fee7 == '\0') && (iRam0002feed != 0)) && (param_1 == '\x01')) {
    param_5 = param_5 + '\x01';
    bVar1 = param_4 + 1;
    param_3 = param_3 + '\x01';
    bVar2 = param_2 + 1;
    if (param_6 == '\x06') {
      movetext(param_5,bVar1 + 1,param_3,bVar2,param_5,bVar1);
      gettext(param_5,bVar2,param_5,bVar2,local_a2);
      FUN_1000_2f8e(param_3,param_5,local_a2,unaff_SS);
    }
    else {
      movetext(param_5,bVar1,param_3,bVar2 - 1,param_5,bVar1 + 1);
      gettext(param_5,bVar1,param_5,bVar1,local_a2);
      FUN_1000_2f8e(param_3,param_5,local_a2,unaff_SS);
      bVar2 = bVar1;
    }
    puttext(param_5,bVar2,param_3,bVar2,local_a2);
  }
  else {
    _VideoInt();
  }
  return;
}


// ==== 1000:311c setblock

undefined2 __cdecl16far setblock(undefined2 param_1,undefined2 param_2)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)();
  if ((bool)in_CF) {
    _IOERROR(uVar2);
  }
  else {
    param_2 = 0xffff;
  }
  return param_2;
}


// ==== 1000:3190 _wherexy

undefined2 __cdecl16near _wherexy(void)

{
  undefined2 extraout_DX;
  
  _VideoInt();
  return extraout_DX;
}


// ==== 1000:31bc atol

long * __cdecl16far atol(long *__return_storage_ptr__,char *__nptr)

{
  ulong uVar1;
  bool bVar2;
  long *plVar3;
  uint uVar4;
  byte bVar5;
  
  plVar3 = (long *)0x0;
  do {
    bVar5 = *(byte *)__return_storage_ptr__;
    __return_storage_ptr__ = (long *)((int)__return_storage_ptr__ + 1);
  } while ((*(byte *)(bVar5 + 0x88a7) & 1) != 0);
  bVar2 = false;
  if (bVar5 != 0x2b) {
    if (bVar5 != 0x2d) goto LAB_1000_31ed;
    bVar2 = true;
  }
  do {
    bVar5 = *(byte *)__return_storage_ptr__;
    __return_storage_ptr__ = (long *)((int)__return_storage_ptr__ + 1);
LAB_1000_31ed:
    if ((0x39 < bVar5) || (bVar5 < 0x30)) goto LAB_1000_3221;
    uVar1 = ZEXT24(plVar3);
    uVar4 = (uint)(uVar1 * 10);
    plVar3 = (long *)(uVar4 + (byte)(bVar5 - 0x30));
  } while ((char)((char)(uVar1 * 10 >> 0x10) + CARRY2(uVar4,(uint)(byte)(bVar5 - 0x30))) == '\0');
  while( true ) {
    bVar5 = *(byte *)__return_storage_ptr__;
    __return_storage_ptr__ = (long *)((int)__return_storage_ptr__ + 1);
    if ((0x39 < bVar5) || (bVar5 < 0x30)) break;
    plVar3 = (long *)((int)plVar3 * 10 + (uint)(byte)(bVar5 - 0x30));
  }
LAB_1000_3221:
  if (bVar2) {
    plVar3 = (long *)-(int)plVar3;
  }
  return plVar3;
}


// ==== 1000:3231 atoi

int __cdecl16far atoi(char *__nptr)

{
  long *plVar1;
  char *in_stack_00000006;
  
  plVar1 = atol((long *)__nptr,in_stack_00000006);
  return (int)plVar1;
}


// ==== 1000:3242 _chmod

int __cdecl16far _chmod(char *__file,__mode_t __mode)

{
  code *pcVar1;
  undefined1 in_CF;
  int in_stack_0000000a;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if ((bool)in_CF) {
    in_stack_0000000a = _IOERROR();
  }
  return in_stack_0000000a;
}


// ==== 1000:325f close

int __cdecl16far close(int __fd)

{
  int iVar1;
  
  if ((uint)__fd < _nfile) {
    *(undefined2 *)((undefined *)&_openfd + __fd * 2) = 0;
    iVar1 = _close(__fd);
  }
  else {
    iVar1 = _IOERROR(6);
  }
  return iVar1;
}


// ==== 1000:3287 _close

undefined2 __cdecl16far _close(int param_1)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if ((bool)in_CF) {
    uVar2 = _IOERROR();
  }
  else {
    *(undefined2 *)((undefined *)&_openfd + param_1 * 2) = 0;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1000:32a5 eof

/* WARNING: Removing unreachable block (ram,0x00013309) */

undefined2 __cdecl16far eof(uint param_1)

{
  code *pcVar1;
  bool bVar2;
  ulong uVar3;
  undefined4 uVar4;
  ulong uVar5;
  undefined2 uVar6;
  
  if (param_1 < _nfile) {
    bVar2 = false;
    if ((*(uint *)((undefined *)&_openfd + param_1 * 2) & 0x200) != 0) {
      return 1;
    }
    pcVar1 = (code *)swi(0x21);
    uVar3 = (*pcVar1)();
    uVar6 = (undefined2)uVar3;
    if (!bVar2) {
      if ((uVar3 & 0x800000) != 0) {
        return 0;
      }
      bVar2 = false;
      pcVar1 = (code *)swi(0x21);
      uVar4 = (*pcVar1)();
      uVar6 = (undefined2)uVar4;
      if (!bVar2) {
        bVar2 = false;
        pcVar1 = (code *)swi(0x21);
        uVar3 = (*pcVar1)((int)((ulong)uVar4 >> 0x10));
        uVar6 = (undefined2)uVar3;
        if (!bVar2) {
          pcVar1 = (code *)swi(0x21);
          uVar5 = (*pcVar1)();
          uVar6 = (undefined2)uVar5;
          if (!bVar2) {
            if (uVar5 < uVar3) {
              return 0;
            }
            return 1;
          }
        }
      }
    }
  }
  else {
    uVar6 = 6;
  }
  uVar6 = _IOERROR(uVar6);
  return uVar6;
}


// ==== 1000:331c fclose

int __cdecl16far fclose(FILE *__stream)

{
  int iVar1;
  char *__name;
  int iVar2;
  undefined2 in_stack_00000006;
  
  iVar2 = -1;
  if ((FILE *)__stream->_IO_save_base == __stream) {
    if (__stream->_IO_read_base != (char *)0x0) {
      if ((___stream->_flags < 0) && (iVar1 = fflush(__stream), iVar1 != 0)) {
        return -1;
      }
      if (((uint)__stream->_IO_read_ptr & 4) != 0) {
        farfree(__stream->_IO_write_base);
      }
    }
    if (-1 < *(char *)&__stream->_IO_read_end) {
      iVar2 = close((int)*(char *)&__stream->_IO_read_end);
    }
    __stream->_IO_read_ptr = (char *)0x0;
    __stream->_IO_read_base = (char *)0x0;
    ___stream->_flags = 0;
    *(undefined1 *)&__stream->_IO_read_end = 0xff;
    if (__stream->_IO_buf_end != (char *)0x0) {
      __name = (char *)_MKNAME(__stream->_IO_buf_end,0,0,0,0);
      unlink(__name);
      __stream->_IO_buf_end = (char *)0x0;
    }
  }
  return iVar2;
}


// ==== 1000:33c7 fflush

int __cdecl16far fflush(FILE *__stream)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *in_stack_00000006;
  
  if (__stream == (FILE *)0x0 && in_stack_00000006 == (char *)0x0) {
    flushall();
  }
  else {
    if ((FILE *)__stream->_IO_save_base != __stream) {
      return -1;
    }
    if (___stream->_flags < 0) {
      pcVar2 = __stream->_IO_read_base + ___stream->_flags + 1;
      ___stream->_flags = ___stream->_flags - (int)pcVar2;
      pcVar3 = __stream->_IO_write_ptr;
      pcVar1 = __stream->_IO_write_base;
      __stream->_IO_buf_base = pcVar3;
      __stream->_IO_write_end = pcVar1;
      pcVar3 = (char *)__write((int)*(char *)&__stream->_IO_read_end,pcVar1,pcVar3,pcVar2);
      if ((pcVar3 != pcVar2) && (((uint)__stream->_IO_read_ptr & 0x200) == 0)) {
        __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 0x10);
        return -1;
      }
    }
    else if ((((uint)__stream->_IO_read_ptr & 8) != 0) ||
            ((__stream->_IO_buf_base == in_stack_00000006 &&
             (__stream->_IO_write_end == (char *)((int)&__stream->_IO_read_end + 1))))) {
      ___stream->_flags = 0;
      if ((__stream->_IO_buf_base == in_stack_00000006) &&
         (__stream->_IO_write_end == (char *)((int)&__stream->_IO_read_end + 1))) {
        pcVar3 = __stream->_IO_write_base;
        __stream->_IO_buf_base = __stream->_IO_write_ptr;
        __stream->_IO_write_end = pcVar3;
      }
    }
  }
  return 0;
}


// ==== 1000:3494 filelength

undefined2 __cdecl16far filelength(void)

{
  code *pcVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  bool bVar4;
  undefined4 uVar5;
  
  bVar4 = false;
  pcVar1 = (code *)swi(0x21);
  uVar5 = (*pcVar1)();
  uVar3 = (int)uVar5;
  if (!bVar4) {
    bVar4 = false;
    pcVar1 = (code *)swi(0x21);
    uVar2 = (*pcVar1)((int)((ulong)uVar5 >> 0x10));
    uVar3 = uVar2;
    if (!bVar4) {
      pcVar1 = (code *)swi(0x21);
      uVar3 = (*pcVar1)();
      if (!bVar4) {
        return uVar2;
      }
    }
  }
  uVar3 = _IOERROR(uVar3);
  return uVar3;
}


// ==== 1000:34d5 flushall

int __cdecl16far flushall(void)

{
  int iVar1;
  int iVar2;
  FILE *local_6;
  
  iVar2 = 0;
  local_6 = (FILE *)(FILE *)&_streams;
  iVar1 = _nfile;
  while (iVar1 != 0) {
    if (((uint)local_6->_IO_read_ptr & 3) != 0) {
      fflush(local_6);
      iVar2 = iVar2 + 1;
    }
    local_6 = (FILE *)&local_6->_IO_backup_base;
    iVar1 = iVar1 + -1;
  }
  return iVar2;
}


// ==== 1000:3517 FUN_1000_3517

uint FUN_1000_3517(undefined2 *param_1,uint *param_2,char *param_3)

{
  char *pcVar1;
  char *pcVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  undefined2 uVar6;
  
  pcVar2 = param_3;
  uVar6 = 0;
  pcVar1 = (char *)param_3;
  param_3 = (char *)CONCAT22(param_3._2_2_,(char *)param_3 + 1);
  cVar3 = *pcVar2;
  if (cVar3 == 'r') {
    uVar4 = 1;
    uVar5 = 1;
  }
  else {
    if (cVar3 == 'w') {
      uVar4 = 0x302;
    }
    else {
      if (cVar3 != 'a') {
        return 0;
      }
      uVar4 = 0x902;
    }
    uVar6 = 0x80;
    uVar5 = 2;
  }
  cVar3 = *param_3;
  param_3 = (char *)CONCAT22(param_3._2_2_,pcVar1 + 2);
  if ((cVar3 == '+') || ((*param_3 == '+' && ((cVar3 == 't' || (cVar3 == 'b')))))) {
    if (cVar3 == '+') {
      cVar3 = *param_3;
    }
    uVar4 = uVar4 & 0xfffc | 4;
    uVar6 = 0x180;
    uVar5 = 3;
  }
  if (cVar3 == 't') {
    uVar4 = uVar4 | 0x4000;
  }
  else {
    if (cVar3 == 'b') {
      uVar4 = uVar4 | 0x8000;
    }
    else {
      uVar4 = uVar4 | _fmode & 0xc000;
      if ((_fmode & 0x8000) == 0) goto LAB_1000_35b3;
    }
    uVar5 = uVar5 | 0x40;
  }
LAB_1000_35b3:
  DAT_2729_89ae = 0x1000;
  _exitfopen = 0x4bb2;
  *param_2 = uVar4;
  *param_1 = uVar6;
  return uVar5;
}


// ==== 1000:35d3 _OPENFP

FILE * _OPENFP(uint param_1,undefined2 param_2,undefined2 param_3,char *param_4,int param_5,
              FILE *param_6)

{
  char *pcVar1;
  int iVar2;
  FILE *__stream;
  char *__buf;
  undefined2 unaff_SS;
  undefined1 local_6 [2];
  uint local_4;
  
  pcVar1 = (char *)FUN_1000_3517(local_6,unaff_SS,&local_4,unaff_SS,param_2,param_3);
  __buf = (char *)((ulong)param_6 >> 0x10);
  __stream = (FILE *)param_6;
  __stream->_IO_read_ptr = pcVar1;
  if (pcVar1 == (char *)0x0) {
LAB_1000_3621:
    *(undefined1 *)&__stream->_IO_read_end = 0xff;
    __stream->_IO_read_ptr = (char *)0x0;
  }
  else {
    if (*(char *)&__stream->_IO_read_end < '\0') {
      iVar2 = open(param_4,param_5,local_4 | param_1);
      *(char *)&__stream->_IO_read_end = (char)iVar2;
      if ((char)iVar2 < '\0') goto LAB_1000_3621;
    }
    iVar2 = isatty((int)*(char *)&__stream->_IO_read_end);
    if (iVar2 != 0) {
      __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 0x200);
    }
    iVar2 = setvbuf(__stream,__buf,0,
                    CONCAT22(0x200,(uint)(((uint)__stream->_IO_read_ptr & 0x200) != 0)));
    if (iVar2 == 0) {
      __stream->_IO_buf_end = (char *)0x0;
      goto LAB_1000_369c;
    }
    fclose(__stream);
  }
  __buf = (char *)0x0;
  __stream = (FILE *)0x0;
LAB_1000_369c:
  return (FILE *)CONCAT22(__buf,__stream);
}


// ==== 1000:36a2 _GETFP

undefined * __cdecl16near _GETFP(void)

{
  undefined *puVar1;
  bool bVar2;
  undefined *local_6;
  undefined2 uStack_4;
  
  local_6 = (undefined *)&_streams;
  uStack_4 = 0x2729;
  do {
    if ((char)local_6[4] < '\0') break;
    puVar1 = local_6 + 0x14;
    bVar2 = local_6 < (undefined *)&_streams + _nfile * 0x14;
    local_6 = puVar1;
  } while (bVar2);
  if (-1 < (char)local_6[4]) {
    uStack_4 = 0;
    local_6 = (undefined *)0x0;
  }
  return (undefined *)CONCAT22(uStack_4,local_6);
}


// ==== 1000:36ec fopen

FILE * __cdecl16far fopen(char *__filename,char *__modes)

{
  FILE *pFVar1;
  long lVar2;
  undefined2 in_stack_00000008;
  undefined2 in_stack_0000000a;
  
  lVar2 = _GETFP();
  if (lVar2 == 0) {
    pFVar1 = (FILE *)0x0;
  }
  else {
    pFVar1 = (FILE *)_OPENFP(0,in_stack_00000008,in_stack_0000000a,__filename,__modes,lVar2);
  }
  return pFVar1;
}


// ==== 1000:3721 fprintf

int __cdecl16far fprintf(FILE *__stream,char *__format,...)

{
  int iVar1;
  undefined2 in_stack_00000008;
  undefined2 in_stack_0000000a;
  undefined1 uStack000c;
  
  iVar1 = _VPRINTER(&uStack000c,in_stack_00000008,in_stack_0000000a,__stream,__format,0x3ee4);
  return iVar1;
}


// ==== 1000:373d FUN_1000_373d

int FUN_1000_373d(uint *param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  undefined2 uVar8;
  undefined4 local_6;
  
  uVar8 = (undefined2)((ulong)param_1 >> 0x10);
  puVar6 = (uint *)param_1;
  if ((int)*param_1 < 0) {
    iVar2 = puVar6[3] + *param_1 + 1;
  }
  else {
    uVar5 = (int)*param_1 >> 0xf;
    iVar2 = (*param_1 ^ uVar5) - uVar5;
  }
  iVar7 = iVar2;
  if ((puVar6[1] & 0x40) == 0) {
    local_6 = (char *)CONCAT22(puVar6[7],(char *)puVar6[6]);
    iVar3 = iVar2;
    if ((int)*param_1 < 0) {
      while (iVar3 = iVar2 + -1, iVar2 != 0) {
        local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + -1);
        iVar2 = iVar3;
        if (*local_6 == '\n') {
          iVar7 = iVar7 + 1;
        }
      }
    }
    else {
      while (pcVar1 = local_6, iVar4 = iVar3 + -1, iVar7 = iVar2, iVar3 != 0) {
        local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
        iVar3 = iVar4;
        if (*pcVar1 == '\n') {
          iVar2 = iVar2 + 1;
        }
      }
    }
  }
  return iVar7;
}


// ==== 1000:37bf fseek

int __cdecl16far fseek(FILE *__stream,long __off,int __whence)

{
  int iVar1;
  __off_t *p_Var2;
  char *pcVar3;
  int unaff_SI;
  undefined2 in_stack_00000006;
  
  iVar1 = fflush(__stream);
  if (iVar1 == 0) {
    if ((__whence == 1) && (0 < ___stream->_flags)) {
      iVar1 = FUN_1000_373d(__stream,in_stack_00000006);
      __off = __off - iVar1;
    }
    __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr & 0xfe5f);
    ___stream->_flags = 0;
    pcVar3 = __stream->_IO_write_base;
    __stream->_IO_buf_base = __stream->_IO_write_ptr;
    __stream->_IO_write_end = pcVar3;
    p_Var2 = lseek((__off_t *)(int)*(char *)&__stream->_IO_read_end,(int)__off,
                   CONCAT22(__whence,__off._2_2_),unaff_SI);
    if ((pcVar3 == (char *)&DAT_3000_728f) && (p_Var2 == (__off_t *)&DAT_3000_728f)) {
      iVar1 = -1;
    }
    else {
      iVar1 = 0;
    }
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}


// ==== 1000:383f ftell

long * __cdecl16far ftell(long *__return_storage_ptr__,FILE *__stream)

{
  int iVar1;
  int in_DX;
  long *local_6;
  
  local_6 = (long *)tell((int)(char)__return_storage_ptr__[1]);
  if ((in_DX != -1) || (local_6 != (long *)&DAT_3000_728f)) {
    if ((int)*___return_storage_ptr__ < 0) {
      iVar1 = FUN_1000_373d(__return_storage_ptr__,__stream);
      local_6 = (long *)((int)local_6 + iVar1);
    }
    else {
      iVar1 = FUN_1000_373d(__return_storage_ptr__,__stream);
      local_6 = (long *)((int)local_6 - iVar1);
    }
  }
  return local_6;
}


// ==== 1000:3897 FUN_1000_3897

void __cdecl16near FUN_1000_3897(void)

{
  int iVar1;
  FILE *local_6;
  
  local_6 = (FILE *)(FILE *)&_streams;
  iVar1 = 0x14;
  while (iVar1 != 0) {
    if (((uint)local_6->_IO_read_ptr & 0x300) == 0x300) {
      fflush(local_6);
    }
    local_6 = (FILE *)&local_6->_IO_backup_base;
    iVar1 = iVar1 + -1;
  }
  return;
}


// ==== 1000:38d5 FUN_1000_38d5

undefined2 FUN_1000_38d5(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined2 uVar5;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  piVar4 = (int *)param_1;
  if ((piVar4[1] & 0x200U) != 0) {
    FUN_1000_3897();
  }
  iVar3 = piVar4[3];
  iVar1 = piVar4[5];
  iVar2 = piVar4[4];
  piVar4[7] = iVar1;
  piVar4[6] = iVar2;
  iVar3 = __read((int)(char)piVar4[2],iVar2,iVar1,iVar3);
  *param_1 = iVar3;
  if (iVar3 < 1) {
    if (*param_1 == 0) {
      piVar4[1] = piVar4[1] & 0xfe7fU | 0x20;
    }
    else {
      *param_1 = 0;
      piVar4[1] = piVar4[1] | 0x10;
    }
    uVar5 = 0xffff;
  }
  else {
    piVar4[1] = piVar4[1] & 0xffdf;
    uVar5 = 0;
  }
  return uVar5;
}


// ==== 1000:394d _fgetc

void __cdecl16far _fgetc(FILE *param_1)

{
  param_1->_flags = param_1->_flags + 1;
  fgetc((FILE *)param_1);
  return;
}


// ==== 1000:3965 fgetc

int __cdecl16far fgetc(FILE *__stream)

{
  char *pcVar1;
  byte *pbVar2;
  byte bVar3;
  int iVar4;
  int in_stack_00000006;
  
  if (__stream == (FILE *)0x0 && in_stack_00000006 == 0) {
    return -1;
  }
  if (___stream->_flags < 1) {
    if (((___stream->_flags < 0) || (((uint)__stream->_IO_read_ptr & 0x110) != 0)) ||
       (((uint)__stream->_IO_read_ptr & 1) == 0)) {
LAB_1000_3a12:
      __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 0x10);
      return -1;
    }
    __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 0x80);
    if (__stream->_IO_read_base == (char *)0x0) {
      do {
        if (((uint)__stream->_IO_read_ptr & 0x200) != 0) {
          FUN_1000_3897();
        }
        iVar4 = __read((int)*(char *)&__stream->_IO_read_end,(undefined1 *)&DAT_2ffc_0098,0x2729,1);
        if (iVar4 == 0) {
          iVar4 = eof((int)*(char *)&__stream->_IO_read_end);
          if (iVar4 == 1) {
            __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr & 0xfe7f | 0x20);
            return -1;
          }
          goto LAB_1000_3a12;
        }
      } while ((DAT_2ffc_0098 == 0xd) && (((uint)__stream->_IO_read_ptr & 0x40) == 0));
      __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr & 0xffdf);
      bVar3 = DAT_2ffc_0098;
      goto LAB_1000_3a4e;
    }
    iVar4 = FUN_1000_38d5(__stream,in_stack_00000006);
    if (iVar4 != 0) {
      return -1;
    }
  }
  ___stream->_flags = ___stream->_flags + -1;
  pcVar1 = __stream->_IO_buf_base;
  pbVar2 = (byte *)__stream->_IO_write_end;
  __stream->_IO_write_end = __stream->_IO_write_end + 1;
  bVar3 = *pbVar2;
LAB_1000_3a4e:
  return (uint)bVar3;
}


// ==== 1000:3a5f getenv

char * __cdecl16far getenv(char *__name)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  bool bVar10;
  int in_stack_00000006;
  undefined4 *local_6;
  
  if (in_stack_00000006 != 0 || __name != (char *)0x0) {
    uVar3 = 0xffff;
    pcVar7 = __name;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar1 = pcVar7;
      pcVar7 = pcVar7 + 1;
    } while (*pcVar1 != '\0');
    iVar4 = ~uVar3 - 1;
    if (iVar4 != 0) {
      iVar8 = (int)((ulong)puRam0002ff30 >> 0x10);
      local_6 = (undefined4 *)puRam0002ff30;
      if (iVar8 != 0 || local_6 != (undefined4 *)0x0) {
        while( true ) {
          pcVar1 = (char *)*local_6;
          iVar9 = (int)((ulong)pcVar1 >> 0x10);
          pcVar7 = (char *)pcVar1;
          if ((iVar9 == 0 && pcVar7 == (char *)0x0) || (*pcVar1 == '\0')) break;
          if ((*___name == *pcVar1) && (pcVar7[iVar4] == '=')) {
            bVar10 = true;
            iVar5 = iVar4;
            pcVar6 = __name;
            do {
              if (iVar5 == 0) break;
              iVar5 = iVar5 + -1;
              pcVar2 = pcVar7;
              pcVar7 = pcVar7 + 1;
              pcVar1 = pcVar6;
              pcVar6 = pcVar6 + 1;
              bVar10 = *pcVar1 == *pcVar2;
            } while (bVar10);
            if (bVar10) {
              return pcVar7 + 1;
            }
          }
          local_6 = local_6 + 1;
        }
      }
    }
  }
  return (char *)0x0;
}


// ==== 1000:3acf memcpy

void * __cdecl16far memcpy(void *__dest,void *__src,size_t __n)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined2 uVar6;
  uint in_stack_0000000c;
  
  uVar6 = (undefined2)(__n >> 0x10);
  puVar4 = (undefined2 *)__n;
  puVar5 = __dest;
  for (uVar3 = in_stack_0000000c >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
    puVar2 = puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar2 = *puVar1;
  }
  if ((in_stack_0000000c & 1) != 0) {
    *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
  }
  return __dest;
}


// ==== 1000:3af3 setmem

void __cdecl16far setmem(undefined2 *param_1,uint param_2,undefined1 param_3)

{
  undefined2 *puVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined2 uVar4;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  puVar3 = (undefined2 *)param_1;
  if (((ulong)param_1 & 1) != 0) {
    if (param_2 == 0) {
      return;
    }
    puVar3 = (undefined2 *)((int)puVar3 + 1);
    *(undefined1 *)param_1 = param_3;
    param_2 = param_2 - 1;
  }
  for (uVar2 = param_2 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar1 = CONCAT11(param_3,param_3);
  }
  if ((param_2 & 1) != 0) {
    *(undefined1 *)puVar3 = param_3;
  }
  return;
}


// ==== 1000:3b17 memset

void * __cdecl16far memset(void *__s,int __c,size_t __n)

{
  setmem(__s,__c,__n._2_2_,(undefined1)__n);
  return __s;
}


// ==== 1000:3b36 FUN_1000_3b36

void FUN_1000_3b36(void)

{
  code *pcVar1;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if ((bool)in_CF) {
    _IOERROR();
  }
  return;
}


// ==== 1000:3b51 FUN_1000_3b51

void FUN_1000_3b51(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}


// ==== 1000:3b63 open

int __cdecl16far open(char *__file,int __oflag,...)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined2 unaff_SI;
  uint uVar4;
  undefined2 unaff_DI;
  uint in_stack_00000008;
  uint in_stack_0000000a;
  undefined4 uVar5;
  uint local_4;
  
  uVar5 = CONCAT22(unaff_SI,unaff_DI);
  if ((in_stack_00000008 & 0xc000) == 0) {
    in_stack_00000008 = in_stack_00000008 | _fmode & 0xc000;
  }
  local_4 = _chmod(__file,__oflag);
  if ((in_stack_00000008 & 0x100) != 0) {
    in_stack_0000000a = in_stack_0000000a & _notUmask;
    if ((in_stack_0000000a & 0x180) == 0) {
      _IOERROR();
    }
    if (local_4 == 0xffff) {
      if (_doserrno != 2) {
LAB_1000_3bbf:
        iVar1 = _IOERROR();
        return iVar1;
      }
      local_4 = (uint)((in_stack_0000000a & 0x80) == 0);
      if ((in_stack_00000008 & 0xf0) == 0) {
        iVar1 = FUN_1000_3b36(local_4,__file,__oflag);
        if (iVar1 < 0) {
          return iVar1;
        }
        goto LAB_1000_3c97;
      }
      iVar1 = FUN_1000_3b36(0,__file,__oflag);
      if (iVar1 < 0) {
        return iVar1;
      }
      _close();
    }
    else if ((in_stack_00000008 & 0x400) != 0) goto LAB_1000_3bbf;
  }
  iVar1 = _open(__file);
  if (-1 < iVar1) {
    uVar2 = ioctl(iVar1);
    if ((uVar2 & 0x80) == 0) {
      if ((in_stack_00000008 & 0x200) != 0) {
        FUN_1000_3b51();
      }
    }
    else {
      uVar4 = in_stack_00000008 | 0x2000;
      uVar3 = in_stack_00000008 & 0x8000;
      in_stack_00000008 = uVar4;
      if (uVar3 != 0) {
        ioctl(iVar1,(ulong)(uVar2 & 0xff | 0x20),1,uVar5,uVar2);
      }
    }
    if ((((local_4 & 1) != 0) && ((in_stack_00000008 & 0x100) != 0)) &&
       ((in_stack_00000008 & 0xf0) != 0)) {
      _chmod(__file,__oflag);
    }
  }
LAB_1000_3c97:
  if (-1 < iVar1) {
    if ((in_stack_00000008 & 0x300) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 0x1000;
    }
    if ((local_4 & 1) == 0) {
      uVar3 = 0x100;
    }
    else {
      uVar3 = 0;
    }
    *(uint *)((undefined *)&_openfd + iVar1 * 2) = in_stack_00000008 & 0xf8ff | uVar2 | uVar3;
  }
  return iVar1;
}


// ==== 1000:3cd2 _open

int __cdecl16far _open(undefined2 param_1,undefined2 param_2,uint param_3)

{
  code *pcVar1;
  int iVar2;
  undefined2 unaff_BP;
  bool bVar3;
  
  bVar3 = false;
  pcVar1 = (code *)swi(0x21);
  iVar2 = (*pcVar1)();
  if (bVar3) {
    iVar2 = _IOERROR(iVar2);
  }
  else {
    *(uint *)((undefined *)&_openfd + iVar2 * 2) = param_3 & 0xb8ff | 0x8000;
  }
  return iVar2;
}


// ==== 1000:3d21 _fputc

void __cdecl16far _fputc(char param_1,FILE *param_2)

{
  param_2->_flags = param_2->_flags + -1;
  fputc((int)param_1,(FILE *)param_2);
  return;
}


// ==== 1000:3d3d fputc

/* WARNING: Type propagation algorithm not settling */

int __cdecl16far fputc(int __c,FILE *__stream)

{
  char *pcVar1;
  byte *pbVar2;
  int iVar3;
  ssize_t sVar4;
  int unaff_SI;
  undefined2 in_stack_00000008;
  
  DAT_2ffc_009a = (byte)__c;
  if (___stream->_flags < -1) {
    ___stream->_flags = ___stream->_flags + 1;
    pcVar1 = __stream->_IO_buf_base;
    pbVar2 = (byte *)__stream->_IO_write_end;
    __stream->_IO_write_end = __stream->_IO_write_end + 1;
    *pbVar2 = DAT_2ffc_009a;
    if ((((uint)__stream->_IO_read_ptr & 8) == 0) ||
       ((DAT_2ffc_009a != 10 && (DAT_2ffc_009a != 0xd)))) goto LAB_1000_3ec8;
    iVar3 = fflush(__stream);
joined_r0x00013d96:
    if (iVar3 == 0) {
LAB_1000_3ec8:
      return (uint)DAT_2ffc_009a;
    }
  }
  else {
    if ((((uint)__stream->_IO_read_ptr & 0x90) == 0) && (((uint)__stream->_IO_read_ptr & 2) != 0)) {
      __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 0x100);
      if (__stream->_IO_read_base != (char *)0x0) {
        if ((___stream->_flags != 0) && (iVar3 = fflush(__stream), iVar3 != 0)) {
          return -1;
        }
        ___stream->_flags = -(int)__stream->_IO_read_base;
        pcVar1 = __stream->_IO_buf_base;
        pbVar2 = (byte *)__stream->_IO_write_end;
        __stream->_IO_write_end = __stream->_IO_write_end + 1;
        *pbVar2 = DAT_2ffc_009a;
        if ((((uint)__stream->_IO_read_ptr & 8) == 0) ||
           ((DAT_2ffc_009a != 10 && (DAT_2ffc_009a != 0xd)))) goto LAB_1000_3ec8;
        iVar3 = fflush(__stream);
        goto joined_r0x00013d96;
      }
      if ((*(uint *)((undefined *)&_openfd + *(char *)&__stream->_IO_read_end * 2) & 0x800) != 0) {
        lseek((__off_t *)(int)*(char *)&__stream->_IO_read_end,0,0x20000,unaff_SI);
      }
      if (((((DAT_2ffc_009a != 10) || (((uint)__stream->_IO_read_ptr & 0x40) != 0)) ||
           (sVar4 = _write((int)*(char *)&__stream->_IO_read_end,(void *)0x8ca4,0x12729), sVar4 == 1
           )) && (sVar4 = _write((int)*(char *)&__stream->_IO_read_end,(undefined1 *)&DAT_2ffc_009a,
                                 0x12729), sVar4 == 1)) ||
         (((uint)__stream->_IO_read_ptr & 0x200) != 0)) goto LAB_1000_3ec8;
    }
    __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 0x10);
  }
  return -1;
}


// ==== 1000:3ed0 fputchar

void __cdecl16far fputchar(int param_1)

{
  fputc(param_1,(FILE *)0x89c8);
  return;
}


// ==== 1000:3ee4 _FPUTN

/* WARNING: Type propagation algorithm not settling */

char * _FPUTN(FILE *param_1,char *param_2,byte *param_3)

{
  byte bVar1;
  char *pcVar2;
  byte *pbVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  char *pcVar7;
  FILE *__stream;
  int unaff_DI;
  undefined2 uVar8;
  
  uVar8 = (undefined2)((ulong)param_1 >> 0x10);
  __stream = (FILE *)param_1;
  pcVar7 = param_2;
  if (((uint)__stream->_IO_read_ptr & 8) == 0) {
    if (((uint)__stream->_IO_read_ptr & 0x40) == 0) {
      if (__stream->_IO_read_base != (char *)0x0) {
        do {
          if (pcVar7 == (char *)0x0) {
            return param_2;
          }
          iVar5 = param_1->_flags;
          param_1->_flags = param_1->_flags + 1;
          if (SCARRY2(iVar5,1) == param_1->_flags < 0) {
            uVar6 = _fputc(*param_3,__stream,uVar8);
          }
          else {
            pcVar2 = __stream->_IO_buf_base;
            pbVar3 = (byte *)__stream->_IO_write_end;
            __stream->_IO_write_end = __stream->_IO_write_end + 1;
            bVar1 = *param_3;
            *pbVar3 = bVar1;
            uVar6 = (uint)bVar1;
          }
          param_3 = (byte *)CONCAT22(param_3._2_2_,(byte *)param_3 + 1);
          pcVar7 = pcVar7 + -1;
        } while (uVar6 != 0xffff);
        return (char *)0x0;
      }
      pcVar7 = (char *)__write((int)*(char *)&__stream->_IO_read_end,(byte *)param_3,param_3._2_2_,
                               param_2);
    }
    else if (__stream->_IO_read_base == (char *)0x0) {
      if ((*(uint *)((undefined *)&_openfd + *(char *)&__stream->_IO_read_end * 2) & 0x800) != 0) {
        lseek((__off_t *)(int)*(char *)&__stream->_IO_read_end,0,0x20000,unaff_DI);
      }
      pcVar7 = (char *)_write((int)*(char *)&__stream->_IO_read_end,(byte *)param_3,
                              CONCAT22(param_2,param_3._2_2_));
    }
    else {
      if (param_2 <= __stream->_IO_read_base) {
        if (SCARRY2(param_1->_flags,(int)param_2) == (int)(param_2 + param_1->_flags) < 0) {
          if (param_1->_flags == 0) {
            param_1->_flags = -1 - (int)__stream->_IO_read_base;
          }
          else {
            iVar5 = fflush(__stream);
            if (iVar5 != 0) {
              return (char *)0x0;
            }
          }
        }
        memcpy(__stream->_IO_write_end,__stream->_IO_buf_base,(size_t)param_3);
        param_1->_flags = (int)(param_2 + param_1->_flags);
        __stream->_IO_write_end = __stream->_IO_write_end + (int)param_2;
        return param_2;
      }
      if ((param_1->_flags != 0) && (iVar5 = fflush(__stream), iVar5 != 0)) {
        return (char *)0x0;
      }
      if ((*(uint *)((undefined *)&_openfd + *(char *)&__stream->_IO_read_end * 2) & 0x800) != 0) {
        lseek((__off_t *)(int)*(char *)&__stream->_IO_read_end,0,0x20000,unaff_DI);
      }
      pcVar7 = (char *)_write((int)*(char *)&__stream->_IO_read_end,(byte *)param_3,
                              CONCAT22(param_2,param_3._2_2_));
    }
    if (param_2 <= pcVar7) {
      return param_2;
    }
  }
  else {
    do {
      pbVar4 = param_3;
      if (pcVar7 == (char *)0x0) {
        return param_2;
      }
      param_3 = (byte *)CONCAT22(param_3._2_2_,(byte *)param_3 + 1);
      iVar5 = fputc((int)(char)*pbVar4,__stream);
      pcVar7 = pcVar7 + -1;
    } while (iVar5 != -1);
  }
  return (char *)0x0;
}


// ==== 1000:40e3 __read

int __cdecl16far __read(__off_t *param_1,char *param_2,int param_3)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  ssize_t sVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  undefined2 unaff_SS;
  undefined2 uVar9;
  char local_5;
  ssize_t local_4;
  
  if (param_1 < _nfile) {
    if ((param_3 + 1U < 2) || ((*(uint *)((undefined *)&_openfd + (int)param_1 * 2) & 0x200) != 0))
    {
      iVar4 = 0;
    }
    else {
      do {
        local_4 = _read((int)param_1,(char *)param_2,CONCAT22(param_3,param_2._2_2_));
        if ((local_4 + 1U < 2) ||
           ((*(uint *)((undefined *)&_openfd + (int)param_1 * 2) & 0x4000) == 0)) {
          return local_4;
        }
        sVar5 = local_4;
        pcVar7 = (char *)param_2;
        pcVar3 = (char *)param_2;
        do {
          while( true ) {
            pcVar8 = pcVar3;
            pcVar1 = pcVar7;
            pcVar7 = pcVar7 + 1;
            cVar2 = *pcVar1;
            pcVar6 = (char *)param_2;
            if (cVar2 == '\x1a') {
              lseek(param_1,-sVar5,CONCAT22(1,-(uint)(sVar5 != 0)),(int)(char *)param_2);
              *(uint *)((undefined *)&_openfd + (int)param_1 * 2) =
                   *(uint *)((undefined *)&_openfd + (int)param_1 * 2) | 0x200;
              goto LAB_1000_41ab;
            }
            if (cVar2 == '\r') break;
            *pcVar8 = cVar2;
            sVar5 = sVar5 + -1;
            pcVar3 = pcVar8 + 1;
            if (sVar5 == 0) goto LAB_1000_4181;
          }
          sVar5 = sVar5 + -1;
          pcVar3 = pcVar8;
        } while (sVar5 != 0);
        uVar9 = param_2._2_2_;
        _read((int)param_1,&local_5,CONCAT22(1,unaff_SS));
        *pcVar8 = local_5;
LAB_1000_4181:
        pcVar8 = pcVar8 + 1;
      } while (pcVar8 == pcVar6);
LAB_1000_41ab:
      iVar4 = (int)pcVar8 - (int)pcVar6;
    }
  }
  else {
    iVar4 = _IOERROR(6);
  }
  return iVar4;
}


// ==== 1000:41b4 rewind

void __cdecl16far rewind(FILE *__stream)

{
  int iVar1;
  undefined2 in_stack_00000006;
  
  iVar1 = fseek(__stream,0,0);
  if (iVar1 == 0) {
    __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr & 0xffef);
  }
  return;
}


// ==== 1000:41d8 setvbuf

int __cdecl16far setvbuf(FILE *__stream,char *__buf,int __modes,size_t __n)

{
  int iVar1;
  char *pcVar2;
  undefined2 unaff_DI;
  char *in_stack_0000000a;
  
  if ((((FILE *)__stream->_IO_save_base == __stream) && ((int)__n < 3)) && (__n < 0x80000000)) {
    if ((iRam0002ff38 == 0) && (__stream == (FILE *)0x89c8)) {
      iRam0002ff38 = 1;
    }
    else if ((iRam0002ff36 == 0) && (__stream == (FILE *)(FILE *)&_streams)) {
      iRam0002ff36 = 1;
    }
    if (___stream->_flags != 0) {
      fseek(__stream,0,1);
    }
    if (((uint)__stream->_IO_read_ptr & 4) != 0) {
      farfree(__stream->_IO_write_base);
    }
    __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr & 0xfff3);
    __stream->_IO_read_base = (char *)0x0;
    pcVar2 = (char *)((int)&__stream->_IO_read_end + 1);
    __stream->_IO_write_ptr = __buf;
    __stream->_IO_write_base = pcVar2;
    __stream->_IO_buf_base = __buf;
    __stream->_IO_write_end = pcVar2;
    if (((int)__n != 2) && (__n._2_2_ != (char *)0x0)) {
      DAT_2729_89aa = 0x1000;
      _exitbuf = 0x4bef;
      if (__modes == 0 && in_stack_0000000a == (char *)0x0) {
        __modes = (int)malloc((size_t)CONCAT22(unaff_DI,__n._2_2_));
        if ((void *)__modes == (void *)0x0 && pcVar2 == (char *)0x0) goto LAB_1000_41fa;
        __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 4);
        in_stack_0000000a = pcVar2;
      }
      __stream->_IO_buf_base = in_stack_0000000a;
      __stream->_IO_write_end = (char *)__modes;
      __stream->_IO_write_ptr = in_stack_0000000a;
      __stream->_IO_write_base = (char *)__modes;
      __stream->_IO_read_base = __n._2_2_;
      if ((int)__n == 1) {
        __stream->_IO_read_ptr = (char *)((uint)__stream->_IO_read_ptr | 8);
      }
    }
    iVar1 = 0;
  }
  else {
LAB_1000_41fa:
    iVar1 = -1;
  }
  return iVar1;
}


// ==== 1000:42f3 FUN_1000_42f3

int FUN_1000_42f3(int *param_1,int param_2,undefined2 param_3,undefined2 param_4)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  memcpy((void *)*param_1,(void *)((int *)param_1)[1],CONCAT22(param_4,param_3));
  *param_1 = *param_1 + param_2;
  *(undefined1 *)*param_1 = 0;
  return param_2;
}


// ==== 1000:4333 sprintf

int __cdecl16far sprintf(char *__s,char *__format,...)

{
  int iVar1;
  undefined2 in_stack_00000008;
  undefined2 in_stack_0000000a;
  undefined1 uStack000c;
  
  *___s = '\0';
  iVar1 = _VPRINTER(&uStack000c,in_stack_00000008,in_stack_0000000a,&__s);
  return iVar1;
}


// ==== 1000:4355 vsprintf

int __cdecl16far vsprintf(char *__s,char *__format,__gnuc_va_list __arg)

{
  int iVar1;
  
  *___s = '\0';
  iVar1 = _VPRINTER();
  return iVar1;
}


// ==== 1000:4376 strcat

char * __cdecl16far strcat(char *__dest,char *__src)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  undefined2 uVar9;
  char *in_stack_00000008;
  
  iVar3 = -1;
  pcVar6 = __dest;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (*pcVar1 != '\0');
  uVar9 = (undefined2)((ulong)in_stack_00000008 >> 0x10);
  pcVar7 = (char *)in_stack_00000008;
  uVar4 = 0xffff;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    pcVar1 = pcVar7;
    pcVar7 = pcVar7 + 1;
  } while (*pcVar1 != '\0');
  uVar4 = ~uVar4;
  pcVar7 = pcVar7 + -uVar4;
  pcVar8 = pcVar6 + -1;
  if (((uint)pcVar7 & 1) != 0) {
    pcVar1 = pcVar7;
    pcVar7 = pcVar7 + 1;
    pcVar6[-1] = *pcVar1;
    uVar4 = uVar4 - 1;
    pcVar8 = pcVar6;
  }
  for (uVar5 = uVar4 >> 1; uVar5 != 0; uVar5 = uVar5 - 1) {
    pcVar2 = pcVar8;
    pcVar8 = pcVar8 + 2;
    pcVar1 = pcVar7;
    pcVar7 = pcVar7 + 2;
    *(undefined2 *)pcVar2 = *(undefined2 *)pcVar1;
  }
  if ((uVar4 & 1) != 0) {
    *pcVar8 = *pcVar7;
  }
  return __dest;
}


// ==== 1000:43b5 strcpy

char * __cdecl16far strcpy(char *__dest,char *__src)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  undefined2 uVar6;
  char *in_stack_00000008;
  
  uVar6 = (undefined2)((ulong)in_stack_00000008 >> 0x10);
  pcVar4 = (char *)in_stack_00000008;
  uVar3 = 0xffff;
  pcVar5 = pcVar4;
  do {
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
  } while (*pcVar1 != '\0');
  pcVar5 = __dest;
  for (uVar3 = ~uVar3; uVar3 != 0; uVar3 = uVar3 - 1) {
    pcVar2 = pcVar5;
    pcVar5 = pcVar5 + 1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    *pcVar2 = *pcVar1;
  }
  return __dest;
}


// ==== 1000:43de strlen

size_t * __cdecl16far strlen(size_t *__return_storage_ptr__,char *__s)

{
  size_t *psVar1;
  size_t *psVar2;
  uint uVar3;
  
  psVar2 = (size_t *)0x0;
  if ((__s != (char *)0x0) || (__return_storage_ptr__ != (size_t *)0x0)) {
    uVar3 = 0xffff;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      psVar1 = __return_storage_ptr__;
      __return_storage_ptr__ = (size_t *)((int)__return_storage_ptr__ + 1);
    } while ((char)*psVar1 != '\0');
    psVar2 = (size_t *)(~uVar3 - 1);
  }
  return psVar2;
}


// ==== 1000:43fd strncpy

char * __cdecl16far strncpy(char *__dest,char *__src,size_t __n)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 uVar7;
  int in_stack_0000000c;
  
  uVar7 = (undefined2)(__n >> 0x10);
  pcVar5 = (char *)__n;
  iVar3 = in_stack_0000000c;
  pcVar6 = pcVar5;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (*pcVar1 != '\0');
  pcVar6 = __dest;
  for (iVar4 = in_stack_0000000c - iVar3; iVar4 != 0; iVar4 = iVar4 + -1) {
    pcVar2 = pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    *pcVar2 = *pcVar1;
  }
  for (; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar1 = pcVar6;
    pcVar6 = pcVar6 + 1;
    *pcVar1 = '\0';
  }
  return __dest;
}


// ==== 1000:442e dostounix

char * __cdecl16far dostounix(uint *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  undefined2 uVar6;
  char *local_6;
  
  tzset();
  iVar4 = timezone + -0x5a00;
  uVar1 = *param_1;
  iVar2 = N_LXMUL_();
  iVar3 = N_LXMUL_();
  local_6 = (char *)(iVar4 + iVar2 + iVar3);
  if ((uVar1 - 0x7bc & 3) != 0) {
    local_6 = (char *)s_Thank_you_for_registering__2729_5167 + 0x19 + (int)local_6;
  }
  iVar3 = 0;
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  puVar5 = (uint *)param_1;
  iVar2 = (int)*(char *)((int)puVar5 + 3);
  while (0 < iVar2 + -1) {
    iVar3 = iVar3 + *(char *)(iVar2 + -0x7358);
    iVar2 = iVar2 + -1;
  }
  iVar3 = iVar3 + (char)puVar5[1] + -1;
  if (('\x02' < *(char *)((int)puVar5 + 3)) && ((*param_1 & 3) == 0)) {
    iVar3 = iVar3 + 1;
  }
  uVar6 = (undefined2)((ulong)param_2 >> 0x10);
  if (daylight != 0) {
    _ISDST(*param_1 - 0x7b2,0,iVar3,*(undefined1 *)((int)param_2 + 1));
  }
  iVar2 = N_LXMUL_();
  iVar3 = N_LXMUL_();
  return local_6 + iVar3 + (uint)*(byte *)((int)param_2 + 3) + iVar2;
}


// ==== 1000:4558 unixtodos

/* WARNING: Removing unreachable block (ram,0x000146de) */
/* WARNING: Removing unreachable block (ram,0x00014610) */
/* WARNING: Removing unreachable block (ram,0x00014747) */

void __cdecl16far unixtodos(char *param_1,int param_2,uint *param_3,undefined1 *param_4)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  undefined1 *puVar7;
  undefined2 uVar8;
  undefined4 uVar9;
  long lVar10;
  long lVar11;
  undefined2 uVar12;
  
  tzset();
  iVar4 = (int)param_1 - (int)(timezone + -0x5a00);
  iVar1 = (param_2 -
          (DAT_2729_8cda + 0x12ce + (uint)((char *)s__SOUND_SETUP_2729_59f5 + 10 < timezone))) -
          (uint)(param_1 < timezone + -0x5a00);
  uVar8 = (undefined2)((ulong)param_4 >> 0x10);
  puVar7 = (undefined1 *)param_4;
  puVar7[2] = 0;
  uVar3 = N_LMOD_(iVar4,iVar1,0x3c,0);
  puVar7[3] = uVar3;
  uVar9 = N_LDIV_(iVar4,iVar1,0x3c,0);
  uVar3 = N_LMOD_(uVar9,0x3c,0);
  *param_4 = uVar3;
  uVar9 = N_LDIV_(uVar9,0x3c,0);
  iVar4 = N_LDIV_(uVar9,0x88f8,0);
  *param_3 = iVar4 * 4 + 0x7bc;
  lVar10 = N_LMOD_(uVar9,0x88f8,0);
  if (0x224f < lVar10) {
    iVar4 = (uint)lVar10 + 0xddb0;
    iVar1 = (int)((ulong)lVar10 >> 0x10) - (uint)((uint)lVar10 < 0x2250);
    *param_3 = *param_3 + 1;
    iVar5 = N_LDIV_(iVar4,iVar1,0x2238,0);
    *param_3 = *param_3 + iVar5;
    lVar10 = N_LMOD_(iVar4,iVar1,0x2238,0);
  }
  if (daylight != 0) {
    uVar12 = 0;
    uVar6 = N_LMOD_(lVar10,0x18,0);
    uVar6 = N_LDIV_(lVar10,0x18,0,uVar6);
    iVar4 = _ISDST(*param_3 - 0x7b2,0,uVar6,uVar12);
    if (iVar4 != 0) {
      lVar10 = lVar10 + 1;
    }
  }
  uVar3 = N_LMOD_(lVar10,0x18,0);
  puVar7[1] = uVar3;
  lVar11 = N_LDIV_(lVar10,0x18,0);
  lVar10 = lVar11 + 1;
  uVar8 = (undefined2)((ulong)param_3 >> 0x10);
  if ((*param_3 & 3) == 0) {
    if (lVar10 < 0x3d) {
      if (lVar10 == 0x3c) {
        *(undefined1 *)((int)(uint *)param_3 + 3) = 2;
        *(undefined1 *)((uint *)param_3 + 1) = 0x1d;
        return;
      }
    }
    else {
      lVar10 = CONCAT22((int)((ulong)lVar10 >> 0x10) - (uint)((int)lVar10 == 0),(int)lVar11);
    }
  }
  *(undefined1 *)((int)(uint *)param_3 + 3) = 0;
  for (; (int)*(char *)(*(char *)((int)(uint *)param_3 + 3) + -0x7356) < lVar10;
      lVar10 = lVar10 - (int)cVar2) {
    cVar2 = *(char *)(*(char *)((int)(uint *)param_3 + 3) + -0x7356);
    *(char *)((int)(uint *)param_3 + 3) = *(char *)((int)(uint *)param_3 + 3) + '\x01';
  }
  *(char *)((int)(uint *)param_3 + 3) = *(char *)((int)(uint *)param_3 + 3) + '\x01';
  param_1._0_1_ = (undefined1)lVar10;
  *(undefined1 *)((uint *)param_3 + 1) = param_1._0_1_;
  return;
}


// ==== 1000:475c tzset

void __cdecl16far tzset(void)

{
  size_t *__return_storage_ptr__;
  size_t *psVar1;
  char *in_DX;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_6;
  
  __return_storage_ptr__ = (size_t *)getenv((char *)0x8cde);
  local_6 = (size_t *)CONCAT22(in_DX,__return_storage_ptr__);
  if (((((__return_storage_ptr__ == (size_t *)0x0 && in_DX == (char *)0x0) ||
        (psVar1 = strlen(__return_storage_ptr__,in_DX), psVar1 < (size_t *)0x4)) ||
       ((*(byte *)((char)*local_6 + -0x7759) & 0xc) == 0)) ||
      ((((*(byte *)(*(char *)((int)__return_storage_ptr__ + 1) + -0x7759) & 0xc) == 0 ||
        ((*(byte *)(*(char *)((int)__return_storage_ptr__ + 2) + -0x7759) & 0xc) == 0)) ||
       ((*(char *)((int)__return_storage_ptr__ + 3) != '-' &&
        ((*(char *)((int)__return_storage_ptr__ + 3) != '+' &&
         ((*(byte *)(*(char *)((int)__return_storage_ptr__ + 3) + -0x7759) & 2) == 0)))))))) ||
     (((*(byte *)(*(char *)((int)__return_storage_ptr__ + 3) + -0x7759) & 2) == 0 &&
      ((*(byte *)((char)__return_storage_ptr__[1] + -0x7759) & 2) == 0)))) {
    daylight = 1;
    DAT_2729_8cda = 0;
    timezone = 18000;
    strcpy((char *)pcRam0002ff60,pcRam0002ff60._2_2_);
    strcpy((char *)pcRam0002ff64,DAT_2729_8cd6);
    uVar3 = CONCAT22(DAT_2729_8cda,timezone);
  }
  else {
    memset((char *)pcRam0002ff64,(int)DAT_2729_8cd6,0x40000);
    strncpy((char *)pcRam0002ff60,pcRam0002ff60._2_2_,(size_t)CONCAT22(in_DX,__return_storage_ptr__)
           );
    ((char *)pcRam0002ff60)[3] = '\0';
    atol((long *)((int)__return_storage_ptr__ + 3),in_DX);
    uVar3 = N_LXMUL_();
    DAT_2729_8cda = (undefined2)((ulong)uVar3 >> 0x10);
    timezone = (undefined2)uVar3;
    daylight = 0;
    for (iVar2 = 3; *(char *)((int)__return_storage_ptr__ + iVar2) != '\0'; iVar2 = iVar2 + 1) {
      if ((*(byte *)(*(char *)((int)__return_storage_ptr__ + iVar2) + -0x7759) & 0xc) != 0) {
        psVar1 = strlen((size_t *)((int)__return_storage_ptr__ + iVar2),in_DX);
        uVar3 = CONCAT22(DAT_2729_8cda,timezone);
        if ((((size_t *)0x2 < psVar1) &&
            (uVar3 = CONCAT22(DAT_2729_8cda,timezone),
            (*(byte *)(*(char *)((int)__return_storage_ptr__ + iVar2 + 1) + -0x7759) & 0xc) != 0))
           && (uVar3 = CONCAT22(DAT_2729_8cda,timezone),
              (*(byte *)(*(char *)((int)__return_storage_ptr__ + iVar2 + 2) + -0x7759) & 0xc) != 0))
        {
          strncpy((char *)pcRam0002ff64,DAT_2729_8cd6,
                  CONCAT22(in_DX,(int)__return_storage_ptr__ + iVar2));
          ((char *)pcRam0002ff64)[3] = '\0';
          uVar3 = CONCAT22(DAT_2729_8cda,timezone);
          daylight = 1;
        }
        break;
      }
    }
  }
  DAT_2729_8cda = (undefined2)((ulong)uVar3 >> 0x10);
  timezone = (undefined2)uVar3;
  return;
}


// ==== 1000:4948 _ISDST

undefined2 _ISDST(int param_1,uint param_2,uint param_3,byte param_4)

{
  int iVar1;
  uint uVar2;
  
  if (param_2 == 0) {
    uVar2 = param_3;
    if ((0x3a < param_3) && ((param_1 + 0x46U & 3) == 0)) {
      uVar2 = param_3 - 1;
    }
    param_2 = 0;
    while (*(uint *)(param_2 * 2 + -0x734a) <= uVar2) {
      param_2 = param_2 + 1;
    }
  }
  else {
    if ((param_2 < 3) || ((param_1 + 0x46U & 3) != 0)) {
      param_3 = param_3 - 1;
    }
    param_3 = param_3 + *(int *)((param_2 - 1) * 2 + -0x734a);
  }
  if (3 < param_2) {
    if (param_2 != 4) {
      if (10 < param_2) {
        return 0;
      }
      if (param_2 != 10) {
        return 1;
      }
    }
    if ((param_1 < 0x11) || (param_2 != 4)) {
      iVar1 = *(int *)(param_2 * 2 + -0x734a);
    }
    else {
      iVar1 = iRam0002ff4c + 7;
    }
    if ((param_1 + 0x7b2U & 3) != 0) {
      iVar1 = iVar1 + -1;
    }
    uVar2 = iVar1 - (param_1 * 0x16d + (param_1 + 1 >> 2) + iVar1 + 4U) % 7;
    if (param_2 == 4) {
      if ((uVar2 < param_3) || ((param_3 == uVar2 && (1 < param_4)))) {
        return 1;
      }
    }
    else {
      if (param_3 < uVar2) {
        return 1;
      }
      if ((param_3 == uVar2) && (param_4 < 2)) {
        return 1;
      }
    }
  }
  return 0;
}


// ==== 1000:4a27 __write

ssize_t __cdecl16far __write(__off_t *param_1,char *param_2,undefined2 param_3,int param_4)

{
  char *pcVar1;
  char *pcVar2;
  ssize_t sVar3;
  int iVar4;
  int unaff_DI;
  undefined2 unaff_SS;
  char local_90 [130];
  undefined4 local_e;
  char local_9;
  int local_8;
  char *local_6;
  undefined2 uVar5;
  
  if (param_1 < _nfile) {
    if (param_4 + 1U < 2) {
      sVar3 = 0;
    }
    else {
      if ((*(uint *)((undefined *)&_openfd + (int)param_1 * 2) & 0x800) != 0) {
        lseek(param_1,0,0x20000,unaff_DI);
      }
      if ((*(uint *)((undefined *)&_openfd + (int)param_1 * 2) & 0x4000) == 0) {
        sVar3 = _write((int)param_1,param_2,CONCAT22(param_4,param_3));
      }
      else {
        *(uint *)((undefined *)&_openfd + (int)param_1 * 2) =
             *(uint *)((undefined *)&_openfd + (int)param_1 * 2) & 0xfdff;
        local_e = (char *)CONCAT22(param_3,param_2);
        local_8 = param_4;
        do {
          _local_6 = (char *)CONCAT22(unaff_SS,local_90);
          do {
            pcVar2 = local_e;
            if (local_8 == 0) {
              iVar4 = (int)local_6 - (int)local_90;
              if ((iVar4 == 0) ||
                 (sVar3 = _write((int)param_1,local_90,CONCAT22(iVar4,unaff_SS)), sVar3 == iVar4)) {
                return param_4;
              }
              if (sVar3 != -1) goto LAB_1000_4b67;
              goto LAB_1000_4b15;
            }
            local_8 = local_8 + -1;
            local_e = (char *)CONCAT22(local_e._2_2_,(char *)local_e + 1);
            local_9 = *pcVar2;
            if (local_9 == '\n') {
              *_local_6 = '\r';
              uVar5 = (undefined2)((ulong)_local_6 >> 0x10);
              _local_6 = (char *)CONCAT22(uVar5,local_6 + 1);
            }
            *_local_6 = local_9;
            pcVar1 = local_6 + 1;
            uVar5 = (undefined2)((ulong)_local_6 >> 0x10);
            _local_6 = (char *)CONCAT22(uVar5,pcVar1);
            iVar4 = -(uint)(pcVar1 < local_90);
          } while ((iVar4 < 0) || ((iVar4 == 0 && ((uint)((int)pcVar1 - (int)local_90) < 0x80))));
          iVar4 = (int)pcVar1 - (int)local_90;
          sVar3 = _write((int)param_1,local_90,CONCAT22(iVar4,unaff_SS));
        } while (sVar3 == iVar4);
        if (sVar3 == -1) {
LAB_1000_4b15:
          sVar3 = -1;
        }
        else {
          param_4 = param_4 - local_8;
LAB_1000_4b67:
          sVar3 = (param_4 + sVar3) - iVar4;
        }
      }
    }
  }
  else {
    sVar3 = _IOERROR();
  }
  return sVar3;
}


// ==== 1000:4b76 _write

ssize_t __cdecl16far _write(int __fd,void *__buf,size_t __n)

{
  code *pcVar1;
  bool bVar2;
  ssize_t sVar3;
  undefined2 uVar4;
  
  bVar2 = false;
  if ((*(uint *)((undefined *)&_openfd + __fd * 2) & 1) == 0) {
    uVar4 = 0x2729;
    pcVar1 = (code *)swi(0x21);
    sVar3 = (*pcVar1)();
    if (!bVar2) {
      *(uint *)((undefined *)&_openfd + __fd * 2) =
           *(uint *)((undefined *)&_openfd + __fd * 2) | 0x1000;
      return sVar3;
    }
  }
  else {
    sVar3 = 5;
  }
  sVar3 = _IOERROR(sVar3);
  return sVar3;
}


// ==== 1000:4bb2 _xfclose

void __cdecl16far _xfclose(void)

{
  uint uVar1;
  FILE *local_6;
  
  uVar1 = 0;
  local_6 = (FILE *)(FILE *)&_streams;
  if (_nfile != 0) {
    do {
      if (((uint)local_6->_IO_read_ptr & 3) != 0) {
        fclose(local_6);
      }
      local_6 = (FILE *)&local_6->_IO_backup_base;
      uVar1 = uVar1 + 1;
    } while (uVar1 < _nfile);
  }
  return;
}


// ==== 1000:4bef _xfflush

void __cdecl16far _xfflush(void)

{
  int iVar1;
  FILE *local_6;
  
  local_6 = (FILE *)(FILE *)&_streams;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    if (((uint)local_6->_IO_read_ptr & 3) != 0) {
      fflush(local_6);
    }
    local_6 = (FILE *)&local_6->_IO_backup_base;
  }
  return;
}


