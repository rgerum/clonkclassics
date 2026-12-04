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


