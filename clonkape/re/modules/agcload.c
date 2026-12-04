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


