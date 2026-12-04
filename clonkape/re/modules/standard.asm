;; ==== 1d32:0006 Inside  ; Inside(long, long, long)
  1d32:0006  PUSH BP
  1d32:0007  MOV BP,SP
  1d32:0009  MOV AX,word ptr [BP + 0x8]
  1d32:000c  MOV DX,word ptr [BP + 0x6]
  1d32:000f  CMP AX,word ptr [BP + 0xc]
  1d32:0012  JL 0x1000:d351 ; -> LAB_1d32_0031
  1d32:0014  JNZ 0x1000:d33b ; -> LAB_1d32_001b
  1d32:0016  CMP DX,word ptr [BP + 0xa]
  1d32:0019  JC 0x1000:d351 ; -> LAB_1d32_0031
  1d32:001b  MOV AX,word ptr [BP + 0x8]
  1d32:001e  MOV DX,word ptr [BP + 0x6]
  1d32:0021  CMP AX,word ptr [BP + 0x10]
  1d32:0024  JG 0x1000:d351 ; -> LAB_1d32_0031
  1d32:0026  JNZ 0x1000:d34d ; -> LAB_1d32_002d
  1d32:0028  CMP DX,word ptr [BP + 0xe]
  1d32:002b  JA 0x1000:d351 ; -> LAB_1d32_0031
  1d32:002d  MOV AL,0x1
  1d32:002f  JMP 0x1000:d355 ; -> LAB_1d32_0035
  1d32:0031  MOV AL,0x0
  1d32:0033  JMP 0x1000:d34f ; -> LAB_1d32_002f
  1d32:0035  POP BP
  1d32:0036  RETF
;; ==== 1d32:0037 BoundBy  ; BoundBy(long, long, long)
  1d32:0037  PUSH BP
  1d32:0038  MOV BP,SP
  1d32:003a  PUSH word ptr [BP + 0x10]
  1d32:003d  PUSH word ptr [BP + 0xe]
  1d32:0040  PUSH word ptr [BP + 0xc]
  1d32:0043  PUSH word ptr [BP + 0xa]
  1d32:0046  PUSH word ptr [BP + 0x8]
  1d32:0049  PUSH word ptr [BP + 0x6]
  1d32:004c  PUSH CS
  1d32:004d  CALL 0x1000:d326 ; -> Inside
  1d32:0050  ADD SP,0xc
  1d32:0053  OR AL,AL
  1d32:0055  JZ 0x1000:d37f ; -> LAB_1d32_005f
  1d32:0057  MOV DX,word ptr [BP + 0x8]
  1d32:005a  MOV AX,word ptr [BP + 0x6]
  1d32:005d  JMP 0x1000:d3a1 ; -> LAB_1d32_0081
  1d32:005f  MOV AX,word ptr [BP + 0x8]
  1d32:0062  MOV DX,word ptr [BP + 0x6]
  1d32:0065  CMP AX,word ptr [BP + 0xc]
  1d32:0068  JG 0x1000:d399 ; -> LAB_1d32_0079
  1d32:006a  JL 0x1000:d391 ; -> LAB_1d32_0071
  1d32:006c  CMP DX,word ptr [BP + 0xa]
  1d32:006f  JNC 0x1000:d399 ; -> LAB_1d32_0079
  1d32:0071  MOV DX,word ptr [BP + 0xc]
  1d32:0074  MOV AX,word ptr [BP + 0xa]
  1d32:0077  JMP 0x1000:d37d ; -> LAB_1d32_005d
  1d32:0079  MOV DX,word ptr [BP + 0x10]
  1d32:007c  MOV AX,word ptr [BP + 0xe]
  1d32:007f  JMP 0x1000:d37d ; -> LAB_1d32_005d
  1d32:0081  POP BP
  1d32:0082  RETF
;; ==== 1d32:0083 Swap  ; Swap(int&, int&)
  1d32:0083  ENTER 0x2,0x0
  1d32:0087  LES BX,[BP + 0xa]
  1d32:008a  MOV AX,word ptr ES:[BX]
  1d32:008d  MOV word ptr [BP + -0x2],AX
  1d32:0090  LES BX,[BP + 0x6]
  1d32:0093  MOV AX,word ptr ES:[BX]
;; ==== 1d32:0096 FUN_1d32_0096
  1d32:0096  LES BX,[BP + 0xa]
  1d32:0099  MOV word ptr ES:[BX],AX
  1d32:009c  LES BX,[BP + 0x6]
  1d32:009f  MOV AX,word ptr [BP + -0x2]
  1d32:00a2  MOV word ptr ES:[BX],AX
  1d32:00a5  LEAVE
  1d32:00a6  RETF
;; ==== 1d32:00a7 Max  ; Max(long, long)
  1d32:00a7  PUSH BP
  1d32:00a8  MOV BP,SP
  1d32:00aa  MOV AX,word ptr [BP + 0x8]
  1d32:00ad  MOV DX,word ptr [BP + 0x6]
  1d32:00b0  CMP AX,word ptr [BP + 0xc]
  1d32:00b3  JL 0x1000:d3e4 ; -> LAB_1d32_00c4
  1d32:00b5  JG 0x1000:d3dc ; -> LAB_1d32_00bc
  1d32:00b7  CMP DX,word ptr [BP + 0xa]
  1d32:00ba  JBE 0x1000:d3e4 ; -> LAB_1d32_00c4
  1d32:00bc  MOV DX,word ptr [BP + 0x8]
  1d32:00bf  MOV AX,word ptr [BP + 0x6]
  1d32:00c2  JMP 0x1000:d3ec ; -> LAB_1d32_00cc
  1d32:00c4  MOV DX,word ptr [BP + 0xc]
  1d32:00c7  MOV AX,word ptr [BP + 0xa]
  1d32:00ca  JMP 0x1000:d3e2 ; -> LAB_1d32_00c2
  1d32:00cc  POP BP
  1d32:00cd  RETF
;; ==== 1d32:00ce Min  ; Min(long, long)
  1d32:00ce  PUSH BP
  1d32:00cf  MOV BP,SP
  1d32:00d1  MOV AX,word ptr [BP + 0x8]
  1d32:00d4  MOV DX,word ptr [BP + 0x6]
  1d32:00d7  CMP AX,word ptr [BP + 0xc]
  1d32:00da  JG 0x1000:d40b ; -> LAB_1d32_00eb
  1d32:00dc  JL 0x1000:d403 ; -> LAB_1d32_00e3
  1d32:00de  CMP DX,word ptr [BP + 0xa]
  1d32:00e1  JNC 0x1000:d40b ; -> LAB_1d32_00eb
  1d32:00e3  MOV DX,word ptr [BP + 0x8]
  1d32:00e6  MOV AX,word ptr [BP + 0x6]
  1d32:00e9  JMP 0x1000:d413 ; -> LAB_1d32_00f3
  1d32:00eb  MOV DX,word ptr [BP + 0xc]
  1d32:00ee  MOV AX,word ptr [BP + 0xa]
  1d32:00f1  JMP 0x1000:d409 ; -> LAB_1d32_00e9
  1d32:00f3  POP BP
  1d32:00f4  RETF
;; ==== 1d32:00f5 Max3  ; Max3(long, long, long)
  1d32:00f5  PUSH BP
  1d32:00f6  MOV BP,SP
  1d32:00f8  PUSH word ptr [BP + 0x10]
  1d32:00fb  PUSH word ptr [BP + 0xe]
  1d32:00fe  PUSH word ptr [BP + 0xc]
  1d32:0101  PUSH word ptr [BP + 0xa]
  1d32:0104  PUSH word ptr [BP + 0x8]
  1d32:0107  PUSH word ptr [BP + 0x6]
  1d32:010a  PUSH CS
  1d32:010b  CALL 0x1000:d3c7 ; -> Max
  1d32:010e  ADD SP,0x8
  1d32:0111  PUSH DX
  1d32:0112  PUSH AX
  1d32:0113  PUSH CS
  1d32:0114  CALL 0x1000:d3c7 ; -> Max
  1d32:0117  ADD SP,0x8
  1d32:011a  JMP 0x1000:d43c ; -> LAB_1d32_011c
  1d32:011c  POP BP
  1d32:011d  RETF
;; ==== 1d32:011e Min3  ; Min3(long, long, long)
  1d32:011e  PUSH BP
  1d32:011f  MOV BP,SP
  1d32:0121  PUSH word ptr [BP + 0x10]
  1d32:0124  PUSH word ptr [BP + 0xe]
  1d32:0127  PUSH word ptr [BP + 0xc]
  1d32:012a  PUSH word ptr [BP + 0xa]
  1d32:012d  PUSH word ptr [BP + 0x8]
  1d32:0130  PUSH word ptr [BP + 0x6]
  1d32:0133  PUSH CS
  1d32:0134  CALL 0x1000:d3ee ; -> Min
  1d32:0137  ADD SP,0x8
  1d32:013a  PUSH DX
  1d32:013b  PUSH AX
  1d32:013c  PUSH CS
  1d32:013d  CALL 0x1000:d3ee ; -> Min
  1d32:0140  ADD SP,0x8
  1d32:0143  JMP 0x1000:d465 ; -> LAB_1d32_0145
  1d32:0145  POP BP
  1d32:0146  RETF
;; ==== 1d32:0147 Abs  ; Abs(long)
  1d32:0147  PUSH BP
  1d32:0148  MOV BP,SP
  1d32:014a  CMP word ptr [BP + 0x8],0x0
  1d32:014e  JG 0x1000:d487 ; -> LAB_1d32_0167
  1d32:0150  JL 0x1000:d478 ; -> LAB_1d32_0158
  1d32:0152  CMP word ptr [BP + 0x6],0x0
  1d32:0156  JNC 0x1000:d487 ; -> LAB_1d32_0167
  1d32:0158  MOV DX,word ptr [BP + 0x8]
  1d32:015b  MOV AX,word ptr [BP + 0x6]
  1d32:015e  NEG DX
  1d32:0160  NEG AX
  1d32:0162  SBB DX,0x0
  1d32:0165  JMP 0x1000:d48f ; -> LAB_1d32_016f
  1d32:0167  MOV DX,word ptr [BP + 0x8]
  1d32:016a  MOV AX,word ptr [BP + 0x6]
  1d32:016d  JMP 0x1000:d485 ; -> LAB_1d32_0165
  1d32:016f  POP BP
  1d32:0170  RETF
;; ==== 1d32:0171 Sign  ; Sign(int)
  1d32:0171  PUSH BP
  1d32:0172  MOV BP,SP
  1d32:0174  CMP word ptr [BP + 0x6],0x0
  1d32:0178  JGE 0x1000:d49f ; -> LAB_1d32_017f
  1d32:017a  MOV AX,0xffff
  1d32:017d  JMP 0x1000:d4ae ; -> LAB_1d32_018e
  1d32:017f  CMP word ptr [BP + 0x6],0x0
  1d32:0183  JLE 0x1000:d4aa ; -> LAB_1d32_018a
  1d32:0185  MOV AX,0x1
  1d32:0188  JMP 0x1000:d49d ; -> LAB_1d32_017d
  1d32:018a  XOR AX,AX
  1d32:018c  JMP 0x1000:d49d ; -> LAB_1d32_017d
  1d32:018e  POP BP
  1d32:018f  RETF
;; ==== 1d32:0190 Toggle  ; Toggle(unsigned char&)
  1d32:0190  PUSH BP
  1d32:0191  MOV BP,SP
  1d32:0193  LES BX,[BP + 0x6]
  1d32:0196  CMP byte ptr ES:[BX],0x0
  1d32:019a  JZ 0x1000:d4c5 ; -> LAB_1d32_01a5
  1d32:019c  LES BX,[BP + 0x6]
  1d32:019f  MOV byte ptr ES:[BX],0x0
  1d32:01a3  JMP 0x1000:d4cc ; -> LAB_1d32_01ac
  1d32:01a5  LES BX,[BP + 0x6]
  1d32:01a8  MOV byte ptr ES:[BX],0x1
  1d32:01ac  POP BP
  1d32:01ad  RETF
;; ==== 1d32:01ae SetBit  ; SetBit(unsigned char&, unsigned char)
  1d32:01ae  ENTER 0x2,0x0
  1d32:01b2  MOV byte ptr [BP + -0x1],0x1
  1d32:01b6  MOV CL,byte ptr [BP + 0xa]
  1d32:01b9  SHL byte ptr [BP + -0x1],CL
  1d32:01bc  LES BX,[BP + 0x6]
  1d32:01bf  MOV AL,byte ptr [BP + -0x1]
  1d32:01c2  OR byte ptr ES:[BX],AL
  1d32:01c5  LEAVE
  1d32:01c6  RETF
;; ==== 1d32:01c7 UnSetBit  ; UnSetBit(unsigned char&, unsigned char)
  1d32:01c7  ENTER 0x2,0x0
  1d32:01cb  MOV byte ptr [BP + -0x1],0x1
  1d32:01cf  MOV CL,byte ptr [BP + 0xa]
  1d32:01d2  SHL byte ptr [BP + -0x1],CL
  1d32:01d5  XOR byte ptr [BP + -0x1],0xff
  1d32:01d9  LES BX,[BP + 0x6]
  1d32:01dc  MOV AL,byte ptr [BP + -0x1]
  1d32:01df  AND byte ptr ES:[BX],AL
  1d32:01e2  LEAVE
  1d32:01e3  RETF
;; ==== 1d32:01e4 GetBit  ; GetBit(unsigned char, unsigned char)
  1d32:01e4  PUSH BP
  1d32:01e5  MOV BP,SP
  1d32:01e7  MOV CL,byte ptr [BP + 0x8]
  1d32:01ea  SHR byte ptr [BP + 0x6],CL
  1d32:01ed  MOV AL,byte ptr [BP + 0x6]
  1d32:01f0  AND AL,0x1
  1d32:01f2  JMP 0x1000:d514 ; -> LAB_1d32_01f4
  1d32:01f4  POP BP
  1d32:01f5  RETF
;; ==== 1d32:01f6 ToggleBit  ; ToggleBit(unsigned char&, unsigned char)
  1d32:01f6  PUSH BP
  1d32:01f7  MOV BP,SP
  1d32:01f9  MOV AL,byte ptr [BP + 0xa]
  1d32:01fc  PUSH AX
  1d32:01fd  LES BX,[BP + 0x6]
  1d32:0200  MOV AL,byte ptr ES:[BX]
  1d32:0203  PUSH AX
  1d32:0204  PUSH CS
  1d32:0205  CALL 0x1000:d504 ; -> GetBit
  1d32:0208  ADD SP,0x4
  1d32:020b  OR AL,AL
  1d32:020d  JZ 0x1000:d53f ; -> LAB_1d32_021f
  1d32:020f  MOV AL,byte ptr [BP + 0xa]
  1d32:0212  PUSH AX
  1d32:0213  PUSH word ptr [BP + 0x8]
  1d32:0216  PUSH word ptr [BP + 0x6]
  1d32:0219  PUSH CS
  1d32:021a  CALL 0x1000:d4e7 ; -> UnSetBit
  1d32:021d  JMP 0x1000:d54d ; -> LAB_1d32_022d
  1d32:021f  MOV AL,byte ptr [BP + 0xa]
  1d32:0222  PUSH AX
  1d32:0223  PUSH word ptr [BP + 0x8]
  1d32:0226  PUSH word ptr [BP + 0x6]
  1d32:0229  PUSH CS
  1d32:022a  CALL 0x1000:d4ce ; -> SetBit
  1d32:022d  ADD SP,0x6
  1d32:0230  POP BP
  1d32:0231  RETF
;; ==== 1d32:0232 SetBBit  ; SetBBit(unsigned char*, unsigned int)
  1d32:0232  PUSH BP
  1d32:0233  MOV BP,SP
  1d32:0235  MOV AL,byte ptr [BP + 0xa]
  1d32:0238  AND AL,0x7
  1d32:023a  PUSH AX
  1d32:023b  MOV AX,word ptr [BP + 0xa]
  1d32:023e  SHR AX,0x3
  1d32:0241  MOV DX,word ptr [BP + 0x6]
  1d32:0244  ADD DX,AX
  1d32:0246  PUSH word ptr [BP + 0x8]
  1d32:0249  PUSH DX
  1d32:024a  PUSH CS
  1d32:024b  CALL 0x1000:d4ce ; -> SetBit
  1d32:024e  ADD SP,0x6
  1d32:0251  POP BP
  1d32:0252  RETF
;; ==== 1d32:0253 GetBBit  ; GetBBit(unsigned char*, unsigned int)
  1d32:0253  PUSH BP
  1d32:0254  MOV BP,SP
  1d32:0256  MOV AL,byte ptr [BP + 0xa]
  1d32:0259  AND AL,0x7
  1d32:025b  PUSH AX
  1d32:025c  MOV AX,word ptr [BP + 0xa]
  1d32:025f  SHR AX,0x3
  1d32:0262  LES BX,[BP + 0x6]
  1d32:0265  ADD BX,AX
  1d32:0267  MOV AL,byte ptr ES:[BX]
  1d32:026a  PUSH AX
  1d32:026b  PUSH CS
  1d32:026c  CALL 0x1000:d504 ; -> GetBit
  1d32:026f  ADD SP,0x4
  1d32:0272  JMP 0x1000:d594 ; -> LAB_1d32_0274
  1d32:0274  POP BP
  1d32:0275  RETF
;; ==== 1d32:0276 ToggleBBit  ; ToggleBBit(unsigned char*, unsigned int)
  1d32:0276  PUSH BP
  1d32:0277  MOV BP,SP
  1d32:0279  MOV AL,byte ptr [BP + 0xa]
  1d32:027c  AND AL,0x7
  1d32:027e  PUSH AX
  1d32:027f  MOV AX,word ptr [BP + 0xa]
  1d32:0282  SHR AX,0x3
  1d32:0285  MOV DX,word ptr [BP + 0x6]
  1d32:0288  ADD DX,AX
  1d32:028a  PUSH word ptr [BP + 0x8]
  1d32:028d  PUSH DX
  1d32:028e  PUSH CS
  1d32:028f  CALL 0x1000:d516 ; -> ToggleBit
  1d32:0292  ADD SP,0x6
  1d32:0295  POP BP
  1d32:0296  RETF
;; ==== 1d32:0297 FillMem  ; FillMem(unsigned char*, unsigned long, unsigned char)
  1d32:0297  PUSH BP
  1d32:0298  MOV BP,SP
  1d32:029a  JMP 0x1000:d5d0 ; -> LAB_1d32_02b0
  1d32:029c  LES BX,[BP + 0x6]
  1d32:029f  MOV AL,byte ptr [BP + 0xe]
  1d32:02a2  MOV byte ptr ES:[BX],AL
  1d32:02a5  SUB word ptr [BP + 0xa],0x1
  1d32:02a9  SBB word ptr [BP + 0xc],0x0
  1d32:02ad  INC word ptr [BP + 0x6]
  1d32:02b0  CMP word ptr [BP + 0xc],0x0
  1d32:02b4  JA 0x1000:d5bc ; -> LAB_1d32_029c
  1d32:02b6  JNZ 0x1000:d5de ; -> LAB_1d32_02be
  1d32:02b8  CMP word ptr [BP + 0xa],0x0
  1d32:02bc  JA 0x1000:d5bc ; -> LAB_1d32_029c
  1d32:02be  POP BP
  1d32:02bf  RETF
;; ==== 1d32:02c0 ZeroMem  ; ZeroMem(unsigned char*, unsigned long)
  1d32:02c0  PUSH BP
  1d32:02c1  MOV BP,SP
  1d32:02c3  JMP 0x1000:d5f7 ; -> LAB_1d32_02d7
  1d32:02c5  LES BX,[BP + 0x6]
  1d32:02c8  MOV byte ptr ES:[BX],0x0
  1d32:02cc  SUB word ptr [BP + 0xa],0x1
  1d32:02d0  SBB word ptr [BP + 0xc],0x0
  1d32:02d4  INC word ptr [BP + 0x6]
  1d32:02d7  CMP word ptr [BP + 0xc],0x0
  1d32:02db  JA 0x1000:d5e5 ; -> LAB_1d32_02c5
  1d32:02dd  JNZ 0x1000:d605 ; -> LAB_1d32_02e5
  1d32:02df  CMP word ptr [BP + 0xa],0x0
  1d32:02e3  JA 0x1000:d5e5 ; -> LAB_1d32_02c5
  1d32:02e5  POP BP
  1d32:02e6  RETF
;; ==== 1d32:02e7 MemEqual  ; MemEqual(unsigned char*, unsigned char*, unsigned long)
  1d32:02e7  PUSH BP
  1d32:02e8  MOV BP,SP
  1d32:02ea  JMP 0x1000:d62c ; -> LAB_1d32_030c
  1d32:02ec  LES BX,[BP + 0x6]
  1d32:02ef  MOV AL,byte ptr ES:[BX]
  1d32:02f2  LES BX,[BP + 0xa]
  1d32:02f5  CMP AL,byte ptr ES:[BX]
  1d32:02f8  JZ 0x1000:d61e ; -> LAB_1d32_02fe
  1d32:02fa  MOV AL,0x0
  1d32:02fc  JMP 0x1000:d63e ; -> LAB_1d32_031e
  1d32:02fe  SUB word ptr [BP + 0xe],0x1
  1d32:0302  SBB word ptr [BP + 0x10],0x0
  1d32:0306  INC word ptr [BP + 0x6]
  1d32:0309  INC word ptr [BP + 0xa]
  1d32:030c  CMP word ptr [BP + 0x10],0x0
  1d32:0310  JA 0x1000:d60c ; -> LAB_1d32_02ec
  1d32:0312  JNZ 0x1000:d63a ; -> LAB_1d32_031a
  1d32:0314  CMP word ptr [BP + 0xe],0x0
  1d32:0318  JA 0x1000:d60c ; -> LAB_1d32_02ec
  1d32:031a  MOV AL,0x1
  1d32:031c  JMP 0x1000:d61c ; -> LAB_1d32_02fc
  1d32:031e  POP BP
  1d32:031f  RETF
;; ==== 1d32:0320 MemCopy  ; MemCopy(unsigned char*, unsigned char*, unsigned long)
  1d32:0320  PUSH BP
  1d32:0321  MOV BP,SP
  1d32:0323  JMP 0x1000:d65f ; -> LAB_1d32_033f
  1d32:0325  LES BX,[BP + 0x6]
  1d32:0328  MOV AL,byte ptr ES:[BX]
  1d32:032b  LES BX,[BP + 0xa]
  1d32:032e  MOV byte ptr ES:[BX],AL
  1d32:0331  INC word ptr [BP + 0xa]
  1d32:0334  INC word ptr [BP + 0x6]
  1d32:0337  SUB word ptr [BP + 0xe],0x1
  1d32:033b  SBB word ptr [BP + 0x10],0x0
  1d32:033f  CMP word ptr [BP + 0x10],0x0
  1d32:0343  JA 0x1000:d645 ; -> LAB_1d32_0325
  1d32:0345  JNZ 0x1000:d66d ; -> LAB_1d32_034d
  1d32:0347  CMP word ptr [BP + 0xe],0x0
  1d32:034b  JA 0x1000:d645 ; -> LAB_1d32_0325
  1d32:034d  POP BP
  1d32:034e  RETF
;; ==== 1d32:034f PathC  ; PathC(int, int, float)
  1d32:034f  ENTER 0x2,0x0
  1d32:0353  MOV AX,word ptr [BP + 0x6]
  1d32:0356  MOV word ptr [BP + -0x2],AX
  1d32:0359  INT 0x3b
  1d32:035b  INC SI
  1d32:035c  DEC byte ptr [BP + DI + 0x846]
  1d32:0360  SUB AX,word ptr [BP + 0x6]
  1d32:0363  MOV word ptr [BP + -0x2],AX
  1d32:0366  INT 0x3b
  1d32:0368  INC SI
  1d32:0369  DEC CH
  1d32:036b  XOR AL,0x4e
  1d32:036d  OR CL,CH
  1d32:036f  CMP AL,CL
  1d32:0371  JMP 0x1000:d693 ; -> LAB_1d32_0373
  1d32:0373  LEAVE
  1d32:0374  RETF
;; ==== 1d32:0375 SLen  ; SLen(char*)
  1d32:0375  ENTER 0x2,0x0
  1d32:0379  MOV word ptr [BP + -0x2],0x0
  1d32:037e  MOV AX,word ptr [BP + 0x6]
  1d32:0381  OR AX,word ptr [BP + 0x8]
  1d32:0384  JNZ 0x1000:d6aa ; -> LAB_1d32_038a
  1d32:0386  XOR AX,AX
  1d32:0388  JMP 0x1000:d6c7 ; -> LAB_1d32_03a7
  1d32:038a  JMP 0x1000:d6af ; -> LAB_1d32_038f
  1d32:038c  INC word ptr [BP + -0x2]
  1d32:038f  CMP word ptr [BP + -0x2],0xff
  1d32:0394  JGE 0x1000:d6c2 ; -> LAB_1d32_03a2
  1d32:0396  LES BX,[BP + 0x6]
  1d32:0399  ADD BX,word ptr [BP + -0x2]
  1d32:039c  CMP byte ptr ES:[BX],0x0
  1d32:03a0  JNZ 0x1000:d6ac ; -> LAB_1d32_038c
  1d32:03a2  MOV AX,word ptr [BP + -0x2]
  1d32:03a5  JMP 0x1000:d6a8 ; -> LAB_1d32_0388
  1d32:03a7  LEAVE
  1d32:03a8  RETF
;; ==== 1d32:03a9 SCopy  ; SCopy(char*, char*, int)
  1d32:03a9  ENTER 0x2,0x0
  1d32:03ad  MOV word ptr [BP + -0x2],0x0
  1d32:03b2  JMP 0x1000:d6e9 ; -> LAB_1d32_03c9
  1d32:03b4  LES BX,[BP + 0x6]
  1d32:03b7  ADD BX,word ptr [BP + -0x2]
  1d32:03ba  MOV AL,byte ptr ES:[BX]
  1d32:03bd  LES BX,[BP + 0xa]
  1d32:03c0  ADD BX,word ptr [BP + -0x2]
  1d32:03c3  MOV byte ptr ES:[BX],AL
  1d32:03c6  INC word ptr [BP + -0x2]
  1d32:03c9  LES BX,[BP + 0x6]
  1d32:03cc  ADD BX,word ptr [BP + -0x2]
  1d32:03cf  CMP byte ptr ES:[BX],0x0
  1d32:03d3  JZ 0x1000:d6fd ; -> LAB_1d32_03dd
  1d32:03d5  MOV AX,word ptr [BP + -0x2]
  1d32:03d8  CMP AX,word ptr [BP + 0xe]
  1d32:03db  JL 0x1000:d6d4 ; -> LAB_1d32_03b4
  1d32:03dd  LES BX,[BP + 0xa]
  1d32:03e0  ADD BX,word ptr [BP + -0x2]
  1d32:03e3  MOV byte ptr ES:[BX],0x0
  1d32:03e7  LEAVE
  1d32:03e8  RETF
;; ==== 1d32:03e9 SCopyB  ; SCopyB(char*, char*, int)
  1d32:03e9  ENTER 0x100,0x0
  1d32:03ed  PUSH word ptr [BP + 0xe]
  1d32:03f0  PUSH SS
  1d32:03f1  LEA AX,[BP + 0xff00]
  1d32:03f5  PUSH AX
  1d32:03f6  PUSH word ptr [BP + 0x8]
  1d32:03f9  PUSH word ptr [BP + 0x6]
  1d32:03fc  PUSH CS
  1d32:03fd  CALL 0x1000:d6c9 ; -> SCopy
  1d32:0400  ADD SP,0xa
  1d32:0403  PUSH word ptr [BP + 0xe]
  1d32:0406  PUSH word ptr [BP + 0xc]
  1d32:0409  PUSH word ptr [BP + 0xa]
  1d32:040c  PUSH SS
  1d32:040d  LEA AX,[BP + 0xff00]
  1d32:0411  PUSH AX
  1d32:0412  PUSH CS
  1d32:0413  CALL 0x1000:d6c9 ; -> SCopy
  1d32:0416  ADD SP,0xa
  1d32:0419  LEAVE
  1d32:041a  RETF
;; ==== 1d32:041b SEqual  ; SEqual(char*, char*)
  1d32:041b  ENTER 0x2,0x0
  1d32:041f  MOV word ptr [BP + -0x2],0x0
  1d32:0424  JMP 0x1000:d761 ; -> LAB_1d32_0441
  1d32:0426  LES BX,[BP + 0x6]
  1d32:0429  ADD BX,word ptr [BP + -0x2]
  1d32:042c  MOV AL,byte ptr ES:[BX]
  1d32:042f  LES BX,[BP + 0xa]
  1d32:0432  ADD BX,word ptr [BP + -0x2]
  1d32:0435  CMP AL,byte ptr ES:[BX]
  1d32:0438  JZ 0x1000:d75e ; -> LAB_1d32_043e
  1d32:043a  MOV AL,0x0
  1d32:043c  JMP 0x1000:d784 ; -> LAB_1d32_0464
  1d32:043e  INC word ptr [BP + -0x2]
  1d32:0441  LES BX,[BP + 0x6]
  1d32:0444  ADD BX,word ptr [BP + -0x2]
  1d32:0447  CMP byte ptr ES:[BX],0x0
  1d32:044b  JZ 0x1000:d780 ; -> LAB_1d32_0460
  1d32:044d  LES BX,[BP + 0xa]
  1d32:0450  ADD BX,word ptr [BP + -0x2]
  1d32:0453  CMP byte ptr ES:[BX],0x0
  1d32:0457  JZ 0x1000:d780 ; -> LAB_1d32_0460
  1d32:0459  CMP word ptr [BP + -0x2],0xff
  1d32:045e  JL 0x1000:d746 ; -> LAB_1d32_0426
  1d32:0460  MOV AL,0x1
  1d32:0462  JMP 0x1000:d75c ; -> LAB_1d32_043c
  1d32:0464  LEAVE
  1d32:0465  RETF
;; ==== 1d32:0466 Capitalize  ; Capitalize(char*)
  1d32:0466  PUSH BP
  1d32:0467  MOV BP,SP
  1d32:0469  JMP 0x1000:d7b9 ; -> LAB_1d32_0499
  1d32:046b  PUSH 0x0
  1d32:046d  PUSH 0x7a
  1d32:046f  PUSH 0x0
  1d32:0471  PUSH 0x61
  1d32:0473  LES BX,[BP + 0x6]
  1d32:0476  MOV AL,byte ptr ES:[BX]
  1d32:0479  CBW
  1d32:047a  CWD
  1d32:047b  PUSH DX
  1d32:047c  PUSH AX
  1d32:047d  PUSH CS
  1d32:047e  CALL 0x1000:d326 ; -> Inside
  1d32:0481  ADD SP,0xc
  1d32:0484  OR AL,AL
  1d32:0486  JZ 0x1000:d7b6 ; -> LAB_1d32_0496
  1d32:0488  LES BX,[BP + 0x6]
  1d32:048b  MOV AL,byte ptr ES:[BX]
  1d32:048e  ADD AL,0xe0
  1d32:0490  LES BX,[BP + 0x6]
  1d32:0493  MOV byte ptr ES:[BX],AL
  1d32:0496  INC word ptr [BP + 0x6]
  1d32:0499  MOV AX,word ptr [BP + 0x6]
  1d32:049c  OR AX,word ptr [BP + 0x8]
  1d32:049f  JZ 0x1000:d7ca ; -> LAB_1d32_04aa
  1d32:04a1  LES BX,[BP + 0x6]
  1d32:04a4  CMP byte ptr ES:[BX],0x0
  1d32:04a8  JNZ 0x1000:d78b ; -> LAB_1d32_046b
  1d32:04aa  POP BP
  1d32:04ab  RETF
;; ==== 1d32:04ac RTCRead  ; RTCRead(unsigned char)
  1d32:04ac  PUSH BP
  1d32:04ad  MOV BP,SP
  1d32:04af  MOV DX,0x70
  1d32:04b2  MOV AL,byte ptr [BP + 0x6]
  1d32:04b5  OUT DX,AL
  1d32:04b6  MOV DX,0x71
  1d32:04b9  IN AL,DX
  1d32:04ba  JMP 0x1000:d7dc ; -> LAB_1d32_04bc
  1d32:04bc  POP BP
  1d32:04bd  RETF
;; ==== 1d32:04be RTCWrite  ; RTCWrite(unsigned char, unsigned char)
  1d32:04be  PUSH BP
  1d32:04bf  MOV BP,SP
  1d32:04c1  MOV DX,0x70
  1d32:04c4  MOV AL,byte ptr [BP + 0x6]
  1d32:04c7  OUT DX,AL
  1d32:04c8  MOV DX,0x71
  1d32:04cb  MOV AL,byte ptr [BP + 0x8]
  1d32:04ce  OUT DX,AL
  1d32:04cf  POP BP
  1d32:04d0  RETF
;; ==== 1d32:04d1 RTCTime  ; RTCTime(unsigned char)
  1d32:04d1  PUSH BP
  1d32:04d2  MOV BP,SP
  1d32:04d4  PUSH 0xb
  1d32:04d6  PUSH CS
  1d32:04d7  CALL 0x1000:d7cc ; -> RTCRead
  1d32:04da  POP CX
  1d32:04db  TEST AL,0x2
  1d32:04dd  JZ 0x1000:d825 ; -> LAB_1d32_0505
  1d32:04df  MOV AL,byte ptr [BP + 0x6]
  1d32:04e2  PUSH AX
  1d32:04e3  PUSH CS
  1d32:04e4  CALL 0x1000:d7cc ; -> RTCRead
  1d32:04e7  POP CX
  1d32:04e8  MOV AH,0x0
  1d32:04ea  SAR AX,0x4
  1d32:04ed  IMUL AX,AX,0xa
  1d32:04f0  PUSH AX
  1d32:04f1  MOV AL,byte ptr [BP + 0x6]
  1d32:04f4  PUSH AX
  1d32:04f5  PUSH CS
  1d32:04f6  CALL 0x1000:d7cc ; -> RTCRead
  1d32:04f9  POP CX
  1d32:04fa  AND AL,0xf
  1d32:04fc  POP DX
  1d32:04fd  ADD DL,AL
  1d32:04ff  MOV AX,DX
  1d32:0501  JMP 0x1000:d830 ; -> LAB_1d32_0510
  1d32:0505  MOV AL,byte ptr [BP + 0x6]
  1d32:0508  PUSH AX
  1d32:0509  PUSH CS
  1d32:050a  CALL 0x1000:d7cc ; -> RTCRead
  1d32:050d  POP CX
  1d32:050e  JMP 0x1000:d830 ; -> LAB_1d32_0510
  1d32:0510  POP BP
  1d32:0511  RETF
;; ==== 1d32:0512 DOSAllocmem  ; DOSAllocmem(unsigned char**, unsigned long)
  1d32:0512  ENTER 0x2,0x0
  1d32:0516  LES BX,[BP + 0x6]
  1d32:0519  MOV word ptr ES:[BX + 0x2],0x0
  1d32:051f  MOV word ptr ES:[BX],0x0
  1d32:0524  PUSH SS
  1d32:0525  LEA AX,[BP + -0x2]
  1d32:0528  PUSH AX
  1d32:0529  MOV DX,word ptr [BP + 0xc]
  1d32:052c  MOV AX,word ptr [BP + 0xa]
  1d32:052f  MOV CL,0x4
  1d32:0531  CALLF 0x1000:164a ; -> LXURSH@
  1d32:0536  INC AX
  1d32:0537  PUSH AX
  1d32:0538  CALLF 0x1000:2504 ; -> _dos_allocmem
  1d32:053d  ADD SP,0x6
  1d32:0540  OR AX,AX
  1d32:0542  JZ 0x1000:d868 ; -> LAB_1d32_0548
  1d32:0544  MOV AL,0x0
  1d32:0546  JMP 0x1000:d87b ; -> LAB_1d32_055b
  1d32:0548  MOV AX,word ptr [BP + -0x2]
  1d32:054b  LES BX,[BP + 0x6]
  1d32:054e  MOV word ptr ES:[BX + 0x2],AX
  1d32:0552  MOV word ptr ES:[BX],0x0
  1d32:0557  MOV AL,0x1
  1d32:0559  JMP 0x1000:d866 ; -> LAB_1d32_0546
  1d32:055b  LEAVE
  1d32:055c  RETF
;; ==== 1d32:055d DOSFreemem  ; DOSFreemem(unsigned char**)
  1d32:055d  PUSH BP
  1d32:055e  MOV BP,SP
  1d32:0560  LES BX,[BP + 0x6]
  1d32:0563  PUSH word ptr ES:[BX + 0x2]
  1d32:0567  CALLF 0x1000:13d8 ; -> _dos_freemem
  1d32:056c  POP CX
  1d32:056d  LES BX,[BP + 0x6]
  1d32:0570  MOV word ptr ES:[BX + 0x2],0x0
  1d32:0576  MOV word ptr ES:[BX],0x0
  1d32:057b  POP BP
  1d32:057c  RETF
;; ==== 1d32:057d DOSOpen  ; DOSOpen(char*, int*)
  1d32:057d  PUSH BP
  1d32:057e  MOV BP,SP
  1d32:0580  PUSH word ptr [BP + 0xc]
  1d32:0583  PUSH word ptr [BP + 0xa]
  1d32:0586  PUSH 0x0
  1d32:0588  PUSH word ptr [BP + 0x8]
  1d32:058b  PUSH word ptr [BP + 0x6]
  1d32:058e  CALLF 0x1000:13ee ; -> _dos_open
  1d32:0593  ADD SP,0xa
  1d32:0596  OR AX,AX
  1d32:0598  JNZ 0x1000:d8be ; -> LAB_1d32_059e
  1d32:059a  MOV AL,0x1
  1d32:059c  JMP 0x1000:d8c2 ; -> LAB_1d32_05a2
  1d32:059e  MOV AL,0x0
  1d32:05a0  JMP 0x1000:d8bc ; -> LAB_1d32_059c
  1d32:05a2  POP BP
  1d32:05a3  RETF
;; ==== 1d32:05a4 DOSCreate  ; DOSCreate(char*, int*)
  1d32:05a4  PUSH BP
  1d32:05a5  MOV BP,SP
  1d32:05a7  PUSH word ptr [BP + 0xc]
  1d32:05aa  PUSH word ptr [BP + 0xa]
  1d32:05ad  PUSH 0x0
  1d32:05af  PUSH word ptr [BP + 0x8]
  1d32:05b2  PUSH word ptr [BP + 0x6]
  1d32:05b5  CALLF 0x1000:1367 ; -> _dos_creat
  1d32:05ba  ADD SP,0xa
  1d32:05bd  OR AX,AX
  1d32:05bf  JNZ 0x1000:d8e5 ; -> LAB_1d32_05c5
  1d32:05c1  MOV AL,0x1
  1d32:05c3  JMP 0x1000:d8e9 ; -> LAB_1d32_05c9
  1d32:05c5  MOV AL,0x0
  1d32:05c7  JMP 0x1000:d8e3 ; -> LAB_1d32_05c3
  1d32:05c9  POP BP
  1d32:05ca  RETF
;; ==== 1d32:05cb DOSClose  ; DOSClose(int)
  1d32:05cb  PUSH BP
  1d32:05cc  MOV BP,SP
  1d32:05ce  PUSH word ptr [BP + 0x6]
  1d32:05d1  CALLF 0x1000:132d ; -> _dos_close
  1d32:05d6  POP CX
  1d32:05d7  POP BP
  1d32:05d8  RETF
;; ==== 1d32:05d9 DOSRead  ; DOSRead(int, void*, unsigned int)
  1d32:05d9  ENTER 0x2,0x0
  1d32:05dd  PUSH SS
  1d32:05de  LEA AX,[BP + -0x2]
  1d32:05e1  PUSH AX
  1d32:05e2  PUSH word ptr [BP + 0xc]
  1d32:05e5  PUSH word ptr [BP + 0xa]
  1d32:05e8  PUSH word ptr [BP + 0x8]
  1d32:05eb  PUSH word ptr [BP + 0x6]
  1d32:05ee  CALLF 0x1000:1424 ; -> _dos_read
  1d32:05f3  ADD SP,0xc
  1d32:05f6  OR AX,AX
  1d32:05f8  JNZ 0x1000:d926 ; -> LAB_1d32_0606
  1d32:05fa  MOV AX,word ptr [BP + -0x2]
  1d32:05fd  CMP AX,word ptr [BP + 0xc]
  1d32:0600  JNZ 0x1000:d926 ; -> LAB_1d32_0606
  1d32:0602  MOV AL,0x1
  1d32:0604  JMP 0x1000:d92a ; -> LAB_1d32_060a
  1d32:0606  MOV AL,0x0
  1d32:0608  JMP 0x1000:d924 ; -> LAB_1d32_0604
  1d32:060a  LEAVE
  1d32:060b  RETF
;; ==== 1d32:060c DOSWrite  ; DOSWrite(int, void*, unsigned int)
  1d32:060c  ENTER 0x2,0x0
  1d32:0610  PUSH SS
  1d32:0611  LEA AX,[BP + -0x2]
  1d32:0614  PUSH AX
  1d32:0615  PUSH word ptr [BP + 0xc]
  1d32:0618  PUSH word ptr [BP + 0xa]
  1d32:061b  PUSH word ptr [BP + 0x8]
  1d32:061e  PUSH word ptr [BP + 0x6]
  1d32:0621  CALLF 0x1000:1448 ; -> _dos_write
  1d32:0626  ADD SP,0xc
  1d32:0629  OR AX,AX
  1d32:062b  JNZ 0x1000:d959 ; -> LAB_1d32_0639
  1d32:062d  MOV AX,word ptr [BP + -0x2]
  1d32:0630  CMP AX,word ptr [BP + 0xc]
  1d32:0633  JNZ 0x1000:d959 ; -> LAB_1d32_0639
  1d32:0635  MOV AL,0x1
  1d32:0637  JMP 0x1000:d95d ; -> LAB_1d32_063d
  1d32:0639  MOV AL,0x0
  1d32:063b  JMP 0x1000:d957 ; -> LAB_1d32_0637
  1d32:063d  LEAVE
  1d32:063e  RETF
;; ==== 1d32:063f DeleteFile  ; DeleteFile(char*)
  1d32:063f  ENTER 0x18,0x0
  1d32:0643  MOV byte ptr [BP + -0x17],0x41
  1d32:0647  MOV AX,word ptr [BP + 0x8]
  1d32:064a  MOV word ptr [BP + -0x2],AX
  1d32:064d  MOV AX,word ptr [BP + 0x6]
  1d32:0650  MOV word ptr [BP + -0x12],AX
  1d32:0653  PUSH SS
  1d32:0654  LEA AX,[BP + -0x8]
  1d32:0657  PUSH AX
  1d32:0658  PUSH SS
  1d32:0659  LEA AX,[BP + -0x18]
  1d32:065c  PUSH AX
  1d32:065d  PUSH SS
  1d32:065e  LEA AX,[BP + -0x18]
  1d32:0661  PUSH AX
  1d32:0662  CALLF 0x1000:2c88 ; -> intdosx
  1d32:0667  ADD SP,0xc
  1d32:066a  CMP word ptr [BP + -0xc],0x0
  1d32:066e  JZ 0x1000:d9a4 ; -> LAB_1d32_0684
  1d32:0670  CMP word ptr [BP + -0x18],0x2
  1d32:0674  JNZ 0x1000:d99a ; -> LAB_1d32_067a
  1d32:0676  MOV AL,0x1
  1d32:0678  JMP 0x1000:d9a8 ; -> LAB_1d32_0688
  1d32:067a  CMP word ptr [BP + -0x18],0x5
  1d32:067e  JNZ 0x1000:d9a4 ; -> LAB_1d32_0684
  1d32:0680  MOV AL,0x2
  1d32:0682  JMP 0x1000:d998 ; -> LAB_1d32_0678
  1d32:0684  MOV AL,0x0
  1d32:0686  JMP 0x1000:d998 ; -> LAB_1d32_0678
  1d32:0688  LEAVE
  1d32:0689  RETF
;; ==== 1d32:068a FloppyProtected  ; FloppyProtected(int)
  1d32:068a  ENTER 0x1e,0x0
  1d32:068e  CMP word ptr [BP + 0x6],0x1
  1d32:0692  JLE 0x1000:d9b9 ; -> LAB_1d32_0699
  1d32:0694  MOV AL,0x2
  1d32:0696  JMP 0x1000:da86 ; -> LAB_1d32_0766
  1d32:0699  PUSH 0x200
  1d32:069c  CALLF 0x1000:18f4 ; -> _bnew_qui
  1d32:06a1  POP CX
  1d32:06a2  MOV word ptr [BP + -0xa],DX
  1d32:06a5  MOV word ptr [BP + -0xc],AX
  1d32:06a8  OR AX,DX
  1d32:06aa  JNZ 0x1000:d9d0 ; -> LAB_1d32_06b0
  1d32:06ac  MOV AL,0x3
  1d32:06ae  JMP 0x1000:d9b6 ; -> LAB_1d32_0696
  1d32:06b0  MOV word ptr [BP + -0xe],0x0
  1d32:06b5  JMP 0x1000:da17 ; -> LAB_1d32_06f7
  1d32:06b7  MOV word ptr [BP + -0x1e],0x201
  1d32:06bc  MOV word ptr [BP + -0x1a],0x1
  1d32:06c1  MOV AX,word ptr [BP + 0x6]
  1d32:06c4  MOV word ptr [BP + -0x18],AX
  1d32:06c7  MOV AX,word ptr [BP + -0xc]
  1d32:06ca  MOV word ptr [BP + -0x1c],AX
  1d32:06cd  MOV AX,word ptr [BP + -0xa]
  1d32:06d0  MOV word ptr [BP + -0x8],AX
  1d32:06d3  PUSH SS
  1d32:06d4  LEA AX,[BP + -0x8]
  1d32:06d7  PUSH AX
  1d32:06d8  PUSH SS
  1d32:06d9  LEA AX,[BP + -0x1e]
  1d32:06dc  PUSH AX
  1d32:06dd  PUSH SS
  1d32:06de  LEA AX,[BP + -0x1e]
  1d32:06e1  PUSH AX
  1d32:06e2  PUSH 0x13
  1d32:06e4  CALLF 0x1000:2bc1 ; -> int86x
  1d32:06e9  ADD SP,0xe
  1d32:06ec  CMP word ptr [BP + -0x1e],0x1
  1d32:06f0  JNZ 0x1000:da14 ; -> LAB_1d32_06f4
  1d32:06f2  JMP 0x1000:da1d ; -> LAB_1d32_06fd
  1d32:06f4  INC word ptr [BP + -0xe]
  1d32:06f7  CMP word ptr [BP + -0xe],0x6
  1d32:06fb  JL 0x1000:d9d7 ; -> LAB_1d32_06b7
  1d32:06fd  CMP word ptr [BP + -0xe],0x6
  1d32:0701  JNZ 0x1000:da33 ; -> LAB_1d32_0713
  1d32:0703  PUSH word ptr [BP + -0xa]
  1d32:0706  PUSH word ptr [BP + -0xc]
  1d32:0709  CALLF 0x1000:131b ; -> _bdele_qnv
  1d32:070e  ADD SP,0x4
  1d32:0711  JMP 0x1000:d9b4 ; -> LAB_1d32_0694
  1d32:0713  MOV word ptr [BP + -0x1e],0x301
  1d32:0718  MOV word ptr [BP + -0x1a],0x1
  1d32:071d  MOV AX,word ptr [BP + 0x6]
  1d32:0720  MOV word ptr [BP + -0x18],AX
  1d32:0723  MOV AX,word ptr [BP + -0xc]
  1d32:0726  MOV word ptr [BP + -0x1c],AX
  1d32:0729  MOV AX,word ptr [BP + -0xa]
  1d32:072c  MOV word ptr [BP + -0x8],AX
  1d32:072f  PUSH SS
  1d32:0730  LEA AX,[BP + -0x8]
  1d32:0733  PUSH AX
  1d32:0734  PUSH SS
  1d32:0735  LEA AX,[BP + -0x1e]
  1d32:0738  PUSH AX
  1d32:0739  PUSH SS
  1d32:073a  LEA AX,[BP + -0x1e]
  1d32:073d  PUSH AX
  1d32:073e  PUSH 0x13
  1d32:0740  CALLF 0x1000:2bc1 ; -> int86x
  1d32:0745  ADD SP,0xe
  1d32:0748  PUSH word ptr [BP + -0xa]
  1d32:074b  PUSH word ptr [BP + -0xc]
  1d32:074e  CALLF 0x1000:131b ; -> _bdele_qnv
  1d32:0753  ADD SP,0x4
  1d32:0756  CMP byte ptr [BP + -0x1d],0x0
  1d32:075a  JNZ 0x1000:da81 ; -> LAB_1d32_0761
  1d32:075c  MOV AL,0x1
  1d32:075e  JMP 0x1000:d9b6 ; -> LAB_1d32_0696
  1d32:0761  MOV AL,0x0
  1d32:0763  JMP 0x1000:d9b6 ; -> LAB_1d32_0696
  1d32:0766  LEAVE
  1d32:0767  RETF
