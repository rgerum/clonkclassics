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


// ==== 14c2:0008 IsVGA

bool __cdecl16far IsVGA(void)

{
  undefined2 local_12 [8];
  
  local_12[0] = 0x1a00;
  int86(0x10,local_12);
  return (char)local_12[0] == '\x1a';
}


// ==== 14c2:003c CloseVGA

void __cdecl16far CloseVGA(void)

{
  undefined2 local_12 [8];
  
  local_12[0] = 3;
  int86(0x10,local_12);
  return;
}


// ==== 14c2:0061 CPageY

void __cdecl16far
CPageY(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,
      undefined1 param_5)

{
  undefined1 extraout_AH;
  
  B4Move(param_1,0,param_2,param_3,0,param_4,0x28,param_5);
  B4Move(param_1,0x28,param_2,param_3,0x28,param_4,CONCAT11(extraout_AH,0x28),
         CONCAT11(extraout_AH,param_5));
  return;
}


// ==== 14cd:000a InitCTVoice

/* InitCTVoice() */

undefined2 __cdecl16far InitCTVoice(void)

{
  undefined2 uVar1;
  
  uVar1 = (*pcRam00027326)(0x14cd);
  return uVar1;
}


// ==== 14cd:001f DeInitCTVoice

/* DeInitCTVoice() */

void __cdecl16far DeInitCTVoice(void)

{
  (*pcRam00027326)(0x14cd);
  _dos_freemem(uRam00027328);
  return;
}


// ==== 14cd:0037 CTVoiceSetBase

/* CTVoiceSetBase(unsigned int) */

void __cdecl16far CTVoiceSetBase(void)

{
  (*pcRam00027326)(0x14cd);
  return;
}


// ==== 14cd:0046 CTVoiceSpeaker

/* CTVoiceSpeaker(unsigned int) */

void __cdecl16far CTVoiceSpeaker(void)

{
  (*pcRam00027326)(0x14cd);
  return;
}


// ==== 14cd:0055 CTVoicePlay

/* CTVoicePlay(unsigned char*) */

void __cdecl16far CTVoicePlay(void)

{
  (*pcRam00027326)(0x14cd);
  return;
}


// ==== 14cd:0081 CTVoiceStop

/* CTVoiceStop() */

void __cdecl16far CTVoiceStop(void)

{
  (*pcRam00027326)(0x14cd);
  return;
}


// ==== 14cd:008d CTVoiceSetInt

/* CTVoiceSetInt(unsigned int) */

void __cdecl16far CTVoiceSetInt(void)

{
  (*pcRam00027326)(0x14cd);
  return;
}


// ==== 14cd:009c CTVoiceSetStatusAdr

/* CTVoiceSetStatusAdr(char*) */

void __cdecl16far CTVoiceSetStatusAdr(void)

{
  (*pcRam00027326)(0x14cd);
  return;
}


// ==== 14cd:00bf LoadCTVoice

/* LoadCTVoice(char*) */

undefined2 __cdecl16far LoadCTVoice(undefined2 param_1,undefined2 param_2)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 in_DX;
  int local_e;
  int local_a;
  int local_8;
  undefined2 local_6;
  undefined2 local_4;
  
  iVar2 = _dos_open(param_1,param_2,1,&local_4);
  if (iVar2 == 0) {
    uVar3 = filelength(local_4,0x10,0);
    local_8 = LDIV_(0x1000,uVar3,in_DX);
    local_8 = local_8 + 1;
    iVar2 = _dos_allocmem(local_8,&local_6);
    uVar3 = local_6;
    if (iVar2 == 0) {
      uRam00027328 = local_6;
      iRam00027326 = 0;
      local_e = 0;
      do {
        iVar2 = _dos_read(local_4,local_e,uVar3,0x4000,&local_a);
        if (iVar2 != 0) {
          _dos_close(local_4);
          _dos_freemem(local_6);
          return 3;
        }
        local_e = local_e + local_a;
      } while (local_a == 0x4000);
      _dos_close(local_4);
      cVar1 = SEqual(iRam00027326 + 3,uRam00027328,0xc0,0x2729);
      if (cVar1 == '\0') {
        _dos_freemem(local_6);
        uVar3 = 4;
      }
      else {
        uVar3 = 0;
      }
    }
    else {
      _dos_close(local_4);
      uVar3 = 2;
    }
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}


// ==== 14cd:01b9 LoadVOC

/* LoadVOC(char*, unsigned char**) */

undefined2 __cdecl16far LoadVOC(undefined2 param_1,undefined2 param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 in_DX;
  int *piVar5;
  undefined2 uVar6;
  int local_e;
  int local_a;
  int local_8;
  int local_6;
  undefined2 local_4;
  
  uVar6 = (undefined2)((ulong)param_3 >> 0x10);
  piVar5 = (int *)param_3;
  piVar5[1] = 0;
  *param_3 = 0;
  iVar2 = _dos_open(param_1,param_2,1,&local_4);
  if (iVar2 == 0) {
    uVar3 = filelength(local_4,0x10,0);
    local_6 = LDIV_(0x1000,uVar3,in_DX);
    local_6 = local_6 + 1;
    iVar2 = _dos_allocmem(local_6,&local_8);
    if (iVar2 == 0) {
      piVar5[1] = local_8;
      *param_3 = 0;
      iVar2 = piVar5[1];
      local_e = *param_3;
      do {
        iVar4 = _dos_read(local_4,local_e,iVar2,0x4000,&local_a);
        if (iVar4 != 0) {
          _dos_freemem(local_8);
          _dos_close(local_4);
          piVar5[1] = 0;
          *param_3 = 0;
          return 3;
        }
        local_e = local_e + local_a;
      } while (local_a == 0x4000);
      _dos_close(local_4);
      cVar1 = SEqual(*param_3,piVar5[1],0xc9,0x2729);
      if (cVar1 == '\0') {
        _dos_freemem(local_8);
        piVar5[1] = 0;
        *param_3 = 0;
        uVar6 = 4;
      }
      else {
        uVar6 = 0;
      }
    }
    else {
      _dos_close(local_4);
      uVar6 = 2;
    }
  }
  else {
    uVar6 = 1;
  }
  return uVar6;
}


// ==== 14cd:02e2 DestroyVOC

/* DestroyVOC(unsigned char**) */

void __cdecl16far DestroyVOC(undefined2 *param_1)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  _dos_freemem(((undefined2 *)param_1)[1]);
  ((undefined2 *)param_1)[1] = 0;
  *param_1 = 0;
  return;
}


// ==== 14cd:0304 InitCTVSound

/* InitCTVSound(char*, unsigned int, unsigned int) */

char __cdecl16far
InitCTVSound(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  char *unaff_SS;
  char local_104 [257];
  char local_3;
  
  sprintf(local_104,unaff_SS,0x170,0x2729,param_1,param_2);
  local_3 = LoadCTVoice(local_104);
  if (local_3 == '\0') {
    local_3 = InitCTVoice();
    if (local_3 == '\0') {
      CTVoiceSetBase(param_3);
      CTVoiceSetInt(param_4);
      CTVoiceSetStatusAdr(0x9e,0x2729);
      CTVoiceSpeaker(1);
      local_3 = '\0';
    }
    else {
      local_3 = local_3 + '\x04';
    }
  }
  return local_3;
}


// ==== 14cd:037e DeInitCTVSound

/* DeInitCTVSound() */

void __cdecl16far DeInitCTVSound(void)

{
  CTVoiceStop();
  CTVoiceSpeaker(0);
  DeInitCTVoice();
  return;
}


// ==== 14cd:0394 CTVPlaySound

/* CTVPlaySound(unsigned char*) */

void __cdecl16far CTVPlaySound(int param_1,int param_2)

{
  if (param_1 != 0 || param_2 != 0) {
    CTVoicePlay(param_1,param_2);
  }
  return;
}


// ==== 14cd:03ae CTVSoundCheck

/* CTVSoundCheck() */

undefined1 __cdecl16far CTVSoundCheck(void)

{
  return uRam0002732e;
}


// ==== 14cd:03b6 AutodetectBlaster

/* AutodetectBlaster(unsigned int*, unsigned int*, char*, int) */

undefined2 __cdecl16far
AutodetectBlaster(int *param_1,int *param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5
                 )

{
  char *pcVar1;
  char *pcVar2;
  undefined1 extraout_AH;
  undefined1 uVar3;
  char *in_DX;
  bool local_b;
  undefined4 local_a;
  
  *param_1 = 0x220;
  *param_2 = 5;
  SCopy(0x184,0x2729,param_3,param_4,param_5);
  pcVar1 = getenv("BLASTER");
  if (pcVar1 == (char *)0x0 && in_DX == (char *)0x0) {
    local_b = false;
    pcVar1 = in_DX;
  }
  else {
    local_a = (char *)CONCAT22(in_DX,pcVar1);
    while( true ) {
      if ((*local_a == '\0') || (*local_a == 'A')) break;
      local_a = (char *)CONCAT22(local_a._2_2_,(char *)local_a + 1);
    }
    local_b = *local_a == 'A';
    if (local_b) {
      *param_1 = ((((char *)local_a)[1] * 100 + ((char *)local_a)[2] * 10 +
                  (int)((char *)local_a)[3]) * 0x10 + -0x5a20) / 10 + 0x210;
    }
    local_a = (char *)CONCAT22(in_DX,pcVar1);
    while( true ) {
      if ((*local_a == '\0') || (*local_a == 'I')) break;
      local_a = (char *)CONCAT22(local_a._2_2_,(char *)local_a + 1);
    }
    if (*local_a == 'I') {
      *param_2 = ((char *)local_a)[1] + -0x30;
    }
    else {
      local_b = false;
    }
  }
  pcVar2 = getenv("SOUND");
  if (pcVar2 == (char *)0x0 && pcVar1 == (char *)0x0) {
    local_b = false;
    uVar3 = 0;
  }
  else {
    SCopy(pcVar2,pcVar1,param_3,param_4,param_5);
    uVar3 = extraout_AH;
  }
  return CONCAT11(uVar3,local_b);
}


// ==== 151c:000e LoadAGC2PageOld

/* LoadAGC2PageOld(char*, unsigned char, int, int, unsigned int*, unsigned int*, unsigned char*,
   unsigned char*) */

uint __cdecl16far
LoadAGC2PageOld(undefined2 param_1,undefined2 param_2,undefined1 param_3,int param_4,int param_5,
               uint *param_6,uint *param_7,int param_8,int param_9,byte *param_10,
               undefined2 param_11)

{
  char cVar1;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  uint uVar2;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined1 uVar3;
  undefined1 extraout_AH_03;
  uint uVar4;
  undefined1 local_31c [3];
  byte local_319;
  byte local_318;
  uint local_317;
  uint local_315;
  undefined1 local_313 [769];
  uint local_12;
  uint local_10;
  undefined2 local_e;
  undefined4 local_c;
  byte local_7;
  int local_6;
  uint uStack_4;
  
  local_c = (byte *)CONCAT22(param_11,param_10);
  cVar1 = DOSOpen(param_1,param_2,&local_e);
  if (cVar1 == '\0') {
    uVar2 = 2;
  }
  else {
    cVar1 = DOSRead(local_e,local_31c);
    if (cVar1 == '\0') {
      DOSClose(local_e);
      uVar2 = CONCAT11(extraout_AH,3);
    }
    else {
      cVar1 = SEqual(local_31c);
      if (cVar1 == '\0') {
        DOSClose(local_e);
        uVar2 = CONCAT11(extraout_AH_00,4);
      }
      else {
        uVar4 = (uint)local_318;
        uVar2 = (uint)local_319 * 10 + uVar4;
        if (uVar2 < 0xb) {
          LPage(CONCAT11((char)(uVar2 >> 8),param_3));
          local_6 = _bnew_qui(local_317);
          uStack_4 = uVar4;
          if (local_6 == 0 && uVar4 == 0) {
            for (local_12 = 0; local_12 < local_315; local_12 = local_12 + 1) {
              for (local_10 = 0; local_10 < local_317; local_10 = local_10 + 1) {
                cVar1 = DOSRead(local_e,&local_7);
                if (cVar1 == '\0') {
                  DOSClose(local_e);
                  return CONCAT11(extraout_AH_02,3);
                }
                uVar3 = (undefined1)(((uint)(byte *)local_c | local_c._2_2_) >> 8);
                if ((((uint)(byte *)local_c | local_c._2_2_) == 0) || (*local_c == 0)) {
                  SPixF(param_4 + local_10,param_5 + local_12,CONCAT11(uVar3,local_7));
                }
                else {
                  SPixF(param_4 + local_10,param_5 + local_12,CONCAT11(uVar3,local_7 ^ *local_c));
                  local_c = (byte *)CONCAT22(local_c._2_2_,(byte *)local_c + 1);
                  if (*local_c == 0) {
                    local_c = (byte *)CONCAT22(param_11,param_10);
                  }
                }
              }
            }
          }
          else {
            for (local_12 = 0; local_12 < local_315; local_12 = local_12 + 1) {
              cVar1 = DOSRead(local_e,local_6,uStack_4,local_317);
              if (cVar1 == '\0') {
                DOSClose(local_e);
                _bdele_qnv(local_6,uStack_4);
                return CONCAT11(extraout_AH_03,3);
              }
              for (local_10 = 0; local_10 < local_317; local_10 = local_10 + 1) {
                uVar3 = (undefined1)(((uint)(byte *)local_c | local_c._2_2_) >> 8);
                if ((((uint)(byte *)local_c | local_c._2_2_) == 0) || (*local_c == 0)) {
                  SPixF(param_4 + local_10,param_5 + local_12,
                        CONCAT11(uVar3,*(undefined1 *)(local_6 + local_10)));
                }
                else {
                  SPixF(param_4 + local_10,param_5 + local_12,
                        CONCAT11(uVar3,*(byte *)(local_6 + local_10) ^ *local_c));
                  local_c = (byte *)CONCAT22(local_c._2_2_,(byte *)local_c + 1);
                  if (*local_c == 0) {
                    local_c = (byte *)CONCAT22(param_11,param_10);
                  }
                }
              }
            }
            _bdele_qnv(local_6,uStack_4);
          }
          DOSClose(local_e);
          if (param_8 == 0 && param_9 == 0) {
            SetDAC(0,0x100,local_313);
          }
          else {
            MemCopy(local_313);
          }
          if ((uint *)param_6 != (uint *)0x0 || param_6._2_2_ != 0) {
            *param_6 = local_317;
          }
          uVar2 = 0;
          if ((uint *)param_7 != (uint *)0x0 || param_7._2_2_ != 0) {
            *param_7 = local_315;
            uVar2 = local_315;
          }
          uVar2 = uVar2 & 0xff00;
        }
        else {
          DOSClose(local_e);
          uVar2 = CONCAT11(extraout_AH_01,1);
        }
      }
    }
  }
  return uVar2;
}


// ==== 154b:0004 SetTimerFreq

/* SetTimerFreq(unsigned int) */

void __cdecl16far SetTimerFreq(uint param_1)

{
  undefined2 uVar1;
  undefined1 local_4;
  
  if (param_1 < 0x13) {
    param_1 = 0x13;
  }
  if (50000 < param_1) {
    param_1 = 50000;
  }
  out(0x43,0x36);
  uVar1 = LDIV_(0x154b,0x34dc,0x12,param_1,0);
  local_4 = (undefined1)uVar1;
  out(0x40,local_4);
  out(0x40,(char)((uint)uVar1 >> 8));
  uRam00027439 = LDIV_(0x1000,0,1,uVar1,0);
  return;
}


// ==== 154b:0061 SetOrigFreq

/* SetOrigFreq() */

undefined2 __cdecl16far SetOrigFreq(void)

{
  out(0x43,0x36);
  out(0x40,0xff);
  out(0x40,0xff);
  return 0xff;
}


// ==== 154b:0089 ReadDSP

/* ReadDSP() */

uint __cdecl16far ReadDSP(void)

{
  byte bVar1;
  bool bVar2;
  int local_4;
  
  local_4 = 0;
  bVar2 = false;
  do {
    if (bVar2) {
      bVar1 = in(iRam0002742c + 10);
      return (uint)bVar1;
    }
    local_4 = local_4 + 1;
    bVar1 = in(iRam0002742c + 0xe);
    bVar2 = (bVar1 & 0x80) == 0x80;
  } while (local_4 != 10000);
  return 0xffff;
}


// ==== 154b:00d8 WriteDSP

/* WriteDSP(unsigned char) */

undefined2 __cdecl16far WriteDSP(undefined1 param_1)

{
  byte bVar1;
  bool bVar2;
  int local_4;
  
  local_4 = 0;
  bVar2 = false;
  do {
    if (bVar2) {
      out(iRam0002742c + 0xc,param_1);
      return 1;
    }
    local_4 = local_4 + 1;
    bVar1 = in(iRam0002742c + 0xc);
    bVar2 = (bVar1 & 0x80) == 0;
  } while (local_4 != 10000);
  return 0;
}


// ==== 154b:0123 SpeakerOn

/* SpeakerOn() */

void __cdecl16far SpeakerOn(void)

{
  WriteDSP(0xd1);
  return;
}


// ==== 154b:0132 SpeakerOff

/* SpeakerOff() */

void __cdecl16far SpeakerOff(void)

{
  WriteDSP(0xd3);
  return;
}


// ==== 154b:0141 InitDSP

/* InitDSP() */

undefined2 __cdecl16far InitDSP(void)

{
  int local_6;
  int local_4;
  
  local_4 = 0;
  local_6 = 0;
  out(iRam0002742c + 6,1);
  delay(1);
  out(iRam0002742c + 6,0);
  while( true ) {
    if (local_6 == 0xaa) {
      return 1;
    }
    local_4 = local_4 + 1;
    local_6 = ReadDSP();
    if (local_6 == -1) break;
    if (local_4 == 1000) {
      return 0;
    }
  }
  return 0;
}


// ==== 154b:019b DTSTimerInt

/* DTSTimerInt(void, ...) */

undefined4 DTSTimerInt(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  bool bVar1;
  byte in_AF;
  byte in_TF;
  byte in_IF;
  bool bVar2;
  byte in_NT;
  
  WriteDirect(*puRam0002742e);
  if (iRam00027432 == iRam00027435) {
    uRam00027434 = 0;
  }
  else {
    iRam00027432 = iRam00027432 + 1;
    puRam0002742e = (undefined1 *)CONCAT22(puRam0002742e._2_2_,(undefined1 *)puRam0002742e + 1);
  }
  uRam00027437 = uRam00027437 + 1;
  bVar1 = uRam00027437 < uRam00027439;
  bVar2 = SBORROW2(uRam00027437,uRam00027439);
  if (uRam00027437 == uRam00027439) {
    uRam00027437 = 0;
    (*pcRam0002743b)(0x154b,(uint)(in_NT & 1) * 0x4000 | (uint)bVar2 * 0x800 |
                            (uint)(in_IF & 1) * 0x200 | (uint)(in_TF & 1) * 0x100 | 0x40 |
                            (uint)(in_AF & 1) * 0x10 | 4 | (uint)bVar1);
  }
  out(0x20,0x20);
  return CONCAT22(in_DX,in_AX);
}


// ==== 154b:01fb DSPPlaySound

/* DSPPlaySound(unsigned char*) */

uint __cdecl16far DSPPlaySound(char *param_1)

{
  uint *puVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  
  if ((char *)param_1 == (char *)0x0 && param_1._2_2_ == 0) {
    uVar3 = 0;
  }
  else {
    puVar1 = (uint *)((int)(char *)param_1 + 0x14);
    pcVar2 = (char *)((int)(char *)param_1 + *puVar1);
    param_1 = (char *)CONCAT22(param_1._2_2_,pcVar2);
    if (*param_1 == '\x01') {
      iVar4 = CONCAT11(pcVar2[2],pcVar2[1]) + -6;
      uVar6 = LDIV_(0x154b,(char *)s_Sound_file_CLONK_BS_SND_not_foun_2729_4228 + 0x18,0xf,
                    0x100 - (uint)(byte)pcVar2[4],(int)(0x100 - (uint)(byte)pcVar2[4]) >> 0xf);
      uVar5 = (undefined2)((ulong)uVar6 >> 0x10);
      if (pcVar2[5] == '\0') {
        if (cRam0002743f != '\0') {
          uRam0002743b = getvect(8);
          cRam0002743f = '\0';
          uRam0002743d = uVar5;
          setvect(8,0x19b,0x154b);
          uRam00027437 = 0;
        }
        SetTimerFreq((uint)uVar6);
        pcRam0002742e = pcVar2 + 6;
        iRam00027430 = param_1._2_2_;
        uRam00027432 = 0;
        uRam00027434 = 1;
        uVar3 = CONCAT11((char)((uint)iVar4 >> 8),1);
        iRam00027435 = iVar4;
      }
      else {
        uVar3 = (uint)uVar6 & 0xff00;
      }
    }
    else {
      uVar3 = *puVar1 & 0xff00;
    }
  }
  return uVar3;
}


// ==== 154b:02e1 DSPSoundCheck

/* DSPSoundCheck() */

uint __cdecl16far DSPSoundCheck(void)

{
  uint uVar1;
  
  if (cRam00027434 == '\0') {
    uVar1 = (uint)bRam0002743f;
    if (uVar1 == 0) {
      setvect(8,uRam0002743b,uRam0002743d);
      bRam0002743f = 1;
      uVar1 = SetOrigFreq();
    }
    uVar1 = uVar1 & 0xff00;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}


// ==== 154b:0319 InitDSPSound

/* InitDSPSound(unsigned int*) */

bool __cdecl16far InitDSPSound(int *param_1)

{
  char cVar1;
  
  iRam0002742c = *param_1;
  cVar1 = InitDSP();
  if (cVar1 == '\0') {
    iRam0002742c = 0x210;
    while ((cVar1 = InitDSP(), cVar1 == '\0' && (iRam0002742c < 0x260))) {
      iRam0002742c = iRam0002742c + 0x10;
    }
    if (iRam0002742c == 0x270) {
      return false;
    }
  }
  cVar1 = SpeakerOn();
  if (cVar1 != '\0') {
    *param_1 = iRam0002742c;
  }
  return cVar1 != '\0';
}


// ==== 154b:0375 DeInitDSPSound

/* DeInitDSPSound() */

void __cdecl16far DeInitDSPSound(void)

{
  SpeakerOff();
  return;
}


// ==== 154b:037e WriteDirect

/* WriteDirect(unsigned char) */

void __cdecl16far WriteDirect(undefined1 param_1)

{
  undefined1 extraout_AH;
  
  WriteDSP(0x10);
  WriteDSP(CONCAT11(extraout_AH,param_1));
  return;
}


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


// ==== 1d32:0006 Inside

/* Inside(long, long, long) */

undefined2 __cdecl16far
Inside(uint param_1,int param_2,uint param_3,int param_4,uint param_5,int param_6)

{
  if (((param_2 < param_4) || (((param_2 == param_4 && (param_1 < param_3)) || (param_6 < param_2)))
      ) || ((param_2 == param_6 && (param_5 < param_1)))) {
    return 0;
  }
  return 1;
}


// ==== 1d32:0037 BoundBy

/* BoundBy(long, long, long) */

uint __cdecl16far
BoundBy(uint param_1,int param_2,uint param_3,int param_4,uint param_5,undefined2 param_6)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_2,param_3,param_4,param_5,param_6);
  if (cVar1 == '\0') {
    if ((param_4 < param_2) || ((param_4 <= param_2 && (param_3 <= param_1)))) {
      param_1 = param_5;
    }
    else {
      param_1 = param_3;
    }
  }
  return param_1;
}


// ==== 1d32:0083 Swap

/* Swap(int&, int&) */

void Swap(undefined2 param_1,undefined2 *param_2,undefined2 *param_3)

{
  undefined2 uVar1;
  
  uVar1 = *param_3;
  *param_3 = *param_2;
  *param_2 = uVar1;
  return;
}


// ==== 1d32:0096 FUN_1d32_0096

void __cdecl16far FUN_1d32_0096(void)

{
  undefined2 in_AX;
  int unaff_BP;
  undefined2 unaff_SS;
  
  *(undefined2 *)*(undefined4 *)(unaff_BP + 10) = in_AX;
  *(undefined2 *)*(undefined4 *)(unaff_BP + 6) = *(undefined2 *)(unaff_BP + -2);
  return;
}


// ==== 1d32:00a7 Max

/* Max(long, long) */

uint __cdecl16far Max(uint param_1,int param_2,uint param_3,int param_4)

{
  if ((param_2 < param_4) || ((param_2 <= param_4 && (param_1 <= param_3)))) {
    param_1 = param_3;
  }
  return param_1;
}


// ==== 1d32:00ce Min

/* Min(long, long) */

uint __cdecl16far Min(uint param_1,int param_2,uint param_3,int param_4)

{
  if ((param_4 < param_2) || ((param_4 <= param_2 && (param_3 <= param_1)))) {
    param_1 = param_3;
  }
  return param_1;
}


// ==== 1d32:00f5 Max3

/* Max3(long, long, long) */

void __cdecl16far
Max3(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
    undefined2 param_6)

{
  undefined2 uVar1;
  undefined2 in_DX;
  
  uVar1 = Max(param_1,param_2,param_3,param_4,param_5,param_6);
  Max(uVar1,in_DX);
  return;
}


// ==== 1d32:011e Min3

/* Min3(long, long, long) */

void __cdecl16far
Min3(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
    undefined2 param_6)

{
  undefined2 uVar1;
  undefined2 in_DX;
  
  uVar1 = Min(param_1,param_2,param_3,param_4,param_5,param_6);
  Min(uVar1,in_DX);
  return;
}


// ==== 1d32:0147 Abs

/* Abs(long) */

int __cdecl16far Abs(int param_1,int param_2)

{
  if ((param_2 < 1) && (param_2 < 0)) {
    param_1 = -param_1;
  }
  return param_1;
}


// ==== 1d32:0171 Sign

/* Sign(int) */

undefined2 __cdecl16far Sign(int param_1)

{
  undefined2 uVar1;
  
  if (param_1 < 0) {
    uVar1 = 0xffff;
  }
  else if (param_1 < 1) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}


// ==== 1d32:0190 Toggle

/* Toggle(unsigned char&) */

void __cdecl16far Toggle(char *param_1)

{
  if (*param_1 == '\0') {
    *param_1 = '\x01';
  }
  else {
    *param_1 = '\0';
  }
  return;
}


// ==== 1d32:01ae SetBit

/* SetBit(unsigned char&, unsigned char) */

void __cdecl16far SetBit(byte *param_1,byte param_2)

{
  *param_1 = *param_1 | '\x01' << (param_2 & 0x1f);
  return;
}


// ==== 1d32:01c7 UnSetBit

/* UnSetBit(unsigned char&, unsigned char) */

void __cdecl16far UnSetBit(byte *param_1,byte param_2)

{
  *param_1 = *param_1 & ('\x01' << (param_2 & 0x1f) ^ 0xffU);
  return;
}


// ==== 1d32:01e4 GetBit

/* GetBit(unsigned char, unsigned char) */

byte __cdecl16far GetBit(byte param_1,byte param_2)

{
  return param_1 >> (param_2 & 0x1f) & 1;
}


// ==== 1d32:01f6 ToggleBit

/* ToggleBit(unsigned char&, unsigned char) */

void __cdecl16far ToggleBit(undefined1 *param_1,undefined1 param_2)

{
  char cVar1;
  
  cVar1 = GetBit(*param_1,param_2);
  if (cVar1 == '\0') {
    SetBit((undefined1 *)param_1,param_1._2_2_,param_2);
  }
  else {
    UnSetBit((undefined1 *)param_1,param_1._2_2_,param_2);
  }
  return;
}


// ==== 1d32:0232 SetBBit

/* SetBBit(unsigned char*, unsigned int) */

void __cdecl16far SetBBit(int param_1,undefined2 param_2,uint param_3)

{
  undefined2 in_AX;
  
  SetBit(param_1 + (param_3 >> 3),param_2,
         CONCAT11((char)((uint)in_AX >> 8),(undefined1)param_3) & 0xff07);
  return;
}


// ==== 1d32:0253 GetBBit

/* GetBBit(unsigned char*, unsigned int) */

void __cdecl16far GetBBit(undefined4 param_1,uint param_2)

{
  undefined2 in_AX;
  
  GetBit(CONCAT11((byte)(param_2 >> 0xb),*(undefined1 *)((int)param_1 + (param_2 >> 3))),
         CONCAT11((char)((uint)in_AX >> 8),(undefined1)param_2) & 0xff07);
  return;
}


// ==== 1d32:0276 ToggleBBit

/* ToggleBBit(unsigned char*, unsigned int) */

void __cdecl16far ToggleBBit(int param_1,undefined2 param_2,uint param_3)

{
  undefined2 in_AX;
  
  ToggleBit(param_1 + (param_3 >> 3),param_2,
            CONCAT11((char)((uint)in_AX >> 8),(undefined1)param_3) & 0xff07);
  return;
}


// ==== 1d32:0297 FillMem

/* FillMem(unsigned char*, unsigned long, unsigned char) */

void __cdecl16far FillMem(undefined1 *param_1,int param_2,int param_3,undefined1 param_4)

{
  for (; (param_3 != 0 || (param_2 != 0)); param_2 = param_2 + -1) {
    *param_1 = param_4;
    param_3 = param_3 - (uint)(param_2 == 0);
    param_1 = (undefined1 *)CONCAT22(param_1._2_2_,(undefined1 *)param_1 + 1);
  }
  return;
}


// ==== 1d32:02c0 ZeroMem

/* ZeroMem(unsigned char*, unsigned long) */

void __cdecl16far ZeroMem(undefined1 *param_1,int param_2,int param_3)

{
  for (; (param_3 != 0 || (param_2 != 0)); param_2 = param_2 + -1) {
    *param_1 = 0;
    param_3 = param_3 - (uint)(param_2 == 0);
    param_1 = (undefined1 *)CONCAT22(param_1._2_2_,(undefined1 *)param_1 + 1);
  }
  return;
}


// ==== 1d32:02e7 MemEqual

/* MemEqual(unsigned char*, unsigned char*, unsigned long) */

undefined1 __cdecl16far MemEqual(char *param_1,char *param_2,int param_3,int param_4)

{
  for (; (param_4 != 0 || (param_3 != 0)); param_3 = param_3 + -1) {
    if (*param_1 != *param_2) {
      return 0;
    }
    param_4 = param_4 - (uint)(param_3 == 0);
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
    param_2 = (char *)CONCAT22(param_2._2_2_,(char *)param_2 + 1);
  }
  return 1;
}


// ==== 1d32:0320 MemCopy

/* MemCopy(unsigned char*, unsigned char*, unsigned long) */

void __cdecl16far MemCopy(undefined1 *param_1,undefined1 *param_2,int param_3,int param_4)

{
  for (; (param_4 != 0 || (param_3 != 0)); param_3 = param_3 + -1) {
    *param_2 = *param_1;
    param_2 = (undefined1 *)CONCAT22(param_2._2_2_,(undefined1 *)param_2 + 1);
    param_1 = (undefined1 *)CONCAT22(param_1._2_2_,(undefined1 *)param_1 + 1);
    param_4 = param_4 - (uint)(param_3 == 0);
  }
  return;
}


// ==== 1d32:034f PathC

/* PathC(int, int, float) */

uint __cdecl16far PathC(void)

{
  code *pcVar1;
  uint uVar2;
  int unaff_DI;
  undefined2 unaff_SS;
  char acStack_7ffe [32764];
  
  pcVar1 = (code *)swi(0x3b);
  (*pcVar1)();
  *(char *)((int)register0x00000010 + unaff_DI + 0x844) =
       *(char *)((int)register0x00000010 + unaff_DI + 0x844) + -1;
  pcVar1 = (code *)swi(0x3b);
  uVar2 = (*pcVar1)();
  return uVar2 ^ 0x4e;
}


// ==== 1d32:0375 SLen

/* SLen(char*) */

int __cdecl16far SLen(undefined4 param_1)

{
  int local_4;
  
  local_4 = 0;
  if ((int)param_1 == 0 && param_1._2_2_ == 0) {
    local_4 = 0;
  }
  else {
    for (; (local_4 < 0xff && (*(char *)((int)param_1 + local_4) != '\0')); local_4 = local_4 + 1) {
    }
  }
  return local_4;
}


// ==== 1d32:03a9 SCopy

/* SCopy(char*, char*, int) */

void __cdecl16far SCopy(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int local_4;
  
  for (local_4 = 0;
      (uVar1 = (undefined2)((ulong)param_1 >> 0x10), uVar2 = (undefined2)((ulong)param_2 >> 0x10),
      *(char *)((int)param_1 + local_4) != '\0' && (local_4 < param_3)); local_4 = local_4 + 1) {
    *(undefined1 *)((int)param_2 + local_4) = *(undefined1 *)((int)param_1 + local_4);
  }
  *(undefined1 *)((int)param_2 + local_4) = 0;
  return;
}


// ==== 1d32:03e9 SCopyB

/* SCopyB(char*, char*, int) */

void __cdecl16far SCopyB(undefined2 param_1,undefined2 param_2)

{
  undefined1 local_102 [256];
  
  SCopy(param_1,param_2,local_102);
  SCopy(local_102);
  return;
}


// ==== 1d32:041b SEqual

/* SEqual(char*, char*) */

undefined1 __cdecl16far SEqual(undefined4 param_1,undefined4 param_2)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int local_4;
  
  local_4 = 0;
  while( true ) {
    uVar1 = (undefined2)((ulong)param_1 >> 0x10);
    if (*(char *)((int)param_1 + local_4) == '\0') {
      return 1;
    }
    uVar2 = (undefined2)((ulong)param_2 >> 0x10);
    if (*(char *)((int)param_2 + local_4) == '\0') {
      return 1;
    }
    if (0xfe < local_4) {
      return 1;
    }
    if (*(char *)((int)param_1 + local_4) != *(char *)((int)param_2 + local_4)) break;
    local_4 = local_4 + 1;
  }
  return 0;
}


// ==== 1d32:0466 Capitalize

/* Capitalize(char*) */

void __cdecl16far Capitalize(char *param_1)

{
  char cVar1;
  
  while (((char *)param_1 != (char *)0x0 || param_1._2_2_ != 0 && (*param_1 != '\0'))) {
    cVar1 = Inside((int)*param_1,(int)*param_1 >> 0xf,0x61,0,0x7a,0);
    if (cVar1 != '\0') {
      *param_1 = *param_1 + -0x20;
    }
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
  }
  return;
}


// ==== 1d32:04ac RTCRead

/* RTCRead(unsigned char) */

undefined1 __cdecl16far RTCRead(undefined1 param_1)

{
  undefined1 uVar1;
  
  out(0x70,param_1);
  uVar1 = in(0x71);
  return uVar1;
}


// ==== 1d32:04be RTCWrite

/* RTCWrite(unsigned char, unsigned char) */

undefined1 __cdecl16far RTCWrite(undefined1 param_1,undefined1 param_2)

{
  out(0x70,param_1);
  out(0x71,param_2);
  return param_2;
}


// ==== 1d32:04d1 RTCTime

/* RTCTime(unsigned char) */

char __cdecl16far RTCTime(undefined1 param_1)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  
  uVar3 = RTCRead(0xb);
  if ((uVar3 & 2) == 0) {
    cVar2 = RTCRead(param_1);
  }
  else {
    bVar1 = RTCRead(param_1);
    cVar2 = (char)((int)(uint)bVar1 >> 4) * '\n';
    bVar1 = RTCRead(param_1);
    cVar2 = cVar2 + (bVar1 & 0xf);
  }
  return cVar2;
}


// ==== 1d32:0512 DOSAllocmem

/* DOSAllocmem(unsigned char**, unsigned long) */

bool __cdecl16far DOSAllocmem(undefined2 *param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 local_4;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  ((undefined2 *)param_1)[1] = 0;
  *param_1 = 0;
  iVar1 = LXURSH_(&local_4);
  iVar1 = _dos_allocmem(iVar1 + 1);
  if (iVar1 == 0) {
    ((undefined2 *)param_1)[1] = local_4;
    *param_1 = 0;
  }
  return iVar1 == 0;
}


// ==== 1d32:055d DOSFreemem

/* DOSFreemem(unsigned char**) */

void __cdecl16far DOSFreemem(undefined2 *param_1)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  _dos_freemem(((undefined2 *)param_1)[1]);
  ((undefined2 *)param_1)[1] = 0;
  *param_1 = 0;
  return;
}


// ==== 1d32:057d DOSOpen

/* DOSOpen(char*, int*) */

uint __cdecl16far
DOSOpen(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  uint uVar1;
  
  uVar1 = _dos_open(param_1,param_2,0,param_3,param_4);
  if (uVar1 == 0) {
    uVar1 = 1;
  }
  else {
    uVar1 = uVar1 & 0xff00;
  }
  return uVar1;
}


// ==== 1d32:05a4 DOSCreate

/* DOSCreate(char*, int*) */

uint __cdecl16far
DOSCreate(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  uint uVar1;
  
  uVar1 = _dos_creat(param_1,param_2,0,param_3,param_4);
  if (uVar1 == 0) {
    uVar1 = 1;
  }
  else {
    uVar1 = uVar1 & 0xff00;
  }
  return uVar1;
}


// ==== 1d32:05cb DOSClose

/* DOSClose(int) */

void __cdecl16far DOSClose(undefined2 param_1)

{
  _dos_close(param_1);
  return;
}


// ==== 1d32:05d9 DOSRead

/* DOSRead(int, void*, unsigned int) */

undefined2 __cdecl16far
DOSRead(undefined2 param_1,undefined2 param_2,undefined2 param_3,uint param_4)

{
  int iVar1;
  undefined2 uVar2;
  uint local_4;
  
  iVar1 = _dos_read(param_1,param_2,param_3,param_4,&local_4);
  if ((iVar1 == 0) && (local_4 == param_4)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1d32:060c DOSWrite

/* DOSWrite(int, void*, unsigned int) */

undefined2 __cdecl16far
DOSWrite(undefined2 param_1,undefined2 param_2,undefined2 param_3,uint param_4)

{
  int iVar1;
  undefined2 uVar2;
  uint local_4;
  
  iVar1 = _dos_write(param_1,param_2,param_3,param_4,&local_4);
  if ((iVar1 == 0) && (local_4 == param_4)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1d32:063f DeleteFile

/* DeleteFile(char*) */

int __cdecl16far DeleteFile(undefined2 param_1,undefined2 param_2)

{
  byte extraout_AH;
  undefined2 local_1a;
  undefined2 local_14;
  int local_e;
  undefined2 local_4;
  
  local_1a = CONCAT11(0x41,(undefined1)local_1a);
  local_4 = param_2;
  local_14 = param_1;
  intdosx(&local_1a);
  if (local_e != 0) {
    if (local_1a == 2) {
      return CONCAT11(extraout_AH,1);
    }
    if (local_1a == 5) {
      return CONCAT11(extraout_AH,2);
    }
  }
  return (uint)extraout_AH << 8;
}


// ==== 1d32:068a FloppyProtected

/* FloppyProtected(int) */

int __cdecl16far FloppyProtected(int param_1)

{
  undefined2 in_AX;
  undefined1 uVar1;
  undefined1 extraout_AH;
  byte extraout_AH_00;
  int in_DX;
  undefined2 local_20;
  int local_1e;
  undefined2 local_1c;
  int local_1a;
  int local_10;
  int local_e;
  int local_c;
  int local_a;
  
  uVar1 = (undefined1)((uint)in_AX >> 8);
  if (param_1 < 2) {
    local_e = _bnew_qui(0x200);
    if (local_e == 0 && in_DX == 0) {
      return 3;
    }
    local_c = in_DX;
    for (local_10 = 0; local_10 < 6; local_10 = local_10 + 1) {
      local_20 = 0x201;
      local_1c = 1;
      local_1a = param_1;
      local_1e = local_e;
      local_a = local_c;
      int86x(0x13,&local_20);
      if (local_20 == 1) break;
    }
    if (local_10 != 6) {
      local_20 = 0x301;
      local_1c = 1;
      local_1a = param_1;
      local_1e = local_e;
      local_a = local_c;
      int86x(0x13,&local_20);
      _bdele_qnv(local_e,local_c);
      if (local_20._1_1_ == '\0') {
        return CONCAT11(extraout_AH_00,1);
      }
      return (uint)extraout_AH_00 << 8;
    }
    _bdele_qnv(local_e,local_c);
    uVar1 = extraout_AH;
  }
  return CONCAT11(uVar1,2);
}


// ==== 1da8:0008 GetDAC

/* GetDAC(int, int, void*) */

void __cdecl16far
GetDAC(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_a;
  
  local_1a = 0x1017;
  local_18 = param_1;
  local_16 = param_2;
  local_14 = param_3;
  local_a = param_4;
  int86x(0x10,&local_1a);
  return;
}


// ==== 1da8:004a SetDAC

/* SetDAC(int, int, void*) */

void __cdecl16far
SetDAC(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_a;
  
  local_1a = 0x1012;
  local_18 = param_1;
  local_16 = param_2;
  local_14 = param_3;
  local_a = param_4;
  int86x(0x10,&local_1a);
  return;
}


// ==== 1da8:008c SaveDAC

/* SaveDAC(char*) */

uint __cdecl16far SaveDAC(undefined2 param_1,undefined2 param_2)

{
  uint uVar1;
  int iVar2;
  undefined1 extraout_AH;
  undefined1 local_306 [768];
  int local_6;
  undefined2 local_4;
  
  GetDAC(0,0x100,local_306);
  uVar1 = _dos_creat(param_1,param_2,0,&local_4);
  if (uVar1 == 0) {
    iVar2 = _dos_write(local_4,local_306);
    if ((iVar2 == 0) && (local_6 == 0x300)) {
      _dos_close(local_4);
      return CONCAT11(extraout_AH,1);
    }
    uVar1 = _dos_close(local_4);
  }
  return uVar1 & 0xff00;
}


// ==== 1da8:0106 LoadDAC

/* LoadDAC(char*) */

uint __cdecl16far LoadDAC(undefined2 param_1,undefined2 param_2)

{
  uint uVar1;
  int iVar2;
  undefined1 extraout_AH;
  undefined1 local_306 [768];
  int local_6;
  undefined2 local_4;
  
  uVar1 = _dos_open(param_1,param_2,0,&local_4);
  if (uVar1 == 0) {
    iVar2 = _dos_read(local_4,local_306);
    if ((iVar2 == 0) && (local_6 == 0x300)) {
      SetDAC(0,0x100,local_306);
      _dos_close(local_4);
      return CONCAT11(extraout_AH,1);
    }
    uVar1 = _dos_close(local_4);
  }
  return uVar1 & 0xff00;
}


// ==== 1da8:0182 LoadCPal

/* LoadCPal(char*, COLORTYPE[256]*, int) */

uint __cdecl16far
LoadCPal(undefined2 param_1,undefined2 param_2,int param_3,undefined2 param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  undefined1 extraout_AH;
  int iVar3;
  int local_6;
  undefined2 local_4;
  
  uVar1 = _dos_open(param_1,param_2,0,&local_4);
  if (uVar1 == 0) {
    for (iVar3 = 0; iVar3 < param_5; iVar3 = iVar3 + 1) {
      iVar2 = _dos_read(local_4,param_3 + iVar3 * 0x300,param_4,0x300,&local_6);
      if ((iVar2 != 0) || (local_6 != 0x300)) {
        uVar1 = _dos_close(local_4);
        goto LAB_1da8_01a3;
      }
    }
    _dos_close(local_4);
    uVar1 = CONCAT11(extraout_AH,1);
  }
  else {
LAB_1da8_01a3:
    uVar1 = uVar1 & 0xff00;
  }
  return uVar1;
}


// ==== 1da8:01fd SetColor

/* SetColor(unsigned char, unsigned char, unsigned char, unsigned char) */

void __cdecl16far
SetColor(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  undefined1 local_6;
  undefined1 local_5;
  undefined1 local_4;
  
  local_6 = param_2;
  local_5 = param_3;
  local_4 = param_4;
  SetDAC(param_1,1,&local_6);
  return;
}


// ==== 1da8:022f FadeDAC

/* FadeDAC(COLORTYPE*, int) */

undefined2 __cdecl16far FadeDAC(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  int iVar2;
  undefined2 unaff_SS;
  char local_604 [768];
  byte local_304 [768];
  int local_4;
  
  GetDAC(0,0x100,local_304);
  local_4 = 0;
  while( true ) {
    if (0x1d < local_4) {
      return 0;
    }
    for (iVar1 = 0; iVar1 < 0x100; iVar1 = iVar1 + 1) {
      for (iVar2 = 0; iVar2 < 3; iVar2 = iVar2 + 1) {
        local_604[iVar1 * 3 + iVar2] =
             local_304[iVar1 * 3 + iVar2] +
             (char)((int)(((uint)*(byte *)((int)param_1 + iVar1 * 3 + iVar2) -
                          (uint)local_304[iVar1 * 3 + iVar2]) * local_4) / 0x1e);
      }
    }
    SetDAC(0,0x100,local_604);
    iVar1 = kbhit();
    if (iVar1 != 0) break;
    delay(param_2);
    local_4 = local_4 + 1;
  }
  return 1;
}


// ==== 1da8:030d Viewport

/* Viewport(int, int, int, int) */

void __cdecl16far
Viewport(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  VPX1 = param_1;
  VPX2 = param_3;
  VPY1 = param_2;
  VPY2 = param_4;
  return;
}


// ==== 1da8:032a NoViewport

/* NoViewport() */

void __cdecl16far NoViewport(void)

{
  VPX1 = MxVPX1;
  VPX2 = MxVPX2;
  VPY1 = MxVPY1;
  VPY2 = MxVPY2;
  return;
}


// ==== 1da8:0347 DLine

/* DLine(int, int, int, int, unsigned char) */

void __cdecl16far DLine(int param_1,int param_2,int param_3,int param_4,undefined1 param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_10;
  
  iVar7 = param_3 - param_1 >> 0xf;
  uVar2 = Abs(param_3 - param_1,iVar7);
  iVar8 = param_4 - param_2 >> 0xf;
  uVar3 = Abs(param_4 - param_2,iVar8);
  if ((iVar8 < iVar7) || ((iVar8 <= iVar7 && (uVar3 <= uVar2)))) {
    if (param_3 < param_1) {
      Swap(0x1d32,&param_1);
      Swap(0x1d32,&param_2);
    }
    if (param_2 < param_4) {
      iVar7 = 1;
    }
    else {
      iVar7 = -1;
    }
    iVar4 = param_3 - param_1;
    iVar5 = Abs(param_4 - param_2,param_4 - param_2 >> 0xf);
    iVar6 = iVar5 * 2 - iVar4;
    local_10 = param_2;
    SPixF(param_1,param_2,param_5);
    iVar8 = param_1;
    while (iVar8 = iVar8 + 1, iVar8 <= param_3) {
      if (iVar6 < 0) {
        iVar1 = iVar5 << 1;
      }
      else {
        local_10 = local_10 + iVar7;
        iVar1 = (iVar5 - iVar4) * 2;
      }
      iVar6 = iVar6 + iVar1;
      SPixF(iVar8,local_10,param_5);
    }
  }
  else {
    if (param_4 < param_2) {
      Swap(0x1d32,&param_1);
      Swap(0x1d32,&param_2);
    }
    if (param_1 < param_3) {
      iVar7 = 1;
    }
    else {
      iVar7 = -1;
    }
    iVar4 = param_4 - param_2;
    iVar5 = Abs(param_3 - param_1,param_3 - param_1 >> 0xf);
    iVar8 = param_1;
    iVar6 = iVar5 * 2 - iVar4;
    SPixF(param_1,param_2,param_5);
    local_10 = param_2;
    while (local_10 = local_10 + 1, local_10 <= param_4) {
      if (iVar6 < 0) {
        iVar1 = iVar5 << 1;
      }
      else {
        iVar8 = iVar8 + iVar7;
        iVar1 = (iVar5 - iVar4) * 2;
      }
      iVar6 = iVar6 + iVar1;
      SPixF(iVar8,local_10,CONCAT11((char)((uint)local_10 >> 8),param_5));
    }
  }
  return;
}


// ==== 1da8:0511 DFrame

/* DFrame(int, int, int, int, unsigned char) */

void __cdecl16far DFrame(int param_1,int param_2,int param_3,int param_4,undefined1 param_5)

{
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = 0x1da8;
  if (param_3 < param_1) {
    uVar2 = 0x1d32;
    Swap(0x1da8,&param_1);
  }
  if (param_4 < param_2) {
    Swap(uVar2,&param_2);
  }
  for (iVar1 = param_1; iVar1 <= param_3; iVar1 = iVar1 + 1) {
    SPixF(iVar1,param_2,param_5);
    SPixF(iVar1,param_4,CONCAT11(extraout_AH,param_5));
  }
  for (iVar1 = param_2; iVar1 <= param_4; iVar1 = iVar1 + 1) {
    SPixF(param_1,iVar1,param_5);
    SPixF(param_3,iVar1,CONCAT11(extraout_AH_00,param_5));
  }
  return;
}


// ==== 1da8:05a2 DBox

/* DBox(int, int, int, int, unsigned char) */

void __cdecl16far DBox(int param_1,int param_2,int param_3,int param_4,undefined1 param_5)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = 0x1da8;
  if (param_3 < param_1) {
    uVar3 = 0x1d32;
    Swap(0x1da8,&param_1);
  }
  if (param_4 < param_2) {
    Swap(uVar3,&param_2);
  }
  param_1 = BoundBy(param_1,param_1 >> 0xf,VPX1,VPX1 >> 0xf,VPX2,VPX2 >> 0xf);
  param_3 = BoundBy(param_3,param_3 >> 0xf,VPX1,VPX1 >> 0xf,VPX2,VPX2 >> 0xf);
  param_2 = BoundBy(param_2,param_2 >> 0xf,VPY1,VPY1 >> 0xf,VPY2,VPY2 >> 0xf);
  param_4 = BoundBy(param_4,param_4 >> 0xf,VPY1,VPY1 >> 0xf,VPY2,VPY2 >> 0xf);
  for (iVar1 = param_2; iVar1 <= param_4; iVar1 = iVar1 + 1) {
    for (iVar2 = param_1; iVar2 <= param_3; iVar2 = iVar2 + 1) {
      SPixA(iVar2,iVar1,param_5);
    }
  }
  return;
}


// ==== 1da8:0677 DFill

/* DFill(int, int, unsigned char) */

void __cdecl16far DFill(int param_1,int param_2,char param_3)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int local_a;
  int local_8;
  int local_6;
  
  cVar1 = GPixF(param_1,param_2);
  if (cVar1 != param_3) {
    local_8 = param_1;
    local_a = param_1;
    iVar4 = param_1;
    while ((iVar3 = iVar4, cVar2 = GPixF(iVar3,param_2), cVar2 == cVar1 && (VPX1 <= iVar3))) {
      SPixF(iVar3,param_2,param_3);
      local_8 = iVar3;
      iVar4 = iVar3 + -1;
    }
    if (param_1 < VPX2) {
      while( true ) {
        iVar4 = local_a + 1;
        cVar2 = GPixF(iVar4,param_2);
        if ((cVar2 != cVar1) || (VPX2 < iVar4)) break;
        SPixF(iVar4,param_2,param_3);
        local_a = iVar4;
      }
    }
    if (VPY1 < param_2) {
      for (local_6 = local_8; local_6 <= local_a; local_6 = local_6 + 1) {
        cVar2 = GPixF(local_6,param_2 + -1);
        if (cVar2 == cVar1) {
          DFill(local_6,param_2 + -1,param_3);
        }
      }
    }
    if (param_2 < VPY2) {
      for (local_6 = local_8; local_6 <= local_a; local_6 = local_6 + 1) {
        cVar2 = GPixF(local_6,param_2 + 1);
        if (cVar2 == cVar1) {
          DFill(local_6,param_2 + 1,param_3);
        }
      }
    }
  }
  return;
}


// ==== 1da8:078b ClPage

/* ClPage() */

void __cdecl16far ClPage(void)

{
  uint in_AX;
  
  DBox(0,0,0x13f,199,in_AX & 0xff00);
  return;
}


// ==== 1da8:07a8 DefFont

/* DefFont() */

void __cdecl16far DefFont(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  for (iVar2 = 0; iVar2 < 0x23; iVar2 = iVar2 + 1) {
    ((undefined2 *)&DAT_2729_5e5c)[iVar2 * 2] = 0;
    ((undefined2 *)&FnBas)[iVar2 * 2] = 0;
    for (iVar3 = 0; iVar3 < 0x20; iVar3 = iVar3 + 1) {
      iVar1 = ((undefined2 *)&FnBas)[iVar2 * 2];
      ((undefined2 *)&DAT_2729_5e5c)[iVar2 * 2] =
           ((undefined2 *)&DAT_2729_5e5c)[iVar2 * 2] << 1 | (uint)(iVar1 < 0);
      ((undefined2 *)&FnBas)[iVar2 * 2] = iVar1 << 1;
      if (*(char *)((int)((undefined4 *)&DAT_2729_5ee7)[iVar2] + iVar3) != ' ') {
        ((undefined2 *)&FnBas)[iVar2 * 2] = ((undefined2 *)&FnBas)[iVar2 * 2] | 1;
        ((undefined2 *)&DAT_2729_5e5c)[iVar2 * 2] = ((undefined2 *)&DAT_2729_5e5c)[iVar2 * 2];
      }
    }
  }
  FntDef = 1;
  return;
}


// ==== 1da8:081c COut

/* COut(unsigned char, int, int, unsigned char, int) */

int __cdecl16far COut(char param_1,int param_2,int param_3,undefined1 param_4,uint param_5)

{
  char cVar1;
  undefined2 uVar2;
  byte bVar4;
  uint uVar3;
  undefined1 uVar5;
  undefined1 extraout_AH;
  int iVar6;
  int iVar7;
  uint local_6;
  uint local_4;
  
  if (FntDef == '\0') {
    DefFont();
  }
  cVar1 = Inside(param_1,0,0x61,0,0x7a,0);
  if (cVar1 != '\0') {
    param_1 = param_1 + -0x20;
  }
  if (param_1 == '|') {
    param_1 = '&';
  }
  if ((param_1 == -0x7c) || (param_1 == -0x72)) {
    param_1 = 'c';
  }
  if ((param_1 == -0x6c) || (param_1 == -0x67)) {
    param_1 = 'd';
  }
  if ((param_1 == -0x7f) || (param_1 == -0x66)) {
    param_1 = 'e';
  }
  if (param_1 == -8) {
    param_1 = '@';
  }
  uVar2 = Inside(param_1,0,0x20,0,0x65,0);
  bVar4 = (byte)((uint)uVar2 >> 8);
  if ((char)uVar2 == '\0') {
    iVar6 = (uint)bVar4 << 8;
  }
  else {
    uVar3 = CONCAT11(bVar4,param_1 - 0x20U);
    for (iVar6 = 0; uVar5 = (undefined1)(uVar3 >> 8), iVar6 < 5; iVar6 = iVar6 + 1) {
      local_4 = ((undefined2 *)&DAT_2729_5e5c)[(((byte)(param_1 - 0x20U) / 10) * 5 + iVar6) * 2];
      uVar3 = LXURSH_();
      local_6 = uVar3;
      for (iVar7 = 0; iVar7 < 3; iVar7 = iVar7 + 1) {
        if ((local_6 & 1) != 0) {
          SPixF((param_2 + 2) - iVar7,param_3 + iVar6,param_4);
        }
        if (((local_6 & 1) == 0) && (-1 < (int)param_5)) {
          SPixF((param_2 + 2) - iVar7,param_3 + iVar6,param_5 & 0xff);
        }
        uVar3 = local_4 >> 1;
        local_6 = (uint)(CONCAT12((local_4 & 1) != 0,local_6) >> 1);
        local_4 = uVar3;
      }
    }
    if (-1 < (int)param_5) {
      DFrame(param_2 + 3,param_3,param_2 + 3,param_3 + 4,CONCAT11(uVar5,(undefined1)param_5));
      uVar5 = extraout_AH;
    }
    iVar6 = CONCAT11(uVar5,1);
  }
  return iVar6;
}


// ==== 1da8:09d5 CSLen

/* CSLen(unsigned char*) */

int __cdecl16far CSLen(char *param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if ((char *)param_1 == (char *)0x0 && param_1._2_2_ == 0) {
    iVar1 = 0;
  }
  else {
    while ((*param_1 != '\0' && (iVar1 < 0x50))) {
      if ((*param_1 == -0x80) || (*param_1 == -0x18)) {
        param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 2);
      }
      else {
        param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
        iVar1 = iVar1 + 1;
      }
    }
  }
  return iVar1;
}


// ==== 1da8:0a1d SOut

/* SOut(unsigned char*, int, int, unsigned char, int, unsigned char) */

void __cdecl16far
SOut(char *param_1,int param_2,undefined2 param_3,char param_4,undefined2 param_5,char param_6)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (param_6 != '\0') {
    iVar1 = CSLen((char *)param_1,param_1._2_2_);
    param_2 = param_2 + ((uint)(param_6 == '\x02') - iVar1 * ((uint)(param_6 == '\x02') * 2 + 2));
  }
  for (; (*param_1 != '\0' && (iVar2 < 0x50)); iVar2 = iVar2 + 1) {
    if (*param_1 == -0x80) {
      param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
      param_4 = *param_1;
    }
    else {
      COut(*param_1,param_2,param_3,param_4,param_5);
      param_2 = param_2 + 4;
    }
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
  }
  return;
}


// ==== 1da8:0aaf SOutS

/* SOutS(unsigned char*, int, int, unsigned char, unsigned char, unsigned char) */

void __cdecl16far
SOutS(undefined2 param_1,undefined2 param_2,int param_3,int param_4,undefined1 param_5,
     undefined1 param_6,undefined1 param_7)

{
  undefined1 extraout_AH;
  
  SOut(param_1,param_2,param_3 + 1,param_4 + 1,CONCAT11(0xff,param_6),0xffff,param_7);
  SOut(param_1,param_2,param_3,param_4,CONCAT11(0xff,param_5),0xffff,CONCAT11(extraout_AH,param_7));
  return;
}


// ==== 1da8:0afa TOut

/* TOut(unsigned char*, int, int, unsigned char, int, unsigned char) */

void __cdecl16far
TOut(char *param_1,undefined2 param_2,undefined2 param_3,int param_4,undefined1 param_5,
    undefined2 param_6,undefined1 param_7)

{
  undefined4 local_6;
  
  local_6 = (char *)CONCAT22(param_2,param_1);
  while (*local_6 != '\0') {
    if (*local_6 == '|') {
      *local_6 = '\0';
      SOut(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
      *local_6 = '|';
      param_4 = param_4 + 6;
      param_1 = (char *)local_6 + 1;
      param_2 = local_6._2_2_;
    }
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  SOut(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}


// ==== 1da8:0b83 TOutS

/* TOutS(unsigned char*, int, int, unsigned char, int, unsigned char) */

void __cdecl16far
TOutS(char *param_1,undefined2 param_2,undefined2 param_3,int param_4,undefined1 param_5,
     undefined1 param_6,undefined1 param_7)

{
  undefined4 local_6;
  
  local_6 = (char *)CONCAT22(param_2,param_1);
  while (*local_6 != '\0') {
    if (*local_6 == '|') {
      *local_6 = '\0';
      SOutS(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
      *local_6 = '|';
      param_4 = param_4 + 6;
      param_1 = (char *)local_6 + 1;
      param_2 = local_6._2_2_;
    }
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  SOutS(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}


// ==== 1da8:0c0e TOutSt

/* TOutSt(unsigned char*, int*, int*) */

void __cdecl16far TOutSt(char *param_1,int *param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = 0;
  *param_2 = 0;
  *param_3 = 1;
  while (*param_1 != '\0') {
    iVar1 = iVar1 + 1;
    if (*param_2 < iVar1) {
      *param_2 = iVar1;
    }
    if (*param_1 == '|') {
      iVar1 = 0;
      *param_3 = *param_3 + 1;
    }
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
  }
  return;
}


// ==== 1da8:0c55 FUN_1da8_0c55

void __cdecl16far FUN_1da8_0c55(void)

{
  MxVPX2 = MaxX;
  MxVPY2 = MaxY;
  VPX1 = MxVPX1;
  VPY1 = MxVPY1;
  VPX2 = MaxX;
  VPY2 = MaxY;
  return;
}


// ==== 1da8:0c7e SPixF

/* SPixF(int, int, unsigned char) */

void __cdecl16far SPixF(int param_1,int param_2,undefined1 param_3)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_1 >> 0xf,VPX1,VPX1 >> 0xf,VPX2,VPX2 >> 0xf);
  if (cVar1 != '\0') {
    cVar1 = Inside(param_2,param_2 >> 0xf,VPY1,VPY1 >> 0xf,VPY2,VPY2 >> 0xf);
    if (cVar1 != '\0') {
      SPixA(param_1,param_2,param_3);
    }
  }
  return;
}


// ==== 1da8:0cd5 GPixF

/* GPixF(int, int) */

uint __cdecl16far GPixF(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = Inside(param_1,param_1 >> 0xf,MxVPX1,MxVPX1 >> 0xf,MxVPX2,MxVPX2 >> 0xf);
  if (((char)uVar1 == '\0') ||
     (uVar1 = Inside(param_2,param_2 >> 0xf,MxVPY1,MxVPY1 >> 0xf,MxVPY2,MxVPY2 >> 0xf),
     (char)uVar1 == '\0')) {
    return uVar1 & 0xff00;
  }
  uVar1 = GPixA(param_1,param_2);
  return uVar1;
}


// ==== 1e7a:000d InitMouse

/* InitMouse() */

undefined2 __cdecl16far InitMouse(void)

{
  int local_12;
  undefined2 local_10;
  
  local_12 = 0;
  int86(0x33,&local_12);
  if (local_12 != -1) {
    local_10 = 0;
  }
  uRam0002ee04 = local_12 == -1;
  return local_10;
}


// ==== 1e7a:0045 Mousebut

/* Mousebut() */

uint __cdecl16far Mousebut(void)

{
  uint in_AX;
  undefined1 extraout_AH;
  uint uVar1;
  undefined2 local_12;
  undefined1 local_10;
  
  if (cRam0002ee04 == '\0') {
    uVar1 = in_AX & 0xff00;
  }
  else {
    local_12 = 3;
    int86(0x33,&local_12);
    uVar1 = CONCAT11(extraout_AH,local_10);
  }
  return uVar1;
}


// ==== 1e7a:0074 MouseX

/* MouseX() */

uint __cdecl16far MouseX(void)

{
  undefined2 local_12 [2];
  uint local_e;
  
  if (cRam0002ee04 == '\0') {
    local_e = 0;
  }
  else {
    local_12[0] = 3;
    int86(0x33,local_12);
    local_e = local_e >> 1;
  }
  return local_e;
}


// ==== 1e7a:00a5 MouseY

/* MouseY() */

undefined2 __cdecl16far MouseY(void)

{
  undefined2 local_12 [3];
  undefined2 local_c;
  
  if (cRam0002ee04 == '\0') {
    local_c = 0;
  }
  else {
    local_12[0] = 3;
    int86(0x33,local_12);
  }
  return local_c;
}


// ==== 1e7a:00d4 DefCBA

/* WARNING: Instruction at (ram,0x0001b802) overlaps instruction at (ram,0x0001b801)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DefCBA(int) */

uint * __cdecl16far
DefCBA(byte *param_1,byte *param_2,int param_3,int param_4,undefined2 param_5,char *param_6,
      char param_7)

{
  char *pcVar1;
  uint *puVar2;
  byte *pbVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  uint *puVar7;
  long *plVar8;
  uint *in_AX;
  byte bVar10;
  uint *puVar9;
  undefined2 in_CX;
  uint uVar11;
  int extraout_DX;
  uint *extraout_DX_00;
  int extraout_DX_01;
  FILE *in_DX;
  char cVar12;
  uint uVar13;
  int iVar14;
  FILE *pFVar15;
  byte *pbVar16;
  byte *pbVar17;
  byte *pbVar18;
  int iVar19;
  int unaff_SI;
  uint *puVar20;
  undefined2 *puVar21;
  uint *unaff_DI;
  undefined2 uVar22;
  uint *puVar23;
  undefined2 uVar24;
  uint *unaff_ES;
  uint *unaff_SS;
  bool bVar25;
  uint *in_stack_00000002;
  undefined1 uStackY_48;
  uint auStackY_47 [21];
  undefined2 uStackY_1c;
  undefined2 uStackY_1a;
  char *pcStackY_18;
  FILE *pFStackY_16;
  uint *puStackY_14;
  uint *puVar26;
  uint *puVar27;
  uint *in_stack_0000fff4;
  uint *in_stack_0000fff6;
  undefined2 local_8;
  undefined4 local_6;
  
  for (local_8 = 0; (int)local_8 < 8; local_8 = local_8 + 1) {
    ((undefined *)&CBA)[local_8] = 0;
    iVar14 = ((int)(byte *)param_1 * 8 + local_8) * 4;
    in_AX = (uint *)*(undefined2 *)(iVar14 + 0x7b78);
    in_DX = (FILE *)*(undefined2 *)(iVar14 + 0x7b76);
    local_6 = (FILE *)CONCAT22(in_AX,in_DX);
    for (in_stack_0000fff6 = (uint *)0x0; (int)in_stack_0000fff6 < 8;
        in_stack_0000fff6 = (uint *)((int)in_stack_0000fff6 + 1)) {
      ((undefined *)&CBA)[local_8] = ((undefined *)&CBA)[local_8] << 1;
      if (*(char *)((int)in_stack_0000fff6 + (int)(in_DX->_shortbuf + -0x27)) != ' ') {
        ((undefined *)&CBA)[local_8] = ((undefined *)&CBA)[local_8] | 1;
      }
      unaff_ES = in_AX;
    }
  }
  uRam0002ee02 = 3;
  uRam0002ee03 = 3;
  if ((byte *)0x7 < (byte *)param_1 + -1) {
    return in_AX;
  }
  pFVar15 = (FILE *)((int)((byte *)param_1 + -1) * 2);
  uVar22 = 0x1000;
  uVar24 = (undefined2)((ulong)param_1 >> 0x10);
  switch((byte *)param_1) {
  case (byte *)0x1:
    pcVar1 = (char *)((int)auStackY_47 + unaff_SI + 0x45);
    *pcVar1 = *pcVar1 + (char)((uint)in_CX >> 8);
    puStackY_14 = (uint *)0x894e;
    GPixA();
    puStackY_14 = (uint *)0x895b;
    cVar6 = Inside();
    if (cVar6 == '\0') {
      puStackY_14 = (uint *)0x8987;
      GPixA();
      puStackY_14 = (uint *)0x8994;
      cVar6 = Inside();
      if (cVar6 == '\0') {
        *(int *)((byte *)param_1 + 6) = *(int *)((byte *)param_1 + 6) + -9;
        ((byte *)param_1 + 8)[0] = 0;
        ((byte *)param_1 + 8)[1] = 0;
        puVar7 = *(uint **)param_1;
        *(uint **)((byte *)param_1 + 4) = puVar7;
        return puVar7;
      }
    }
    if ((0x94 < *(int *)((byte *)param_1 + 2)) && (0 < *(int *)((byte *)param_1 + 0xe))) {
      ((byte *)param_1 + 0xe)[0] = 0;
      ((byte *)param_1 + 0xe)[1] = 0;
    }
    puStackY_14 = (uint *)0x8a02;
    GPixA();
    puStackY_14 = (uint *)0x8a0f;
    puVar7 = (uint *)Inside();
    if ((char)puVar7 != '\0') {
      *(int *)((byte *)param_1 + 6) = *(int *)((byte *)param_1 + 6) + -2;
      ((byte *)param_1 + 8)[0] = 0;
      ((byte *)param_1 + 8)[1] = 0;
      ((byte *)param_1 + 0xc)[0] = 200;
      ((byte *)param_1 + 0xc)[1] = 0;
    }
    return puVar7;
  case (byte *)0x2:
    while( true ) {
      puStackY_14 = (uint *)(local_6._2_2_ * 0x34 + 0x1e01);
      pcStackY_18 = (char *)s__CONTENTS_2729_5b33 + 8;
      pFStackY_16 = (FILE *)uVar22;
      CreateASprite();
      puStackY_14 = (uint *)(local_6._2_2_ * 0x34 + 0x1ed1);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_CLONK___Advanced_Players_Edition_2729_5b57 + 0xb;
      CreateASprite();
      puStackY_14 = (uint *)(local_6._2_2_ * 0x34 + 0x1fa1);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_Please_mark_all_players_who_want_2729_5b78 + 0x11;
      CreateASprite();
      uVar13 = local_6._2_2_ + 1;
      local_6 = (FILE *)((ulong)uVar13 << 0x10);
      if (3 < (int)uVar13) break;
      puStackY_14 = (uint *)((undefined *)&FireSpr + uVar13 * 0x34);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_Warning__This_is_not_a_legal_IRQ_2729_5aa1 + 0x23;
      CreateASprite();
      puStackY_14 = (uint *)(uVar13 * 0xd + 0x8ad);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_Options_2729_5aeb + 2;
      CreateBSprite();
      puStackY_14 = (uint *)((undefined *)&RckSpr + uVar13 * 0x34);
      pFStackY_16 = (FILE *)0x2331;
      uVar22 = 0x2331;
      pcStackY_18 = (char *)s_About_CLONK_Help_Keyboard_Contro_2729_5af3 + 0x21;
      CreateASprite();
    }
    for (iVar14 = 0; iVar14 < 6; iVar14 = iVar14 + 1) {
      puStackY_14 = (uint *)(iVar14 * 0xd + 0x7b6);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_Unregistered_copy__2729_5bae + 0x12;
      CreateBSprite();
    }
    for (local_6._0_2_ = (FILE *)0x0; (int)(FILE *)local_6 < 2;
        local_6._0_2_ = (FILE *)((int)(FILE *)local_6 + 1)) {
      for (local_6._2_2_ = 0; (int)local_6._2_2_ < 6; local_6._2_2_ = local_6._2_2_ + 1) {
        puStackY_14 = (uint *)((int)(FILE *)local_6 * 0x4e + local_6._2_2_ * 0xd + 0x804);
        pFStackY_16 = (FILE *)0x2331;
        pcStackY_18 = (char *)s_Options_2729_5c10;
        CreateBSprite();
      }
    }
    puStackY_14 = (uint *)0x8a0;
    pFStackY_16 = (FILE *)0x2331;
    pcStackY_18 = (char *)s_Player_Name_Rank_Score_Rnds_Avg_Q_2729_5c30 + 8;
    CreateBSprite();
    for (local_6._2_2_ = 0; (int)local_6._2_2_ < 2; local_6._2_2_ = local_6._2_2_ + 1) {
      puStackY_14 = (uint *)((undefined *)&MonSpr + local_6._2_2_ * 0x9c);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_Players_marked___02d_2729_5c63 + 5;
      CreateASprite();
      puStackY_14 = (uint *)(local_6._2_2_ * 0x9c + 0x20a5);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_No_player_selected_2729_5c8b + 6;
      CreateASprite();
      puStackY_14 = (uint *)(local_6._2_2_ * 0x9c + 0x20d9);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_At_least_one_player_needs_to_joi_2729_5cb1 + 9;
      CreateASprite();
    }
    for (local_6._2_2_ = 0; uVar22 = 0x2331, (int)local_6._2_2_ < 9;
        local_6._2_2_ = local_6._2_2_ + 1) {
      puStackY_14 = (uint *)((undefined *)&WipfSpr + local_6._2_2_ * 0x34);
      pFStackY_16 = (FILE *)0x2331;
      pcStackY_18 = (char *)s_Please_register_your_copy_of_CLO_2729_5cee + 8;
      CreateASprite();
    }
  case (byte *)0x4:
    puStackY_14 = (uint *)0x21a9;
    pcStackY_18 = (char *)s_RedWolf_Design_CLONK_A_P_E__2729_5d12 + 3;
    pFStackY_16 = (FILE *)uVar22;
    puVar7 = (uint *)CreateASprite();
    return puVar7;
  case (byte *)0x3:
    do {
      if (local_6._2_2_ != 0) {
        local_6 = (FILE *)CONCAT22(local_6._2_2_,(FILE *)((int)(FILE *)local_6 + 1));
      }
      do {
        do {
          iVar14 = local_6._2_2_ + 1;
          local_6 = (FILE *)CONCAT22(iVar14,(FILE *)local_6);
          if (0x14 < iVar14) {
            if (Tick3 == '\0') {
              if ((FILE *)local_6 != DAT_2729_379e) {
                DAT_2729_379e = (FILE *)local_6;
                local_8 = 0x100;
              }
              if (DAT_2729_254a != DAT_2729_379a) {
                DAT_2729_379a = DAT_2729_254a;
                local_8 = 0x100;
              }
              if ((DAT_2729_4b95 != '\0') && (DAT_2729_2550 != caphas2)) {
                caphas2 = DAT_2729_2550;
                local_8 = 0x100;
              }
            }
            return (uint *)(local_8 >> 8);
          }
        } while (*(int *)((int)(undefined2 *)&DAT_2729_2546 + iVar14 * 0x13) < 0);
        puStackY_14 = (uint *)0x1000;
        pFStackY_16 = (FILE *)0x8bf2;
        MoveMan();
      } while (*(int *)((int)(undefined2 *)&DAT_2729_2546 + iVar14 * 0x13) == 0xb);
    } while( true );
  case (byte *)0x5:
    while( true ) {
      pFVar15->_IO_read_base = param_6;
      plVar8 = random((long *)&DAT_2729_000a);
      unaff_ES = (uint *)((ulong)local_6 >> 0x10);
      iVar14 = (int)local_6;
      *(undefined2 *)(iVar14 + 10) = plVar8 + 0x14;
      *(undefined2 *)(iVar14 + 0xe) = 0;
      *(undefined2 *)(iVar14 + 0xc) = 0;
      if (param_7 == '\0') {
        *(undefined2 *)(iVar14 + 0x10) = 0xffff;
      }
      else {
        *(undefined2 *)(iVar14 + 0x10) = 0;
      }
      *(undefined1 *)(iVar14 + 0x12) = 0;
      pFVar15 = (FILE *)(iVar14 + 0x13);
      local_6 = (FILE *)CONCAT22(unaff_ES,pFVar15);
      if ((FILE *)((byte *)param_1 + (int)(byte *)param_2 * 0x13) <= pFVar15) break;
      plVar8 = random((long *)(param_4 - param_3));
      local_6->_flags = param_3 + (int)plVar8;
      *(undefined2 *)(iVar14 + 0x15) = param_5;
      *(int *)(iVar14 + 0x17) = local_6->_flags;
      plVar8 = random((long *)0x8);
      *(undefined2 *)(iVar14 + 0x1b) = plVar8;
    }
    *(uint **)((byte *)param_1 + 10) = param_2._2_2_;
    return param_2._2_2_;
  case (byte *)0x6:
    while( true ) {
      iVar14 = (int)(FILE *)local_6;
      pFVar15 = (FILE *)((int)(FILE *)local_6 + 0x14);
      local_6 = (FILE *)CONCAT22(local_6._2_2_,pFVar15);
      iVar19 = unaff_SI + -1;
      if (unaff_SI == 0) break;
      unaff_SI = iVar19;
      if ((*(uint *)(iVar14 + 0x16) & 3) != 0) {
        fflush(pFVar15);
        unaff_DI = (uint *)((int)unaff_DI + 1);
      }
    }
    return unaff_DI;
  case (byte *)0x8:
    pbVar17 = (byte *)(unaff_SI + -1);
    LOCK();
    *(int *)(pbVar17 + (int)(pFVar15->_shortbuf + -0x27)) = (int)(char)in_AX * (int)(char)in_CX;
    UNLOCK();
switchD_1000_1c85_caseD_f:
    param_1 = (byte *)CONCAT22(param_1._2_2_,pbVar17);
    local_8 = (int)in_DX << 8;
    if ((int)in_stack_0000fff4 < 0) {
      in_stack_0000fff4 = (uint *)0x6;
    }
    puStackY_14 = auStackY_47;
    pcStackY_18 = (char *)(local_6._2_2_ & 1);
    if (((ulong)local_6 & 0x1000000) == 0) {
      puVar7 = in_stack_00000002 + 4;
      uStackY_1a = 6;
    }
    else {
      uStackY_1a = 8;
      puVar7 = in_stack_00000002 + 5;
    }
    uStackY_1c = 0x1ecd;
    puVar9 = in_stack_0000fff4;
    pFStackY_16 = in_DX;
    _REALCVT();
    puVar20 = auStackY_47;
    puVar23 = in_stack_00000002;
    puVar27 = unaff_SS;
LAB_1000_1ed2:
    cVar6 = (char)((uint)puVar23 >> 8);
    puVar26 = in_stack_0000fff4;
    if (((ulong)local_6 & 0x80000) == 0) goto LAB_1000_1ef1;
    if ((int)in_stack_0000fff6 < 1) goto LAB_1000_1ef1;
LAB_1000_1ee0:
    cVar6 = (char)((uint)puVar23 >> 8);
    puVar27 = (uint *)0x1ee3;
    FUN_1000_1bce();
    if ((char)*puVar20 == '-') {
      puVar9 = (uint *)((int)puVar9 + -1);
    }
    puVar26 = in_stack_0000fff4;
    if ((uint *)(extraout_DX - (int)puVar9) != (uint *)0x0 && (int)puVar9 <= extraout_DX) {
      puVar26 = (uint *)(extraout_DX - (int)puVar9);
    }
LAB_1000_1ef1:
    if ((char)*puVar20 != '-') {
      if (cVar6 == '\0') goto LAB_1000_1f12;
      puVar20 = (uint *)((int)puVar20 + -1);
      *(char *)puVar20 = cVar6;
    }
    if ((0 < (int)puVar26) && (puVar9 = puVar27, (int)puVar27 < 0)) {
      puVar26 = (uint *)((int)puVar26 + -1);
    }
LAB_1000_1f12:
    FUN_1000_1bce();
    puVar23 = unaff_SS;
LAB_1000_1f15:
    pFVar15 = (FILE *)local_6;
    if ((local_6._2_2_ & 5) == 5) {
      if (local_8._1_1_ == 'o') {
        if ((int)puVar26 < 1) {
          puVar26 = (uint *)0x1;
        }
      }
      else if ((local_8._1_1_ == 'x') || (local_8._1_1_ == 'X')) {
        local_6 = (FILE *)((ulong)local_6 | 0x400000);
        in_stack_0000fff6 = in_stack_0000fff6 + -1;
        bVar25 = (int)puVar26 < 2;
        puVar26 = puVar26 + -1;
        if (bVar25) {
          puVar26 = (uint *)0x0;
        }
      }
    }
    iVar14 = (int)puVar9 + (int)puVar26;
    if (((ulong)local_6 & 0x20000) == 0) {
      for (; iVar14 < (int)in_stack_0000fff6;
          in_stack_0000fff6 = (uint *)((int)in_stack_0000fff6 + -1)) {
        FUN_1000_1bdb();
      }
    }
    if (((ulong)local_6 & 0x400000) != 0) {
      FUN_1000_1bdb();
      FUN_1000_1bdb();
    }
    if (0 < (int)puVar26) {
      iVar14 = iVar14 - (int)puVar26;
      in_stack_0000fff6 = (uint *)((int)in_stack_0000fff6 - (int)puVar26);
      cVar6 = (char)*puVar20;
      if (((cVar6 == '-') || (cVar6 == ' ')) || (cVar6 == '+')) {
        puVar20 = (uint *)((int)puVar20 + 1);
        FUN_1000_1bdb();
        iVar14 = iVar14 + -1;
        in_stack_0000fff6 = (uint *)((int)in_stack_0000fff6 + -1);
        puVar26 = extraout_DX_00;
      }
      for (; puVar26 != (uint *)0x0; puVar26 = (uint *)((int)puVar26 + -1)) {
        FUN_1000_1bdb();
        iVar14 = extraout_DX_01;
      }
    }
    local_6._0_2_ = pFVar15;
    if (iVar14 != 0) {
      in_stack_0000fff6 = (uint *)((int)in_stack_0000fff6 - iVar14);
      do {
        puVar2 = puVar20;
        puVar20 = (uint *)((int)puVar20 + 1);
        *(char *)&((FILE *)local_6)->_flags = (char)*puVar2;
        local_6._0_2_ = (FILE *)((int)&((FILE *)local_6)->_flags + 1);
        cVar12 = (char)pFStackY_16;
        cVar6 = (char)pFStackY_16 + -1;
        pFStackY_16 = (FILE *)CONCAT11(pFStackY_16._1_1_,cVar6);
        if (cVar6 == '\0' || cVar12 < '\x01') {
          FUN_1000_1be4();
        }
        iVar14 = iVar14 + -1;
      } while (iVar14 != 0);
    }
    if (0 < (int)in_stack_0000fff6) {
      do {
        FUN_1000_1bdb();
        in_stack_0000fff6 = (uint *)((int)in_stack_0000fff6 + -1);
      } while (in_stack_0000fff6 != (uint *)0x0);
    }
LAB_1000_1c24:
    uVar22 = (undefined2)((ulong)param_1 >> 0x10);
    pbVar16 = (byte *)param_1;
LAB_1000_1c27:
    pbVar18 = pbVar16 + 1;
    bVar5 = *pbVar16;
    if (bVar5 == 0) goto LAB_1000_2022;
    cVar6 = (char)pFStackY_16;
    pbVar17 = pbVar18;
    if (bVar5 == 0x25) {
      pbVar17 = pbVar16 + 2;
      bVar5 = *pbVar18;
      if (bVar5 != 0x25) goto code_r0x00011c4b;
    }
    *(byte *)&((FILE *)local_6)->_flags = bVar5;
    local_6._0_2_ = (FILE *)((int)&((FILE *)local_6)->_flags + 1);
    cVar12 = (char)pFStackY_16 + -1;
    pFStackY_16 = (FILE *)CONCAT11(pFStackY_16._1_1_,cVar12);
    pbVar16 = pbVar17;
    if (cVar12 == '\0' || cVar6 < '\x01') {
      FUN_1000_1be4();
    }
    goto LAB_1000_1c27;
  }
switchD_1000_e8ea_caseD_7:
  _VPTR();
  puStackY_14 = (uint *)0x1;
  pFStackY_16 = (FILE *)0x21e5;
  _VRAM();
LAB_1000_2205:
  local_6 = (FILE *)CONCAT22(local_6._2_2_ + 1,(FILE *)local_6);
  iVar14 = unaff_SI;
  do {
    pbVar3 = param_2;
    if ((int)(uint)FUN_2729_8c4d < (int)local_6._2_2_) {
      local_6 = (FILE *)(ulong)CONCAT12(FUN_2729_8c4d,(int)(FILE *)local_6 + __wscroll);
    }
    if ((int)(uint)FUN_2729_8c4d < (int)(FILE *)local_6) {
      puStackY_14 = (uint *)(uint)FUN_2729_8c4d;
      pFStackY_16 = (FILE *)0x1;
      pcStackY_18 = (char *)0x2243;
      _SCROLL();
      local_6 = (FILE *)CONCAT22(local_6._2_2_,(FILE *)((int)(FILE *)local_6 + -1));
    }
    unaff_SI = iVar14 + -1;
    if (iVar14 == 0) {
      _VideoInt();
      return (uint *)(local_8 >> 8);
    }
    param_2 = (byte *)CONCAT22(param_2._2_2_,(byte *)param_2 + 1);
    local_8 = (uint)*pbVar3 << 8;
    iVar14 = unaff_SI;
    switch(*pbVar3) {
    case 7:
      _VideoInt();
      break;
    case 8:
      if ((int)(uint)FUN_2729_8c4d < (int)local_6._2_2_) {
        local_6 = (FILE *)CONCAT22(local_6._2_2_ + -1,(FILE *)local_6);
      }
      break;
    default:
      goto switchD_1000_2184_caseD_9;
    case 10:
      local_6 = (FILE *)CONCAT22(local_6._2_2_,(FILE *)((int)&((FILE *)local_6)->_flags + 1));
      break;
    case 0xd:
      local_6 = (FILE *)(ulong)CONCAT12(FUN_2729_8c4d,(FILE *)local_6);
    }
  } while( true );
code_r0x00011c4b:
  puVar9 = (uint *)0x0;
  puVar26 = (uint *)0x0;
  local_6 = (FILE *)CONCAT22(0x20,(FILE *)local_6);
  bVar4 = 0;
  in_stack_00000002 = puVar7;
  in_stack_0000fff4 = (uint *)&DAT_3000_728f;
  in_stack_0000fff6 = (uint *)&DAT_3000_728f;
  do {
    in_DX = (FILE *)(uint)bVar5;
    if (0x5f < (byte)(bVar5 - 0x20)) goto switchD_1000_1c85_caseD_13;
    cVar6 = *(char *)((byte)(bVar5 - 0x20) + 0x8beb);
    cVar12 = cVar6 * '\x02';
    bVar10 = (byte)((uint)puVar9 >> 8);
    puVar20 = in_stack_0000fff4;
    puVar7 = in_stack_0000fff6;
    switch(cVar6) {
    case '\0':
      if (bVar10 != 0) goto switchD_1000_1c85_caseD_13;
      if (bVar4 != 0x2b) {
        bVar4 = bVar5;
      }
      break;
    case '\x01':
      if (bVar10 != 0) goto switchD_1000_1c85_caseD_13;
      local_6 = (FILE *)((ulong)local_6 | 0x10000);
      break;
    case '\x02':
      puVar7 = (uint *)*in_stack_00000002;
      in_stack_00000002 = in_stack_00000002 + 1;
      if (bVar10 < 2) {
        if ((int)puVar7 < 0) {
          puVar7 = (uint *)-(int)puVar7;
          local_6 = (FILE *)((ulong)local_6 | 0x20000);
        }
        puVar9 = (uint *)0x300;
      }
      else {
        if (bVar10 != 4) goto switchD_1000_1c85_caseD_13;
        puVar9 = (uint *)0x500;
        puVar20 = puVar7;
        puVar7 = in_stack_0000fff6;
      }
      break;
    case '\x03':
      if (bVar10 != 0) goto switchD_1000_1c85_caseD_13;
      local_6 = (FILE *)((ulong)local_6 | 0x20000);
      break;
    case '\x04':
      if (3 < bVar10) goto switchD_1000_1c85_caseD_13;
      puVar9 = (uint *)0x400;
      puVar20 = (uint *)((int)in_stack_0000fff4 + 1);
      break;
    case '\x05':
switchD_1000_1c85_caseD_5:
      puVar23 = (uint *)(int)(char)(bVar5 - 0x30);
      if (bVar10 < 3) {
        puVar9 = (uint *)0x200;
        LOCK();
        UNLOCK();
        puVar7 = puVar23;
        if (-1 < (int)in_stack_0000fff6) {
          puVar7 = puVar23 + (int)in_stack_0000fff6 * 5;
        }
      }
      else {
        if (bVar10 != 4) {
switchD_1000_1c85_caseD_13:
          do {
            FUN_1000_1bdb();
            pbVar3 = pbVar18;
            pbVar18 = pbVar18 + 1;
          } while (*pbVar3 != 0);
LAB_1000_2022:
          if ((char)pFStackY_16 < 'P') {
            FUN_1000_1be4();
          }
          if (pcStackY_18 != (char *)0x0) {
            puStackY_14 = (uint *)&DAT_3000_728f;
          }
          return puStackY_14;
        }
        LOCK();
        UNLOCK();
        puVar20 = puVar23;
        if (in_stack_0000fff4 != (uint *)0x0) {
          puVar20 = puVar23 + (int)in_stack_0000fff4 * 5;
        }
      }
      break;
    case '\x06':
      local_6 = (FILE *)((ulong)local_6 | 0x100000);
      goto LAB_1000_1cbd;
    case '\a':
      local_6 = (FILE *)((ulong)local_6 | 0x1000000);
    case '\b':
      local_6 = (FILE *)((ulong)local_6 & 0xffefffff);
      goto LAB_1000_1cbd;
    case '\t':
      if (bVar10 != 0) goto switchD_1000_1c85_caseD_5;
      if (((ulong)local_6 & 0x20000) == 0) {
        local_6 = (FILE *)((ulong)local_6 | 0x80000);
        puVar9 = (uint *)0x100;
      }
      break;
    case '\n':
      goto switchD_1000_1c85_caseD_a;
    case '\v':
      uVar13 = CONCAT11(8,cVar12);
      goto LAB_1000_1d76;
    case '\f':
      uVar13 = CONCAT11(10,cVar12);
      goto LAB_1000_1d76;
    case '\r':
      uVar13 = CONCAT11(0x10,bVar5 - 0x17);
LAB_1000_1d76:
      uVar11 = 0;
      local_8 = (uint)bVar5 << 8;
      puVar23 = (uint *)*in_stack_00000002;
      goto LAB_1000_1d96;
    case '\x0e':
      param_1 = (byte *)CONCAT22(uVar22,pbVar17);
      puVar9 = (uint *)&uStackY_48;
      puVar7 = in_stack_00000002 + 1;
      if (((ulong)local_6 & 0x200000) != 0) {
        puVar7 = in_stack_00000002 + 2;
        FUN_1000_1b9c();
        puVar9 = auStackY_47;
        uStackY_48 = 0x3a;
      }
      puVar27 = (uint *)0x1e12;
      puVar23 = unaff_SS;
      FUN_1000_1b9c();
      *(undefined1 *)puVar9 = 0;
      local_8 = (uint)bVar5 << 8;
      puVar20 = (uint *)&uStackY_48;
      puVar9 = (uint *)((int)puVar9 - (int)puVar20);
      in_stack_0000fff4 = puVar26;
      goto LAB_1000_1ed2;
    case '\x0f':
      goto switchD_1000_1c85_caseD_f;
    case '\x10':
      param_1 = (byte *)CONCAT22(uVar22,pbVar17);
      local_8 = (uint)bVar5 << 8;
      puVar7 = in_stack_00000002 + 1;
      puVar20 = auStackY_47;
      auStackY_47[0] = *in_stack_00000002 & 0xff;
      puVar9 = (uint *)0x1;
      puVar23 = unaff_SS;
      goto LAB_1000_1f15;
    case '\x11':
      param_1 = (byte *)CONCAT22(uVar22,pbVar17);
      local_8 = (uint)bVar5 << 8;
      if (((ulong)local_6 & 0x200000) == 0) {
        puVar20 = (uint *)*in_stack_00000002;
        puVar7 = in_stack_00000002 + 1;
        puVar23 = (uint *)0x2729;
        bVar25 = puVar20 == (uint *)0x0;
      }
      else {
        puVar23 = (uint *)((ulong)*(uint **)in_stack_00000002 >> 0x10);
        puVar20 = (uint *)*(uint **)in_stack_00000002;
        puVar7 = in_stack_00000002 + 2;
        bVar25 = puVar23 == (uint *)0x0 && puVar20 == (uint *)0x0;
      }
      if (bVar25) {
        puVar23 = (uint *)0x2729;
        puVar20 = (uint *)&DAT_2729_8be4;
      }
      puVar27 = (uint *)0x1e83;
      FUN_1000_1bce();
      if (puVar27 < puVar9) {
        puVar9 = puVar27;
      }
      goto LAB_1000_1f15;
    case '\x12':
      if (((ulong)local_6 & 0x200000) == 0) {
        puVar21 = (undefined2 *)*in_stack_00000002;
        puVar7 = in_stack_00000002 + 1;
        uVar24 = 0x2729;
      }
      else {
        uVar24 = (undefined2)((ulong)*(undefined2 **)in_stack_00000002 >> 0x10);
        puVar21 = (undefined2 *)*(undefined2 **)in_stack_00000002;
        puVar7 = in_stack_00000002 + 2;
      }
      *puVar21 = (undefined1 *)((uint)(byte)(0x50 - (char)pFStackY_16) + (int)puStackY_14);
      if (((ulong)local_6 & 0x100000) != 0) {
        puVar21[1] = 0;
      }
      goto LAB_1000_1c21;
    default:
      goto switchD_1000_1c85_caseD_13;
    case '\x16':
      local_6 = (FILE *)((ulong)local_6 & 0xffdfffff);
      goto LAB_1000_1cbd;
    case '\x17':
      local_6 = (FILE *)((ulong)local_6 | 0x200000);
LAB_1000_1cbd:
      puVar9 = (uint *)0x500;
    }
    pbVar3 = pbVar17;
    pbVar17 = pbVar17 + 1;
    bVar5 = *pbVar3;
    in_stack_0000fff4 = puVar20;
    in_stack_0000fff6 = puVar7;
  } while( true );
switchD_1000_1c85_caseD_a:
  uVar13 = CONCAT11(10,cVar12);
  local_8 = CONCAT11(bVar5,1);
  puVar23 = (uint *)*in_stack_00000002;
  uVar11 = (int)puVar23 >> 0xf;
LAB_1000_1d96:
  puVar7 = in_stack_00000002 + 1;
  param_1 = (byte *)CONCAT22(uVar22,pbVar17);
  if (((ulong)local_6 & 0x100000) != 0) {
    uVar11 = *puVar7;
    puVar7 = in_stack_00000002 + 2;
  }
  puVar20 = auStackY_47;
  if ((puVar23 == (uint *)0x0) && (uVar11 == 0)) {
    if (in_stack_0000fff4 == (uint *)0x0) {
LAB_1000_1c21:
      param_1 = (byte *)CONCAT22(uVar22,pbVar17);
      goto LAB_1000_1c24;
    }
  }
  else {
    local_6 = (FILE *)((ulong)local_6 | 0x40000);
  }
  puStackY_14 = (uint *)(int)(char)(uVar13 >> 8);
  pFStackY_16 = (FILE *)(local_8 & 0xff);
  uStackY_1a = 0x1dd2;
  pcStackY_18 = (char *)uVar13;
  _LONGTOA();
  in_stack_0000fff4 = unaff_SS;
  puVar27 = unaff_SS;
  if (-1 < (int)unaff_SS) goto LAB_1000_1ee0;
  goto LAB_1000_1ed2;
switchD_1000_2184_caseD_9:
  if ((cRam0002fee7 == '\0') && (iRam0002feed != 0)) goto switchD_1000_e8ea_caseD_7;
  _VideoInt();
  _VideoInt();
  goto LAB_1000_2205;
}


// ==== 1e7a:018f DrawMouse

/* DrawMouse(int, int) */

void __cdecl16far DrawMouse(int param_1,int param_2)

{
  undefined1 extraout_AH;
  byte local_5;
  byte local_4;
  byte local_3;
  
  for (local_3 = 0; local_3 < 8; local_3 = local_3 + 1) {
    local_5 = ((undefined *)&CBA)[local_3];
    for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
      if ((local_5 & 0x80) != 0) {
        SPixF(((param_1 + (uint)local_4) - (uint)bRam0002ee02) + 1,
              ((param_2 + (uint)local_3) - (uint)bRam0002ee03) + 1,MC2);
        SPixF((param_1 + (uint)local_4) - (uint)bRam0002ee02,
              (param_2 + (uint)local_3) - (uint)bRam0002ee03,CONCAT11(extraout_AH,MC1));
      }
      local_5 = local_5 << 1;
    }
  }
  return;
}


// ==== 1e7a:0230 DrawRFrame

/* DrawRFrame(int, int, int, int, unsigned char) */

void __cdecl16far DrawRFrame(int param_1,int param_2,int param_3,int param_4,undefined1 param_5)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined1 extraout_AH;
  int iVar3;
  undefined1 extraout_AH_00;
  int iVar4;
  int local_8;
  undefined1 *local_6;
  
  local_6 = &RFBackBuf;
  for (local_8 = param_1; iVar4 = param_2, local_8 <= param_1 + param_3 + -1; local_8 = local_8 + 1)
  {
    uVar2 = GPixF(local_8,param_2);
    *local_6 = uVar2;
    puVar1 = (undefined1 *)local_6;
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,(undefined1 *)local_6 + 1);
    uVar2 = GPixF(local_8,param_2 + param_4 + -1);
    *local_6 = uVar2;
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,puVar1 + 2);
  }
  while (local_8 = iVar4 + 1, local_8 <= param_2 + param_4 + -2) {
    uVar2 = GPixF(param_1,local_8);
    *local_6 = uVar2;
    puVar1 = (undefined1 *)local_6;
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,(undefined1 *)local_6 + 1);
    uVar2 = GPixF(param_1 + param_3 + -1,local_8);
    *local_6 = uVar2;
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,puVar1 + 2);
    iVar4 = local_8;
  }
  for (local_8 = param_1; iVar3 = param_1 + param_3 + -1, iVar4 = param_2, local_8 <= iVar3;
      local_8 = local_8 + 1) {
    SPixF(local_8,param_2,CONCAT11((char)((uint)iVar3 >> 8),param_5));
    SPixF(local_8,param_2 + param_4 + -1,CONCAT11(extraout_AH,param_5));
  }
  while( true ) {
    local_8 = iVar4 + 1;
    iVar4 = param_2 + param_4 + -2;
    if (iVar4 < local_8) break;
    SPixF(param_1,local_8,CONCAT11((char)((uint)iVar4 >> 8),param_5));
    SPixF(param_1 + param_3 + -1,local_8,CONCAT11(extraout_AH_00,param_5));
    iVar4 = local_8;
  }
  return;
}


// ==== 1e7a:0358 RemoveRFrame

/* RemoveRFrame(int, int, int, int) */

void __cdecl16far RemoveRFrame(int param_1,int param_2,int param_3,int param_4)

{
  undefined1 *puVar1;
  undefined1 extraout_AH;
  int iVar2;
  undefined1 extraout_AH_00;
  int iVar3;
  int local_8;
  undefined1 *local_6;
  
  local_6 = &RFBackBuf;
  for (local_8 = param_1; iVar2 = param_1 + param_3 + -1, iVar3 = param_2, local_8 <= iVar2;
      local_8 = local_8 + 1) {
    SPixF(local_8,param_2,CONCAT11((char)((uint)iVar2 >> 8),*local_6));
    puVar1 = (undefined1 *)local_6;
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,(undefined1 *)local_6 + 1);
    SPixF(local_8,param_2 + param_4 + -1,CONCAT11(extraout_AH,*local_6));
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,puVar1 + 2);
  }
  while( true ) {
    local_8 = iVar3 + 1;
    iVar3 = param_2 + param_4 + -2;
    if (iVar3 < local_8) break;
    SPixF(param_1,local_8,CONCAT11((char)((uint)iVar3 >> 8),*local_6));
    puVar1 = (undefined1 *)local_6;
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,(undefined1 *)local_6 + 1);
    SPixF(param_1 + param_3 + -1,local_8,CONCAT11(extraout_AH_00,*local_6));
    local_6 = (undefined1 *)CONCAT22(local_6._2_2_,puVar1 + 2);
    iVar3 = local_8;
  }
  return;
}


// ==== 1e7a:0401 RFramePlacement

/* RFramePlacement(int, int, int, int, int*, int*, int, int, int, int, unsigned char) */

void __cdecl16far
RFramePlacement(int param_1,int param_2,int param_3,int param_4,undefined2 *param_5,
               undefined2 *param_6,int param_7,int param_8,int param_9,int param_10,
               undefined1 param_11)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  int iVar5;
  
  do {
    iVar2 = MouseX();
    iVar3 = MouseY();
    uVar4 = BoundBy(iVar2 + param_3,iVar2 + param_3 >> 0xf,param_7,param_7 >> 0xf,param_9 - param_1,
                    param_9 - param_1 >> 0xf);
    *param_5 = uVar4;
    uVar4 = BoundBy(iVar3 + param_4,iVar3 + param_4 >> 0xf,param_8,param_8 >> 0xf,param_10 - param_2
                    ,param_10 - param_2 >> 0xf);
    *param_6 = uVar4;
    DrawRFrame(*param_5,*param_6,param_1,param_2,param_11);
    do {
      cVar1 = Mousebut();
      if ((cVar1 != '\0') || (iVar5 = MouseX(), iVar5 != iVar2)) break;
      iVar5 = MouseY();
    } while (iVar5 == iVar3);
    RemoveRFrame(*param_5,*param_6,param_1,param_2);
    cVar1 = Mousebut();
    if (cVar1 != '\0') {
      return;
    }
  } while( true );
}


// ==== 1e7a:04c2 RFrameMorph

/* WARNING: Removing unreachable block (ram,0x0001edb7) */
/* RFrameMorph(int, int, int, int, int, int, int, int, unsigned char) */

void __cdecl16far RFrameMorph(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x3b);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x35);
  (*pcVar1)();
  func_0x0001274a();
  pcVar1 = (code *)swi(0x34);
  (*pcVar1)();
  pcVar1 = (code *)swi(1);
  (*pcVar1)();
  return;
}


// ==== 1e7a:0619 RFrameSize

/* RFrameSize(int, int, int, int, int, int, int, int, int*, int*, unsigned char) */

void __cdecl16far
RFrameSize(uint param_1,uint param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
          int param_8,undefined2 *param_9,undefined2 *param_10,undefined1 param_11)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined2 uVar6;
  int iVar7;
  
  cVar1 = Mousebut();
  do {
    iVar3 = MouseX();
    iVar4 = MouseY();
    iVar7 = iVar3 + param_7 >> 0xf;
    uVar5 = BoundBy(iVar3 + param_7,iVar7,0,0,MaxX,MaxX >> 0xf,param_3,param_3 >> 0xf,param_5,
                    param_5 >> 0xf);
    uVar6 = BoundBy((uVar5 - param_1) + 1,
                    ((iVar7 - ((int)param_1 >> 0xf)) - (uint)(uVar5 < param_1)) +
                    (uint)(0xfffe < uVar5 - param_1));
    *param_9 = uVar6;
    iVar7 = iVar4 + param_8 >> 0xf;
    uVar5 = BoundBy(iVar4 + param_8,iVar7,0,0,MaxY,MaxY >> 0xf,param_4,param_4 >> 0xf,param_6,
                    param_6 >> 0xf);
    uVar6 = BoundBy((uVar5 - param_2) + 1,
                    ((iVar7 - ((int)param_2 >> 0xf)) - (uint)(uVar5 < param_2)) +
                    (uint)(0xfffe < uVar5 - param_2));
    *param_10 = uVar6;
    DrawRFrame(param_1,param_2,*param_9,*param_10,param_11);
    do {
      cVar2 = Mousebut();
      if ((cVar2 != cVar1) || (iVar7 = MouseX(), iVar7 != iVar3)) break;
      iVar7 = MouseY();
    } while (iVar7 == iVar4);
    RemoveRFrame(param_1,param_2,*param_9,*param_10);
    cVar2 = Mousebut();
    if (cVar2 != cVar1) {
      return;
    }
  } while( true );
}


// ==== 1e7a:0731 DrawWindow

/* DrawWindow(int, int, int, int) */

void __cdecl16far DrawWindow(int param_1,int param_2,int param_3,int param_4)

{
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined1 extraout_AH_03;
  
  DBox(param_1,param_2,param_3,param_4,WG1);
  DFrame(param_1,param_2,param_3,param_4,CONCAT11(extraout_AH,WB2));
  DBox(param_1 + 2,param_4 + 1,param_3 + 2,param_4 + 2,CONCAT11(extraout_AH_00,WS1));
  DBox(param_3 + 1,param_2 + 2,param_3 + 2,param_4 + 2,CONCAT11(extraout_AH_01,WS1));
  DLine(param_1,param_4,param_1,param_2,CONCAT11(extraout_AH_02,WB1));
  DLine(param_1,param_2,param_3,param_2,CONCAT11(extraout_AH_03,WB1));
  return;
}


// ==== 1e7a:07e2 DrawWindowT

/* DrawWindowT(int, int, int, int, char*) */

void __cdecl16far
DrawWindowT(int param_1,int param_2,int param_3,undefined2 param_4,undefined2 param_5,
           undefined2 param_6)

{
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  int iVar1;
  
  DrawWindow(param_1,param_2,param_3,param_4);
  SOut(param_5,param_6,(param_1 + param_3) / 2,param_2 + 3,CONCAT11(extraout_AH,WT1),0xffff,1);
  iVar1 = SLen(param_5,param_6,param_2 + 9,CONCAT11(extraout_AH_00,WT1));
  iVar1 = SLen(param_5,param_6,param_2 + 9,(param_1 + param_3) / 2 + iVar1 * 2 + -2);
  DLine((param_1 + param_3) / 2 + iVar1 * -2);
  return;
}


// ==== 1e7a:0883 ReserveIcons

/* ReserveIcons(int, int*) */

uint __cdecl16far ReserveIcons(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined2 uVar2;
  uint local_6;
  int local_4;
  
  local_4 = 0;
  while( true ) {
    iVar1 = (int)param_2;
    uVar2 = (undefined2)((ulong)param_2 >> 0x10);
    if (param_1 <= local_4) {
      for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
        *(undefined2 *)((undefined *)&Icon + *(int *)(iVar1 + local_4 * 2) * 0x29) = 0xffff;
      }
      return CONCAT11((char)((uint)local_4 >> 8),1);
    }
    *(undefined2 *)(iVar1 + local_4 * 2) = 0xffff;
    local_6 = 0;
    while (((int)local_6 < 100 && (*(int *)(iVar1 + local_4 * 2) == -1))) {
      if (*(int *)((undefined *)&Icon + local_6 * 0x29) < 0) {
        *(int *)(iVar1 + local_4 * 2) = local_6;
        *(undefined2 *)((undefined *)&Icon + local_6 * 0x29) = 100;
      }
      local_6 = local_6 + 1;
    }
    if (*(int *)(iVar1 + local_4 * 2) == -1) break;
    local_4 = local_4 + 1;
  }
  for (local_6 = 0; (int)local_6 < local_4; local_6 = local_6 + 1) {
    *(undefined2 *)((undefined *)&Icon + *(int *)(iVar1 + local_6 * 2) * 0x29) = 0xffff;
  }
  return local_6 & 0xff00;
}


// ==== 1e7a:095f SetIcon

/* SetIcon(int, int, int, int, int, char*, unsigned char) */

uint __cdecl16far
SetIcon(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
       undefined2 param_6,undefined2 param_7,undefined1 param_8)

{
  uint in_AX;
  uint uVar1;
  undefined1 extraout_AH;
  
  if (*(int *)((undefined *)&Icon + param_1 * 0x29) < 0) {
    *(undefined2 *)((undefined *)&Icon + param_1 * 0x29) = param_2;
    *(undefined2 *)(param_1 * 0x29 + 0x642b) = param_3;
    *(undefined2 *)(param_1 * 0x29 + 0x642d) = param_4;
    *(undefined2 *)(param_1 * 0x29 + 0x642f) = param_5;
    *(undefined1 *)(param_1 * 0x29 + 0x6450) = param_8;
    *(undefined1 *)(param_1 * 0x29 + 0x6451) = 0;
    SCopy(param_6,param_7,param_1 * 0x29 + 0x6431,0x2729,0x1e);
    uVar1 = CONCAT11(extraout_AH,1);
  }
  else {
    uVar1 = in_AX & 0xff00;
  }
  return uVar1;
}


// ==== 1e7a:09e0 DrawIcon

/* DrawIcon(int) */

void __cdecl16far DrawIcon(int param_1)

{
  undefined1 uVar1;
  char cVar2;
  char cVar3;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  
  cVar2 = *(char *)(param_1 * 0x29 + 0x6451);
  cVar3 = *(char *)(param_1 * 0x29 + 0x6431);
  if (cVar3 != '\0') {
    if (cVar2 == '\0') {
      uVar1 = WG1;
    }
    else {
      uVar1 = WG2;
    }
    DBox(*(undefined2 *)((undefined *)&Icon + param_1 * 0x29),
         *(undefined2 *)(param_1 * 0x29 + 0x642b),
         *(int *)((undefined *)&Icon + param_1 * 0x29) + *(int *)(param_1 * 0x29 + 0x642d),
         *(int *)(param_1 * 0x29 + 0x642b) + 6,CONCAT11(cVar3 >> 7,uVar1));
    if (cVar2 == '\0') {
      uVar1 = WB2;
    }
    else {
      uVar1 = WB1;
    }
    DFrame(*(undefined2 *)((undefined *)&Icon + param_1 * 0x29),
           *(undefined2 *)(param_1 * 0x29 + 0x642b),
           *(int *)((undefined *)&Icon + param_1 * 0x29) + *(int *)(param_1 * 0x29 + 0x642d),
           *(int *)(param_1 * 0x29 + 0x642b) + *(int *)(param_1 * 0x29 + 0x642f),
           CONCAT11(extraout_AH,uVar1));
    if (cVar2 == '\0') {
      uVar1 = WB1;
    }
    else {
      uVar1 = WB2;
    }
    DLine(*(undefined2 *)((undefined *)&Icon + param_1 * 0x29),*(int *)(param_1 * 0x29 + 0x642b) + 6
          ,*(undefined2 *)((undefined *)&Icon + param_1 * 0x29),
          *(undefined2 *)(param_1 * 0x29 + 0x642b),CONCAT11(extraout_AH_00,uVar1));
    if (cVar2 == '\0') {
      uVar1 = WB1;
    }
    else {
      uVar1 = WB2;
    }
    DLine(*(undefined2 *)((undefined *)&Icon + param_1 * 0x29),
          *(undefined2 *)(param_1 * 0x29 + 0x642b),
          *(int *)((undefined *)&Icon + param_1 * 0x29) + *(int *)(param_1 * 0x29 + 0x642d),
          *(undefined2 *)(param_1 * 0x29 + 0x642b),CONCAT11(extraout_AH_01,uVar1));
    if (cVar2 == '\0') {
      uVar1 = WT1;
    }
    else {
      uVar1 = WT2;
    }
    SOut(param_1 * 0x29 + 0x6431,0x2729,
         *(int *)((undefined *)&Icon + param_1 * 0x29) + *(int *)(param_1 * 0x29 + 0x642d) / 2 + 1,
         *(int *)(param_1 * 0x29 + 0x642b) + 1,CONCAT11(extraout_AH_02,uVar1),0xffff,1);
  }
  return;
}


// ==== 1e7a:0b87 PressIcon

/* PressIcon(int) */

void __cdecl16far PressIcon(int param_1)

{
  if ((-1 < *(int *)((undefined *)&Icon + param_1 * 0x29)) &&
     (*(char *)(param_1 * 0x29 + 0x6451) == '\0')) {
    *(undefined1 *)(param_1 * 0x29 + 0x6451) = 1;
    DrawIcon(param_1);
  }
  return;
}


// ==== 1e7a:0bbc ReleaseIcon

/* ReleaseIcon(int) */

void __cdecl16far ReleaseIcon(int param_1)

{
  if ((-1 < *(int *)((undefined *)&Icon + param_1 * 0x29)) &&
     (*(char *)(param_1 * 0x29 + 0x6451) != '\0')) {
    *(undefined1 *)(param_1 * 0x29 + 0x6451) = 0;
    DrawIcon(param_1);
  }
  return;
}


// ==== 1e7a:0bee CreateIcon

/* CreateIcon(int, int, int, int, char*) */

void __cdecl16far
CreateIcon(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
          undefined2 param_6)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_1 >> 0xf,0,0,100,0);
  if (cVar1 != '\0') {
    cVar1 = SetIcon(param_1,param_2,param_3,param_4,6,param_5,param_6,1);
    if (cVar1 != '\0') {
      DrawIcon(param_1);
    }
  }
  return;
}


// ==== 1e7a:0c36 DestroyIcon

/* DestroyIcon(int) */

void __cdecl16far DestroyIcon(int param_1)

{
  if (-1 < *(int *)((undefined *)&Icon + param_1 * 0x29)) {
    *(undefined2 *)((undefined *)&Icon + param_1 * 0x29) = 0xffff;
  }
  return;
}


// ==== 1e7a:0c54 CreateZone

/* CreateZone(int, int, int, int, int, unsigned char) */

void __cdecl16far
CreateZone(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
          undefined1 param_6)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_1 >> 0xf,0,0,100,0);
  if (cVar1 != '\0') {
    SetIcon(param_1,param_2,param_3,param_4,param_5,0x83f5,0x2729,param_6);
  }
  return;
}


// ==== 1e7a:0c91 SetFlag

/* SetFlag(int, int, int, unsigned char*, char*) */

int __cdecl16far
SetFlag(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
       undefined2 param_6,undefined2 param_7)

{
  int in_AX;
  byte bVar1;
  undefined1 extraout_AH;
  int local_4;
  
  bVar1 = (byte)((uint)in_AX >> 8);
  if (*(int *)((undefined *)&Flag + param_1 * 0x29) < 0) {
    *(undefined2 *)((undefined *)&Flag + param_1 * 0x29) = 0xffff;
    *(undefined2 *)(param_1 * 0x29 + 0x7435) = 0xffff;
    local_4 = 0;
    while ((bVar1 = (byte)((uint)in_AX >> 8), local_4 < 100 &&
           (*(int *)(param_1 * 0x29 + 0x7435) == -1))) {
      if (*(int *)((undefined *)&Icon + local_4 * 0x29) < 0) {
        *(int *)(param_1 * 0x29 + 0x7435) = local_4;
        in_AX = local_4;
      }
      local_4 = local_4 + 1;
    }
    if (*(int *)(param_1 * 0x29 + 0x7435) != -1) {
      *(undefined2 *)((undefined *)&Flag + param_1 * 0x29) = param_2;
      *(undefined2 *)(param_1 * 0x29 + 0x742f) = param_3;
      *(undefined2 *)(param_1 * 0x29 + 0x7433) = param_5;
      *(undefined2 *)(param_1 * 0x29 + 0x7431) = param_4;
      SCopy(param_6,param_7,param_1 * 0x29 + 0x7437,0x2729,0x1e);
      SetIcon(*(undefined2 *)(param_1 * 0x29 + 0x7435),param_2,param_3,6,6,0x83f6,0x2729,1);
      return CONCAT11(extraout_AH,1);
    }
  }
  return (uint)bVar1 << 8;
}


// ==== 1e7a:0d76 DrawFlag

/* DrawFlag(int, unsigned char) */

void __cdecl16far DrawFlag(int param_1,char param_2)

{
  undefined2 in_AX;
  undefined1 uVar1;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  
  uVar1 = (undefined1)((uint)in_AX >> 8);
  if (param_2 != '\0') {
    SOut(param_1 * 0x29 + 0x7437,0x2729,*(int *)((undefined *)&Flag + param_1 * 0x29) + 9,
         *(int *)(param_1 * 0x29 + 0x742f) + 1,CONCAT11(uVar1,WT1),0xffff,0);
    uVar1 = extraout_AH;
  }
  DFrame(*(undefined2 *)((undefined *)&Flag + param_1 * 0x29),
         *(undefined2 *)(param_1 * 0x29 + 0x742f),*(int *)((undefined *)&Flag + param_1 * 0x29) + 6,
         *(int *)(param_1 * 0x29 + 0x742f) + 6,CONCAT11(uVar1,WT1));
  DBox(*(int *)((undefined *)&Flag + param_1 * 0x29) + 1,*(int *)(param_1 * 0x29 + 0x742f) + 1,
       *(int *)((undefined *)&Flag + param_1 * 0x29) + 5,*(int *)(param_1 * 0x29 + 0x742f) + 5,
       CONCAT11(extraout_AH_00,WG1));
  if (*(char *)*(undefined4 *)(param_1 * 0x29 + 0x7431) != '\0') {
    DLine(*(undefined2 *)((undefined *)&Flag + param_1 * 0x29),
          *(undefined2 *)(param_1 * 0x29 + 0x742f),*(int *)((undefined *)&Flag + param_1 * 0x29) + 6
          ,*(int *)(param_1 * 0x29 + 0x742f) + 6,CONCAT11(extraout_AH_01,CRD));
    DLine(*(int *)((undefined *)&Flag + param_1 * 0x29) + 6,*(undefined2 *)(param_1 * 0x29 + 0x742f)
          ,*(undefined2 *)((undefined *)&Flag + param_1 * 0x29),
          *(int *)(param_1 * 0x29 + 0x742f) + 6,CONCAT11(extraout_AH_02,CRD));
  }
  return;
}


// ==== 1e7a:0eba DestroyFlag

/* DestroyFlag(int) */

void __cdecl16far DestroyFlag(int param_1)

{
  if (-1 < *(int *)((undefined *)&Flag + param_1 * 0x29)) {
    *(undefined2 *)((undefined *)&Flag + param_1 * 0x29) = 0xffff;
    DestroyIcon(*(undefined2 *)(param_1 * 0x29 + 0x7435));
  }
  return;
}


// ==== 1e7a:0ee7 CreateFlag

/* CreateFlag(int, int, int, unsigned char*, char*) */

void __cdecl16far
CreateFlag(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
          undefined2 param_6,undefined2 param_7)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_1 >> 0xf,0,0,10,0);
  if (cVar1 != '\0') {
    cVar1 = SetFlag(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
    if (cVar1 != '\0') {
      DrawFlag(param_1,1);
    }
  }
  return;
}


// ==== 1e7a:0f32 SetValB

/* SetValB(int, int, int, int, int, int, int*, char*, unsigned char) */

int __cdecl16far
SetValB(int param_1,int param_2,int param_3,undefined2 param_4,undefined2 param_5,undefined2 param_6
       ,undefined2 param_7,undefined2 param_8,undefined2 param_9,undefined2 param_10,
       undefined1 param_11)

{
  int in_AX;
  byte bVar1;
  undefined1 extraout_AH;
  int local_4;
  
  bVar1 = (byte)((uint)in_AX >> 8);
  if (*(int *)(param_1 * 0x32 + 0x75c7) < 0) {
    *(undefined2 *)(param_1 * 0x32 + 0x75c7) = 0xffff;
    *(undefined2 *)(param_1 * 0x32 + 0x75f4) = 0xffff;
    *(undefined2 *)(param_1 * 0x32 + 0x75f6) = 0xffff;
    local_4 = 0;
    while ((local_4 < 100 && (*(int *)(param_1 * 0x32 + 0x75f4) == -1))) {
      if (*(int *)((undefined *)&Icon + local_4 * 0x29) < 0) {
        *(int *)(param_1 * 0x32 + 0x75f4) = local_4;
        in_AX = local_4;
      }
      local_4 = local_4 + 1;
    }
    local_4 = 0;
    while ((bVar1 = (byte)((uint)in_AX >> 8), local_4 < 100 &&
           (*(int *)(param_1 * 0x32 + 0x75f6) == -1))) {
      if ((*(int *)((undefined *)&Icon + local_4 * 0x29) < 0) &&
         (in_AX = *(int *)(param_1 * 0x32 + 0x75f4), in_AX != local_4)) {
        *(int *)(param_1 * 0x32 + 0x75f6) = local_4;
        in_AX = local_4;
      }
      local_4 = local_4 + 1;
    }
    if ((*(int *)(param_1 * 0x32 + 0x75f4) != -1) && (*(int *)(param_1 * 0x32 + 0x75f6) != -1)) {
      *(int *)(param_1 * 0x32 + 0x75c7) = param_2;
      *(int *)(param_1 * 0x32 + 0x75c9) = param_3;
      *(undefined2 *)(param_1 * 0x32 + 0x75cb) = param_4;
      *(undefined2 *)(param_1 * 0x32 + 0x75cd) = param_5;
      *(undefined2 *)(param_1 * 0x32 + 0x75cf) = param_6;
      *(undefined2 *)(param_1 * 0x32 + 0x75d3) = param_8;
      *(undefined2 *)(param_1 * 0x32 + 0x75d1) = param_7;
      *(undefined1 *)(param_1 * 0x32 + 0x75f8) = param_11;
      SCopy(param_9,param_10,param_1 * 0x32 + 0x75d5,0x2729,0x1e);
      SetIcon(*(undefined2 *)(param_1 * 0x32 + 0x75f4),param_2 + 0xd,param_3 + 0x10,6,6,0x83f7,
              0x2729,1);
      SetIcon(*(undefined2 *)(param_1 * 0x32 + 0x75f6),param_2 + 0x15,param_3 + 0x10,6,6,0x83f9,
              0x2729,1);
      return CONCAT11(extraout_AH,1);
    }
  }
  return (uint)bVar1 << 8;
}


// ==== 1e7a:10dc DrawValB

/* DrawValB(int, unsigned char) */

void __cdecl16far DrawValB(int param_1,char param_2)

{
  undefined2 in_AX;
  undefined1 uVar2;
  int iVar1;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  char *unaff_SS;
  undefined2 uVar3;
  undefined2 uVar4;
  char local_66 [100];
  
  uVar2 = (undefined1)((uint)in_AX >> 8);
  if (param_2 != '\0') {
    if (*(char *)(param_1 * 0x32 + 0x75f8) == '\0') {
      uVar4 = 2;
      uVar3 = *(undefined2 *)(param_1 * 0x32 + 0x75c9);
      iVar1 = *(int *)(param_1 * 0x32 + 0x75c7) + 0x1b;
    }
    else {
      uVar4 = 0;
      uVar3 = *(undefined2 *)(param_1 * 0x32 + 0x75c9);
      iVar1 = *(int *)(param_1 * 0x32 + 0x75c7);
    }
    SOut(param_1 * 0x32 + 0x75d5,0x2729,iVar1,uVar3,CONCAT11(uVar2,WT1),0xffff,uVar4);
    DFrame(*(undefined2 *)(param_1 * 0x32 + 0x75c7),*(int *)(param_1 * 0x32 + 0x75c9) + 6,
           *(int *)(param_1 * 0x32 + 0x75c7) + 0x1b,*(int *)(param_1 * 0x32 + 0x75c9) + 0xe,
           CONCAT11(extraout_AH,WB2));
    DBox(*(int *)(param_1 * 0x32 + 0x75c7) + 1,*(int *)(param_1 * 0x32 + 0x75c9) + 7,
         *(int *)(param_1 * 0x32 + 0x75c7) + 0x1a,*(int *)(param_1 * 0x32 + 0x75c9) + 0xd,
         CONCAT11(extraout_AH_00,WB1));
    sprintf(local_66,unaff_SS,0x83fb,0x2729,*(undefined2 *)*(undefined4 *)(param_1 * 0x32 + 0x75d1))
    ;
    SOut(local_66);
    DrawIcon(*(undefined2 *)(param_1 * 0x32 + 0x75f4));
    DrawIcon(*(undefined2 *)(param_1 * 0x32 + 0x75f6));
    uVar2 = extraout_AH_01;
  }
  DBox(*(int *)(param_1 * 0x32 + 0x75c7) + 1,*(int *)(param_1 * 0x32 + 0x75c9) + 7,
       *(int *)(param_1 * 0x32 + 0x75c7) + 0x1a,*(int *)(param_1 * 0x32 + 0x75c9) + 0xd,
       CONCAT11(uVar2,WB1));
  sprintf(local_66,unaff_SS,0x83fe,0x2729,*(undefined2 *)*(undefined4 *)(param_1 * 0x32 + 0x75d1));
  SOut(local_66);
  return;
}


// ==== 1e7a:12c9 CreateValB

/* CreateValB(int, int, int, int, int, int, int*, char*, unsigned char) */

void __cdecl16far
CreateValB(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
          undefined2 param_6,undefined2 param_7,undefined2 param_8,undefined2 param_9,
          undefined2 param_10,undefined1 param_11)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_1 >> 0xf,0,0,10,0);
  if (cVar1 != '\0') {
    cVar1 = SetValB(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9,param_10
                    ,param_11);
    if (cVar1 != '\0') {
      DrawValB(param_1,1);
    }
  }
  return;
}


// ==== 1e7a:1321 DestroyValB

/* DestroyValB(int) */

void __cdecl16far DestroyValB(int param_1)

{
  if (-1 < *(int *)(param_1 * 0x32 + 0x75c7)) {
    *(undefined2 *)(param_1 * 0x32 + 0x75c7) = 0xffff;
    DestroyIcon(*(undefined2 *)(param_1 * 0x32 + 0x75f4));
    DestroyIcon(*(undefined2 *)(param_1 * 0x32 + 0x75f6));
  }
  return;
}


// ==== 1e7a:135d SetLstB

/* SetLstB(int, int, int, int, int, int, int, int*, char*, char*, unsigned char*, int) */

uint __cdecl16far
SetLstB(int param_1,int param_2,int param_3,int param_4,int param_5,undefined2 param_6,
       undefined2 param_7,undefined2 param_8,undefined2 param_9,undefined2 param_10,
       undefined2 param_11,undefined2 param_12,undefined2 param_13,undefined2 param_14,
       undefined2 param_15,undefined2 param_16)

{
  char cVar1;
  uint in_AX;
  undefined1 extraout_AH;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  undefined2 local_6;
  undefined2 local_4;
  
  if (*(int *)((undefined *)&LstB + param_1 * 0x123) < 0) {
    cVar1 = ReserveIcons(5,&local_c);
    if (cVar1 != '\0') {
      *(undefined2 *)(param_1 * 0x123 + 0x77cb) = local_c;
      *(undefined2 *)(param_1 * 0x123 + 0x77cd) = local_a;
      *(undefined2 *)(param_1 * 0x123 + 0x77cf) = local_8;
      *(undefined2 *)(param_1 * 0x123 + 0x77d1) = local_6;
      *(undefined2 *)(param_1 * 0x123 + 0x77d5) = local_4;
      *(int *)((undefined *)&LstB + param_1 * 0x123) = param_2;
      *(int *)(param_1 * 0x123 + 0x77bd) = param_3;
      *(int *)(param_1 * 0x123 + 0x77bf) = param_4;
      *(int *)(param_1 * 0x123 + 0x77c1) = param_5;
      *(undefined2 *)(param_1 * 0x123 + 0x77c3) = param_6;
      *(undefined2 *)(param_1 * 0x123 + 0x77c9) = param_9;
      *(undefined2 *)(param_1 * 0x123 + 0x77c7) = param_8;
      *(undefined2 *)(param_1 * 0x123 + 0x77c5) = param_7;
      SCopy(param_10,param_11,param_1 * 0x123 + 0x77d7,0x2729,0xff);
      *(undefined2 *)(param_1 * 0x123 + 0x78d8) = param_13;
      *(undefined2 *)(param_1 * 0x123 + 0x78d6) = param_12;
      *(undefined2 *)(param_1 * 0x123 + 0x78dc) = param_15;
      *(undefined2 *)(param_1 * 0x123 + 0x78da) = param_14;
      *(undefined2 *)(param_1 * 0x123 + 0x77d3) = param_16;
      SetIcon(*(undefined2 *)(param_1 * 0x123 + 0x77cb),param_2 + param_4 * 4 + 6,param_3 + 8,6,6,
              0x8401,0x2729,0);
      SetIcon(*(undefined2 *)(param_1 * 0x123 + 0x77cd),param_2 + param_4 * 4 + 6,
              param_3 + param_5 * 6 + 4,6,6,0x8403,0x2729,0);
      CreateZone(*(undefined2 *)(param_1 * 0x123 + 0x77cf),param_2 + param_4 * 4 + 7,param_3 + 0x11,
                 4,param_5 * 6 + -0x10,0);
      CreateZone(*(undefined2 *)(param_1 * 0x123 + 0x77d1),param_2 + 1,param_3 + 10,param_4 * 4 + 2,
                 param_5 * 6 + -2,0);
      CreateZone(*(undefined2 *)(param_1 * 0x123 + 0x77d5),param_2,param_3,param_4 * 4 + 4,
                 param_5 * 6 + 10,0);
      return CONCAT11(extraout_AH,1);
    }
    in_AX = 0;
  }
  return in_AX & 0xff00;
}


// ==== 1e7a:1599 DrawLstB

/* DrawLstB(int, unsigned char) */

void __cdecl16far DrawLstB(int param_1,char param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined1 extraout_AH_03;
  int iVar5;
  int iVar6;
  
  iVar1 = *(int *)((undefined *)&LstB + param_1 * 0x123);
  iVar2 = *(int *)(param_1 * 0x123 + 0x77bd);
  iVar3 = *(int *)(param_1 * 0x123 + 0x77bf);
  iVar4 = *(int *)(param_1 * 0x123 + 0x77c1);
  if (param_2 != '\0') {
    if (*(char *)(param_1 * 0x123 + 0x77d7) != '\0') {
      DBox(iVar1 + 1,iVar2 + 1,iVar1 + iVar3 * 4 + 3,iVar2 + 7,
           CONCAT11((char)((uint)iVar4 >> 8),WB1));
      DFrame(iVar1,iVar2,iVar1 + iVar3 * 4 + 4,iVar2 + 8,CONCAT11(extraout_AH,WT1));
      SOut(param_1 * 0x123 + 0x77d7,0x2729,iVar1 + 2,iVar2 + 2,CONCAT11(extraout_AH_00,WT1),0xffff,0
          );
    }
    DBox(iVar1 + 1,iVar2 + 9,iVar1 + iVar3 * 4 + 3,iVar2 + iVar4 * 6 + 9,WB1);
    DFrame(iVar1,iVar2 + 8,iVar1 + iVar3 * 4 + 4,iVar2 + iVar4 * 6 + 10,CONCAT11(extraout_AH_01,WT1)
          );
    DFrame(iVar1 + iVar3 * 4 + 6,iVar2 + 0x10,iVar1 + iVar3 * 4 + 0xc,iVar2 + iVar4 * 6 + 2,
           CONCAT11(extraout_AH_02,WT1));
    DrawIcon(*(undefined2 *)(param_1 * 0x123 + 0x77cb));
    DrawIcon(*(undefined2 *)(param_1 * 0x123 + 0x77cd));
  }
  if (0 < iVar4) {
    FUN_2729_8c4d();
    return;
  }
  DBox(iVar1 + iVar3 * 4 + 7,iVar2 + 0x11,iVar1 + iVar3 * 4 + 0xb,iVar2 + iVar4 * 6 + 1,WB1);
  if (0 < *(int *)(param_1 * 0x123 + 0x77c3)) {
    iVar5 = iVar4 * 6 + -0x10;
    iVar6 = (iVar4 * iVar4 * 6) / *(int *)(param_1 * 0x123 + 0x77c3) -
            (iVar4 << 4) / *(int *)(param_1 * 0x123 + 0x77c3);
    iVar5 = BoundBy(iVar6,iVar6 >> 0xf,0,0,iVar5,iVar5 >> 0xf,CONCAT11(extraout_AH_03,WB2));
    DBox(iVar1 + iVar3 * 4 + 7,
         iVar2 + ((iVar4 * 6 + -0x10) * *(int *)(param_1 * 0x123 + 0x77c5)) /
                 *(int *)(param_1 * 0x123 + 0x77c3) + 0x11,iVar1 + iVar3 * 4 + 0xb,
         iVar2 + ((iVar4 * 6 + -0x10) * *(int *)(param_1 * 0x123 + 0x77c5)) /
                 *(int *)(param_1 * 0x123 + 0x77c3) + iVar5 + 0x11);
  }
  return;
}


// ==== 1e7a:1983 CreateLstB

/* CreateLstB(int, int, int, int, int, int, int, int*, char*, char*, unsigned char*, int) */

void __cdecl16far
CreateLstB(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
          undefined2 param_6,undefined2 param_7,undefined2 param_8,undefined2 param_9,
          undefined2 param_10,undefined2 param_11,undefined2 param_12,undefined2 param_13,
          undefined2 param_14,undefined2 param_15,undefined2 param_16)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_1 >> 0xf,0,0,3,0);
  if (cVar1 != '\0') {
    cVar1 = FUN_2729_886d(0x1d32,param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,
                          param_9,param_10,param_11,param_12,param_13,param_14,param_15,param_16);
    if (cVar1 != '\0') {
      FUN_2729_8aa9(0x1d32,param_1,1);
    }
  }
  return;
}


// ==== 1e7a:19e9 DestroyLstB

/* DestroyLstB(int) */

void __cdecl16far DestroyLstB(int param_1)

{
  if (-1 < *(int *)((undefined *)&LstB + param_1 * 0x123)) {
    *(undefined2 *)((undefined *)&LstB + param_1 * 0x123) = 0xffff;
    FUN_2729_8146(0x1e7a,*(undefined2 *)(param_1 * 0x123 + 0x77cb));
    FUN_2729_8146(0x1e7a,*(undefined2 *)(param_1 * 0x123 + 0x77cd));
  }
  return;
}


// ==== 1e7a:1a29 SetTxtB

/* SetTxtB(int, int, int, int, int, char*) */

int __cdecl16far
SetTxtB(int param_1,undefined2 param_2,undefined2 param_3,int param_4,int param_5,undefined2 param_6
       ,undefined2 param_7)

{
  int in_AX;
  byte bVar2;
  undefined2 uVar1;
  undefined1 extraout_AH;
  int local_4;
  
  bVar2 = (byte)((uint)in_AX >> 8);
  if (*(int *)((undefined *)&TxtB + param_1 * 0xe) < 0) {
    *(undefined2 *)((undefined *)&TxtB + param_1 * 0xe) = 0xffff;
    *(undefined2 *)(param_1 * 0xe + 0x7b2c) = 0xffff;
    local_4 = 0;
    while ((bVar2 = (byte)((uint)in_AX >> 8), local_4 < 100 &&
           (*(int *)(param_1 * 0xe + 0x7b2c) == -1))) {
      if (*(int *)((undefined *)&Icon + local_4 * 0x29) < 0) {
        *(int *)(param_1 * 0xe + 0x7b2c) = local_4;
        in_AX = local_4;
      }
      local_4 = local_4 + 1;
    }
    if (*(int *)(param_1 * 0xe + 0x7b2c) != -1) {
      *(undefined2 *)((undefined *)&TxtB + param_1 * 0xe) = param_2;
      *(undefined2 *)(param_1 * 0xe + 0x7b26) = param_3;
      *(int *)(param_1 * 0xe + 0x7b28) = param_4;
      uVar1 = Min(param_5,param_5 >> 0xf,param_4 + -1,param_4 + -1 >> 0xf);
      *(undefined2 *)(param_1 * 0xe + 0x7b2a) = uVar1;
      *(undefined2 *)(param_1 * 0xe + 0x7b30) = param_7;
      *(undefined2 *)(param_1 * 0xe + 0x7b2e) = param_6;
      func_0x0002f3f4(0x1d32,*(undefined2 *)(param_1 * 0xe + 0x7b2c),param_2,param_3,param_4 * 4 + 2
                      ,9,1);
      return CONCAT11(extraout_AH,1);
    }
  }
  return (uint)bVar2 << 8;
}


// ==== 1e7a:1b23 DrawTxtB

/* DrawTxtB(int, unsigned char) */

void __cdecl16far DrawTxtB(int param_1,char param_2)

{
  undefined1 extraout_AH;
  int iVar1;
  undefined1 extraout_AH_00;
  
  if (param_2 != '\0') {
    DFrame(*(undefined2 *)((undefined *)&TxtB + param_1 * 0xe),
           *(undefined2 *)(param_1 * 0xe + 0x7b26),
           *(int *)((undefined *)&TxtB + param_1 * 0xe) + *(int *)(param_1 * 0xe + 0x7b28) * 4 + 2,
           *(int *)(param_1 * 0xe + 0x7b26) + 9,WB2);
    DBox(*(int *)((undefined *)&TxtB + param_1 * 0xe) + 1,*(int *)(param_1 * 0xe + 0x7b26) + 1,
         *(int *)((undefined *)&TxtB + param_1 * 0xe) + *(int *)(param_1 * 0xe + 0x7b28) * 4 + 1,
         *(int *)(param_1 * 0xe + 0x7b26) + 8,CONCAT11(extraout_AH,WB1));
  }
  SOut(*(undefined2 *)(param_1 * 0xe + 0x7b2e),*(undefined2 *)(param_1 * 0xe + 0x7b30),
       *(int *)((undefined *)&TxtB + param_1 * 0xe) + 2,*(int *)(param_1 * 0xe + 0x7b26) + 2,WT1,WB1
       ,0);
  iVar1 = SLen(*(undefined2 *)(param_1 * 0xe + 0x7b2e),*(undefined2 *)(param_1 * 0xe + 0x7b30));
  if (iVar1 < *(int *)(param_1 * 0xe + 0x7b28)) {
    iVar1 = SLen(*(undefined2 *)(param_1 * 0xe + 0x7b2e),*(undefined2 *)(param_1 * 0xe + 0x7b30),
                 *(int *)(param_1 * 0xe + 0x7b26) + 2,
                 *(int *)((undefined *)&TxtB + param_1 * 0xe) + *(int *)(param_1 * 0xe + 0x7b28) * 4
                 + 1,*(int *)(param_1 * 0xe + 0x7b26) + 6,WB1);
    DBox(*(int *)((undefined *)&TxtB + param_1 * 0xe) + iVar1 * 4 + 2);
  }
  DFrame(*(int *)((undefined *)&TxtB + param_1 * 0xe) + 2,*(int *)(param_1 * 0xe + 0x7b26) + 7,
         *(int *)((undefined *)&TxtB + param_1 * 0xe) + *(int *)(param_1 * 0xe + 0x7b28) * 4 + 1,
         *(int *)(param_1 * 0xe + 0x7b26) + 7,WB1);
  if (-1 < *(int *)(param_1 * 0xe + 0x7b2a)) {
    DFrame(*(int *)((undefined *)&TxtB + param_1 * 0xe) + *(int *)(param_1 * 0xe + 0x7b2a) * 4 + 2,
           *(int *)(param_1 * 0xe + 0x7b26) + 7,
           *(int *)((undefined *)&TxtB + param_1 * 0xe) + *(int *)(param_1 * 0xe + 0x7b2a) * 4 + 4,
           *(int *)(param_1 * 0xe + 0x7b26) + 7,CONCAT11(extraout_AH_00,WB2));
  }
  return;
}


// ==== 1e7a:1d55 CreateTxtB

/* CreateTxtB(int, int, int, int, int, char*) */

void __cdecl16far
CreateTxtB(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
          undefined2 param_6,undefined2 param_7)

{
  char cVar1;
  
  cVar1 = Inside(param_1,param_1 >> 0xf,0,0,5,0);
  if (cVar1 != '\0') {
    cVar1 = SetTxtB(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
    if (cVar1 != '\0') {
      DrawTxtB(param_1,1);
    }
  }
  return;
}


// ==== 1e7a:1da0 DestroyTxtB

/* DestroyTxtB(int) */

void __cdecl16far DestroyTxtB(int param_1)

{
  if (-1 < *(int *)((undefined *)&TxtB + param_1 * 0xe)) {
    *(undefined2 *)((undefined *)&TxtB + param_1 * 0xe) = 0xffff;
  }
  return;
}


// ==== 1e7a:1dbe ClearIcons

/* ClearIcons() */

void __cdecl16far ClearIcons(void)

{
  int local_4;
  
  for (local_4 = 0; local_4 < 100; local_4 = local_4 + 1) {
    FUN_2729_8146(0x1e7a,local_4);
  }
  for (local_4 = 0; local_4 < 10; local_4 = local_4 + 1) {
    FUN_2729_83ca(0x1e7a,local_4);
  }
  for (local_4 = 0; local_4 < 10; local_4 = local_4 + 1) {
    FUN_2729_8831(0x1e7a,local_4);
  }
  for (local_4 = 0; local_4 < 3; local_4 = local_4 + 1) {
    DestroyLstB(local_4);
  }
  for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
    DestroyTxtB(local_4);
  }
  return;
}


// ==== 1e7a:1e3c InCom

/* InCom(unsigned char) */

undefined2 __cdecl16far InCom(undefined2 param_1,undefined2 param_2,char param_3)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  undefined2 uVar5;
  undefined2 unaff_SS;
  undefined1 local_60 [82];
  int local_e;
  int local_c;
  int local_a;
  int local_8;
  uint local_6;
  char local_4;
  undefined1 local_3;
  
  uVar5 = 0x1e7a;
  local_4 = '\0';
  local_3 = 0;
  bVar1 = FUN_2729_7555(0x1e7a);
  local_6 = (uint)bVar1;
  local_a = FUN_2729_7584(0x1e7a);
  local_8 = FUN_2729_75b5(0x1e7a);
  cVar2 = FUN_2729_7555(0x1e7a);
  if (cVar2 == '\0') {
    do {
      local_a = FUN_2729_7584(uVar5);
      local_8 = FUN_2729_75b5(uVar5);
      for (local_e = 0; local_e < 9; local_e = local_e + 1) {
        for (local_c = 0; local_c < 9; local_c = local_c + 1) {
          uVar5 = 0x1da8;
          uVar3 = GPixF((local_a + local_c) - (uint)bRam0002ee02,
                        (local_8 + local_e) - (uint)bRam0002ee03);
          local_60[local_e * 9 + local_c] = uVar3;
        }
      }
      FUN_2729_769f(uVar5,local_a,local_8);
      do {
        iVar4 = FUN_2729_7584(uVar5);
        if (((iVar4 != local_a) || (iVar4 = FUN_2729_75b5(uVar5), iVar4 != local_8)) ||
           (cVar2 = FUN_2729_7555(uVar5), cVar2 != '\0')) break;
        uVar5 = 0x1000;
        iVar4 = kbhit();
      } while (iVar4 == 0);
      for (local_e = 0; local_e < 9; local_e = local_e + 1) {
        for (local_c = 0; local_c < 9; local_c = local_c + 1) {
          uVar5 = 0x1da8;
          SPixF((local_a + local_c) - (uint)bRam0002ee02,(local_8 + local_e) - (uint)bRam0002ee03,
                CONCAT11((char)((uint)local_60 >> 8),local_60[local_e * 9 + local_c]));
        }
      }
      cVar2 = FUN_2729_7555(uVar5);
      if (cVar2 != '\0') break;
      uVar5 = 0x1000;
      iVar4 = kbhit();
    } while (iVar4 == 0);
    bVar1 = FUN_2729_7555(uVar5);
    local_6 = (uint)bVar1;
    if (local_6 == 0) {
      uVar5 = 0x1000;
      local_4 = getch();
      if (local_4 == '\0') {
        uVar5 = 0x1000;
        local_3 = getch();
      }
    }
    while (param_3 != '\0') {
      param_3 = FUN_2729_7555(uVar5);
    }
  }
  SCOPY_(&local_a,unaff_SS,param_1,param_2);
  return param_1;
}


// ==== 1e7a:1fc2 IconHit

/* IconHit(int, int, int) */

undefined2 __cdecl16far IconHit(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  if ((-1 < *(int *)((undefined *)&Icon + param_1 * 0x29)) &&
     (iVar2 = *(int *)((undefined *)&Icon + param_1 * 0x29) + *(int *)(param_1 * 0x29 + 0x642d),
     cVar1 = Inside(param_2,param_2 >> 0xf,*(int *)((undefined *)&Icon + param_1 * 0x29),
                    *(int *)((undefined *)&Icon + param_1 * 0x29) >> 0xf,iVar2,iVar2 >> 0xf),
     cVar1 != '\0')) {
    iVar3 = *(int *)(param_1 * 0x29 + 0x642b) + *(int *)(param_1 * 0x29 + 0x642f);
    iVar2 = *(int *)(param_1 * 0x29 + 0x642b);
    cVar1 = Inside(param_3,param_3 >> 0xf,iVar2,iVar2 >> 0xf,iVar3,iVar3 >> 0xf);
    if (cVar1 != '\0') {
      return 1;
    }
  }
  return 0;
}


// ==== 1e7a:2048 IconIn

/* IconIn(int, int) */

int __cdecl16far IconIn(undefined2 param_1,undefined2 param_2)

{
  char cVar1;
  int local_4;
  
  local_4 = 0;
  while( true ) {
    if (99 < local_4) {
      return -1;
    }
    cVar1 = IconHit(local_4,param_1,param_2);
    if (cVar1 != '\0') break;
    local_4 = local_4 + 1;
  }
  return local_4;
}


// ==== 1e7a:207c NextIcDwn

/* NextIcDwn(int*) */

void __cdecl16far NextIcDwn(int *param_1)

{
  do {
    *param_1 = *param_1 + -1;
    if (*param_1 < 0) {
      *param_1 = 99;
    }
  } while ((*(int *)((undefined *)&Icon + *param_1 * 0x29) < 0) ||
          (*(char *)(*param_1 * 0x29 + 0x6450) == '\0'));
  return;
}


// ==== 1e7a:20b8 NextIcUp

/* NextIcUp(int*) */

void __cdecl16far NextIcUp(int *param_1)

{
  do {
    *param_1 = *param_1 + 1;
    if (99 < *param_1) {
      *param_1 = 0;
    }
  } while ((*(int *)((undefined *)&Icon + *param_1 * 0x29) < 0) ||
          (*(char *)(*param_1 * 0x29 + 0x6450) == '\0'));
  return;
}


// ==== 1e7a:20f4 MarkIcon

/* MarkIcon(int) */

void __cdecl16far MarkIcon(int param_1)

{
  DFrame(*(int *)((undefined *)&Icon + param_1 * 0x29) + -1,*(int *)(param_1 * 0x29 + 0x642b) + -1,
         *(int *)((undefined *)&Icon + param_1 * 0x29) + *(int *)(param_1 * 0x29 + 0x642d) + 1,
         *(int *)(param_1 * 0x29 + 0x642b) + *(int *)(param_1 * 0x29 + 0x642f) + 1,WT1);
  return;
}


// ==== 1e7a:2149 UnmarkIcon

/* UnmarkIcon(int) */

void __cdecl16far UnmarkIcon(int param_1)

{
  DFrame(*(int *)((undefined *)&Icon + param_1 * 0x29) + -1,*(int *)(param_1 * 0x29 + 0x642b) + -1,
         *(int *)((undefined *)&Icon + param_1 * 0x29) + *(int *)(param_1 * 0x29 + 0x642d) + 1,
         *(int *)(param_1 * 0x29 + 0x642b) + *(int *)(param_1 * 0x29 + 0x642f) + 1,WG1);
  return;
}


// ==== 1e7a:219e UnmarkAllTxtB

/* UnmarkAllTxtB() */

void __cdecl16far UnmarkAllTxtB(void)

{
  int local_4;
  
  for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
    if (-1 < *(int *)((undefined *)&TxtB + local_4 * 0xe)) {
      DFrame(*(int *)((undefined *)&TxtB + local_4 * 0xe) + 2,*(int *)(local_4 * 0xe + 0x7b26) + 7,
             *(int *)((undefined *)&TxtB + local_4 * 0xe) + *(int *)(local_4 * 0xe + 0x7b28) * 4 + 1
             ,*(int *)(local_4 * 0xe + 0x7b26) + 7,WB1);
    }
  }
  return;
}


// ==== 1e7a:2212 NextTxtBUp

/* NextTxtBUp(int*) */

void __cdecl16far NextTxtBUp(int *param_1)

{
  do {
    *param_1 = *param_1 + 1;
    if (4 < *param_1) {
      *param_1 = 0;
    }
  } while (*(int *)((undefined *)&TxtB + *param_1 * 0xe) < 0);
  return;
}


// ==== 1e7a:223e IcIncom

/* IcIncom(int*, char*, char*) */

int __cdecl16far IcIncom(int *param_1,char *param_2,char *param_3)

{
  char cVar1;
  int local_c;
  undefined2 local_a;
  undefined2 local_8;
  int local_6;
  char local_4;
  char local_3;
  
  FUN_2729_75e4(0x1e7a,1);
  if (*param_1 != -1) {
    MarkIcon(*param_1);
  }
  do {
    local_c = -3;
    InCom(&local_a);
    *param_2 = local_4;
    *param_3 = local_3;
    if (local_6 == 1) {
      local_c = IconIn(local_a,local_8);
      if (local_c == -1) {
        local_c = -2;
      }
      if (local_c != -2) {
        FUN_2729_8097(0x1e7a,local_c);
      }
    }
    if (local_4 == '\x1b') {
      local_c = -1;
    }
    if (local_4 == '\r') {
      local_c = *param_1;
    }
    if ((local_3 == 'H') && (*param_1 != -1)) {
      UnmarkIcon(*param_1);
      NextIcDwn((int *)param_1,param_1._2_2_);
      MarkIcon(*param_1);
      local_c = -2;
    }
    if ((local_3 == 'P') && (*param_1 != -1)) {
      UnmarkIcon(*param_1);
      NextIcUp((int *)param_1,param_1._2_2_);
      MarkIcon(*param_1);
      local_c = -2;
    }
    if ((local_3 == ';') && (cRam0002ee05 == '\0')) {
      Help();
      local_c = -4;
    }
    if (local_c == -2) {
      do {
        cVar1 = FUN_2729_7555(0x1e7a);
      } while (cVar1 != '\0');
    }
  } while (local_c == -2);
  return local_c;
}


// ==== 1e7a:2372 EIcIncom

/* EIcIncom(int*, void(*)(void)*) */

int __cdecl16far EIcIncom(undefined2 *param_1,int param_2,code *param_3,int param_4)

{
  int *piVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  int iVar7;
  undefined2 uVar8;
  int unaff_SS;
  undefined2 local_e;
  int local_c;
  char local_a;
  char local_9;
  int local_8;
  int local_6;
  int local_4;
  
  uVar8 = 0x1e7a;
  local_4 = -2;
  local_c = -1;
  local_e = 0;
  if (param_1 == (undefined2 *)0x0 && param_2 == 0) {
    param_1 = &local_e;
    param_2 = unaff_SS;
  }
  UnmarkAllTxtB();
  local_8 = 0;
  while ((local_8 < 5 && (local_c == -1))) {
    if ((-1 < *(int *)((undefined *)&TxtB + local_8 * 0xe)) &&
       (-1 < *(int *)(local_8 * 0xe + 0x7b2a))) {
      local_c = local_8;
      DrawTxtB(local_8,0);
    }
    local_8 = local_8 + 1;
  }
  do {
    local_a = '\x01';
    local_9 = '\x01';
    local_4 = IcIncom(param_1,param_2,&local_9);
    if (-1 < local_4) {
      for (local_8 = 0; local_8 < 10; local_8 = local_8 + 1) {
        if ((-1 < *(int *)((undefined *)&Flag + local_8 * 0x29)) &&
           (*(int *)(local_8 * 0x29 + 0x7435) == local_4)) {
          if (*(char *)*(undefined4 *)(local_8 * 0x29 + 0x7431) == '\0') {
            *(undefined1 *)*(undefined4 *)(local_8 * 0x29 + 0x7431) = 1;
          }
          else {
            *(undefined1 *)*(undefined4 *)(local_8 * 0x29 + 0x7431) = 0;
          }
          func_0x0002f516(uVar8,local_8,0);
          local_4 = -2;
          do {
            cVar3 = FUN_2729_7555(uVar8);
          } while (cVar3 != '\0');
        }
      }
      for (local_8 = 0; local_8 < 10; local_8 = local_8 + 1) {
        if (-1 < *(int *)(local_8 * 0x32 + 0x75c7)) {
          if (*(int *)(local_8 * 0x32 + 0x75f4) == local_4) {
            while ((cVar3 = FUN_2729_7555(uVar8), cVar3 != '\0' || (local_4 != -2))) {
              iVar5 = *(int *)(local_8 * 0x32 + 0x75cd);
              iVar7 = *(int *)(local_8 * 0x32 + 0x75cb);
              iVar4 = *(int *)*(undefined4 *)(local_8 * 0x32 + 0x75d1) +
                      *(int *)(local_8 * 0x32 + 0x75cf);
              uVar8 = BoundBy(iVar4,iVar4 >> 0xf,iVar7,iVar7 >> 0xf,iVar5,iVar5 >> 0xf);
              *(undefined2 *)*(undefined4 *)(local_8 * 0x32 + 0x75d1) = uVar8;
              func_0x0002f87c(0x1d32,local_8,0);
              local_4 = -2;
              uVar8 = 0x1000;
              delay(100);
            }
          }
          if (*(int *)(local_8 * 0x32 + 0x75f6) == local_4) {
            while ((cVar3 = FUN_2729_7555(uVar8), cVar3 != '\0' || (local_4 != -2))) {
              iVar5 = *(int *)(local_8 * 0x32 + 0x75cd);
              iVar7 = *(int *)(local_8 * 0x32 + 0x75cb);
              iVar4 = *(int *)*(undefined4 *)(local_8 * 0x32 + 0x75d1) -
                      *(int *)(local_8 * 0x32 + 0x75cf);
              uVar8 = BoundBy(iVar4,iVar4 >> 0xf,iVar7,iVar7 >> 0xf,iVar5,iVar5 >> 0xf);
              *(undefined2 *)*(undefined4 *)(local_8 * 0x32 + 0x75d1) = uVar8;
              func_0x0002f87c(0x1d32,local_8,0);
              local_4 = -2;
              uVar8 = 0x1000;
              delay(100);
            }
          }
        }
      }
      for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
        if (-1 < *(int *)((undefined *)&LstB + local_8 * 0x123)) {
          if (*(int *)(local_8 * 0x123 + 0x77cb) == local_4) {
            while ((cVar3 = FUN_2729_7555(uVar8), cVar3 != '\0' || (local_4 != -2))) {
              if (0 < *(int *)(local_8 * 0x123 + 0x77c5)) {
                piVar1 = (int *)(local_8 * 0x123 + 0x77c5);
                *piVar1 = *piVar1 + -1;
                FUN_2729_8aa9(uVar8,local_8,0);
              }
              local_4 = -2;
              uVar8 = 0x1000;
              delay(100);
            }
          }
          if (*(int *)(local_8 * 0x123 + 0x77cd) == local_4) {
            while ((cVar3 = FUN_2729_7555(uVar8), cVar3 != '\0' || (local_4 != -2))) {
              if (*(int *)(local_8 * 0x123 + 0x77c5) <
                  *(int *)(local_8 * 0x123 + 0x77c3) - *(int *)(local_8 * 0x123 + 0x77c1)) {
                piVar1 = (int *)(local_8 * 0x123 + 0x77c5);
                *piVar1 = *piVar1 + 1;
                FUN_2729_8aa9(uVar8,local_8,0);
              }
              local_4 = -2;
              uVar8 = 0x1000;
              delay(100);
            }
          }
          if (*(int *)(local_8 * 0x123 + 0x77cf) == local_4) {
            iVar5 = *(int *)(local_8 * 0x123 + 0x77c3) - *(int *)(local_8 * 0x123 + 0x77c1);
            iVar7 = *(int *)(local_8 * 0x123 + 0x77c3) - *(int *)(local_8 * 0x123 + 0x77c1);
            iVar4 = iVar7 >> 0xf;
            uVar8 = BoundBy(iVar7,iVar4,0,0,iVar5,iVar5 >> 0xf);
            iVar5 = FUN_2729_75b5(0x1d32,0,0,uVar8,iVar4);
            iVar5 = (*(int *)(local_8 * 0x123 + 0x77c3) *
                    (iVar5 - *(int *)(local_4 * 0x29 + 0x642b))) / *(int *)(local_4 * 0x29 + 0x642f)
                    - *(int *)(local_8 * 0x123 + 0x77c1) / 2;
            uVar8 = 0x1d32;
            uVar6 = BoundBy(iVar5,iVar5 >> 0xf);
            *(undefined2 *)(local_8 * 0x123 + 0x77c5) = uVar6;
            FUN_2729_8aa9(0x1d32,local_8,0);
            local_4 = -2;
            do {
              cVar3 = FUN_2729_7555(0x1d32);
            } while (cVar3 != '\0');
          }
          if (*(int *)(local_8 * 0x123 + 0x77d1) == local_4) {
            local_6 = local_4;
            local_4 = -2;
            iVar5 = FUN_2729_75b5(uVar8);
            if ((iVar5 - *(int *)(local_6 * 0x29 + 0x642b)) / 6 + *(int *)(local_8 * 0x123 + 0x77c5)
                < *(int *)(local_8 * 0x123 + 0x77c3)) {
              if ((*(int *)(local_8 * 0x123 + 0x77d3) < 0) ||
                 (iVar5 = FUN_2729_75b5(uVar8),
                 (iVar5 - *(int *)(local_6 * 0x29 + 0x642b)) / 6 +
                 *(int *)(local_8 * 0x123 + 0x77c5) !=
                 *(int *)*(undefined4 *)(local_8 * 0x123 + 0x77c7))) {
                iVar5 = FUN_2729_75b5(uVar8);
                *(int *)*(undefined4 *)(local_8 * 0x123 + 0x77c7) =
                     (iVar5 - *(int *)(local_6 * 0x29 + 0x642b)) / 6 +
                     *(int *)(local_8 * 0x123 + 0x77c5);
                FUN_2729_8aa9(uVar8,local_8,0);
              }
              else {
                local_4 = *(int *)(local_8 * 0x123 + 0x77d3);
              }
            }
            do {
              cVar3 = FUN_2729_7555(uVar8);
            } while (cVar3 != '\0');
          }
          if (*(int *)(local_8 * 0x123 + 0x77d5) == local_4) {
            local_4 = -2;
            do {
              cVar3 = FUN_2729_7555(uVar8);
            } while (cVar3 != '\0');
          }
        }
      }
      for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        if ((-1 < *(int *)((undefined *)&TxtB + local_8 * 0xe)) &&
           (*(int *)(local_8 * 0xe + 0x7b2c) == local_4)) {
          local_c = local_8;
          UnmarkAllTxtB();
          if ((local_9 == '\0') && (local_a == '\0')) {
            iVar5 = *(int *)(local_8 * 0xe + 0x7b28) + -1;
            iVar5 = SLen(*(undefined2 *)(local_8 * 0xe + 0x7b2e),
                         *(undefined2 *)(local_8 * 0xe + 0x7b30),iVar5,iVar5 >> 0xf);
            iVar7 = iVar5 >> 0xf;
            uVar8 = Min(iVar5,iVar7);
            iVar5 = FUN_2729_7584(0x1d32,0,0,uVar8,iVar7);
            iVar5 = ((iVar5 - *(int *)((undefined *)&Icon + local_4 * 0x29)) + -2) / 4;
            uVar8 = 0x1d32;
            uVar6 = BoundBy(iVar5,iVar5 >> 0xf);
            *(undefined2 *)(local_8 * 0xe + 0x7b2a) = uVar6;
          }
          if (*(int *)(local_8 * 0xe + 0x7b2a) == -1) {
            *(undefined2 *)(local_8 * 0xe + 0x7b2a) = 0;
          }
          DrawTxtB(local_8,0);
          local_4 = -2;
          do {
            cVar3 = FUN_2729_7555(uVar8);
          } while (cVar3 != '\0');
        }
      }
    }
    if (local_4 == -3) {
      if (-1 < local_c) {
        if (local_a == 'K') {
          piVar1 = (int *)(local_c * 0xe + 0x7b2a);
          *piVar1 = *piVar1 + -1;
          local_4 = -2;
        }
        if (local_a == 'M') {
          piVar1 = (int *)(local_c * 0xe + 0x7b2a);
          *piVar1 = *piVar1 + 1;
          local_4 = -2;
        }
        if (local_a == 'G') {
          *(undefined2 *)(local_c * 0xe + 0x7b2a) = 0;
          local_4 = -2;
        }
        if (local_a == 'O') {
          *(undefined2 *)(local_c * 0xe + 0x7b2a) = 1000;
          local_4 = -2;
        }
        if (local_a == 'S') {
          iVar5 = SLen(*(undefined2 *)(local_c * 0xe + 0x7b2e),
                       *(undefined2 *)(local_c * 0xe + 0x7b30));
          if (*(int *)(local_c * 0xe + 0x7b2a) < iVar5) {
            SCopyB(*(int *)(local_c * 0xe + 0x7b2e) + *(int *)(local_c * 0xe + 0x7b2a) + 1,
                   *(undefined2 *)(local_c * 0xe + 0x7b30),
                   *(int *)(local_c * 0xe + 0x7b2e) + *(int *)(local_c * 0xe + 0x7b2a),
                   *(undefined2 *)(local_c * 0xe + 0x7b30),0xff);
          }
          uVar8 = 0x1d32;
          local_4 = -2;
        }
        if (local_9 == '\b') {
          if (0 < *(int *)(local_c * 0xe + 0x7b2a)) {
            uVar8 = 0x1d32;
            SCopyB(*(int *)(local_c * 0xe + 0x7b2e) + *(int *)(local_c * 0xe + 0x7b2a),
                   *(undefined2 *)(local_c * 0xe + 0x7b30),
                   *(int *)(local_c * 0xe + 0x7b2e) + *(int *)(local_c * 0xe + 0x7b2a) + -1,
                   *(undefined2 *)(local_c * 0xe + 0x7b30),0xff);
            piVar1 = (int *)(local_c * 0xe + 0x7b2a);
            *piVar1 = *piVar1 + -1;
          }
          local_4 = -2;
        }
        if (local_9 == '\t') {
          UnmarkAllTxtB();
          NextTxtBUp(&local_c);
          local_4 = -2;
        }
        if ((local_4 == -3) && (local_9 != '\0')) {
          uVar8 = 0x1d32;
          iVar5 = SLen(*(undefined2 *)(local_c * 0xe + 0x7b2e),
                       *(undefined2 *)(local_c * 0xe + 0x7b30));
          if (iVar5 < *(int *)(local_c * 0xe + 0x7b28)) {
            uVar8 = 0x1d32;
            SCopyB(*(int *)(local_c * 0xe + 0x7b2e) + *(int *)(local_c * 0xe + 0x7b2a),
                   *(undefined2 *)(local_c * 0xe + 0x7b30),
                   *(int *)(local_c * 0xe + 0x7b2e) + *(int *)(local_c * 0xe + 0x7b2a) + 1,
                   *(undefined2 *)(local_c * 0xe + 0x7b30),0xff);
            uVar2 = *(undefined4 *)(local_c * 0xe + 0x7b2e);
            *(char *)((int)uVar2 + *(int *)(local_c * 0xe + 0x7b2a)) = local_9;
            piVar1 = (int *)(local_c * 0xe + 0x7b2a);
            *piVar1 = *piVar1 + 1;
            local_4 = -2;
          }
        }
        if (local_4 == -2) {
          iVar5 = *(int *)(local_c * 0xe + 0x7b28) + -1;
          iVar5 = SLen(*(undefined2 *)(local_c * 0xe + 0x7b2e),
                       *(undefined2 *)(local_c * 0xe + 0x7b30),iVar5,iVar5 >> 0xf);
          iVar7 = iVar5 >> 0xf;
          uVar6 = Min(iVar5,iVar7);
          iVar5 = *(int *)(local_c * 0xe + 0x7b2a);
          uVar8 = 0x1d32;
          uVar6 = BoundBy(iVar5,iVar5 >> 0xf,0,0,uVar6,iVar7);
          *(undefined2 *)(local_c * 0xe + 0x7b2a) = uVar6;
          DrawTxtB(local_c,0);
        }
      }
      local_4 = -2;
    }
    do {
      cVar3 = FUN_2729_7555(uVar8);
    } while (cVar3 != '\0');
    for (local_8 = 0; local_8 < 100; local_8 = local_8 + 1) {
      FUN_2729_80cc(uVar8,local_8);
    }
    if (param_3 != (code *)0x0 || param_4 != 0) {
      (*param_3)(uVar8);
    }
  } while (local_4 == -2);
  return local_4;
}


// ==== 1e7a:2bbf AIcIncom

/* AIcIncom(unsigned char) */

undefined2 __cdecl16far AIcIncom(undefined2 param_1,undefined2 param_2,undefined1 param_3)

{
  char cVar1;
  undefined2 unaff_SS;
  int local_c;
  int local_a;
  int local_8;
  int local_6;
  
  FUN_2729_75e4(0x1e7a,param_3);
  do {
    local_c = -1;
    InCom(&local_a);
    if (local_6 != 0) {
      local_c = IconIn(local_a,local_8);
      if (local_c == -1) {
        if (local_6 == 1) {
          local_c = -2;
          do {
            cVar1 = FUN_2729_7555(0x1e7a);
          } while (cVar1 != '\0');
        }
      }
      else {
        if (*(char *)(local_c * 0x29 + 0x6431) != '\0') {
          FUN_2729_8097(0x1e7a,local_c);
          do {
            cVar1 = FUN_2729_7555(0x1e7a);
          } while (cVar1 != '\0');
          FUN_2729_80cc(0x1e7a,local_c);
        }
        local_a = local_a - *(int *)((undefined *)&Icon + local_c * 0x29);
        local_8 = local_8 - *(int *)(local_c * 0x29 + 0x642b);
      }
    }
  } while (local_c == -2);
  SCOPY_(&local_c,unaff_SS,param_1,param_2);
  return param_1;
}


// ==== 1e7a:2c7b FormAlert

/* FormAlert(char*, char*, int) */

int __cdecl16far
FormAlert(char *param_1,undefined2 param_2,char *param_3,undefined2 param_4,undefined1 param_5)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  char local_34e [30];
  char local_330 [800];
  undefined2 local_10;
  int local_e;
  int local_c;
  int local_a;
  byte local_8;
  byte local_7;
  undefined4 local_6;
  
  local_7 = 0;
  local_8 = 0;
  local_a = 0;
  local_c = 0;
  local_e = 0;
  local_6 = (char *)CONCAT22(param_2,param_1);
  while (*local_6 != '\0') {
    if (*local_6 == '|') {
      local_330[(uint)local_7 * 0x50 + local_a] = '\0';
      local_a = 0;
      if (local_7 < 9) {
        local_7 = local_7 + 1;
      }
    }
    else if (local_a < 0x4f) {
      local_330[(uint)local_7 * 0x50 + local_a] = *local_6;
      local_a = local_a + 1;
    }
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  local_330[(uint)local_7 * 0x50 + local_a] = '\0';
  local_a = 0;
  local_6 = (char *)CONCAT22(param_4,param_3);
  while (*local_6 != '\0') {
    if (*local_6 == '|') {
      local_34e[(uint)local_8 * 10 + local_a] = '\0';
      local_a = 0;
      if (local_8 < 2) {
        local_8 = local_8 + 1;
      }
    }
    else if (local_a < 9) {
      local_34e[(uint)local_8 * 10 + local_a] = *local_6;
      local_a = local_a + 1;
    }
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  local_34e[(uint)local_8 * 10 + local_a] = '\0';
  for (local_a = 0; local_a <= (int)(uint)local_7; local_a = local_a + 1) {
    iVar1 = SLen(local_330 + local_a * 0x50);
    local_c = Max(local_c,local_c >> 0xf,iVar1 << 2,(iVar1 << 2) >> 0xf);
  }
  uVar2 = 0x1d32;
  local_c = Max(local_c + 10,local_c + 10 >> 0xf,0xaa,0);
  local_e = (local_7 + 1) * 6 + 0xd;
  while( true ) {
    FUN_2729_7c41(uVar2,0x9f - local_c / 2,99 - local_e / 2,local_c / 2 + 0xa0,local_e / 2 + 100);
    for (local_a = 0; local_a <= (int)(uint)local_7; local_a = local_a + 1) {
      uVar2 = 0x1da8;
      SOut(local_330 + local_a * 0x50);
    }
    ClearIcons();
    for (local_a = 0; local_a <= (int)(uint)local_8; local_a = local_a + 1) {
      FUN_2729_80fe(uVar2,local_a,(local_8 + 1) * -0x19 + 0xa0 + local_a * 0x32,local_e / 2 + 0x5b,
                    0x30,local_34e + local_a * 10);
    }
    iVar1 = EIcIncom(&param_5);
    if (iVar1 != -4) break;
    local_10 = 0xfffc;
  }
  return iVar1;
}


// ==== 1e7a:2f14 FormMenu

/* FormMenu(char*, char*, int) */

int FormMenu(undefined2 param_1,undefined2 param_2,undefined2 param_3,char *param_4,
            undefined2 param_5,undefined1 param_6)

{
  int iVar1;
  undefined1 extraout_AH;
  undefined2 uVar2;
  undefined2 unaff_SS;
  char local_146 [310];
  undefined2 local_10;
  int local_e;
  int local_c;
  int local_a;
  byte local_7;
  undefined4 local_6;
  
  local_7 = 0;
  local_a = 0;
  local_c = 0;
  local_e = 0;
  local_6 = (char *)CONCAT22(param_5,param_4);
  while (*local_6 != '\0') {
    if (*local_6 == '|') {
      local_146[(uint)local_7 * 0x1f + local_a] = '\0';
      local_a = 0;
      if (local_7 < 9) {
        local_7 = local_7 + 1;
      }
    }
    else if (local_a < 0x1d) {
      local_146[(uint)local_7 * 0x1f + local_a] = *local_6;
      local_a = local_a + 1;
    }
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  local_146[(uint)local_7 * 0x1f + local_a] = '\0';
  for (local_a = 0; local_a <= (int)(uint)local_7; local_a = local_a + 1) {
    iVar1 = SLen(local_146 + local_a * 0x1f);
    iVar1 = iVar1 * 4 + 0x14;
    local_c = Max(local_c,local_c >> 0xf,iVar1,iVar1 >> 0xf);
  }
  iVar1 = SLen(param_2,param_3);
  iVar1 = iVar1 * 4 + 10;
  uVar2 = 0x1d32;
  local_c = Max(local_c,local_c >> 0xf,iVar1,iVar1 >> 0xf);
  local_e = (local_7 + 1) * 8 + 0x12;
  while( true ) {
    FUN_2729_7c41(uVar2,0x9f - local_c / 2,99 - local_e / 2,local_c / 2 + 0xa0,local_e / 2 + 100);
    uVar2 = 0x1da8;
    SOut(param_2,param_3,0xa0,0x68 - local_e / 2,CONCAT11(extraout_AH,WT1),0xffff,1);
    ClearIcons();
    for (local_a = 0; local_a <= (int)(uint)local_7; local_a = local_a + 1) {
      FUN_2729_80fe(0x1da8,local_a,0xa4 - local_c / 2,(0x72 - local_e / 2) + local_a * 8,
                    local_c + -10,local_146 + local_a * 0x1f);
    }
    iVar1 = EIcIncom(&param_6);
    if (iVar1 != -4) break;
    local_10 = 0xfffc;
  }
  return iVar1;
}


// ==== 1e7a:3108 FUN_1e7a_3108

undefined2 __cdecl16far FUN_1e7a_3108(void)

{
  int in_CX;
  int unaff_BP;
  undefined2 unaff_SS;
  
  return *(undefined2 *)(unaff_BP + in_CX + -0xe);
}


// ==== 1e7a:3113 Message

/* Message(char*) */

void __cdecl16far Message(undefined2 param_1,undefined2 param_2)

{
  FormAlert(param_1,param_2,*(undefined2 *)((uint)Language * 0x10 + 0x63f7),
            *(undefined2 *)((uint)Language * 0x10 + 0x63f9),0);
  return;
}


// ==== 1e7a:3139 Confirm

/* Confirm(char*) */

uint __cdecl16far Confirm(undefined2 param_1,undefined2 param_2)

{
  uint uVar1;
  
  uVar1 = FormAlert(param_1,param_2,*(undefined2 *)((uint)Language * 0x10 + 0x63fb),
                    *(undefined2 *)((uint)Language * 0x10 + 0x63fd),0);
  if (uVar1 == 0) {
    uVar1 = 1;
  }
  else {
    uVar1 = uVar1 & 0xff00;
  }
  return uVar1;
}


// ==== 1e7a:316b Decision

/* Decision(char*) */

uint __cdecl16far Decision(undefined2 param_1,undefined2 param_2)

{
  uint uVar1;
  
  uVar1 = FormAlert(param_1,param_2,*(undefined2 *)((uint)Language * 0x10 + 0x63ff),
                    *(undefined2 *)((uint)Language * 0x10 + 0x6401),0);
  if (uVar1 == 0) {
    uVar1 = 1;
  }
  else {
    uVar1 = uVar1 & 0xff00;
  }
  return uVar1;
}


// ==== 1e7a:319d LineInput

/* LineInput(char*, char*, int) */

uint __cdecl16far
LineInput(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,int param_5)

{
  int iVar1;
  undefined2 uVar2;
  undefined1 extraout_AH;
  uint uVar3;
  int iVar4;
  undefined2 uVar5;
  
  iVar1 = param_5 * 4 + 6;
  iVar1 = SLen(param_1,param_2,iVar1,iVar1 >> 0xf,0x5a,0);
  iVar1 = iVar1 * 4 + 3;
  iVar4 = iVar1 >> 0xf;
  uVar2 = Max(iVar1,iVar4);
  uVar5 = 0x1d32;
  iVar1 = Max(uVar2,iVar4);
  do {
    FUN_2729_7c41(uVar5,0xa0 - iVar1 / 2,0x55,(0xa0 - iVar1 / 2) + iVar1,0x72);
    uVar5 = 0x1da8;
    SOut(param_1,param_2,0xa2 - iVar1 / 2,0x57,CONCAT11(extraout_AH,WT1),0xffff,0);
    ClearIcons();
    FUN_2729_80fe(0x1da8,0,(iVar1 - iVar1 / 2) + 0x4a,0x69,0x28,
                  *(undefined2 *)((uint)Language * 0x10 + 0x63f7),
                  *(undefined2 *)((uint)Language * 0x10 + 0x63f9));
    FUN_2729_80fe(0x1da8,1,(iVar1 - iVar1 / 2) + 0x75,0x69,0x28,
                  *(undefined2 *)((uint)Language * 0x10 + 0x6403),
                  *(undefined2 *)((uint)Language * 0x10 + 0x6405));
    CreateTxtB(0,0xa2 - iVar1 / 2,0x5d,param_5,0,param_3,param_4);
    uVar3 = EIcIncom(0,0,0,0);
  } while (uVar3 == 0xfffc);
  if (uVar3 == 0) {
    uVar3 = 1;
  }
  else {
    uVar3 = uVar3 & 0xff00;
  }
  return uVar3;
}


// ==== 1e7a:32f2 LineInput2

/* LineInput2(char*, char*, int) */

void __cdecl16far
LineInput2(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,int param_5)

{
  int iVar1;
  undefined2 uVar2;
  undefined1 extraout_AH;
  int iVar3;
  undefined2 uVar4;
  
  iVar1 = param_5 * 4 + 6;
  iVar1 = SLen(param_1,param_2,iVar1,iVar1 >> 0xf,0x5a,0);
  iVar1 = iVar1 * 4 + 3;
  iVar3 = iVar1 >> 0xf;
  uVar2 = Max(iVar1,iVar3);
  uVar4 = 0x1d32;
  iVar1 = Max(uVar2,iVar3);
  do {
    FUN_2729_7c41(uVar4,0xa0 - iVar1 / 2,0x55,(0xa0 - iVar1 / 2) + iVar1,0x72);
    uVar4 = 0x1da8;
    SOut(param_1,param_2,0xa2 - iVar1 / 2,0x57,CONCAT11(extraout_AH,WT1),0xffff,0);
    ClearIcons();
    FUN_2729_80fe(0x1da8,0,(iVar1 - iVar1 / 2) + 0x75,0x69,0x28,
                  *(undefined2 *)((uint)Language * 0x10 + 0x63f7),
                  *(undefined2 *)((uint)Language * 0x10 + 0x63f9));
    CreateTxtB(0,0xa2 - iVar1 / 2,0x5d,param_5,0,param_3,param_4);
    iVar3 = EIcIncom(0,0,0,0);
  } while (iVar3 == -4);
  return;
}


// ==== 1e7a:3405 CreatePBox

/* CreatePBox(unsigned char, char*) */

void __cdecl16far CreatePBox(undefined1 param_1,undefined2 param_2,undefined2 param_3)

{
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  
  LPage(param_1);
  FUN_2729_7c41(0x1000,0x37,0x55,0x109,0x6e);
  SOut(param_2,param_3,0x3c,0x5a,CONCAT11(extraout_AH,WT1),0xffff,0);
  DFrame(0x3c,100,0x104,0x69,CONCAT11(extraout_AH_00,WT1));
  DBox(0x3d,0x65,0x103,0x68,CONCAT11(extraout_AH_01,WB1));
  return;
}


// ==== 1e7a:3468 UpdatePBox

/* UpdatePBox(unsigned char, int) */

void __cdecl16far UpdatePBox(undefined1 param_1,int param_2)

{
  int iVar1;
  undefined1 extraout_AH;
  undefined2 uVar2;
  char *unaff_SS;
  char local_c [10];
  
  LPage(param_1);
  iVar1 = BoundBy(param_2,param_2 >> 0xf,0,0,100,0);
  sprintf(local_c,unaff_SS,0x8405,0x2729,iVar1);
  SOut(local_c);
  iVar1 = iVar1 * 2 + 0x3d;
  uVar2 = Min(iVar1,iVar1 >> 0xf,0x103,0,0x68,CONCAT11(extraout_AH,CRD));
  DBox(0x3d,0x65,uVar2);
  return;
}


// ==== 1e7a:34ee DefColors

/* DefColors() */

void __cdecl16far DefColors(void)

{
  SetDAC(0,0x10,0x80f2,0x2729);
  return;
}


// ==== 1e7a:3503 EmMessage

/* EmMessage(char*) */

void __cdecl16far EmMessage(undefined2 param_1,undefined2 param_2)

{
  LPage(0);
  PPage(0);
  DefColors();
  Message(param_1,param_2);
  return;
}


// ==== 1e7a:3529 CheckLanguage

/* CheckLanguage() */

undefined1 __cdecl16far CheckLanguage(void)

{
  return Language;
}


// ==== 1e7a:3533 SetLanguage

/* SetLanguage(unsigned char) */

void __cdecl16far SetLanguage(undefined1 param_1)

{
  Language = param_1;
  return;
}


// ==== 1e7a:353e DTAFirstEntry

/* DTAFirstEntry(char*, unsigned char) */

bool __cdecl16far DTAFirstEntry(undefined2 param_1,undefined2 param_2,byte param_3)

{
  undefined1 local_1a;
  undefined1 local_19;
  uint local_16;
  undefined2 local_14;
  int local_e;
  undefined2 local_4;
  
  local_19 = 0x4e;
  local_16 = (uint)param_3;
  local_4 = param_2;
  local_14 = param_1;
  intdosx(&local_1a);
  return local_e == 0;
}


// ==== 1e7a:357d DTANextEntry

/* DTANextEntry() */

bool __cdecl16far DTANextEntry(void)

{
  undefined1 local_12;
  undefined1 local_11;
  int local_6;
  
  local_11 = 0x4f;
  intdos(&local_12);
  return local_6 == 0;
}


// ==== 1e7a:35a3 DTASet

/* DTASet(DTAENTRYTYPE*) */

void __cdecl16far DTASet(undefined2 param_1,undefined2 param_2)

{
  undefined1 local_1a;
  undefined1 local_19;
  undefined2 local_14;
  undefined2 local_4;
  
  local_19 = 0x1a;
  local_4 = param_2;
  local_14 = param_1;
  intdosx(&local_1a);
  return;
}


// ==== 1e7a:35d0 GeneralPath

/* GeneralPath(char*) */

char * __cdecl16far GeneralPath(char *param_1)

{
  undefined2 unaff_SS;
  char *pcVar1;
  char local_112 [256];
  int local_12;
  char local_f;
  char *local_e;
  char *local_a;
  undefined2 local_8;
  undefined4 local_6;
  
  local_f = '\0';
  local_e = param_1;
  while (*local_e != '\0') {
    if (*local_e == '\\') {
      local_f = '\x01';
    }
    local_e = (char *)CONCAT22(local_e._2_2_,(char *)local_e + 1);
  }
  if (local_f == '\0') {
    pcVar1 = "*.*";
  }
  else {
    local_6 = param_1;
    while (*local_6 != '\0') {
      if (*local_6 == '\\') {
        local_8 = local_6._2_2_;
        local_a = (char *)local_6;
      }
      local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
    }
    for (local_12 = 0; (char *)param_1 + local_12 <= local_a; local_12 = local_12 + 1) {
      local_112[local_12] = ((char *)param_1)[local_12];
    }
    SCopy(0x840f,0x2729,local_112 + local_12);
    pcVar1 = local_112;
  }
  SCopy(pcVar1);
  return (char *)param_1;
}


// ==== 1e7a:36ab DiskReadOK

/* DiskReadOK(char*) */

undefined2 __cdecl16far DiskReadOK(char *param_1)

{
  char cVar1;
  int local_22;
  undefined2 local_20;
  undefined2 local_1e;
  int local_1c;
  int local_12;
  int local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_12 = *param_1 + -0x41;
  if (0x1f < local_12) {
    local_12 = *param_1 + -0x61;
  }
  if ((local_12 < 2) && (cVar1 = DOSAllocmem(&local_e), cVar1 != '\0')) {
    for (local_10 = 0; local_10 < 6; local_10 = local_10 + 1) {
      local_22 = 0x201;
      local_1e = 1;
      local_1c = local_12;
      local_20 = local_e;
      local_a = local_c;
      int86x(0x13,&local_22);
      if (local_22 == 1) break;
    }
    DOSFreemem(&local_e);
    if (local_10 == 6) {
      return 0;
    }
  }
  return 1;
}


// ==== 1e7a:3755 SearchPath

/* SearchPath(char*, unsigned char, unsigned char*, unsigned char*, unsigned char, int, int&) */

void __cdecl16far
SearchPath(undefined2 param_1,undefined2 param_2,undefined1 param_3,undefined2 param_4,
          undefined2 param_5,undefined4 param_6,undefined2 param_7,int param_8,int *param_9)

{
  char cVar1;
  undefined2 uVar2;
  int iVar3;
  undefined2 in_DX;
  undefined2 uVar4;
  undefined1 local_12e [256];
  undefined1 local_2e [21];
  byte local_19;
  undefined1 local_10 [14];
  
  cVar1 = DiskReadOK(param_1,param_2);
  if (cVar1 != '\0') {
    SCopy(param_1,param_2,local_12e);
    *param_9 = 0;
    DTASet(local_2e);
    uVar4 = 0x1f;
    uVar2 = GeneralPath(local_12e);
    cVar1 = DTAFirstEntry(uVar2,in_DX,uVar4);
    iVar3 = (int)param_6;
    uVar2 = (undefined2)((ulong)param_6 >> 0x10);
    if (cVar1 != '\0') {
      do {
        if ((local_19 & 0x10) != 0) {
          SCopy(local_10);
          *(undefined1 *)(iVar3 + *param_9) = CBL;
          *param_9 = *param_9 + 1;
        }
        cVar1 = DTANextEntry();
      } while ((cVar1 != '\0') && (*param_9 < param_8));
    }
    if ((*param_9 < param_8) &&
       (cVar1 = DTAFirstEntry(param_1,param_2,CONCAT11((char)((uint)*param_9 >> 8),param_3)),
       cVar1 != '\0')) {
      do {
        if ((local_19 & 0x10) == 0) {
          SCopy(local_10);
          *(undefined1 *)(iVar3 + *param_9) = WT1;
          if ((local_19 & 1) != 0) {
            *(undefined1 *)(iVar3 + *param_9) = CGN;
          }
          if ((local_19 & 2) != 0) {
            *(undefined1 *)(iVar3 + *param_9) = CLB;
          }
          if ((local_19 & 4) != 0) {
            *(undefined1 *)(iVar3 + *param_9) = CRD;
          }
          if ((local_19 & 8) != 0) {
            *(undefined1 *)(iVar3 + *param_9) = CYL;
          }
          *param_9 = *param_9 + 1;
        }
        cVar1 = DTANextEntry();
      } while ((cVar1 != '\0') && (*param_9 < param_8));
    }
  }
  FUN_1e7a_3919();
  return;
}


// ==== 1e7a:388d FUN_1e7a_388d

void FUN_1e7a_388d(void)

{
  char cVar1;
  int in_AX;
  int *in_BX;
  int unaff_BP;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  undefined2 in_stack_00000000;
  
  do {
    *(undefined1 *)(in_AX + *in_BX) = CGN;
    do {
      if ((*(byte *)(unaff_BP + -0x17) & 2) != 0) {
        *(undefined1 *)
         ((int)*(undefined4 *)(unaff_BP + 0x10) + *(int *)*(undefined4 *)(unaff_BP + 0x18)) = CLB;
      }
      if ((*(byte *)(unaff_BP + -0x17) & 4) != 0) {
        *(undefined1 *)
         ((int)*(undefined4 *)(unaff_BP + 0x10) + *(int *)*(undefined4 *)(unaff_BP + 0x18)) = CRD;
      }
      if ((*(byte *)(unaff_BP + -0x17) & 8) != 0) {
        *(undefined1 *)
         ((int)*(undefined4 *)(unaff_BP + 0x10) + *(int *)*(undefined4 *)(unaff_BP + 0x18)) = CYL;
      }
      *(int *)*(undefined4 *)(unaff_BP + 0x18) = *(int *)*(undefined4 *)(unaff_BP + 0x18) + 1;
      do {
        cVar1 = DTANextEntry();
        if ((cVar1 == '\0') ||
           (*(int *)(unaff_BP + 0x16) <= *(int *)*(undefined4 *)(unaff_BP + 0x18))) {
          FUN_1e7a_3919();
          return;
        }
      } while ((*(byte *)(unaff_BP + -0x17) & 0x10) != 0);
      SCopy(unaff_BP + -0xe);
      *(undefined1 *)
       ((int)*(undefined4 *)(unaff_BP + 0x10) + *(int *)*(undefined4 *)(unaff_BP + 0x18)) = WT1;
    } while ((*(byte *)(unaff_BP + -0x17) & 1) == 0);
    in_stack_00000000 = (undefined2)((ulong)*(undefined4 *)(unaff_BP + 0x18) >> 0x10);
    in_BX = (int *)(int *)*(undefined4 *)(unaff_BP + 0x18);
    unaff_ES = (undefined2)((ulong)*(undefined4 *)(unaff_BP + 0x10) >> 0x10);
    in_AX = (int)*(undefined4 *)(unaff_BP + 0x10);
  } while( true );
}


// ==== 1e7a:3919 FUN_1e7a_3919

void __cdecl16far FUN_1e7a_3919(void)

{
  return;
}


// ==== 1e7a:391b FSClearUpPath

/* FSClearUpPath(char*) */

void __cdecl16far FSClearUpPath(char *param_1,undefined2 param_2)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  undefined2 unaff_SS;
  char local_10a [257];
  char local_9;
  int local_8;
  undefined4 local_6;
  
  local_8 = 0;
  local_9 = '\0';
  local_6 = (char *)CONCAT22(param_2,param_1);
  while (*local_6 != '\0') {
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  while( true ) {
    pcVar3 = (char *)local_6;
    pcVar1 = (char *)local_6 + -1;
    local_6 = (char *)CONCAT22(local_6._2_2_,pcVar1);
    if (pcVar1 < param_1) break;
    if (*local_6 == '\\') {
      if (local_9 != '\0') {
        local_9 = local_9 + -1;
      }
      cVar2 = local_9;
      if ((((param_1 <= pcVar3 + -2) && (pcVar3[-2] == '.')) &&
          (local_9 = local_9 + '\x01', param_1 <= pcVar3 + -3)) && (pcVar3[-3] == '.')) {
        local_9 = cVar2 + '\x02';
      }
    }
    if (local_9 == '\0') {
      local_10a[local_8] = *local_6;
      local_8 = local_8 + 1;
    }
  }
  local_6 = (char *)CONCAT22(param_2,param_1);
  for (local_8 = local_8 + -1; -1 < local_8; local_8 = local_8 + -1) {
    *local_6 = local_10a[local_8];
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  *local_6 = '\0';
  return;
}


// ==== 1e7a:39e4 FSChangePath

/* FSChangePath(char*, char*) */

void __cdecl16far FSChangePath(char *param_1)

{
  char *__s;
  char *__format;
  char *unaff_SS;
  char local_206 [256];
  char local_106 [256];
  int local_6;
  int local_4;
  
  local_6 = -1;
  for (local_4 = 0; __format = (char *)((ulong)param_1 >> 0x10), __s = (char *)param_1,
      __s[local_4] != '\0'; local_4 = local_4 + 1) {
    if (__s[local_4] == '\\') {
      local_6 = local_4;
    }
  }
  for (local_4 = 0; local_4 <= local_6; local_4 = local_4 + 1) {
    local_106[local_4] = __s[local_4];
  }
  local_106[local_4] = '\0';
  sprintf(local_206,unaff_SS,0x8413,0x2729,local_106);
  local_4 = 0;
  while (__s[local_4 + local_6 + 1] != '\0') {
    local_106[local_4] = __s[local_4 + local_6 + 1];
    local_4 = local_4 + 1;
  }
  local_106[local_4] = '\0';
  sprintf(__s,__format,0x8419,0x2729,local_206);
  FSClearUpPath(__s,__format);
  return;
}


// ==== 1e7a:3ada AddPath

/* AddPath(char*, char*) */

void __cdecl16far AddPath(char *param_1,char *param_2,undefined4 param_3)

{
  int iVar1;
  undefined2 uVar2;
  char *unaff_SS;
  char local_206 [256];
  undefined1 local_106 [256];
  int local_6;
  int local_4;
  
  local_6 = -1;
  for (local_4 = 0; uVar2 = (undefined2)((ulong)param_3 >> 0x10), iVar1 = (int)param_3,
      *(char *)(iVar1 + local_4) != '\0'; local_4 = local_4 + 1) {
    if (*(char *)(iVar1 + local_4) == '\\') {
      local_6 = local_4;
    }
  }
  for (local_4 = 0; local_4 <= local_6; local_4 = local_4 + 1) {
    local_106[local_4] = *(undefined1 *)(iVar1 + local_4);
  }
  local_106[local_4] = 0;
  sprintf(local_206,unaff_SS,0x841e,0x2729,local_106);
  sprintf(param_1,param_2,0x8423,0x2729,local_206);
  return;
}


// ==== 1e7a:3b77 EnforceExtension

/* EnforceExtension(char*, char*) */

void __cdecl16far EnforceExtension(char *param_1,undefined2 param_2,undefined2 param_3)

{
  while ((*param_1 != '\0' && (*param_1 != '.'))) {
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
  }
  SCopy(param_2,param_3,(char *)param_1,param_1._2_2_,4);
  return;
}


// ==== 1e7a:3ba9 AddExtension

/* AddExtension(char*, char*) */

void __cdecl16far
AddExtension(char *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  char local_7;
  undefined4 local_6;
  
  local_7 = '\0';
  local_6 = (char *)CONCAT22(param_2,param_1);
  while (*local_6 != '\0') {
    if (*local_6 == '.') {
      local_7 = local_7 + '\x01';
    }
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  if (local_7 == '\0') {
    EnforceExtension(param_1,param_2,param_3,param_4);
  }
  return;
}


// ==== 1e7a:3bf5 GetFileName

/* GetFileName(char*, char*) */

void __cdecl16far GetFileName(char *param_1,undefined1 *param_2)

{
  undefined4 local_6;
  
  local_6 = param_1;
  *param_2 = 0;
  while (*param_1 != '\0') {
    if (*param_1 == '\\') {
      local_6 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
    }
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
  }
  if (*local_6 != '\0') {
    SCopy((char *)local_6,local_6._2_2_,(undefined1 *)param_2,param_2._2_2_,0xd);
  }
  return;
}


// ==== 1e7a:3c51 GetFileName2

/* GetFileName2(char*, char*) */

void __cdecl16far GetFileName2(char *param_1,char *param_2)

{
  undefined4 local_6;
  
  local_6 = param_1;
  *param_2 = '\0';
  while (*param_1 != '\0') {
    if (*param_1 == '\\') {
      local_6 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
    }
    param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
  }
  if (*local_6 != '\0') {
    SCopy((char *)local_6,local_6._2_2_,(char *)param_2,param_2._2_2_,8);
  }
  local_6 = param_2;
  while (*local_6 != '\0') {
    if (*local_6 == '.') {
      *local_6 = '\0';
    }
    local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
  }
  return;
}


// ==== 1e7a:3cd7 FileSelect

/* FileSelect(char*, char*, char*) */

int __cdecl16far
FileSelect(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,char *param_5
          )

{
  char cVar1;
  undefined2 uVar2;
  byte extraout_AH;
  int iVar3;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  int in_DX;
  char *unaff_SS;
  char local_78 [101];
  undefined1 local_13;
  undefined2 local_12;
  int local_10;
  undefined2 local_e;
  int local_c;
  int local_a;
  int iStack_8;
  int local_6;
  int local_4;
  
  local_6 = _bnew_qui(0x2000);
  if (local_6 == 0 && in_DX == 0) {
    if (Language == 0) {
      uVar2 = 0x843b;
    }
    else {
      uVar2 = 0x8426;
    }
  }
  else {
    uVar2 = 0x1000;
    local_4 = in_DX;
    iVar3 = _bnew_qui(0x100);
    _local_a = CONCAT22(in_DX,iVar3);
    if (iVar3 != 0 || in_DX != 0) {
      local_12 = 1;
      do {
        local_c = -1;
        while( true ) {
          cVar1 = SearchPath(param_3,param_4,0x1f,local_6,local_4,local_a,iStack_8,0x20,0x100,
                             &local_e);
          if (cVar1 != '\0') break;
          LineInput2(0x8478,0x2729,param_3,param_4,0x30);
        }
        ClearIcons();
        FUN_2729_7cf2(uVar2,0x3c,0x32,0x104,0x93,param_1,param_2);
        SOut(0x84a3,0x2729,0xcf,0x7a,CONCAT11(extraout_AH_00,WT1),0xffff,0);
        if (Language == 0) {
          uVar2 = 0x84b6;
        }
        else {
          uVar2 = 0x84af;
        }
        FUN_2729_80fe(0x1da8,0,0xcf,0x56,0x32,uVar2,0x2729);
        FUN_2729_80fe(0x1da8,1,0xcf,0x81,0x32,*(undefined2 *)((uint)Language * 0x10 + 0x63f7),
                      *(undefined2 *)((uint)Language * 0x10 + 0x63f9));
        FUN_2729_80fe(0x1da8,2,0xcf,0x8a,0x32,*(undefined2 *)((uint)Language * 0x10 + 0x6403),
                      *(undefined2 *)((uint)Language * 0x10 + 0x6405));
        if (Language == 0) {
          uVar2 = 0x84d9;
        }
        else {
          uVar2 = 0x84c8;
        }
        sprintf(local_78,unaff_SS,0x84c2,0x2729,local_e,uVar2,0x2729);
        CreateLstB(0,0x3f,0x4a,0x20,10,local_e,0,&local_c);
        CreateTxtB(0,0x3f,0x3e,0x30,0xffff,param_3,param_4);
        uVar2 = SLen((char *)param_5,param_5._2_2_,(char *)param_5,param_5._2_2_);
        CreateTxtB(1,0xcf,0x4a,0xc,uVar2);
        local_10 = EIcIncom(&local_12);
        if (((local_10 == 1) && (*param_5 == '\0')) && (local_c != -1)) {
          local_10 = 10;
        }
        if (local_10 == 10) {
          if (*(char *)((int)_local_a + local_c) == CBL) {
            FSChangePath(param_3,param_4,local_6 + local_c * 0x20,local_4);
          }
          else {
            SCopy(local_6 + local_c * 0x20,local_4,(char *)param_5,param_5._2_2_,0xc);
            local_10 = 1;
          }
        }
        if (local_10 == -4) {
          local_10 = 0;
        }
        if (local_10 < 0) break;
        uVar2 = 0x1d32;
        cVar1 = Inside(local_10,local_10 >> 0xf,1,0,2,0);
      } while (cVar1 == '\0');
      if ((local_10 == 1) && (*param_5 != '\0')) {
        AddPath((char *)param_5,param_5._2_2_,param_3,param_4);
        local_13 = 1;
      }
      else {
        *param_5 = '\0';
        local_13 = 0;
      }
      _bdele_qnv(local_6,local_4);
      _bdele_qnv(local_a,iStack_8);
      return CONCAT11(extraout_AH_01,local_13);
    }
    _bdele_qnv(local_6,local_4);
    if (Language == 0) {
      uVar2 = 0x8464;
    }
    else {
      uVar2 = 0x844f;
    }
  }
  Message(uVar2,0x2729);
  return (uint)extraout_AH << 8;
}


// ==== 1e7a:3fcc FileSelect2

/* FileSelect2(char*, char*, char*, char*, int, int*) */

int __cdecl16far
FileSelect2(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
           char *param_5,int param_6,undefined2 param_7,undefined2 param_8,int *param_9)

{
  char cVar1;
  undefined2 uVar2;
  byte extraout_AH;
  int iVar3;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  int in_DX;
  char *unaff_SS;
  char local_7a;
  undefined1 local_79 [100];
  undefined1 local_15;
  undefined2 local_14;
  int local_12;
  int local_10;
  undefined2 local_e;
  int local_c;
  int local_a;
  int iStack_8;
  int local_6;
  int local_4;
  
  local_6 = _bnew_qui(0x2000);
  if (local_6 == 0 && in_DX == 0) {
    if (Language == 0) {
      uVar2 = 0x84fa;
    }
    else {
      uVar2 = 0x84e5;
    }
  }
  else {
    uVar2 = 0x1000;
    local_4 = in_DX;
    iVar3 = _bnew_qui(0x100);
    _local_a = CONCAT22(in_DX,iVar3);
    if (iVar3 != 0 || in_DX != 0) {
      local_10 = *param_9;
      local_14 = 1;
      do {
        local_c = -1;
        while( true ) {
          cVar1 = SearchPath(param_3,param_4,0x1f,local_6,local_4,local_a,iStack_8,0x20,0x100,
                             &local_e);
          if (cVar1 != '\0') break;
          LineInput2(0x8537,0x2729,param_3,param_4,0x30);
        }
        ClearIcons();
        FUN_2729_7cf2(uVar2,0x3c,0x1e,0x104,0x9e,param_1,param_2);
        SOut(0x8562,0x2729,0xcf,0x66,CONCAT11(extraout_AH_00,WT1),0xffff,0);
        if (Language == 0) {
          uVar2 = 0x8575;
        }
        else {
          uVar2 = 0x856e;
        }
        FUN_2729_80fe(0x1da8,0,0xcf,0x42,0x32,uVar2,0x2729);
        FUN_2729_80fe(0x1da8,1,0xcf,0x6d,0x32,*(undefined2 *)((uint)Language * 0x10 + 0x63f7),
                      *(undefined2 *)((uint)Language * 0x10 + 0x63f9));
        FUN_2729_80fe(0x1da8,2,0xcf,0x76,0x32,*(undefined2 *)((uint)Language * 0x10 + 0x6403),
                      *(undefined2 *)((uint)Language * 0x10 + 0x6405));
        if (Language == 0) {
          uVar2 = 0x8598;
        }
        else {
          uVar2 = 0x8587;
        }
        sprintf(&local_7a,unaff_SS,0x8581,0x2729,local_e,uVar2,0x2729);
        CreateLstB(0,0x3f,0x36,0x20,10,local_e,0,&local_c);
        CreateLstB(1,0x3f,0x7f,0x2d,3,param_8,0,&local_10);
        CreateTxtB(0,0x3f,0x2a,0x30,0xffff,param_3,param_4);
        uVar2 = SLen((char *)param_5,param_5._2_2_,(char *)param_5,param_5._2_2_);
        CreateTxtB(1,0xcf,0x36,0xc,uVar2);
        local_12 = EIcIncom(&local_14);
        if (local_12 == -1) {
          local_12 = 2;
        }
        if (((local_12 == 1) && (*param_5 == '\0')) && (local_c != -1)) {
          local_12 = 0x14;
        }
        if (local_12 == 0x14) {
          if (*(char *)((int)_local_a + local_c) == CBL) {
            FSChangePath(param_3,param_4,local_6 + local_c * 0x20,local_4);
          }
          else {
            SCopy(local_6 + local_c * 0x20,local_4,(char *)param_5,param_5._2_2_,0xc);
            local_12 = 1;
          }
        }
        if (local_12 == 0x15) {
          *param_9 = local_10;
          local_7a = '.';
          SCopy(param_6 + *param_9 * 0x2d,param_7,local_79);
          EnforceExtension(param_3,param_4,&local_7a);
        }
        uVar2 = 0x1d32;
        cVar1 = Inside(local_12,local_12 >> 0xf,1,0,2,0);
      } while (cVar1 == '\0');
      if ((local_12 == 1) && (*param_5 != '\0')) {
        AddPath((char *)param_5,param_5._2_2_,param_3,param_4);
        local_15 = 1;
      }
      else {
        *param_5 = '\0';
        local_15 = 0;
      }
      _bdele_qnv(local_6,local_4);
      _bdele_qnv(local_a,iStack_8);
      return CONCAT11(extraout_AH_01,local_15);
    }
    _bdele_qnv(local_6,local_4);
    if (Language == 0) {
      uVar2 = 0x8523;
    }
    else {
      uVar2 = 0x850e;
    }
  }
  Message(uVar2,0x2729);
  return (uint)extraout_AH << 8;
}


// ==== 1e7a:4346 GetPath

/* GetPath(char*) */

void __cdecl16far GetPath(char *param_1)

{
  char local_11c [256];
  byte local_1c [6];
  char local_16;
  char *local_14;
  int local_10;
  byte local_b;
  
  local_1c[1] = 0x19;
  intdos(local_1c);
  local_b = local_1c[0];
  local_1c[1] = 0x47;
  local_16 = local_1c[0] + 1;
  local_14 = local_11c;
  intdosx(local_1c);
  if (local_10 == 0) {
    if (local_11c[0] == '\0') {
      sprintf((char *)param_1,param_1._2_2_,0x85c3,0x2729,local_b + 0x41);
    }
    else {
      sprintf((char *)param_1,param_1._2_2_,0x85bc,0x2729,local_b + 0x41,local_11c);
    }
  }
  else {
    *param_1 = '\0';
  }
  return;
}


// ==== 1e7a:43e9 Decode

/* Decode(int&) */

void __cdecl16far Decode(int *param_1)

{
  if ((*param_1 != -1) && (*param_1 = *param_1 + -0x6f, *param_1 < 0)) {
    *param_1 = *param_1 + 0xff;
  }
  return;
}


// ==== 1e7a:440f SearchFile

/* SearchFile(FILE*, char*) */

undefined2 __cdecl16far SearchFile(FILE *param_1,undefined2 param_2,undefined4 param_3)

{
  int iVar1;
  undefined2 uVar2;
  char local_d;
  int local_c;
  int local_a;
  int local_6;
  int local_4;
  
  local_c = 0;
  local_d = '\0';
  iVar1 = SLen((int)param_3,param_3._2_2_);
  local_a = 0;
  local_6 = 0;
  do {
    local_4 = fgetc(param_1);
    Decode(&local_4);
    if (local_4 == -1) {
      rewind(param_1);
      local_4 = fgetc(param_1);
      Decode(&local_4);
      local_c = local_c + 1;
      if (1 < local_c) {
        local_d = '\x02';
      }
    }
    if (*(char *)((int)param_3 + local_a) == local_4) {
      local_6 = local_6 + 1;
      local_a = local_a + 1;
      if (local_6 == iVar1) {
        local_d = '\x01';
      }
    }
    else {
      local_a = 0;
      local_6 = 0;
    }
  } while (local_d == '\0');
  if (local_d == '\x01') {
    local_4 = fgetc(param_1);
    if (local_4 == -1) {
      rewind(param_1);
    }
    local_4 = fgetc(param_1);
    if (local_4 == -1) {
      rewind(param_1);
    }
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== 1e7a:4521 NewHLink

/* NewHLink(HLINK*) */

int __cdecl16far NewHLink(undefined2 param_1,undefined2 param_2)

{
  char cVar1;
  int iVar2;
  undefined1 local_6 [4];
  
  cVar1 = DOSAllocmem(local_6);
  if (cVar1 == '\0') {
    iVar2 = 0;
  }
  else {
    iVar2 = local_6._0_2_;
    *(undefined2 *)(iVar2 + 0x25) = param_2;
    *(undefined2 *)(iVar2 + 0x23) = param_1;
  }
  return iVar2;
}


// ==== 1e7a:455d ClearHLinks

/* ClearHLinks(HLINK*) */

void __cdecl16far ClearHLinks(undefined4 param_1)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  while ((int)param_1 != 0 || param_1._2_2_ != 0) {
    uVar1 = *(undefined2 *)((int)param_1 + 0x25);
    uVar2 = *(undefined2 *)((int)param_1 + 0x23);
    DOSFreemem(&param_1);
    param_1 = CONCAT22(uVar1,uVar2);
  }
  return;
}


// ==== 1e7a:4597 Help
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x00020c83) overlaps instruction at (ram,0x00020c82)

// ==== 1e7a:4a4c InitHelp

/* InitHelp(char*, char*) */

bool __cdecl16far InitHelp(undefined2 param_1,undefined2 param_2,char *param_3,char *param_4)

{
  int in_DX;
  bool bVar1;
  
  pFRam0002f3bb = fopen(param_3,param_4);
  iRam0002f3bd = in_DX;
  bVar1 = pFRam0002f3bb != (FILE *)0x0 || in_DX != 0;
  if (bVar1) {
    uRam0002f3ba = 1;
    uRam0002f3b8 = param_2;
    uRam0002f3b6 = param_1;
  }
  return bVar1;
}


// ==== 1e7a:4a88 DeInitHelp

/* DeInitHelp() */

void __cdecl16far DeInitHelp(void)

{
  if (cRam0002f3ba != '\0') {
    fclose(pFRam0002f3bb);
  }
  return;
}


// ==== 1e7a:4aa4 IMsgOut

/* IMsgOut(char*) */

void __cdecl16far IMsgOut(undefined2 param_1,undefined2 param_2)

{
  LPage(0);
  SOut(param_1,param_2,0,(uint)bRam0002f3bf * 6,2,0xffff,0);
  bRam0002f3bf = bRam0002f3bf + 1;
  return;
}


// ==== 1e7a:4ad4 InitSVI

/* InitSVI(char*, char*, unsigned char) */

undefined2 __cdecl16far
InitSVI(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
       undefined1 param_5)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  undefined1 extraout_AH;
  
  iVar2 = IsVGA();
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else {
    InitVGA();
    LPage(0);
    PPage(0);
    ClPage();
    DefColors();
    FUN_2729_75e4(0x1da8,1);
    SetLanguage(CONCAT11(extraout_AH,param_5));
    IMsgOut(0x8678,0x2729);
    IMsgOut(param_1,param_2);
    cVar1 = InitHelp(param_1,param_2,param_3,param_4);
    if (cVar1 == '\0') {
      IMsgOut(0x8680,0x2729);
    }
    iVar2 = FUN_2729_751d(0x1da8);
    if (iVar2 == 0) {
      IMsgOut(0x8698,0x2729);
    }
    uVar3 = 1;
  }
  return uVar3;
}


// ==== 1e7a:4b69 CloseSVI

/* CloseSVI() */

void __cdecl16far CloseSVI(void)

{
  DeInitHelp();
  CloseVGA();
  return;
}


// ==== 2331:0007 RWCopy

/* RWCopy(unsigned char, int, int, unsigned char, int, int, int, int, unsigned char) */

void __cdecl16far
RWCopy(undefined1 param_1,int param_2,int param_3,undefined1 param_4,int param_5,int param_6,
      int param_7,int param_8,char param_9)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined2 unaff_SS;
  byte local_146 [320];
  byte *local_6;
  undefined2 uVar4;
  
  for (iVar3 = 0; iVar3 < param_8; iVar3 = iVar3 + 1) {
    LPage(param_1);
    _local_6 = (byte *)CONCAT22(unaff_SS,local_146);
    for (iVar2 = 0; iVar2 < param_7; iVar2 = iVar2 + 1) {
      bVar1 = GPixF(param_2 + iVar2,param_3);
      *_local_6 = bVar1;
      uVar4 = (undefined2)((ulong)_local_6 >> 0x10);
      _local_6 = (byte *)CONCAT22(uVar4,local_6 + 1);
    }
    LPage(param_4);
    _local_6 = (byte *)CONCAT22(unaff_SS,local_146);
    for (iVar2 = 0; iVar2 < param_7; iVar2 = iVar2 + 1) {
      if ((param_9 == '\0') || (*_local_6 != 0)) {
        SPixF(param_5 + iVar2,param_6,*_local_6);
      }
      uVar4 = (undefined2)((ulong)_local_6 >> 0x10);
      _local_6 = (byte *)CONCAT22(uVar4,local_6 + 1);
    }
    param_3 = param_3 + 1;
    param_6 = param_6 + 1;
  }
  LPage(param_4);
  return;
}


// ==== 2331:00b6 RWCopyE

/* RWCopyE(unsigned char, int, int, unsigned char, int, int, int, int, unsigned char, float, float)
    */

void __cdecl16far
RWCopyE(undefined1 param_1,undefined2 param_2,undefined2 param_3,undefined1 param_4,int param_5,
       int param_6,undefined2 param_7,undefined2 param_8,char param_9)

{
  char *pcVar1;
  code *pcVar2;
  undefined1 uVar3;
  uint uVar4;
  byte in_CL;
  uint uVar5;
  byte bVar6;
  byte bVar7;
  int in_BX;
  int iVar8;
  int iVar9;
  undefined2 uVar10;
  int iVar11;
  undefined2 uVar12;
  undefined2 unaff_SS;
  bool bVar13;
  char cVar14;
  char cVar15;
  char cVar16;
  char cVar17;
  char acStack_7ffe [32438];
  byte abStack_142 [4];
  undefined1 auStack_13e [4];
  undefined2 uStack_13a;
  undefined2 uStack_138;
  int iStack_136;
  int iStack_134;
  uint uStack_132;
  undefined2 uStack_12c;
  int iStack_12a;
  undefined2 uStack_128;
  undefined2 uStack_126;
  undefined2 uStack_124;
  undefined2 uStack_122;
  uint local_4;
  
  uVar10 = 0x2331;
  pcVar2 = (code *)swi(0x35);
  (*pcVar2)();
  uVar5 = (uint)in_CL;
  bVar6 = (byte)in_BX;
  cVar16 = SBORROW1(bVar6,in_CL);
  cVar14 = (char)(bVar6 - in_CL) < '\0';
  bVar13 = bVar6 == in_CL;
  pcVar2 = (code *)swi(0x39);
  (*pcVar2)();
  do {
  } while (bVar13 || cVar16 != cVar14);
  pcVar2 = (code *)swi(0x3d);
  (*pcVar2)();
  if ((local_4 & 0x4000) == 0) {
    pcVar2 = (code *)swi(0x35);
    (*pcVar2)();
    cVar14 = (char)uVar5;
    cVar16 = (char)in_BX;
    cVar17 = SBORROW1(cVar16,cVar14);
    cVar15 = (char)(cVar16 - cVar14) < '\0';
    bVar13 = cVar16 == cVar14;
    pcVar2 = (code *)swi(0x39);
    (*pcVar2)();
    do {
    } while (bVar13 || cVar17 != cVar15);
    pcVar2 = (code *)swi(0x3d);
    (*pcVar2)();
    if ((local_4 & 0x4000) == 0) {
      iVar9 = 0;
      while( true ) {
        cVar14 = (char)uVar5;
        pcVar2 = (code *)swi(0x3b);
        local_4 = iVar9;
        local_4 = (*pcVar2)();
        *(char *)((int)register0x00000010 + iVar9 + 0x1444) =
             *(char *)((int)register0x00000010 + iVar9 + 0x1444) + -1;
        pcVar2 = (code *)swi(0x3b);
        (*pcVar2)();
        cVar16 = (char)in_BX;
        cVar17 = SBORROW1(cVar16,cVar14);
        cVar15 = (char)(cVar16 - cVar14) < '\0';
        bVar13 = cVar16 == cVar14;
        pcVar2 = (code *)swi(0x39);
        (*pcVar2)();
        do {
        } while (bVar13 || cVar17 != cVar15);
        pcVar2 = (code *)swi(0x3d);
        (*pcVar2)();
        uVar3 = (undefined1)(local_4 >> 8);
        uStack_124 = uVar10;
        if ((local_4 & 0x100) != 0 || (local_4 & 0x4000) != 0) break;
        uStack_122 = CONCAT11(uVar3,param_1);
        iVar11 = 0x1000;
        uStack_126 = 0x340c;
        LPage();
        iVar8 = 0;
        while( true ) {
          cVar14 = (char)uStack_122;
          pcVar2 = (code *)swi(0x3b);
          local_4 = iVar8;
          local_4 = (*pcVar2)();
          *(char *)((int)register0x00000010 + iVar9 + 0x1244) =
               *(char *)((int)register0x00000010 + iVar9 + 0x1244) + -1;
          pcVar2 = (code *)swi(0x3b);
          (*pcVar2)();
          cVar16 = (char)in_BX;
          cVar17 = SBORROW1(cVar16,cVar14);
          cVar15 = (char)(cVar16 - cVar14) < '\0';
          bVar13 = cVar16 == cVar14;
          pcVar2 = (code *)swi(0x39);
          (*pcVar2)();
          do {
          } while (bVar13 || cVar17 != cVar15);
          pcVar2 = (code *)swi(0x3d);
          (*pcVar2)();
          if ((local_4 & 0x100) != 0 || (local_4 & 0x4000) != 0) break;
          local_4 = param_3;
          pcVar2 = (code *)swi(0x3b);
          (*pcVar2)();
          pcVar1 = (char *)(in_BX + iVar9 + -0x182);
          *pcVar1 = *pcVar1 + -1;
          pcVar2 = (code *)swi(0x3b);
          (*pcVar2)();
          uStack_12c = 0x342e;
          iStack_12a = iVar11;
          iStack_12a = FTOL_();
          local_4 = param_2;
          pcVar2 = (code *)swi(0x3b);
          (*pcVar2)();
          pcVar1 = (char *)(in_BX + iVar9 + -0x18a);
          *pcVar1 = *pcVar1 + -1;
          pcVar2 = (code *)swi(0x3b);
          (*pcVar2)();
          uStack_124 = 0x1000;
          uStack_126 = 0x344c;
          uStack_124 = FTOL_();
          uStack_126 = 0x1000;
          iVar11 = 0x1da8;
          uStack_128 = 0x3452;
          uVar3 = GPixF();
          auStack_13e[iVar8] = uVar3;
          iVar8 = iVar8 + 7;
        }
        uStack_132 = CONCAT11((char)(local_4 >> 8),param_4);
        iStack_136 = 0x3486;
        iStack_134 = iVar11;
        LPage();
        iVar8 = 0;
        uVar5 = uStack_132;
        uVar10 = 0x1000;
        while( true ) {
          bVar6 = (byte)uVar5;
          pcVar2 = (code *)swi(0x3b);
          local_4 = iVar8;
          local_4 = (*pcVar2)();
          *(char *)((int)register0x00000010 + iVar9 + 0x1244) =
               *(char *)((int)register0x00000010 + iVar9 + 0x1244) + -1;
          pcVar2 = (code *)swi(0x3b);
          (*pcVar2)();
          uVar5 = (uint)bVar6;
          bVar7 = (byte)in_BX;
          cVar16 = SBORROW1(bVar7,bVar6);
          cVar14 = (char)(bVar7 - bVar6) < '\0';
          bVar13 = bVar7 == bVar6;
          pcVar2 = (code *)swi(0x39);
          (*pcVar2)();
          do {
          } while (bVar13 || cVar16 != cVar14);
          pcVar2 = (code *)swi(0x3d);
          (*pcVar2)();
          if ((local_4 & 0x100) != 0 || (local_4 & 0x4000) != 0) break;
          uVar4 = local_4;
          if ((param_9 == '\0') || (uVar4 = (uint)abStack_142[iVar8], uVar12 = uVar10, uVar4 != 0))
          {
            uStack_132 = CONCAT11((char)(uVar4 >> 8),abStack_142[iVar8]);
            iStack_134 = param_6 + iVar9;
            iStack_136 = param_5 + iVar8 + 2;
            uVar12 = 0x1da8;
            uStack_13a = 0x34b1;
            uStack_138 = uVar10;
            SPixF();
          }
          iVar8 = iVar8 + 3;
          uVar10 = uVar12;
        }
        iVar9 = iVar9 + 1;
      }
      uStack_122 = CONCAT11(uVar3,param_4);
      uStack_126 = 0x350a;
      LPage();
    }
  }
  return;
}


// ==== 2331:0201 MaskSize

/* MaskSize(int, int) */

int __cdecl16far MaskSize(int param_1,int param_2)

{
  return (param_1 * param_2 + 7) / 8;
}


// ==== 2331:0217 CreateMask

/* CreateMask(unsigned char*, unsigned char, int, int, int, int) */

void __cdecl16far
CreateMask(undefined4 param_1,undefined1 param_2,int param_3,int param_4,uint param_5,uint param_6)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined2 uVar6;
  uint local_6;
  
  uVar2 = MaskSize(param_5,param_6);
  uVar5 = 0;
  LPage(param_2);
  for (uVar4 = 0; uVar4 < uVar2; uVar4 = uVar4 + 1) {
    uVar6 = (undefined2)((ulong)param_1 >> 0x10);
    iVar3 = (int)param_1;
    *(undefined1 *)(iVar3 + uVar4) = 0;
    for (local_6 = 0; local_6 < 8; local_6 = local_6 + 1) {
      *(byte *)(iVar3 + uVar4) = *(byte *)(iVar3 + uVar4) >> 1;
      cVar1 = GPixF(param_3 + uVar5 % param_5,param_4 + uVar5 / param_5);
      if ((cVar1 != '\0') && (uVar5 / param_5 <= param_6)) {
        *(byte *)(iVar3 + uVar4) = *(byte *)(iVar3 + uVar4) | 0x80;
      }
      uVar5 = uVar5 + 1;
    }
  }
  return;
}


// ==== 2331:02a0 TBMove

/* TBMove(unsigned char, int, int, unsigned char, int, int, unsigned char, unsigned char) */

undefined2 __cdecl16far
TBMove(undefined1 param_1,undefined2 param_2,undefined2 param_3,undefined1 param_4,
      undefined2 param_5,undefined2 param_6,undefined1 param_7,undefined1 param_8)

{
  undefined2 uVar1;
  undefined1 extraout_AH;
  undefined1 uVar2;
  undefined1 extraout_AH_00;
  int in_DX;
  int local_8;
  int local_6;
  
  uVar1 = MaskSize(param_7,param_8);
  local_8 = _bnew_qui(uVar1);
  if (local_8 == 0 && in_DX == 0) {
    local_6 = 0;
    local_8 = 0;
    uVar2 = 0;
  }
  else {
    CreateMask(local_8,in_DX,param_1,param_2,param_3,param_7,param_8);
    local_6 = in_DX;
    uVar2 = extraout_AH;
  }
  BMove(CONCAT11(uVar2,param_1),param_2,param_3,CONCAT11(uVar2,param_4),param_5,param_6,
        CONCAT11(uVar2,param_7),CONCAT11(uVar2,param_8),local_6,local_8);
  if (local_8 == 0 && local_6 == 0) {
    uVar1 = 0;
  }
  else {
    _bdele_qnv(local_8,local_6);
    uVar1 = CONCAT11(extraout_AH_00,1);
  }
  return uVar1;
}


// ==== 2331:034a CreateCSprite

/* CreateCSprite(unsigned char, int, int, int, int) */

void __cdecl16far CreateCSprite(undefined1 param_1,int param_2,int param_3,int param_4,int param_5)

{
  byte extraout_AH;
  uint uVar1;
  int iVar2;
  undefined1 uVar3;
  int iVar4;
  
  LPage(param_1);
  uVar1 = DBox(param_2 + param_4,param_3,param_2 + (param_4 + 4) * 4 + -1,param_3 + param_5 + -1,
               (uint)extraout_AH << 8);
  for (iVar4 = 0; iVar4 < 3; iVar4 = iVar4 + 1) {
    iVar2 = (param_4 + 4) * iVar4;
    uVar3 = (undefined1)((uint)iVar2 >> 8);
    uVar1 = RWCopy(CONCAT11(uVar3,param_1),param_2,param_3,CONCAT11(uVar3,param_1),
                   param_2 + param_4 + iVar2 + iVar4 + 5,param_3,param_4,param_5,uVar1 & 0xff00);
  }
  return;
}


// ==== 2331:03c9 CreateBSprite

/* CreateBSprite(BSPRITE*, unsigned char, int, int, int, int) */

undefined2 __cdecl16far
CreateBSprite(undefined1 *param_1,undefined1 param_2,undefined2 param_3,undefined2 param_4,
             undefined2 param_5,undefined2 param_6)

{
  undefined2 uVar1;
  uint uVar2;
  undefined1 extraout_AH;
  uint in_DX;
  undefined1 *puVar3;
  undefined2 uVar4;
  
  *param_1 = param_2;
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  puVar3 = (undefined1 *)param_1;
  *(undefined2 *)(puVar3 + 1) = param_3;
  *(undefined2 *)(puVar3 + 3) = param_4;
  *(undefined2 *)(puVar3 + 5) = param_5;
  *(undefined2 *)(puVar3 + 7) = param_6;
  uVar1 = MaskSize(param_5,param_6);
  uVar2 = _bnew_qui(uVar1);
  *(uint *)(puVar3 + 0xb) = in_DX;
  *(uint *)(puVar3 + 9) = uVar2;
  if ((uVar2 | in_DX) == 0) {
    *(undefined2 *)(puVar3 + 0xb) = 0;
    *(undefined2 *)(puVar3 + 9) = 0;
    uVar1 = 0;
  }
  else {
    CreateMask(*(undefined2 *)(puVar3 + 9),*(undefined2 *)(puVar3 + 0xb),
               CONCAT11((char)((uVar2 | in_DX) >> 8),param_2),param_3,param_4,param_5,param_6);
    uVar1 = CONCAT11(extraout_AH,1);
  }
  return uVar1;
}


// ==== 2331:0460 DestroyBSprite

/* DestroyBSprite(BSPRITE*) */

void __cdecl16far DestroyBSprite(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(int *)(iVar1 + 9) != 0 || *(int *)(iVar1 + 0xb) != 0) {
    _bdele_qnv(*(undefined2 *)(iVar1 + 9),*(undefined2 *)(iVar1 + 0xb));
  }
  return;
}


// ==== 2331:0484 CreateASprite

/* CreateASprite(ASPRITE*, unsigned char, int, int, int, int) */

void __cdecl16far
CreateASprite(int param_1,undefined2 param_2,undefined1 param_3,int param_4,undefined2 param_5,
             int param_6,undefined2 param_7)

{
  int iVar1;
  int iVar2;
  
  CreateCSprite(param_3,param_4,param_5,param_6,param_7);
  for (iVar2 = 0; iVar2 < 4; iVar2 = iVar2 + 1) {
    iVar1 = (param_6 + 4) * iVar2;
    CreateBSprite(param_1 + iVar2 * 0xd,param_2,CONCAT11((char)((uint)iVar1 >> 8),param_3),
                  param_4 + iVar1,param_5,param_6 + 4,param_7);
  }
  return;
}


// ==== 2331:04e3 DestroyASprite

/* DestroyASprite(ASPRITE*) */

void __cdecl16far DestroyASprite(int param_1,undefined2 param_2)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 < 4; iVar1 = iVar1 + 1) {
    DestroyBSprite(param_1 + iVar1 * 0xd,param_2);
  }
  return;
}


// ==== 2331:050a ASprite

/* ASprite(ASPRITE*, unsigned char, int, int) */

void __cdecl16far
ASprite(int param_1,undefined2 param_2,undefined1 param_3,int param_4,undefined2 param_5)

{
  int iVar1;
  
  iVar1 = param_4 / 4 << 2;
  BSprite(param_1 + (param_4 % 4) * 0xd,param_2,CONCAT11((char)((uint)iVar1 >> 8),param_3),iVar1,
          param_5);
  return;
}


// ==== 2331:0548 BSprite

/* BSprite(BSPRITE*, unsigned char, int, int) */

void __cdecl16far BSprite(undefined1 *param_1,undefined1 param_2,int param_3,int param_4)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  puVar2 = (undefined1 *)param_1;
  uVar1 = BoundBy(param_4,param_4 >> 0xf,0,0,200 - *(int *)(puVar2 + 7),
                  200 - *(int *)(puVar2 + 7) >> 0xf,puVar2[5],puVar2[7],
                  *(undefined2 *)(puVar2 + 0xb),*(undefined2 *)(puVar2 + 9));
  uVar1 = BoundBy(param_3,param_3 >> 0xf,0,0,0x140 - *(int *)(puVar2 + 5),
                  0x140 - *(int *)(puVar2 + 5) >> 0xf,uVar1);
  BMove(*param_1,*(undefined2 *)(puVar2 + 1),*(undefined2 *)(puVar2 + 3),param_2,uVar1);
  return;
}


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


// ==== 3300:0000 DefConfig

/* DefConfig(unsigned char) */

void __cdecl16far DefConfig(char param_1)

{
  char cVar1;
  
  Conf = 0x43;
  DAT_2729_4d8f = 0x46;
  DAT_2729_4d90 = 0x47;
  DAT_2729_4d91 = 0x79;
  DAT_2729_4d92 = 0x78;
  DAT_2729_4d93 = 99;
  DAT_2729_4d94 = 0x61;
  DAT_2729_4d95 = 0x73;
  DAT_2729_4d96 = 100;
  DAT_2729_4d97 = 0x71;
  DAT_2729_4d98 = 0x77;
  DAT_2729_4d99 = 0x65;
  DAT_2729_4d9a = 0x1b;
  DAT_2729_4d9b = 0x31;
  DAT_2729_4d9c = 0x32;
  DAT_2729_4d9d = 0x33;
  DAT_2729_4d9e = 0x34;
  DAT_2729_4d9f = 0x35;
  DAT_2729_4da0 = 0x36;
  DAT_2729_4da1 = 0x37;
  DAT_2729_4da2 = 0x38;
  DAT_2729_4da3 = 0x39;
  DAT_2729_4da4 = 0x2d;
  if (param_1 == '\0') {
    DAT_2729_4da5 = 0;
    cVar1 = AutodetectBlaster((undefined2 *)&DAT_2729_4da6,0x2729,(undefined2 *)&DAT_2729_4da8,
                              0x2729,0x4daa,0x2729,0x1e);
    if (cVar1 != '\0') {
      IMsgOut((char *)s_SoundBlaster_variables_autodetec_2729_502e,0x2729);
    }
    SCOPY_(0x4dcd,0x2729,(undefined1 *)&DBSA,0x2729);
    SCOPY_(0x4e0f,0x2729,(undefined2 *)&DBSP,0x2729);
    DAT_2729_4dcb = 0;
    DAT_2729_4dc9 = 0;
    ZeroMem((undefined *)&TutoDone,0x2729,8,0);
  }
  return;
}


// ==== 3300:00e8 LoadConfig

/* LoadConfig() */

int LoadConfig(void)

{
  char cVar1;
  int iVar2;
  byte extraout_AH;
  byte extraout_AH_00;
  byte extraout_AH_01;
  byte extraout_AH_02;
  undefined2 local_4;
  
  cVar1 = DOSOpen((char *)s_CLONK_CFG_2729_5053,0x2729,&local_4);
  if (cVar1 == '\0') {
    iVar2 = 0;
  }
  else {
    cVar1 = DOSRead(local_4,(undefined1 *)&Conf,0x2729,0x3f);
    if (cVar1 == '\0') {
      DOSClose(local_4);
      iVar2 = (uint)extraout_AH << 8;
    }
    else {
      cVar1 = DOSRead(local_4,(undefined1 *)&DBSA,0x2729,0x42);
      if (cVar1 == '\0') {
        DOSClose(local_4);
        iVar2 = (uint)extraout_AH_00 << 8;
      }
      else {
        cVar1 = DOSRead(local_4,(undefined2 *)&DBSP,0x2729,10);
        if (cVar1 == '\0') {
          DOSClose(local_4);
          iVar2 = (uint)extraout_AH_01 << 8;
        }
        else {
          cVar1 = DOSRead(local_4,(undefined *)&TutoDone,0x2729,8);
          if (cVar1 == '\0') {
            DOSClose(local_4);
            iVar2 = (uint)extraout_AH_02 << 8;
          }
          else {
            DOSClose(local_4);
            cVar1 = SEqual((undefined1 *)&Conf,0x2729,0x505d,0x2729);
            if (cVar1 == '\0') {
              iVar2 = 0;
            }
            else {
              iVar2 = 1;
            }
          }
        }
      }
    }
  }
  return iVar2;
}


// ==== 3300:00f3 FUN_3300_00f3

int __cdecl16far FUN_3300_00f3(void)

{
  char cVar1;
  int iVar2;
  byte extraout_AH;
  byte extraout_AH_00;
  byte extraout_AH_01;
  byte extraout_AH_02;
  int unaff_BP;
  undefined2 unaff_SS;
  
  cVar1 = DOSOpen((char *)s_CLONK_CFG_2729_5053,0x2729);
  if (cVar1 == '\0') {
    iVar2 = 0;
  }
  else {
    cVar1 = DOSRead(*(undefined2 *)(unaff_BP + -2),(undefined1 *)&Conf);
    if (cVar1 == '\0') {
      DOSClose();
      iVar2 = (uint)extraout_AH << 8;
    }
    else {
      cVar1 = DOSRead(*(undefined2 *)(unaff_BP + -2),(undefined1 *)&DBSA);
      if (cVar1 == '\0') {
        DOSClose();
        iVar2 = (uint)extraout_AH_00 << 8;
      }
      else {
        cVar1 = DOSRead(*(undefined2 *)(unaff_BP + -2),(undefined2 *)&DBSP);
        if (cVar1 == '\0') {
          DOSClose();
          iVar2 = (uint)extraout_AH_01 << 8;
        }
        else {
          cVar1 = DOSRead(*(undefined2 *)(unaff_BP + -2),(undefined *)&TutoDone);
          if (cVar1 == '\0') {
            DOSClose();
            iVar2 = (uint)extraout_AH_02 << 8;
          }
          else {
            DOSClose();
            cVar1 = SEqual((undefined1 *)&Conf,0x2729);
            if (cVar1 == '\0') {
              iVar2 = 0;
            }
            else {
              iVar2 = 1;
            }
          }
        }
      }
    }
  }
  return iVar2;
}


// ==== 3300:01cc SaveConfig

/* SaveConfig() */

int __cdecl16far SaveConfig(void)

{
  char cVar1;
  int iVar2;
  byte extraout_AH;
  byte extraout_AH_00;
  byte extraout_AH_01;
  byte extraout_AH_02;
  undefined1 extraout_AH_03;
  undefined2 local_4;
  
  cVar1 = DOSCreate((char *)s_CLONK_CFG_2729_5061,0x2729,&local_4);
  if (cVar1 == '\0') {
    iVar2 = 0;
  }
  else {
    cVar1 = DOSWrite(local_4,(undefined1 *)&Conf,0x2729,0x3f);
    if (cVar1 == '\0') {
      DOSClose(local_4);
      iVar2 = (uint)extraout_AH << 8;
    }
    else {
      cVar1 = DOSWrite(local_4,(undefined1 *)&DBSA,0x2729,0x42);
      if (cVar1 == '\0') {
        DOSClose(local_4);
        iVar2 = (uint)extraout_AH_00 << 8;
      }
      else {
        cVar1 = DOSWrite(local_4,(undefined2 *)&DBSP,0x2729,10);
        if (cVar1 == '\0') {
          DOSClose(local_4);
          iVar2 = (uint)extraout_AH_01 << 8;
        }
        else {
          cVar1 = DOSWrite(local_4,(undefined *)&TutoDone,0x2729,8);
          if (cVar1 == '\0') {
            DOSClose(local_4);
            iVar2 = (uint)extraout_AH_02 << 8;
          }
          else {
            DOSClose(local_4);
            iVar2 = CONCAT11(extraout_AH_03,1);
          }
        }
      }
    }
  }
  return iVar2;
}


// ==== 3300:0296 SetCon

/* SetCon(unsigned char) */

void __cdecl16far SetCon(byte param_1)

{
  char cVar1;
  char *pcVar2;
  char *unaff_SS;
  char local_6c [100];
  undefined1 local_8;
  char local_7;
  int local_6;
  int local_4;
  
  if (param_1 == 0) {
    pcVar2 = (char *)s_Left_Player_2729_5078;
  }
  else {
    pcVar2 = (char *)s_Right_Player_2729_506b;
  }
  DrawWindowT(0x37,0x32,0x109,0x90,pcVar2,0x2729);
  SOut((char *)s_Enter_new_keyboard_commands__2729_5084,0x2729,0x41,0x41,CONCAT11(0x27,WT1),0xffff,0
      );
  for (local_4 = 0; local_4 < 10; local_4 = local_4 + 1) {
    ((undefined1 *)&DAT_2729_4d91)[local_4 + (uint)param_1 * 10] = 0;
  }
  for (local_4 = 0; local_4 < 9; local_4 = local_4 + 1) {
    sprintf(local_6c,unaff_SS,0x50a1,0x2729,*(undefined2 *)((undefined *)&KCDef + local_4 * 4),
            *(undefined2 *)(local_4 * 4 + 0x456a));
    SOut(local_6c);
    do {
      do {
        local_8 = 0;
        local_7 = 0;
        local_7 = getch();
        if (local_7 == '\0') {
          local_8 = getch();
        }
        cVar1 = Inside((int)local_7,(int)local_7 >> 0xf,0x1e,0,0x80,0);
      } while (cVar1 == '\0');
      ((undefined1 *)&DAT_2729_4d91)[local_4 + (uint)param_1 * 10] = local_7;
      for (local_6 = 0; local_6 < 0x14; local_6 = local_6 + 1) {
        if ((((undefined1 *)&DAT_2729_4d91)[local_6] == local_7) &&
           (local_4 + (uint)param_1 * 10 != local_6)) {
          ((undefined1 *)&DAT_2729_4d91)[local_4 + (uint)param_1 * 10] = 0;
        }
      }
    } while (((undefined1 *)&DAT_2729_4d91)[local_4 + (uint)param_1 * 10] == '\0');
    cVar1 = COut(CONCAT11((char)((uint)param_1 * 10 >> 8),
                          ((undefined1 *)&DAT_2729_4d91)[local_4 + (uint)param_1 * 10]),0xa3,
                 local_4 * 6 + 0x4b,CONCAT11(0x27,WT1),0xffff);
    if (cVar1 == '\0') {
      sprintf(local_6c,unaff_SS,(char *)s_CHR__d_2729_50a5,0x2729,
              (int)(char)((undefined1 *)&DAT_2729_4d91)[local_4 + (uint)param_1 * 10]);
      SOut(local_6c);
    }
  }
  return;
}


// ==== 3300:04a6 RedefKeys

/* WARNING: Removing unreachable block (ram,0x000336d1) */
/* RedefKeys() */

void __cdecl16far RedefKeys(void)

{
  char cVar1;
  int iVar2;
  int local_4;
  
  uRam0002f3b4 = 0x2729;
  pcRam0002f3b2 = (char *)s__KEYBOARD_CONTROLS_2729_50ac;
  do {
    DrawWindowT(0x32,0x2d,0x10e,0xad,(char *)s_Redefine_keyboard_control_2729_50bf,0x2729);
    SOut((char *)s_Command_Left_Player_Right_Player_2729_50d9,0x2729,0x6e,0x3c,CONCAT11(0x27,WT1),
         0xffff,0);
    for (local_4 = 0; local_4 < 9; local_4 = local_4 + 1) {
      SOut(*(undefined2 *)((undefined *)&KCDef + local_4 * 4),*(undefined2 *)(local_4 * 4 + 0x456a),
           0x8c,local_4 * 6 + 0x46,CONCAT11(0x27,WT1),0xffff,2);
      iVar2 = local_4 * 6 + 0x46;
      cVar1 = COut(CONCAT11((char)((uint)iVar2 >> 8),((undefined1 *)&DAT_2729_4d91)[local_4]),0xaa,
                   iVar2,CONCAT11(0x27,WT1),0xffff);
      if (cVar1 == '\0') {
        sprintf((char *)&OSTR,(char *)0x2729,(char *)s_CHR__d_2729_50fd,0x2729,
                (int)(char)((undefined1 *)&DAT_2729_4d91)[local_4]);
        SOut((undefined1 *)&OSTR,0x2729,0xac,local_4 * 6 + 0x46,CONCAT11(0x27,WT1),0xffff,1);
      }
      iVar2 = local_4 * 6 + 0x46;
      cVar1 = COut(CONCAT11((char)((uint)iVar2 >> 8),((undefined1 *)&DAT_2729_4d9b)[local_4]),0xde,
                   iVar2,CONCAT11(0x27,WT1),0xffff);
      if (cVar1 == '\0') {
        sprintf((char *)&OSTR,(char *)0x2729,(char *)s_CHR__d_2729_5104,0x2729,
                (int)(char)((undefined1 *)&DAT_2729_4d9b)[local_4]);
        SOut((undefined1 *)&OSTR,0x2729,0xe0,local_4 * 6 + 0x46,CONCAT11(0x27,WT1),0xffff,1);
      }
    }
    ClearIcons();
    CreateIcon(0,100,0x8a,0x78,(char *)s_Edit_left_player_2729_510b,0x2729);
    CreateIcon(1,100,0x92,0x78,(char *)s_Edit_right_player_2729_511c,0x2729);
    CreateIcon(2,100,0x9a,0x78,(char *)s_Reset_to_standard_2729_512e,0x2729);
    CreateIcon(3,100,0xa2,0x78,(char *)s_Return_to_options_menu_2729_5140,0x2729);
    iVar2 = EIcIncom(0,0,0,0);
  } while (4 < iVar2 + 1U);
                    /* WARNING: Could not emulate address calculation at 0x00033695 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*(undefined2 *)((iVar2 + 1U) * 2 + 0x6d3))();
  return;
}


// ==== 3300:06dd Registered

/* Registered() */

undefined1 __cdecl16far Registered(void)

{
  undefined1 uVar1;
  
  if ((DAT_2729_4dcb == -0x7a6a) &&
     (DAT_2729_4dc9 == (char *)s_Difficulty_modifier__3_1f_2729_5541 + 0x21)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


// ==== 3300:06f8 EnterPassword

/* EnterPassword() */

uint __cdecl16far EnterPassword(void)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  char local_14 [13];
  undefined1 local_7;
  int local_6;
  undefined2 local_4;
  
  local_4 = 0xd;
  for (local_6 = 0; local_6 < 0xd; local_6 = local_6 + 1) {
    local_14[local_6] = *(char *)(0x4e25 - local_6) + -100;
  }
  local_7 = 0;
  OSTR = '\0';
  uVar2 = LineInput((char *)s_Enter_password__2729_5157,0x2729,(undefined1 *)&OSTR,0x2729,0x14);
  if (((char)uVar2 != '\0') && (OSTR != '\0')) {
    Capitalize((undefined1 *)&OSTR,0x2729);
    iVar3 = SLen((undefined1 *)&OSTR,0x2729);
    if ((iVar3 == 0xd) && (cVar1 = SEqual((undefined1 *)&OSTR,0x2729,local_14), cVar1 != '\0')) {
      DAT_2729_4dcb = 0x8596;
      DAT_2729_4dc9 = (char *)s_Difficulty_modifier__3_1f_2729_5541 + 0x21;
      Message((char *)s_Thank_you_for_registering__2729_5167,0x2729);
      return CONCAT11(extraout_AH,1);
    }
    uVar2 = Message((char *)s_Nice_try__How_about_registering__2729_5182,0x2729);
  }
  return uVar2 & 0xff00;
}


// ==== 3300:07ae RegCheck

/* RegCheck() */

undefined2 __cdecl16far RegCheck(void)

{
  char cVar1;
  undefined2 uVar2;
  
  uRam0002f3b4 = 0x2729;
  pcRam0002f3b2 = (char *)s__ADDITIONAL_FEATURES_2729_51a3;
  cVar1 = Registered();
  if (cVar1 == '\0') {
    sprintf((char *)&OSTR,(char *)0x2729,0x51b8,0x2729,(uint)WB2,(uint)WT1);
    cVar1 = Decision((undefined1 *)&OSTR,0x2729);
    if (cVar1 != '\0') {
      cVar1 = EnterPassword();
      if (cVar1 != '\0') {
        return 1;
      }
    }
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== 3300:0816 SetPlayer

/* SetPlayer(PLAYERTYPE*) */

undefined2 __cdecl16far SetPlayer(char *param_1)

{
  char cVar1;
  undefined2 uVar2;
  int iVar3;
  char local_4;
  
  cVar1 = LineInput((char *)s_Name__2729_5237,0x2729,(char *)param_1,param_1._2_2_,0x12);
  if ((cVar1 == '\0') || (*param_1 == '\0')) {
    uVar2 = 0;
  }
  else {
    iVar3 = FormMenu(0x1e7a,(char *)s_Color__2729_523d,0x2729,
                     (char *)s_Red_Blue_Green_Yellow_2729_5244,0x2729,((char *)param_1)[0x24]);
    if (iVar3 == -1) {
      uVar2 = 0;
    }
    else {
      local_4 = (char)iVar3;
      ((char *)param_1)[0x24] = local_4;
      iVar3 = FormAlert((char *)s_Preferred_side__2729_525a,0x2729,(char *)s_Left_Right_2729_526a,
                        0x2729,((char *)param_1)[0x25]);
      if (iVar3 == -1) {
        uVar2 = 0;
      }
      else {
        local_4 = (char)iVar3;
        ((char *)param_1)[0x25] = local_4;
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}


// ==== 3300:08ab NewPlayer

/* NewPlayer(PLAYERTYPE*) */

void __cdecl16far NewPlayer(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  int local_4;
  
  for (local_4 = 0;
      (uVar3 = (undefined2)((ulong)param_1 >> 0x10), iVar2 = (int)param_1,
      *(char *)(iVar2 + local_4 * 0x2a) != '\0' && (local_4 < 0x14)); local_4 = local_4 + 1) {
  }
  if (local_4 < 0x14) {
    *(undefined1 *)(iVar2 + local_4 * 0x2a) = 0;
    *(undefined1 *)(iVar2 + local_4 * 0x2a + 0x23) = 0;
    *(undefined2 *)(iVar2 + local_4 * 0x2a + 0x26) = 0;
    *(undefined1 *)(iVar2 + local_4 * 0x2a + 0x24) = 0;
    *(undefined1 *)(iVar2 + local_4 * 0x2a + 0x25) = 0;
    *(undefined2 *)(iVar2 + local_4 * 0x2a + 0x28) = 0;
    *(undefined1 *)(iVar2 + local_4 * 0x2a + 0x13) = 0;
    cVar1 = SetPlayer(iVar2 + local_4 * 0x2a,uVar3);
    if (cVar1 == '\0') {
      *(undefined1 *)(iVar2 + local_4 * 0x2a) = 0;
    }
  }
  else {
    Message((char *)s_Sorry__player_log_full_2729_5275,0x2729);
  }
  return;
}


// ==== 3300:0999 DeletePlayer

/* DeletePlayer(PLAYERTYPE*, int) */

void __cdecl16far DeletePlayer(undefined4 param_1,int param_2)

{
  char cVar1;
  int local_4;
  
  sprintf((char *)&OSTR,(char *)0x2729,(char *)s_Delete_player__s__2729_528c,0x2729,
          (int)param_1 + param_2 * 0x2a,param_1._2_2_);
  cVar1 = Confirm((undefined1 *)&OSTR,0x2729);
  if (cVar1 != '\0') {
    for (local_4 = param_2; local_4 < 0x13; local_4 = local_4 + 1) {
      SCOPY_(local_4 * 0x2a + (int)param_1 + 0x2a,param_1._2_2_,(int)param_1 + local_4 * 0x2a,
             param_1._2_2_);
    }
    *(undefined1 *)((int)param_1 + 0x31e) = 0;
  }
  return;
}


// ==== 3300:0a17 EditPlayer

/* EditPlayer(PLAYERTYPE*, int) */

void __cdecl16far EditPlayer(int param_1,undefined2 param_2,int param_3)

{
  char cVar1;
  undefined2 unaff_SS;
  undefined1 local_2c [42];
  
  SCOPY_(param_1 + param_3 * 0x2a,param_2,local_2c,unaff_SS);
  cVar1 = SetPlayer(param_1 + param_3 * 0x2a,param_2);
  if (cVar1 == '\0') {
    SCOPY_(local_2c,unaff_SS,param_1 + param_3 * 0x2a,param_2);
  }
  return;
}


// ==== 3300:0a79 InitPLog

/* InitPLog(PLAYERTYPE*) */

void __cdecl16far InitPLog(undefined4 param_1)

{
  int local_4;
  
  for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
    *(undefined1 *)((int)param_1 + local_4 * 0x2a) = 0;
  }
  SCOPY_((char *)s_WORLD_2729_4e26,0x2729,(int)param_1,param_1._2_2_);
  return;
}


// ==== 3300:0ab4 LoadPLog

/* LoadPLog(PLAYERTYPE*) */

int __cdecl16far LoadPLog(undefined2 param_1,undefined2 param_2)

{
  char cVar1;
  int iVar2;
  byte extraout_AH;
  byte extraout_AH_00;
  byte extraout_AH_01;
  byte extraout_AH_02;
  undefined1 extraout_AH_03;
  byte local_8;
  byte local_7;
  undefined2 local_6;
  int local_4;
  
  InitPLog(param_1,param_2);
  for (local_4 = 0; local_4 < 0x28; local_4 = local_4 + 1) {
    if (local_4 < 0x13) {
      SCopy(*(undefined2 *)(local_4 * 4 + 0x4e50),*(undefined2 *)(local_4 * 4 + 0x4e52),
            (undefined *)&RankName + local_4 * 0xb,0x2729,10);
    }
    else {
      ((undefined *)&RankName)[local_4 * 0xb] = 0;
    }
  }
  cVar1 = DOSOpen((char *)s_CLONK_LOG_2729_5329,0x2729,&local_6);
  if (cVar1 == '\0') {
    iVar2 = 0;
  }
  else {
    cVar1 = DOSRead(local_6,&local_7);
    if (cVar1 == '\0') {
      DOSClose(local_6);
      iVar2 = (uint)extraout_AH << 8;
    }
    else {
      cVar1 = DOSRead(local_6,param_1,param_2,(uint)local_7 * 0x2a);
      if (cVar1 == '\0') {
        DOSClose(local_6);
        iVar2 = (uint)extraout_AH_00 << 8;
      }
      else {
        cVar1 = DOSRead(local_6,&local_8);
        if (cVar1 == '\0') {
          DOSClose(local_6);
          iVar2 = (uint)extraout_AH_01 << 8;
        }
        else {
          cVar1 = DOSRead(local_6,(undefined *)&RankName,0x2729,(uint)local_8 * 0xb);
          if (cVar1 == '\0') {
            DOSClose(local_6);
            iVar2 = (uint)extraout_AH_02 << 8;
          }
          else {
            DOSClose(local_6);
            iVar2 = CONCAT11(extraout_AH_03,1);
          }
        }
      }
    }
  }
  return iVar2;
}


// ==== 3300:0bed SavePLog

/* SavePLog(PLAYERTYPE*) */

int __cdecl16far SavePLog(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  byte extraout_AH;
  byte extraout_AH_00;
  byte extraout_AH_01;
  byte extraout_AH_02;
  undefined1 extraout_AH_03;
  undefined2 uVar3;
  byte local_6;
  byte local_5;
  undefined2 local_4;
  
  local_5 = 0;
  local_6 = 0;
  cVar1 = DOSCreate((char *)s_CLONK_LOG_2729_5333,0x2729,&local_4);
  if (cVar1 == '\0') {
    iVar2 = 0;
  }
  else {
    for (; (uVar3 = (undefined2)((ulong)param_1 >> 0x10),
           *(char *)((int)param_1 + (uint)local_5 * 0x2a) != '\0' && (local_5 < 0x14));
        local_5 = local_5 + 1) {
    }
    cVar1 = DOSWrite(local_4,&local_5);
    if (cVar1 == '\0') {
      DOSClose(local_4);
      iVar2 = (uint)extraout_AH << 8;
    }
    else {
      cVar1 = DOSWrite(local_4,(int)param_1,uVar3,(uint)local_5 * 0x2a);
      if (cVar1 == '\0') {
        DOSClose(local_4);
        iVar2 = (uint)extraout_AH_00 << 8;
      }
      else {
        for (; (((undefined *)&RankName)[(uint)local_6 * 0xb] != '\0' && (local_6 < 0x28));
            local_6 = local_6 + 1) {
        }
        cVar1 = DOSWrite(local_4,&local_6);
        if (cVar1 == '\0') {
          DOSClose(local_4);
          iVar2 = (uint)extraout_AH_01 << 8;
        }
        else {
          cVar1 = DOSWrite(local_4,(undefined *)&RankName,0x2729,(uint)local_6 * 0xb);
          if (cVar1 == '\0') {
            DOSClose(local_4);
            iVar2 = (uint)extraout_AH_02 << 8;
          }
          else {
            DOSClose(local_4);
            iVar2 = CONCAT11(extraout_AH_03,1);
          }
        }
      }
    }
  }
  return iVar2;
}


// ==== 3300:0d14 Difficulty

/* Difficulty(BSSTATUS&) */

void Difficulty(undefined2 param_1,char *param_2)

{
  code *pcVar1;
  int iVar2;
  char *pcVar3;
  undefined2 uVar4;
  int local_4;
  
  uVar4 = (undefined2)((ulong)param_2 >> 0x10);
  pcVar3 = (char *)param_2;
  iVar2 = Max(*(int *)(pcVar3 + 0x14),*(int *)(pcVar3 + 0x14) >> 0xf,*(int *)(pcVar3 + 0x16),
              *(int *)(pcVar3 + 0x16) >> 0xf);
  local_4 = (((*(int *)(pcVar3 + 0x20) / 1000 - iVar2) + *(int *)(pcVar3 + 0x22) * 5 +
              *(int *)(pcVar3 + 0x30) + *(int *)(pcVar3 + 0x36) * 10 + *(int *)(pcVar3 + 0x38) / 2 +
             (uint)(pcVar3[0x40] != '\0') * -0x19) - *(int *)(pcVar3 + 0x32)) +
            *(int *)(pcVar3 + 0x24) * 2;
  if (*param_2 == '\x02') {
    local_4 = local_4 + *(int *)(pcVar3 + 0x2a) * 2;
  }
  else if (*param_2 == '\x04') {
    local_4 = local_4 + *(int *)(pcVar3 + 0x38) * 2 + *(int *)(pcVar3 + 0x38);
  }
  pcVar1 = (code *)swi(0x3b);
  (*pcVar1)(0,100,0,local_4 + 0x2d);
  pcVar1 = (code *)swi(0x38);
  (*pcVar1)();
  return;
}


// ==== 3300:0e1d PromotePlayer

/* PromotePlayer(PLAYERTYPE*) */

void __cdecl16far PromotePlayer(undefined4 param_1)

{
  int iVar1;
  long *plVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  uRam0002f3b4 = 0x2729;
  pcRam0002f3b2 = (char *)s___PROMOTION_2729_5344 + 1;
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  if ((*(byte *)(iVar3 + 0x23) < 0x27) &&
     ((uint)*(byte *)(iVar3 + 0x23) < *(uint *)(iVar3 + 0x26) / 300)) {
    *(char *)(iVar3 + 0x23) = *(char *)(iVar3 + 0x23) + '\x01';
    do {
      if ((((undefined *)&RankName)[(uint)*(byte *)(iVar3 + 0x23) * 0xb] == '\0') &&
         (LineInput2((char *)s_Please_enter_a_new_rank_name__2729_5350,0x2729,
                     (undefined *)&RankName + (uint)*(byte *)(iVar3 + 0x23) * 0xb,0x2729,10),
         ((undefined *)&RankName)[(uint)*(byte *)(iVar3 + 0x23) * 0xb] == '\0')) {
        SCopy((char *)s_Undefined_2729_536e,0x2729,
              (undefined *)&RankName + (uint)*(byte *)(iVar3 + 0x23) * 0xb,0x2729,10);
      }
      sprintf((char *)&OSTR,(char *)0x2729,(char *)s__s_achieves_a_new_rank___s_2729_5378,0x2729,
              iVar3,uVar4,(undefined *)&RankName + (uint)*(byte *)(iVar3 + 0x23) * 0xb,0x2729);
      DrawWindowT(0x28,0x4b,0x118,0x7e,(undefined1 *)&OSTR,0x2729);
      sprintf((char *)&OSTR,(char *)0x2729,(char *)s_Please_comment_on_your_promotion_2729_5393,
              0x2729,iVar3,uVar4);
      SOut((undefined1 *)&OSTR,0x2729,0xa0,0x5a,CONCAT11(0x27,WT1),0xffff,1);
      ClearIcons();
      CreateIcon(0,0x8a,0x73,0x2d,0x53b5,0x2729);
      *(undefined1 *)(iVar3 + 0x13) = 0;
      CreateTxtB(0,0x82,100,0xf,0,iVar3 + 0x13,uVar4);
      iVar1 = EIcIncom(0,0,0,0);
    } while (iVar1 == -4);
    if (*(char *)(iVar3 + 0x13) == '\0') {
      uVar5 = 0xf;
      iVar3 = iVar3 + 0x13;
      plVar2 = random((long *)0x9);
      SCopy(*(undefined2 *)((undefined *)&DefQuote + (int)plVar2 * 4),
            *(undefined2 *)((int)plVar2 * 4 + 0x4546),iVar3,uVar4,uVar5);
    }
  }
  return;
}


// ==== 3300:0fdc RoundEval

/* RoundEval(PLAYERTYPE*, int, int, BSSTATUS) */

void __cdecl16far
RoundEval(undefined4 param_1,int param_2,int param_3,byte param_4,undefined2 param_5,uint param_6,
         undefined2 param_7,undefined2 param_8,undefined2 param_9,undefined2 param_10,
         undefined2 param_11,int param_12,int param_13,undefined2 param_14,undefined2 param_15,
         int param_16,int param_17)

{
  code *pcVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  undefined2 extraout_DX;
  undefined2 extraout_DX_00;
  int extraout_DX_01;
  undefined2 extraout_DX_02;
  undefined2 extraout_DX_03;
  undefined2 uVar7;
  undefined2 unaff_CS;
  int in_stack_00000042;
  undefined2 in_stack_0000ffe4;
  undefined2 in_stack_0000ffe6;
  undefined2 in_stack_0000ffe8;
  undefined2 in_stack_0000ffea;
  undefined2 in_stack_0000ffec;
  int iVar8;
  
  uRam0002f3b4 = 0x2729;
  pcRam0002f3b2 = (char *)s__SCORES_2729_53b8;
  if (param_2 == 0) {
    param_12 = 0;
  }
  if (param_3 == 0) {
    param_13 = 0;
  }
  if ((param_2 != 0) && (param_12 < 1)) {
    sprintf((char *)&OSTR,(char *)0x2729,(char *)s__s__your_captain_has_been_killed_2729_53c0,0x2729
            ,param_7,param_8);
    unaff_CS = 0x1e7a;
    Message((undefined1 *)&OSTR,0x2729);
  }
  if ((param_3 != 0) && (param_13 < 1)) {
    sprintf((char *)&OSTR,(char *)0x2729,(char *)s__s__your_captain_has_been_killed_2729_53e2,0x2729
            ,param_9,param_10);
    unaff_CS = 0x1e7a;
    Message((undefined1 *)&OSTR,0x2729);
  }
  if (((0 < param_12) || (param_2 == 0)) && ((0 < param_13 || (param_3 == 0)))) {
    unaff_CS = 0x1e7a;
    Message((char *)s_You_have_completed_your_mission__2729_5404,0x2729);
  }
  iVar3 = (uint)(0 < param_12) * 0x14;
  iVar4 = (uint)(0 < param_13) * 0x14;
  if (param_4 < 2) {
  }
  else {
    param_17 = param_16 + param_17;
    param_16 = param_17;
  }
  iVar5 = (DAT_2729_4b82 - in_stack_00000042) * 10;
  uVar7 = (undefined2)((ulong)param_1 >> 0x10);
  iVar8 = iVar5;
  if (param_2 == 0) {
    *(undefined2 *)((int)param_1 + 0x26) = 0;
    iVar8 = 0;
    iVar3 = 0;
    param_16 = 0;
  }
  if (param_3 == 0) {
    *(undefined2 *)((int)param_1 + 0x26) = 0;
    iVar5 = 0;
    iVar4 = 0;
    param_17 = 0;
  }
  Difficulty(unaff_CS,(undefined1 *)&DBSA,0x2729,in_stack_0000ffe4,in_stack_0000ffe6,
             in_stack_0000ffe8,in_stack_0000ffea,in_stack_0000ffec,param_17 + iVar4 + iVar5);
  BoundBy(param_6 / 0x3c,0,0,0,0x1e,0,iVar8,iVar4,iVar3,param_17,param_16);
  pcVar1 = (code *)swi(0x3b);
  uVar2 = (*pcVar1)();
  out(0xcd,uVar2);
  pcVar1 = (code *)swi(0x3d);
  (*pcVar1)();
  if (param_4 == 1) {
    pcVar1 = (code *)swi(0x35);
    (*pcVar1)();
    func_0x00037766();
    func_0x00037f6a();
  }
  pcVar1 = (code *)swi(0x3b);
  uVar2 = (*pcVar1)(0);
  out(0xcd,uVar2);
  func_0x0003883c();
  in(extraout_DX);
  pcVar1 = (code *)swi(0x3b);
  uVar2 = (*pcVar1)();
  out(0xcd,uVar2);
  uVar6 = FTOL_();
  iVar3 = Max(uVar6);
  iVar3 = *(int *)(iVar3 + param_2 * 0x2a + 0x26) + iVar3;
  *(int *)(iVar3 + param_2 * 0x2a + 0x26) = iVar3;
  pcVar1 = (code *)swi(0x3b);
  uVar2 = (*pcVar1)();
  out(0xcd,uVar2);
  func_0x00038892();
  in(extraout_DX_00);
  pcVar1 = (code *)swi(0x3b);
  uVar2 = (*pcVar1)();
  out(0xcd,uVar2);
  iVar3 = extraout_DX_01;
  FTOL_();
  iVar4 = Max();
  *(int *)((char *)s_Sound_file_CLONK_BS_SND_not_foun_2729_4228 + 0x1c + iVar3 * 0x2a) =
       *(int *)((char *)s_Sound_file_CLONK_BS_SND_not_foun_2729_4228 + 0x1c + iVar3 * 0x2a) + iVar4;
  do {
    sprintf((char *)&OSTR,(char *)0x2729);
    DrawWindowT();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    DFrame();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    pcVar1 = (code *)swi(0x35);
    (*pcVar1)();
    FUN_3300_00f3();
    pcVar1 = (code *)swi(0x3d);
    (*pcVar1)();
    sprintf((char *)s_Difficulty_modifier__3_1f_2729_5541,(char *)0x2729);
    SOut();
    pcVar1 = (code *)swi(0x3b);
    uVar2 = (*pcVar1)();
    out(0xcd,uVar2);
    func_0x00038b45();
    in(extraout_DX_02);
    pcVar1 = (code *)swi(0x3b);
    uVar2 = (*pcVar1)();
    out(0xcd,uVar2);
    FTOL_();
    Max();
    pcVar1 = (code *)swi(0x3b);
    uVar2 = (*pcVar1)();
    out(0xcd,uVar2);
    func_0x00038b74();
    in(extraout_DX_03);
    pcVar1 = (code *)swi(0x3b);
    uVar2 = (*pcVar1)();
    out(0xcd,uVar2);
    FTOL_();
    Max();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    sprintf((char *)&OSTR,(char *)0x2729);
    SOut();
    ClearIcons();
    CreateIcon();
    iVar3 = EIcIncom();
  } while (iVar3 == -4);
  PromotePlayer();
  PromotePlayer();
  iRam0002a507 = iRam0002a507 + 1;
  iRam00022d79 = iRam00022d79 + 1;
  return;
}


// ==== 3300:160c SetPreferences

/* SetPreferences() */

void __cdecl16far SetPreferences(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  
  bVar1 = false;
  cVar2 = RegCheck();
  if (cVar2 != '\0') {
    do {
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__PREFERENCES_2729_55b2;
      DrawWindowT(0x3c,0x28,0x104,0x91,(char *)s_Preferences_2729_55bf,0x2729);
      ClearIcons();
      CreateIcon(0,0x8c,0x85,0x28,0x55cb,0x2729);
      CreateValB(0,0x46,0x3c,5,0x19,1,(undefined2 *)&DBSP,0x2729,(char *)s_Explosion_rds_2729_55ce,
                 0x2729,1);
      CreateValB(1,0x46,0x5a,4,0x32,2,(undefined2 *)&DAT_2729_4b90,0x2729,
                 (char *)s_Wipf_jump_prb_2729_55dc,0x2729,1);
      CreateValB(2,0x82,0x3c,1,10,1,(undefined2 *)&DAT_2729_4b96,0x2729,
                 (char *)s_Game_Speed_2729_55ea,0x2729,1);
      CreateValB(3,0x82,0x5a,5,0x14,1,0x4b92,0x2729,(char *)s_Bridge_length_2729_55f5,0x2729,1);
      CreateFlag(0,0xbe,0x3c,(undefined1 *)&DAT_2729_4b94,0x2729,0x5603,0x2729);
      CreateFlag(1,0xbe,0x46,(undefined1 *)&DAT_2729_4b95,0x2729,(char *)s_Captain_Load_2729_5609,
                 0x2729);
      SOut((char *)s_Indicator_2729_5616,0x2729,199,0x4d,CONCAT11(0x27,WT1),0xffff,0);
      iVar3 = EIcIncom(0,0,0,0);
      if ((iVar3 == -1) || (iVar3 == 0)) {
        bVar1 = true;
      }
    } while (!bVar1);
  }
  return;
}


// ==== 3300:1759 CRSDiffOut

/* CRSDiffOut() */

void __cdecl16far CRSDiffOut(void)

{
  undefined2 unaff_BP;
  undefined2 unaff_CS;
  
  Difficulty(unaff_CS,(undefined1 *)&DBSA,0x2729,unaff_BP);
  sprintf((char *)&OSTR,(char *)0x2729);
  SOut();
  return;
}


// ==== 3300:17a2 CustomRoundSetting

/* CustomRoundSetting(PLAYERTYPE*, int, int) */

undefined2 __cdecl16far CustomRoundSetting(int param_1,undefined2 param_2,int param_3,int param_4)

{
  char cVar1;
  byte bVar2;
  undefined1 extraout_AH;
  long *plVar3;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined1 extraout_AH_03;
  undefined1 extraout_AH_04;
  undefined1 extraout_AH_05;
  int iVar4;
  undefined2 uVar5;
  uint uVar6;
  int local_8;
  undefined2 local_6;
  char local_3;
  
  local_6 = 0;
  if (CustomAGCOk == '\0') {
    cVar1 = LoadAGC2PageOld((char *)s_CUSTOM_AGC_2729_5627,0x2729,CPGE == '\0',0,0,0,0,0,0,0,0,
                            (char *)s_CLONK_APE_SCRAM_2729_5632,0x2729);
    if (cVar1 != '\0') {
      LPage(CPGE == '\0');
      ClPage();
      LPage(CONCAT11(extraout_AH,CPGE));
      Message((char *)s_Error_loading_CUSTOM_AGC_2729_5642,0x2729);
    }
    CustomAGCOk = '\x01';
    LPage(CPGE);
  }
  if (DBSA == 0) {
    DBSA = 1;
  }
  if (((param_3 == 0) || (param_4 == 0)) && (DBSA == 1)) {
    plVar3 = random((long *)0x3);
    DBSA = (char)plVar3 + 2;
  }
  DAT_2729_4b62 = 0;
  DAT_2729_4b76 = 0xf;
  DAT_2729_4b6c = (DAT_2729_4b6c / 1000) * 1000;
  do {
    uRam0002f3b4 = 0x2729;
    pcRam0002f3b2 = (char *)s__CUSTOM_ROUND_SETTINGS_2729_565b;
    DrawWindowT(10,0x1c,0x136,0xaa,(char *)s_Custom_Round_Settings_2729_5672,0x2729);
    sprintf((char *)&OSTR,(char *)0x2729,(char *)s__s_vs___s_2729_5688,0x2729,
            param_1 + param_3 * 0x2a,param_2,param_1 + param_4 * 0x2a,param_2);
    SOut((undefined1 *)&OSTR,0x2729,0xa0,0x29,CONCAT11(0x27,WT2),0xffff,1);
    SOut((char *)s_Game_mode_2729_5692,0x2729,0x30,0x32,CONCAT11(0x27,WT1),0xffff,1);
    SOut((char *)s_Difficulty_2729_569c,0x2729,0x30,0x71,CONCAT11(0x27,WT1),0xffff,1);
    ClearIcons();
    CreateIcon(0,0x52,0x9d,0x2d,0x56a7,0x2729);
    CreateIcon(1,0x89,0x9d,0x2d,(char *)s_Cancel_2729_56ac,0x2729);
    CreateIcon(2,0xc0,0x9d,0x2d,(char *)s_Prefs_2729_56b3,0x2729);
    CreateIcon(3,0x14,0x67,0x1a,0x56b9,0x2729);
    CreateIcon(4,0x31,0x67,0x19,0x56bc,0x2729);
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
      CreateZone(local_8 + 5,local_8 * 0x1e + 0x14,0x7f,0x18,0x18,1);
    }
    for (local_8 = 0; local_8 < 9; local_8 = local_8 + 1) {
      iVar4 = (local_8 / 3) * 0x3c + 0x72;
      RWCopy(CPGE == '\0',local_8 * 0x14 + 0x7d,0x2d,CONCAT11((char)((uint)iVar4 >> 8),CPGE),iVar4,
             (local_8 % 3) * 0x19 + 0x34,0x14,0x14,0);
    }
    CreateValB(0,0x55,0x32,0,0x14,1,(undefined2 *)&DAT_2729_4b60,0x2729,0x56bf,0x2729,0);
    CreateValB(1,0x55,0x4b,0,5,1,(undefined2 *)&DAT_2729_4b82,0x2729,(char *)s_Monsters_2729_56c6,
               0x2729,0);
    CreateValB(2,0x55,100,0,0xf,1,(undefined2 *)&DAT_2729_4b84,0x2729,0x56cf,0x2729,0);
    CreateValB(3,0x91,0x32,0,20000,1000,(undefined2 *)&DAT_2729_4b6c,0x2729,
               (char *)s_Rainfall_2729_56d5,0x2729,0);
    CreateValB(4,0x91,0x4b,0,8,1,(undefined2 *)&DAT_2729_4b6e,0x2729,(char *)s_Lightning_2729_56de,
               0x2729,0);
    CreateValB(5,0x91,100,0,8,1,(undefined2 *)&DAT_2729_4b70,0x2729,(char *)s_Comet_2729_56e8,0x2729
               ,0);
    CreateValB(6,0xcd,0x32,0,10,1,(undefined2 *)&DAT_2729_4b7a,0x2729,(char *)s_Zap_nests_2729_56ee,
               0x2729,0);
    CreateValB(7,0xcd,0x4b,0,10,1,(undefined2 *)&DAT_2729_4b7c,0x2729,(char *)s_Zup_nests_2729_56f8,
               0x2729,0);
    CreateValB(8,0xcd,100,0,0x14,1,(undefined2 *)&DAT_2729_4b7e,0x2729,0x5702,0x2729,0);
    do {
      local_3 = '\x02';
      CRSDiffOut();
      RWCopy(CPGE == '\0',(uint)DBSA * 0x37 + -0x37,0,CONCAT11(extraout_AH_00,CPGE),0x14,0x38,0x37,
             0x2d,0);
      SOutS(*(undefined2 *)((undefined *)&ModeName + (uint)DBSA * 4),
            *(undefined2 *)((uint)DBSA * 4 + 0x4592),0x30,0x5f,CONCAT11(0x27,FGC),CONCAT11(0x27,BGC)
            ,1);
      RWCopy(CPGE == '\0',0,(uint)DAT_2729_4b88 * 0x19 + 0x2d,CONCAT11(extraout_AH_01,CPGE),0x14,
             0x7f,0x19,0x19,0);
      RWCopy(CPGE == '\0',0x19,(uint)DAT_2729_4b8a * 0x19 + 0x2d,CONCAT11(extraout_AH_02,CPGE),0x32,
             0x7f,0x19,0x19,0);
      RWCopy(CPGE == '\0',0x32,(DAT_2729_4b8c == '\x03') * '\x19' + '-',
             CONCAT11(extraout_AH_03,CPGE),0x50,0x7f,0x19,0x19,0);
      RWCopy(CPGE == '\0',0x4b,(uint)DAT_2729_4b86 * 0x19 + 0x2d,CONCAT11(extraout_AH_04,CPGE),0x6e,
             0x7f,0x19,0x19,0);
      RWCopy(CPGE == '\0',100,(DAT_2729_4b87 == '\0') * '\x19' + '-',CONCAT11(extraout_AH_05,CPGE),
             0x8c,0x7f,0x19,0x19,0);
      iVar4 = EIcIncom(&local_6);
      if (iVar4 + 1U < 0xb) {
                    /* WARNING: Could not emulate address calculation at 0x00034cce */
                    /* WARNING: Treating indirect jump as call */
        uVar5 = (*(code *)*(undefined2 *)((iVar4 + 1U) * 2 + 0x1df9))();
        return uVar5;
      }
    } while (local_3 == '\x03');
  } while (local_3 == '\x02');
  DAT_2729_4b62 = DAT_2729_4b60;
  DAT_2729_4b8b = DAT_2729_4b8a;
  DAT_2729_4b89 = DAT_2729_4b88;
  if (DAT_2729_4b8c != '\0') {
    DAT_2729_4b8c = '\x03';
  }
  uVar6 = CONCAT11((char)((uint)DAT_2729_4b60 >> 8),DAT_2729_4b8c);
  DAT_2729_4b8d = DAT_2729_4b8c;
  if (local_3 == '\x01') {
    bVar2 = RegCheck();
    uVar6 = (uint)bVar2;
    if (uVar6 == 0) {
      local_3 = '\0';
    }
  }
  return CONCAT11((char)(uVar6 >> 8),local_3);
}


// ==== 3300:1e0f RandomRoundSetting

/* RandomRoundSetting(int, int) */

void __cdecl16far RandomRoundSetting(int param_1,int param_2)

{
  char cVar1;
  long *plVar2;
  long *plVar3;
  
  if ((param_1 == 0) || (param_2 == 0)) {
    plVar2 = random((long *)0x3);
    DBSA = (char)plVar2 + 2;
  }
  else {
    DBSA = 1;
    plVar2 = random((long *)&DAT_2729_000a);
    if (plVar2 == (long *)0x0) {
      plVar2 = random((long *)0x3);
      DBSA = (char)plVar2 + 2;
    }
  }
  plVar2 = random((long *)0x15);
  plVar3 = random((long *)0x3);
  DAT_2729_4b60 = (int)plVar2 / ((int)plVar3 + 1);
  DAT_2729_4b62 = DAT_2729_4b60;
  if (1 < DBSA) {
    plVar2 = random((long *)0x15);
    DAT_2729_4b62 = (int)plVar2 / 2;
  }
  DAT_2729_4b6c = (long *)0x0;
  DAT_2729_4b60 = DAT_2729_4b62;
  plVar2 = random((long *)0x2);
  if (plVar2 == (long *)0x0) {
    DAT_2729_4b6c = random((long *)0x4e20);
  }
  DAT_2729_4b6e = (long *)0x0;
  if (((DAT_2729_4b6c != (long *)0x0) && (plVar2 = random((long *)0x2), plVar2 == (long *)0x0)) ||
     (plVar2 = random((long *)&LAB_2729_000b_1), plVar2 == (long *)0x0)) {
    DAT_2729_4b6e = random((long *)0x9);
  }
  DAT_2729_4b82 = 0;
  plVar2 = random((long *)0x8);
  if (plVar2 == (long *)0x0) {
    plVar2 = random((long *)0x5);
    plVar3 = random((long *)0x3);
    DAT_2729_4b82 = (int)plVar2 * (uint)(plVar3 == (long *)0x0) + 1;
  }
  DAT_2729_4b84 = 0;
  plVar2 = random((long *)0x8);
  if (plVar2 == (long *)0x0) {
    plVar2 = random((long *)0xf);
    DAT_2729_4b84 = (int)plVar2 + 1;
  }
  plVar2 = random((long *)0x3);
  DAT_2729_4b88 = SUB21(plVar2,0);
  DAT_2729_4b89 = DAT_2729_4b88;
  plVar2 = random((long *)((uint)(DAT_2729_4b60 < 5) * -2 + 4));
  DAT_2729_4b8a = plVar2 == (long *)0x0;
  DAT_2729_4b8b = DAT_2729_4b8a;
  plVar2 = random((long *)0x3);
  DAT_2729_4b8c = (plVar2 == (long *)0x0) * '\x03';
  DAT_2729_4b8d = DAT_2729_4b8c;
  plVar2 = random((long *)0x2);
  DAT_2729_4b86 = SUB21(plVar2,0);
  DAT_2729_4b70 = random((long *)0x4);
  plVar2 = random((long *)0x3);
  if (plVar2 == (long *)0x0) {
    DAT_2729_4b70 = random((long *)0x9);
  }
  DAT_2729_4b87 = 1;
  plVar2 = random((long *)0x3);
  if (plVar2 == (long *)0x0) {
    DAT_2729_4b87 = 0;
  }
  DAT_2729_4b7e = 0;
  DAT_2729_4b7c = 0;
  DAT_2729_4b7a = 0;
  cVar1 = Registered();
  if (cVar1 != '\0') {
    plVar2 = random((long *)0x3);
    if (plVar2 == (long *)0x0) {
      plVar2 = random((long *)&DAT_2729_000a);
      DAT_2729_4b7a = (int)plVar2 + 1;
    }
    plVar2 = random((long *)0x3);
    if (plVar2 == (long *)0x0) {
      plVar2 = random((long *)&DAT_2729_000a);
      DAT_2729_4b7c = (int)plVar2 + 1;
    }
    plVar2 = random((long *)0x2);
    if (plVar2 == (long *)0x0) {
      plVar2 = random((long *)0x14);
      DAT_2729_4b7e = (int)plVar2 + 1;
    }
  }
  return;
}


// ==== 3300:2060 TutorialRoundSetting

/* TutorialRoundSetting() */

uint __cdecl16far TutorialRoundSetting(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  undefined2 local_a;
  int local_8;
  int local_6;
  int local_4;
  
  local_a = 1;
  bVar1 = false;
  local_4 = 0x38;
  local_6 = 0x90;
  while( true ) {
    uRam0002f3b4 = 0x2729;
    pcRam0002f3b2 = (char *)s__TUTORIAL_ROUNDS_2729_5707;
    DrawWindowT(0x50,local_4,0xf0,local_6,(char *)s_Tutorial_Rounds_2729_5718,0x2729);
    SOut((char *)s_Please_choose_a_round_to_play__2729_5728,0x2729,0xa0,local_4 + 0xd,
         CONCAT11(0x27,WB2),0xffff,1);
    for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
      SOut(*(undefined2 *)(local_8 * 0x14 + 0x45ac),*(undefined2 *)(local_8 * 0x14 + 0x45ae),0x5a,
           local_4 + local_8 * 6 + 0x15,CONCAT11(0x27,WT1),0xffff,0);
      if (((undefined *)&TutoDone)[local_8] != '\0') {
        SOut((char *)s_Played_2729_5747,0x2729,0xe6,local_4 + local_8 * 6 + 0x15,CONCAT11(0x27,WT2),
             0xffff,2);
      }
    }
    ClearIcons();
    CreateZone(0,0x5a,local_4 + 0x15,0x8b,0x2e,0);
    CreateIcon(1,0x87,local_6 + -0xb,0x32,(char *)s_Cancel_2729_574e,0x2729);
    uVar2 = EIcIncom(&local_a);
    if (uVar2 == 0xffff) break;
    if (uVar2 == 0) {
      iVar3 = MouseY(0,0,7,0);
      iVar3 = ((iVar3 - local_4) + -0x15) / 6;
      iVar3 = BoundBy(iVar3,iVar3 >> 0xf);
      sprintf((char *)&OSTR,(char *)0x2729,(char *)s__TUTORIAL_ROUND__d_2729_5755,0x2729,iVar3 + 1);
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)&OSTR;
      Help();
      ((undefined *)&TutoDone)[iVar3] = 1;
      DBSA = 0;
      DAT_2729_4b60 = *(undefined2 *)(iVar3 * 0x14 + 0x45b0);
      DAT_2729_4b6c = *(undefined2 *)(iVar3 * 0x14 + 0x45b2);
      DAT_2729_4b6e = *(undefined2 *)(iVar3 * 0x14 + 0x45b4);
      DAT_2729_4b70 = *(undefined2 *)(iVar3 * 0x14 + 0x45b6);
      DAT_2729_4b82 = *(undefined2 *)(iVar3 * 0x14 + 0x45b8);
      DAT_2729_4b84 = *(undefined2 *)(iVar3 * 0x14 + 0x45ba);
      DAT_2729_4b86 = *(undefined1 *)(iVar3 * 0x14 + 0x45bc);
      DAT_2729_4b88 = *(undefined1 *)(iVar3 * 0x14 + 0x45bd);
      DAT_2729_4b8a = *(undefined1 *)(iVar3 * 0x14 + 0x45be);
      DAT_2729_4b8c = *(undefined1 *)(iVar3 * 0x14 + 0x45bf);
      DAT_2729_4b87 = 1;
      bVar1 = true;
      DAT_2729_4b62 = DAT_2729_4b60;
      DAT_2729_4b89 = DAT_2729_4b88;
      DAT_2729_4b8b = DAT_2729_4b8a;
      DAT_2729_4b8d = DAT_2729_4b8c;
    }
    else if (uVar2 == 1) break;
    if (bVar1) {
      return 1;
    }
  }
  return uVar2 & 0xff00;
}


// ==== 3300:22da PlayRound_3300

/* PlayRound(unsigned char, PLAYERTYPE*, int, int) */

void __cdecl16far
PlayRound_3300(char param_1,undefined2 param_2,undefined2 param_3,int param_4,int param_5)

{
  char cVar1;
  long *plVar2;
  int iVar3;
  undefined2 unaff_SS;
  undefined2 uVar4;
  undefined2 uVar5;
  char local_44;
  char local_43;
  undefined4 local_3e;
  undefined4 local_3a;
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  undefined1 local_4;
  undefined1 local_3;
  
  if (param_1 == '\0') {
    cVar1 = TutorialRoundSetting();
  }
  else {
    if (param_1 == '\x01') {
      RandomRoundSetting(param_4,param_5);
      goto LAB_3300_232f;
    }
    if (param_1 != '\x02') goto LAB_3300_232f;
    cVar1 = CustomRoundSetting(param_2,param_3,param_4,param_5);
  }
  if (cVar1 == '\0') {
    return;
  }
LAB_3300_232f:
  if (DBSA == '\x02') {
    DAT_2729_4b8b = 1;
    DAT_2729_4b8a = '\x01';
  }
  else if (DBSA == '\x03') {
    if (DAT_2729_4b82 == 0) {
      plVar2 = random((long *)0x2);
      if ((param_4 < 1) || (param_5 < 1)) {
        iVar3 = 0;
      }
      else {
        iVar3 = 1;
      }
      DAT_2729_4b82 = (iVar3 * 2 + 3) - (int)plVar2;
    }
  }
  else if (DBSA == '\x04') {
    plVar2 = random((long *)0x6);
    DAT_2729_4b84 = (int)plVar2 + 10;
    DAT_2729_4b87 = 1;
    DAT_2729_4b8b = 1;
    DAT_2729_4b8a = '\x01';
    cVar1 = Registered();
    if ((cVar1 != '\0') && (DAT_2729_4b7e == 0)) {
      plVar2 = random((long *)0x14);
      DAT_2729_4b7e = (int)plVar2 + 1;
    }
  }
  DAT_2729_4b5e = 100;
  DAT_2729_4b5c = 100;
  DAT_2729_4b66 = 0;
  DAT_2729_4b64 = 0;
  DAT_2729_4b72 = random((long *)0x14);
  plVar2 = random((long *)0x28);
  DAT_2729_4b74 = (int)plVar2 + 0x1e;
  DAT_2729_4b76 = (long *)0x0;
  if ((DAT_2729_4b8a != '\0') && (DBSA != '\x04')) {
    plVar2 = random((long *)0xf);
    DAT_2729_4b76 = (long *)((int)plVar2 + 10);
    if ((0 < param_4) && (0 < param_5)) {
      DAT_2729_4b76 = plVar2 + 5;
    }
    DAT_2729_4b74 = DAT_2729_4b74 + -0x14;
  }
  DAT_2729_4b78 = random((long *)0x28);
  if (DAT_2729_4b82 != 0) {
    plVar2 = random((long *)0x1e);
    DAT_2729_4b78 = plVar2 + 5;
  }
  if (DBSA == '\x02') {
    uVar5 = 0;
    uVar4 = 0;
    plVar2 = random((long *)0x6);
    iVar3 = (int)DAT_2729_4b78 + (-0xf - (int)plVar2);
    DAT_2729_4b78 = (long *)Max(iVar3,iVar3 >> 0xf,uVar4,uVar5);
  }
  SCOPY_((undefined1 *)&DBSA,0x2729,&local_44,unaff_SS);
  if (param_4 == 0) {
    *local_3e = '\0';
    local_6 = 0;
    local_8 = 0;
    local_4 = 0;
  }
  if (param_5 == 0) {
    *local_3a = '\0';
    local_5 = 0;
    local_7 = 0;
    local_3 = 0;
  }
  cVar1 = BattleSequence(&local_44);
  if (cVar1 == '\0') {
    EmMessage((char *)s_Error__Cannot_execute_battle_seq_2729_5768,0x2729);
  }
  CustomAGCOk = 0;
  if (*local_3e == '\0') {
    SCopy((char *)s_WORLD_2729_578e,0x2729,(char *)local_3e,local_3e._2_2_,0xff);
  }
  if (*local_3a == '\0') {
    SCopy((char *)s_WORLD_2729_5794,0x2729,(char *)local_3a,local_3a._2_2_,0xff);
  }
  if ((local_44 != '\0') && (local_43 == '\0')) {
    SPUSH_();
    RoundEval(param_2,param_3,param_4,param_5);
  }
  return;
}


// ==== 3300:2556 NextOpponent

/* NextOpponent(PLAYERTYPE*, unsigned char*, int*, int*) */

uint __cdecl16far NextOpponent(undefined4 param_1,undefined4 param_2,uint *param_3,uint *param_4)

{
  do {
    *param_4 = *param_4 + 1;
    *param_4 = (int)*param_4 % 0x14;
    if (*param_4 == *param_3) {
      return *param_4 & 0xff00;
    }
  } while ((*(char *)((int)param_1 + *param_4 * 0x2a) == '\0') ||
          (*(char *)((int)param_2 + *param_4) == '\0'));
  return 1;
}


// ==== 3300:25b9 GetContestants

/* GetContestants(PLAYERTYPE*, unsigned char*, int*, int*, int*, int*) */

void __cdecl16far
GetContestants(undefined4 param_1,undefined4 param_2,int *param_3,int *param_4,int *param_5,
              int *param_6)

{
  char cVar1;
  int local_4;
  
  *param_4 = -1;
  *param_3 = -1;
  if (*param_5 == -1) {
    for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
      if ((*(char *)((int)param_1 + local_4 * 0x2a) != '\0') &&
         (*(char *)((int)param_2 + local_4) != '\0')) {
        *param_5 = local_4;
        break;
      }
    }
    *param_6 = *param_5;
  }
  cVar1 = NextOpponent((int)param_1,param_1._2_2_,(int)param_2,param_2._2_2_,(int *)param_5,
                       param_5._2_2_,(int *)param_6,param_6._2_2_);
  if (cVar1 == '\0') {
    do {
      do {
        *param_5 = *param_5 + 1;
        *param_5 = *param_5 % 0x14;
      } while (*(char *)((int)param_1 + *param_5 * 0x2a) == '\0');
    } while (*(char *)((int)param_2 + *param_5) == '\0');
    *param_6 = *param_5;
    NextOpponent((int)param_1,param_1._2_2_,(int)param_2,param_2._2_2_,(int *)param_5,param_5._2_2_,
                 (int *)param_6,param_6._2_2_);
  }
  *param_3 = *param_5;
  *param_4 = *param_6;
  return;
}


// ==== 3300:26d1 PlaySession

/* WARNING: Removing unreachable block (ram,0x00035a4c) */
/* WARNING: Removing unreachable block (ram,0x00035a5b) */
/* PlaySession(PLAYERTYPE*, unsigned char*) */

void __cdecl16far PlaySession(undefined4 param_1,undefined2 param_2,undefined2 param_3)

{
  long *plVar1;
  int iVar2;
  undefined2 unaff_CS;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  int local_6;
  int local_4;
  
  local_8 = 0xffff;
  local_a = 0xffff;
  local_c = 0;
  DAT_2729_4b4e = 0;
  do {
    uRam0002f3b4 = 0x2729;
    pcRam0002f3b2 = (char *)s__SESSION_2729_579a;
    DAT_2729_4b4e = DAT_2729_4b4e + 1;
    GetContestants((int)param_1,param_1._2_2_,param_2,param_3,&local_4);
    if (local_4 == 0) {
      *(char *)((int)param_1 + 0x25) =
           '\x01' - (*(char *)((int)param_1 + local_6 * 0x2a + 0x25) != '\0');
      *(char *)((int)param_1 + 0x24) =
           '\x01' - (*(char *)((int)param_1 + local_6 * 0x2a + 0x24) != '\0');
    }
    if (local_6 == 0) {
      *(char *)((int)param_1 + 0x25) =
           '\x01' - (*(char *)((int)param_1 + local_4 * 0x2a + 0x25) != '\0');
      *(char *)((int)param_1 + 0x24) =
           '\x01' - (*(char *)((int)param_1 + local_4 * 0x2a + 0x24) != '\0');
    }
    if (*(char *)((int)param_1 + local_4 * 0x2a + 0x25) ==
        *(char *)((int)param_1 + local_6 * 0x2a + 0x25)) {
      plVar1 = random((long *)0x2);
      if (plVar1 == (long *)0x0) {
        Swap(0x1584,&local_4);
      }
    }
    else if (*(char *)((int)param_1 + local_4 * 0x2a + 0x25) != '\0') {
      Swap(unaff_CS,&local_4);
    }
    DAT_2729_4b52 = (int)param_1 + local_4 * 0x2a;
    DAT_2729_4b54 = param_1._2_2_;
    DAT_2729_4b56 = (int)param_1 + local_6 * 0x2a;
    DAT_2729_4b58 = param_1._2_2_;
    DAT_2729_4b5a = *(byte *)((int)param_1 + local_4 * 0x2a + 0x24);
    DAT_2729_4b5b = *(byte *)((int)param_1 + local_6 * 0x2a + 0x24);
    if (DAT_2729_4b5a == DAT_2729_4b5b) {
      plVar1 = random((long *)0x2);
      if (plVar1 == (long *)0x0) {
        DAT_2729_4b5a = (byte)((DAT_2729_4b5a + 1) % 4);
      }
      else {
        DAT_2729_4b5b = (byte)((DAT_2729_4b5b + 1) % 4);
      }
    }
    sprintf((char *)&OSTR,(char *)0x2729,(char *)s_Round__d_2729_57a3,0x2729,DAT_2729_4b4e);
    DrawWindowT(100,0x32,0xdc,0x8b,(undefined1 *)&OSTR,0x2729);
    SOut((int)param_1 + local_4 * 0x2a,param_1._2_2_,0xa0,0x41,CONCAT11(0x27,WT1),0xffff,1);
    SOut(0x57ac,0x2729,0xa0,0x49,CONCAT11(0x27,WT1),0xffff,1);
    SOut((int)param_1 + local_6 * 0x2a,param_1._2_2_,0xa0,0x51,CONCAT11(0x27,WT1),0xffff,1);
    ClearIcons();
    CreateIcon(0,0x78,0x5c,0x50,(char *)s_Play_Tutorial_Round_2729_57b0,0x2729);
    CreateIcon(1,0x78,0x65,0x50,(char *)s_Play_Random_Round_2729_57c4,0x2729);
    CreateIcon(2,0x78,0x6e,0x50,(char *)s_Play_Custom_Round_2729_57d6,0x2729);
    CreateIcon(3,0x78,0x77,0x50,(char *)s_Preferences_2729_57e8,0x2729);
    CreateIcon(4,0x78,0x80,0x50,(char *)s_End_Session_2729_57f4,0x2729);
    unaff_CS = 0x1e7a;
    iVar2 = EIcIncom(&local_c);
  } while (8 < iVar2 + 4U);
                    /* WARNING: Could not emulate address calculation at 0x000359dd */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*(undefined2 *)((iVar2 + 4U) * 2 + 0x2a5d))();
  return;
}


// ==== 3300:2a6f SortPLog

/* SortPLog(PLAYERTYPE*) */

void __cdecl16far SortPLog(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined1 local_32 [42];
  int local_8;
  int local_6;
  char local_3;
  
  local_8 = 0;
  local_6 = 0;
  while( true ) {
    iVar1 = (int)param_1;
    uVar2 = (undefined2)((ulong)param_1 >> 0x10);
    if (0x12 < local_6) break;
    if (*(char *)(iVar1 + local_6 * 0x2a) == '\0') {
      MemCopy(local_6 * 0x2a + iVar1 + 0x2a,uVar2,iVar1 + local_6 * 0x2a,uVar2,
              (0x13 - local_6) * 0x2a,0);
      *(undefined1 *)(iVar1 + 0x31e) = 0;
    }
    else {
      local_8 = local_8 + 1;
    }
    local_6 = local_6 + 1;
  }
  do {
    local_3 = '\0';
    for (local_6 = 1; local_6 < local_8 + -1; local_6 = local_6 + 1) {
      if (*(uint *)(iVar1 + local_6 * 0x2a + 0x26) < *(uint *)(local_6 * 0x2a + iVar1 + 0x50)) {
        SCOPY_(iVar1 + local_6 * 0x2a,uVar2,local_32,unaff_SS);
        SCOPY_(local_6 * 0x2a + iVar1 + 0x2a,uVar2,iVar1 + local_6 * 0x2a,uVar2);
        SCOPY_(local_32,unaff_SS,local_6 * 0x2a + iVar1 + 0x2a,uVar2);
        local_3 = '\x01';
      }
    }
  } while (local_3 != '\0');
  return;
}


// ==== 3300:2ba1 GameInfo

/* GameInfo() */

void __cdecl16far GameInfo(void)

{
  uRam0002f3b4 = 0x2729;
  pcRam0002f3b2 = (char *)s__GAME_INFO_2729_5800;
  sprintf((char *)&OSTR,(char *)0x2729,0x580b,0x2729,(uint)WB2);
  Message((undefined1 *)&OSTR,0x2729);
  return;
}


// ==== 3300:2bdf InitTestDSPMethod

/* InitTestDSPMethod() */

void __cdecl16far InitTestDSPMethod(void)

{
  char cVar1;
  undefined2 local_6;
  undefined2 local_4;
  
  DrawWindow(0x5f,0x5c,0xe1,0x6a);
  SOut((char *)s_Playing_a_sound____2729_5879,0x2729,0xa0,0x61,CONCAT11(0x27,WT1),0xffff,1);
  cVar1 = LoadVOC((char *)s_TEST_VOC_2729_588c,0x2729,&local_6);
  if (cVar1 == '\0') {
    cVar1 = InitDSPSound((undefined2 *)&DAT_2729_4da6,0x2729);
    if (cVar1 == '\0') {
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__SOUND_CARD_INIT_ERROR_2729_58c5;
      Message((char *)s_Sound_card_DSP_init_error_2729_58dc,0x2729);
      DestroyVOC(&local_6);
    }
    else {
      DSPPlaySound(local_6,local_4);
      do {
        cVar1 = DSPSoundCheck();
      } while (cVar1 != '\0');
      DeInitDSPSound();
      DestroyVOC(&local_6);
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__SOUND_SETUP_2729_58f6;
      cVar1 = Decision((char *)s_Did_the_sound_play_okay__2729_5903,0x2729);
      if (cVar1 == '\0') {
        DAT_2729_4da5 = 0;
      }
      else {
        DAT_2729_4da5 = 2;
      }
    }
  }
  else {
    uRam0002f3b4 = 0x2729;
    pcRam0002f3b2 = (char *)s__SOUND_TEST_SAMPLE_ERROR_2729_5895;
    Message((char *)s_Error_loading_TEST_VOC_2729_58ae,0x2729);
  }
  return;
}


// ==== 3300:2ce0 InitTestCTVMethod

/* InitTestCTVMethod() */

void __cdecl16far InitTestCTVMethod(void)

{
  char cVar1;
  byte bVar2;
  undefined2 local_6;
  undefined2 local_4;
  
  DAT_2729_4da5 = 0;
  DrawWindow(0x5f,0x5c,0xe1,0x6a);
  SOut((char *)s_Playing_a_sound____2729_591c,0x2729,0xa0,0x61,CONCAT11(0x27,WT1),0xffff,1);
  cVar1 = LoadVOC((char *)s_TEST_VOC_2729_592f,0x2729,&local_6);
  if (cVar1 == '\0') {
    bVar2 = InitCTVSound(0x4daa,0x2729,DAT_2729_4da6,DAT_2729_4da8);
    if (bVar2 == 0) {
      CTVPlaySound(local_6,local_4);
      do {
        cVar1 = CTVSoundCheck();
      } while (cVar1 != '\0');
      DeInitCTVSound();
      DestroyVOC(&local_6);
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__SOUND_SETUP_2729_59cf;
      cVar1 = Decision((char *)s_Did_the_sound_play_okay__2729_59dc,0x2729);
      if (cVar1 != '\0') {
        DAT_2729_4da5 = 1;
      }
    }
    else {
      uRam0002f3b4 = 0x2729;
      pcRam0002f3b2 = (char *)s__SOUND_CARD_INIT_ERROR_2729_5968;
      SCopy(*(undefined2 *)((uint)bVar2 * 4 + 0xa0),*(undefined2 *)((uint)bVar2 * 4 + 0xa2),
            (undefined1 *)&OSTR,0x2729,100);
      if (bVar2 == 1) {
        sprintf((char *)&OSTR,(char *)0x2729,0x597f,0x2729,(uint)WT2,0x4daa,0x2729,(uint)WT1);
      }
      Message((undefined1 *)&OSTR,0x2729);
      DestroyVOC(&local_6);
    }
  }
  else {
    uRam0002f3b4 = 0x2729;
    pcRam0002f3b2 = (char *)s__SOUND_TEST_SAMPLE_ERROR_2729_5938;
    Message((char *)s_Error_loading_TEST_VOC_2729_5951,0x2729);
  }
  return;
}


// ==== 3300:2e46 SoundSetup
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    No pcode could be generated at address: r0x0003a668
// ==== 3300:3099 Options
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    No pcode could be generated at address: r0x000376ff
// ==== 3300:311a MainPrg
// decompile failed: Low-level Error: Bad instruction count exceeded:
    ...
    No pcode could be generated at address: r0x000326c0
// ==== 3300:35b9 main

void __cdecl16far main(void)

{
  char cVar1;
  
  randomize();
  cVar1 = InitSVI((char *)s_RedWolf_Design_CLONK_A_P_E__2729_5d12,0x2729,
                  (char *)s_CLONK_HLP_2729_5d2e,0x2729,0);
  if (cVar1 == '\0') {
    cprintf((char *)s_RedWolf_Design_CLONK_A_P_E__requ_2729_5e06,0x2729);
  }
  else {
    IMsgOut((char *)s_Configuration_check____2729_5d38,0x2729);
    cVar1 = LoadConfig(0x1e7a);
    if (cVar1 == '\0') {
      DefConfig(0);
    }
    IMsgOut((char *)s_Init_battle_sequence____2729_5d4f,0x2729);
    cVar1 = InitBS();
    if (cVar1 == '\0') {
      EmMessage((char *)s_File_or_memory_error_Program_ter_2729_5d67,0x2729);
    }
    else {
      IMsgOut((char *)s_Ready____2729_5d8f,0x2729);
      stub_Intro(0x1e7a);
      MainPrg();
      DeInitBS();
    }
    CloseSVI();
    cVar1 = SaveConfig();
    if (cVar1 == '\0') {
      cprintf((char *)s_Unable_to_save_configuration_fil_2729_5d98,0x2729);
    }
    cVar1 = SavePLog((undefined *)&Players,0x2729);
    if (cVar1 == '\0') {
      cprintf((char *)s_Unable_to_save_player_log_CLONK__2729_5dc6,0x2729);
    }
    cprintf((char *)s_Thanks_for_playing_CLONK__2729_5dec,0x2729);
  }
  return;
}


// ==== 3300:368c randomize

/* randomize() */

void __cdecl16far randomize(void)

{
  time_t *__seed;
  
  __seed = time((time_t *)0x0,(time_t *)0x0);
  srand((uint)__seed);
  return;
}


