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


