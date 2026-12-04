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


