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


