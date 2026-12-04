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


