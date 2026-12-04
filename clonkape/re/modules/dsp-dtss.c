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


