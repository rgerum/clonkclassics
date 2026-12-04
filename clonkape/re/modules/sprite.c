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


