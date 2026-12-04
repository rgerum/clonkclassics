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


