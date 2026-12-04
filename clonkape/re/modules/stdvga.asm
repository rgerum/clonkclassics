;; ==== 1da8:0008 GetDAC  ; GetDAC(int, int, void*)
  1da8:0008  PUSH BP
  1da8:0009  MOV BP,SP
  1da8:000b  SUB SP,0x18
  1da8:000e  MOV word ptr [BP + -0x18],0x1017
  1da8:0013  MOV AX,word ptr [BP + 0x6]
  1da8:0016  MOV word ptr [BP + -0x16],AX
  1da8:0019  MOV AX,word ptr [BP + 0x8]
  1da8:001c  MOV word ptr [BP + -0x14],AX
  1da8:001f  MOV AX,word ptr [BP + 0xa]
  1da8:0022  MOV word ptr [BP + -0x12],AX
  1da8:0025  MOV AX,word ptr [BP + 0xc]
  1da8:0028  MOV word ptr [BP + -0x8],AX
  1da8:002b  PUSH SS
  1da8:002c  LEA AX,[BP + -0x8]
  1da8:002f  PUSH AX
  1da8:0030  PUSH SS
  1da8:0031  LEA AX,[BP + -0x18]
  1da8:0034  PUSH AX
  1da8:0035  PUSH SS
  1da8:0036  LEA AX,[BP + -0x18]
  1da8:0039  PUSH AX
  1da8:003a  MOV AX,0x10
  1da8:003d  PUSH AX
  1da8:003e  CALLF 0x1000:2bc1 ; -> int86x
  1da8:0043  ADD SP,0xe
  1da8:0046  MOV SP,BP
  1da8:0048  POP BP
  1da8:0049  RETF
;; ==== 1da8:004a SetDAC  ; SetDAC(int, int, void*)
  1da8:004a  PUSH BP
  1da8:004b  MOV BP,SP
  1da8:004d  SUB SP,0x18
  1da8:0050  MOV word ptr [BP + -0x18],0x1012
  1da8:0055  MOV AX,word ptr [BP + 0x6]
  1da8:0058  MOV word ptr [BP + -0x16],AX
  1da8:005b  MOV AX,word ptr [BP + 0x8]
  1da8:005e  MOV word ptr [BP + -0x14],AX
  1da8:0061  MOV AX,word ptr [BP + 0xa]
  1da8:0064  MOV word ptr [BP + -0x12],AX
  1da8:0067  MOV AX,word ptr [BP + 0xc]
  1da8:006a  MOV word ptr [BP + -0x8],AX
  1da8:006d  PUSH SS
  1da8:006e  LEA AX,[BP + -0x8]
  1da8:0071  PUSH AX
  1da8:0072  PUSH SS
  1da8:0073  LEA AX,[BP + -0x18]
  1da8:0076  PUSH AX
  1da8:0077  PUSH SS
  1da8:0078  LEA AX,[BP + -0x18]
  1da8:007b  PUSH AX
  1da8:007c  MOV AX,0x10
  1da8:007f  PUSH AX
  1da8:0080  CALLF 0x1000:2bc1 ; -> int86x
  1da8:0085  ADD SP,0xe
  1da8:0088  MOV SP,BP
  1da8:008a  POP BP
  1da8:008b  RETF
;; ==== 1da8:008c SaveDAC  ; SaveDAC(char*)
  1da8:008c  PUSH BP
  1da8:008d  MOV BP,SP
  1da8:008f  SUB SP,0x304
  1da8:0093  PUSH SS
  1da8:0094  LEA AX,[BP + 0xfcfc]
  1da8:0098  PUSH AX
  1da8:0099  MOV AX,0x100
  1da8:009c  PUSH AX
  1da8:009d  XOR AX,AX
  1da8:009f  PUSH AX
  1da8:00a0  PUSH CS
  1da8:00a1  CALL 0x1000:da88 ; -> GetDAC
  1da8:00a4  ADD SP,0x8
  1da8:00a7  PUSH SS
  1da8:00a8  LEA AX,[BP + -0x2]
  1da8:00ab  PUSH AX
  1da8:00ac  XOR AX,AX
  1da8:00ae  PUSH AX
  1da8:00af  PUSH word ptr [BP + 0x8]
  1da8:00b2  PUSH word ptr [BP + 0x6]
  1da8:00b5  CALLF 0x1000:1367 ; -> _dos_creat
  1da8:00ba  ADD SP,0xa
  1da8:00bd  OR AX,AX
  1da8:00bf  JZ 0x1000:db45 ; -> LAB_1da8_00c5
  1da8:00c1  MOV AL,0x0
  1da8:00c3  JMP 0x1000:db82 ; -> LAB_1da8_0102
  1da8:00c5  PUSH SS
  1da8:00c6  LEA AX,[BP + -0x4]
  1da8:00c9  PUSH AX
  1da8:00ca  MOV AX,0x300
  1da8:00cd  PUSH AX
  1da8:00ce  PUSH SS
  1da8:00cf  LEA AX,[BP + 0xfcfc]
  1da8:00d3  PUSH AX
  1da8:00d4  PUSH word ptr [BP + -0x2]
  1da8:00d7  CALLF 0x1000:1448 ; -> _dos_write
  1da8:00dc  ADD SP,0xc
  1da8:00df  OR AX,AX
  1da8:00e1  JNZ 0x1000:db6a ; -> LAB_1da8_00ea
  1da8:00e3  CMP word ptr [BP + -0x4],0x300
  1da8:00e8  JZ 0x1000:db75 ; -> LAB_1da8_00f5
  1da8:00ea  PUSH word ptr [BP + -0x2]
  1da8:00ed  CALLF 0x1000:132d ; -> _dos_close
  1da8:00f2  POP CX
  1da8:00f3  JMP 0x1000:db41 ; -> LAB_1da8_00c1
  1da8:00f5  PUSH word ptr [BP + -0x2]
  1da8:00f8  CALLF 0x1000:132d ; -> _dos_close
  1da8:00fd  POP CX
  1da8:00fe  MOV AL,0x1
  1da8:0100  JMP 0x1000:db43 ; -> LAB_1da8_00c3
  1da8:0102  MOV SP,BP
  1da8:0104  POP BP
  1da8:0105  RETF
;; ==== 1da8:0106 LoadDAC  ; LoadDAC(char*)
  1da8:0106  PUSH BP
  1da8:0107  MOV BP,SP
  1da8:0109  SUB SP,0x304
  1da8:010d  PUSH SS
  1da8:010e  LEA AX,[BP + -0x2]
  1da8:0111  PUSH AX
  1da8:0112  XOR AX,AX
  1da8:0114  PUSH AX
  1da8:0115  PUSH word ptr [BP + 0x8]
  1da8:0118  PUSH word ptr [BP + 0x6]
  1da8:011b  CALLF 0x1000:13ee ; -> _dos_open
  1da8:0120  ADD SP,0xa
  1da8:0123  OR AX,AX
  1da8:0125  JZ 0x1000:dbab ; -> LAB_1da8_012b
  1da8:0127  MOV AL,0x0
  1da8:0129  JMP 0x1000:dbfe ; -> LAB_1da8_017e
  1da8:012b  PUSH SS
  1da8:012c  LEA AX,[BP + -0x4]
  1da8:012f  PUSH AX
  1da8:0130  MOV AX,0x300
  1da8:0133  PUSH AX
  1da8:0134  PUSH SS
  1da8:0135  LEA AX,[BP + 0xfcfc]
  1da8:0139  PUSH AX
  1da8:013a  PUSH word ptr [BP + -0x2]
  1da8:013d  CALLF 0x1000:1424 ; -> _dos_read
  1da8:0142  ADD SP,0xc
  1da8:0145  OR AX,AX
  1da8:0147  JNZ 0x1000:dbd0 ; -> LAB_1da8_0150
  1da8:0149  CMP word ptr [BP + -0x4],0x300
  1da8:014e  JZ 0x1000:dbdd ; -> LAB_1da8_015d
  1da8:0150  PUSH word ptr [BP + -0x2]
  1da8:0153  CALLF 0x1000:132d ; -> _dos_close
  1da8:0158  POP CX
  1da8:0159  JMP 0x1000:dba7 ; -> LAB_1da8_0127
  1da8:015d  PUSH SS
  1da8:015e  LEA AX,[BP + 0xfcfc]
  1da8:0162  PUSH AX
  1da8:0163  MOV AX,0x100
  1da8:0166  PUSH AX
  1da8:0167  XOR AX,AX
  1da8:0169  PUSH AX
  1da8:016a  PUSH CS
  1da8:016b  CALL 0x1000:daca ; -> SetDAC
  1da8:016e  ADD SP,0x8
  1da8:0171  PUSH word ptr [BP + -0x2]
  1da8:0174  CALLF 0x1000:132d ; -> _dos_close
  1da8:0179  POP CX
  1da8:017a  MOV AL,0x1
  1da8:017c  JMP 0x1000:dba9 ; -> LAB_1da8_0129
  1da8:017e  MOV SP,BP
  1da8:0180  POP BP
  1da8:0181  RETF
;; ==== 1da8:0182 LoadCPal  ; LoadCPal(char*, COLORTYPE[256]*, int)
  1da8:0182  PUSH BP
  1da8:0183  MOV BP,SP
  1da8:0185  SUB SP,0x4
  1da8:0188  PUSH SI
  1da8:0189  PUSH SS
  1da8:018a  LEA AX,[BP + -0x2]
  1da8:018d  PUSH AX
  1da8:018e  XOR AX,AX
  1da8:0190  PUSH AX
  1da8:0191  PUSH word ptr [BP + 0x8]
  1da8:0194  PUSH word ptr [BP + 0x6]
  1da8:0197  CALLF 0x1000:13ee ; -> _dos_open
  1da8:019c  ADD SP,0xa
  1da8:019f  OR AX,AX
  1da8:01a1  JZ 0x1000:dc27 ; -> LAB_1da8_01a7
  1da8:01a3  MOV AL,0x0
  1da8:01a5  JMP 0x1000:dc78 ; -> LAB_1da8_01f8
  1da8:01a7  XOR SI,SI
  1da8:01a9  JMP 0x1000:dc66 ; -> LAB_1da8_01e6
  1da8:01ab  PUSH SS
  1da8:01ac  LEA AX,[BP + -0x4]
  1da8:01af  PUSH AX
  1da8:01b0  MOV AX,0x300
  1da8:01b3  PUSH AX
  1da8:01b4  MOV AX,SI
  1da8:01b6  MOV DX,0x300
  1da8:01b9  IMUL DX
  1da8:01bb  MOV DX,word ptr [BP + 0xa]
  1da8:01be  ADD DX,AX
  1da8:01c0  PUSH word ptr [BP + 0xc]
  1da8:01c3  PUSH DX
  1da8:01c4  PUSH word ptr [BP + -0x2]
  1da8:01c7  CALLF 0x1000:1424 ; -> _dos_read
  1da8:01cc  ADD SP,0xc
  1da8:01cf  OR AX,AX
  1da8:01d1  JNZ 0x1000:dc5a ; -> LAB_1da8_01da
  1da8:01d3  CMP word ptr [BP + -0x4],0x300
  1da8:01d8  JZ 0x1000:dc65 ; -> LAB_1da8_01e5
  1da8:01da  PUSH word ptr [BP + -0x2]
  1da8:01dd  CALLF 0x1000:132d ; -> _dos_close
  1da8:01e2  POP CX
  1da8:01e3  JMP 0x1000:dc23 ; -> LAB_1da8_01a3
  1da8:01e5  INC SI
  1da8:01e6  CMP SI,word ptr [BP + 0xe]
  1da8:01e9  JL 0x1000:dc2b ; -> LAB_1da8_01ab
  1da8:01eb  PUSH word ptr [BP + -0x2]
  1da8:01ee  CALLF 0x1000:132d ; -> _dos_close
  1da8:01f3  POP CX
  1da8:01f4  MOV AL,0x1
  1da8:01f6  JMP 0x1000:dc25 ; -> LAB_1da8_01a5
  1da8:01f8  POP SI
  1da8:01f9  MOV SP,BP
  1da8:01fb  POP BP
  1da8:01fc  RETF
;; ==== 1da8:01fd SetColor  ; SetColor(unsigned char, unsigned char, unsigned char, unsigned char)
  1da8:01fd  PUSH BP
  1da8:01fe  MOV BP,SP
  1da8:0200  SUB SP,0x4
  1da8:0203  MOV AL,byte ptr [BP + 0x8]
  1da8:0206  MOV byte ptr [BP + -0x4],AL
  1da8:0209  MOV AL,byte ptr [BP + 0xa]
  1da8:020c  MOV byte ptr [BP + -0x3],AL
  1da8:020f  MOV AL,byte ptr [BP + 0xc]
  1da8:0212  MOV byte ptr [BP + -0x2],AL
  1da8:0215  PUSH SS
  1da8:0216  LEA AX,[BP + -0x4]
  1da8:0219  PUSH AX
  1da8:021a  MOV AX,0x1
  1da8:021d  PUSH AX
  1da8:021e  MOV AL,byte ptr [BP + 0x6]
  1da8:0221  MOV AH,0x0
  1da8:0223  PUSH AX
  1da8:0224  PUSH CS
  1da8:0225  CALL 0x1000:daca ; -> SetDAC
  1da8:0228  ADD SP,0x8
  1da8:022b  MOV SP,BP
  1da8:022d  POP BP
  1da8:022e  RETF
;; ==== 1da8:022f FadeDAC  ; FadeDAC(COLORTYPE*, int)
  1da8:022f  PUSH BP
  1da8:0230  MOV BP,SP
  1da8:0232  SUB SP,0x602
  1da8:0236  PUSH SI
  1da8:0237  PUSH DI
  1da8:0238  PUSH SS
  1da8:0239  LEA AX,[BP + 0xfcfe]
  1da8:023d  PUSH AX
  1da8:023e  MOV AX,0x100
  1da8:0241  PUSH AX
  1da8:0242  XOR AX,AX
  1da8:0244  PUSH AX
  1da8:0245  PUSH CS
  1da8:0246  CALL 0x1000:da88 ; -> GetDAC
  1da8:0249  ADD SP,0x8
  1da8:024c  MOV word ptr [BP + -0x2],0x0
  1da8:0251  JMP 0x1000:dd7a ; -> LAB_1da8_02fa
  1da8:0254  XOR SI,SI
  1da8:0256  JMP 0x1000:dd47 ; -> LAB_1da8_02c7
  1da8:0258  XOR DI,DI
  1da8:025a  JMP 0x1000:dd41 ; -> LAB_1da8_02c1
  1da8:025c  MOV AX,SI
  1da8:025e  MOV DX,0x3
  1da8:0261  IMUL DX
  1da8:0263  LES BX,[BP + 0x6]
  1da8:0266  ADD BX,AX
  1da8:0268  MOV AL,byte ptr ES:[BX + DI]
  1da8:026b  MOV AH,0x0
  1da8:026d  PUSH AX
  1da8:026e  MOV AX,SI
  1da8:0270  MOV DX,0x3
  1da8:0273  IMUL DX
  1da8:0275  ADD AX,DI
  1da8:0277  LEA DX,[BP + 0xfcfe]
  1da8:027b  ADD AX,DX
  1da8:027d  MOV BX,AX
  1da8:027f  MOV AL,byte ptr SS:[BX]
  1da8:0282  MOV AH,0x0
  1da8:0284  MOV DX,AX
  1da8:0286  POP AX
  1da8:0287  SUB AX,DX
  1da8:0289  IMUL word ptr [BP + -0x2]
  1da8:028c  MOV BX,0x1e
  1da8:028f  CWD
  1da8:0290  IDIV BX
  1da8:0292  PUSH AX
  1da8:0293  MOV AX,SI
  1da8:0295  MOV DX,0x3
  1da8:0298  IMUL DX
  1da8:029a  ADD AX,DI
  1da8:029c  LEA DX,[BP + 0xfcfe]
  1da8:02a0  ADD AX,DX
  1da8:02a2  MOV BX,AX
  1da8:02a4  MOV AL,byte ptr SS:[BX]
  1da8:02a7  POP DX
  1da8:02a8  ADD AL,DL
  1da8:02aa  PUSH AX
  1da8:02ab  MOV AX,SI
  1da8:02ad  MOV DX,0x3
  1da8:02b0  IMUL DX
  1da8:02b2  ADD AX,DI
  1da8:02b4  LEA DX,[BP + 0xf9fe]
  1da8:02b8  ADD AX,DX
  1da8:02ba  MOV BX,AX
  1da8:02bc  POP AX
  1da8:02bd  MOV byte ptr SS:[BX],AL
  1da8:02c0  INC DI
  1da8:02c1  CMP DI,0x3
  1da8:02c4  JL 0x1000:dcdc ; -> LAB_1da8_025c
  1da8:02c6  INC SI
  1da8:02c7  CMP SI,0x100
  1da8:02cb  JL 0x1000:dcd8 ; -> LAB_1da8_0258
  1da8:02cd  PUSH SS
  1da8:02ce  LEA AX,[BP + 0xf9fe]
  1da8:02d2  PUSH AX
  1da8:02d3  MOV AX,0x100
  1da8:02d6  PUSH AX
  1da8:02d7  XOR AX,AX
  1da8:02d9  PUSH AX
  1da8:02da  PUSH CS
  1da8:02db  CALL 0x1000:daca ; -> SetDAC
  1da8:02de  ADD SP,0x8
  1da8:02e1  CALLF 0x1000:2d11 ; -> kbhit
  1da8:02e6  OR AX,AX
  1da8:02e8  JZ 0x1000:dd6e ; -> LAB_1da8_02ee
  1da8:02ea  MOV AL,0x1
  1da8:02ec  JMP 0x1000:dd87 ; -> LAB_1da8_0307
  1da8:02ee  PUSH word ptr [BP + 0xa]
  1da8:02f1  CALLF 0x1000:24a3 ; -> delay
  1da8:02f6  POP CX
  1da8:02f7  INC word ptr [BP + -0x2]
  1da8:02fa  CMP word ptr [BP + -0x2],0x1e
  1da8:02fe  JGE 0x1000:dd83 ; -> LAB_1da8_0303
  1da8:0300  JMP 0x1000:dcd4 ; -> LAB_1da8_0254
  1da8:0303  MOV AL,0x0
  1da8:0305  JMP 0x1000:dd6c ; -> LAB_1da8_02ec
  1da8:0307  POP DI
  1da8:0308  POP SI
  1da8:0309  MOV SP,BP
  1da8:030b  POP BP
  1da8:030c  RETF
;; ==== 1da8:030d Viewport  ; Viewport(int, int, int, int)
  1da8:030d  PUSH BP
  1da8:030e  MOV BP,SP
  1da8:0310  MOV AX,word ptr [BP + 0x6]
  1da8:0313  MOV [0x5e52],AX ; -> VPX1
  1da8:0316  MOV AX,word ptr [BP + 0xa]
  1da8:0319  MOV [0x5e56],AX ; -> VPX2
  1da8:031c  MOV AX,word ptr [BP + 0x8]
  1da8:031f  MOV [0x5e54],AX ; -> VPY1
  1da8:0322  MOV AX,word ptr [BP + 0xc]
  1da8:0325  MOV [0x5e58],AX ; -> VPY2
  1da8:0328  POP BP
  1da8:0329  RETF
;; ==== 1da8:032a NoViewport  ; NoViewport()
  1da8:032a  PUSH BP
  1da8:032b  MOV BP,SP
  1da8:032d  MOV AX,[0x5e4a] ; -> MxVPX1
  1da8:0330  MOV [0x5e52],AX ; -> VPX1
  1da8:0333  MOV AX,[0x5e4e] ; -> MxVPX2
  1da8:0336  MOV [0x5e56],AX ; -> VPX2
  1da8:0339  MOV AX,[0x5e4c] ; -> MxVPY1
  1da8:033c  MOV [0x5e54],AX ; -> VPY1
  1da8:033f  MOV AX,[0x5e50] ; -> MxVPY2
  1da8:0342  MOV [0x5e58],AX ; -> VPY2
  1da8:0345  POP BP
  1da8:0346  RETF
;; ==== 1da8:0347 DLine  ; DLine(int, int, int, int, unsigned char)
  1da8:0347  PUSH BP
  1da8:0348  MOV BP,SP
  1da8:034a  SUB SP,0xe
  1da8:034d  PUSH SI
  1da8:034e  PUSH DI
  1da8:034f  MOV AX,word ptr [BP + 0xa]
  1da8:0352  SUB AX,word ptr [BP + 0x6]
  1da8:0355  CWD
  1da8:0356  PUSH DX
  1da8:0357  PUSH AX
  1da8:0358  CALLF 0x1000:d467 ; -> Abs
  1da8:035d  POP CX
  1da8:035e  POP CX
  1da8:035f  PUSH AX
  1da8:0360  PUSH DX
  1da8:0361  MOV AX,word ptr [BP + 0xc]
  1da8:0364  SUB AX,word ptr [BP + 0x8]
  1da8:0367  CWD
  1da8:0368  PUSH DX
  1da8:0369  PUSH AX
  1da8:036a  CALLF 0x1000:d467 ; -> Abs
  1da8:036f  POP CX
  1da8:0370  POP CX
  1da8:0371  POP BX
  1da8:0372  CMP BX,DX
  1da8:0374  POP DX
  1da8:0375  JLE 0x1000:ddfa ; -> LAB_1da8_037a
  1da8:0377  JMP 0x1000:deca ; -> LAB_1da8_044a
  1da8:037a  JL 0x1000:de03 ; -> LAB_1da8_0383
  1da8:037c  CMP DX,AX
  1da8:037e  JC 0x1000:de03 ; -> LAB_1da8_0383
  1da8:0380  JMP 0x1000:deca ; -> LAB_1da8_044a
  1da8:0383  MOV AX,word ptr [BP + 0x8]
  1da8:0386  CMP AX,word ptr [BP + 0xc]
  1da8:0389  JLE 0x1000:de2f ; -> LAB_1da8_03af
  1da8:038b  PUSH SS
  1da8:038c  LEA AX,[BP + 0xa]
  1da8:038f  PUSH AX
  1da8:0390  PUSH SS
  1da8:0391  LEA AX,[BP + 0x6]
  1da8:0394  PUSH AX
  1da8:0395  CALLF 0x1000:d3a3 ; -> Swap
  1da8:039a  ADD SP,0x8
  1da8:039d  PUSH SS
  1da8:039e  LEA AX,[BP + 0xc]
  1da8:03a1  PUSH AX
  1da8:03a2  PUSH SS
  1da8:03a3  LEA AX,[BP + 0x8]
  1da8:03a6  PUSH AX
  1da8:03a7  CALLF 0x1000:d3a3 ; -> Swap
  1da8:03ac  ADD SP,0x8
  1da8:03af  MOV AX,word ptr [BP + 0xa]
  1da8:03b2  CMP AX,word ptr [BP + 0x6]
  1da8:03b5  JLE 0x1000:de3c ; -> LAB_1da8_03bc
  1da8:03b7  MOV AX,0x1
  1da8:03ba  JMP 0x1000:de3f ; -> LAB_1da8_03bf
  1da8:03bc  MOV AX,0xffff
  1da8:03bf  MOV word ptr [BP + -0xa],AX
  1da8:03c2  MOV AX,word ptr [BP + 0xc]
  1da8:03c5  SUB AX,word ptr [BP + 0x8]
  1da8:03c8  MOV word ptr [BP + -0x4],AX
  1da8:03cb  MOV AX,word ptr [BP + 0xa]
  1da8:03ce  SUB AX,word ptr [BP + 0x6]
  1da8:03d1  CWD
  1da8:03d2  PUSH DX
  1da8:03d3  PUSH AX
  1da8:03d4  CALLF 0x1000:d467 ; -> Abs
  1da8:03d9  POP CX
  1da8:03da  POP CX
  1da8:03db  MOV word ptr [BP + -0x2],AX
  1da8:03de  MOV AX,word ptr [BP + -0x2]
  1da8:03e1  SHL AX,0x1
  1da8:03e3  SUB AX,word ptr [BP + -0x4]
  1da8:03e6  MOV SI,AX
  1da8:03e8  MOV AX,word ptr [BP + -0x2]
  1da8:03eb  SUB AX,word ptr [BP + -0x4]
  1da8:03ee  SHL AX,0x1
  1da8:03f0  MOV word ptr [BP + -0x6],AX
  1da8:03f3  MOV AX,word ptr [BP + -0x2]
  1da8:03f6  SHL AX,0x1
  1da8:03f8  MOV word ptr [BP + -0x8],AX
  1da8:03fb  MOV DI,word ptr [BP + 0x6]
  1da8:03fe  MOV AX,word ptr [BP + 0x8]
  1da8:0401  MOV word ptr [BP + -0xe],AX
  1da8:0404  MOV AL,byte ptr [BP + 0xe]
  1da8:0407  PUSH AX
  1da8:0408  PUSH word ptr [BP + -0xe]
  1da8:040b  PUSH DI
  1da8:040c  NOP
  1da8:040d  PUSH CS
  1da8:040e  CALL 0x1000:e6fe ; -> SPixF
  1da8:0411  ADD SP,0x6
  1da8:0414  MOV AX,word ptr [BP + 0x8]
  1da8:0417  INC AX
  1da8:0418  MOV word ptr [BP + -0xe],AX
  1da8:041b  JMP 0x1000:debf ; -> LAB_1da8_043f
  1da8:041d  OR SI,SI
  1da8:041f  JL 0x1000:dea9 ; -> LAB_1da8_0429
  1da8:0421  ADD DI,word ptr [BP + -0xa]
  1da8:0424  ADD SI,word ptr [BP + -0x6]
  1da8:0427  JMP 0x1000:deac ; -> LAB_1da8_042c
  1da8:0429  ADD SI,word ptr [BP + -0x8]
  1da8:042c  MOV AL,byte ptr [BP + 0xe]
  1da8:042f  PUSH AX
  1da8:0430  PUSH word ptr [BP + -0xe]
  1da8:0433  PUSH DI
  1da8:0434  NOP
  1da8:0435  PUSH CS
  1da8:0436  CALL 0x1000:e6fe ; -> SPixF
  1da8:0439  ADD SP,0x6
  1da8:043c  INC word ptr [BP + -0xe]
  1da8:043f  MOV AX,word ptr [BP + -0xe]
  1da8:0442  CMP AX,word ptr [BP + 0xc]
  1da8:0445  JLE 0x1000:de9d ; -> LAB_1da8_041d
  1da8:0447  JMP 0x1000:df8b ; -> LAB_1da8_050b
  1da8:044a  MOV AX,word ptr [BP + 0x6]
  1da8:044d  CMP AX,word ptr [BP + 0xa]
  1da8:0450  JLE 0x1000:def6 ; -> LAB_1da8_0476
  1da8:0452  PUSH SS
  1da8:0453  LEA AX,[BP + 0xa]
  1da8:0456  PUSH AX
  1da8:0457  PUSH SS
  1da8:0458  LEA AX,[BP + 0x6]
  1da8:045b  PUSH AX
  1da8:045c  CALLF 0x1000:d3a3 ; -> Swap
  1da8:0461  ADD SP,0x8
  1da8:0464  PUSH SS
  1da8:0465  LEA AX,[BP + 0xc]
  1da8:0468  PUSH AX
  1da8:0469  PUSH SS
  1da8:046a  LEA AX,[BP + 0x8]
  1da8:046d  PUSH AX
  1da8:046e  CALLF 0x1000:d3a3 ; -> Swap
  1da8:0473  ADD SP,0x8
  1da8:0476  MOV AX,word ptr [BP + 0xc]
  1da8:0479  CMP AX,word ptr [BP + 0x8]
  1da8:047c  JLE 0x1000:df03 ; -> LAB_1da8_0483
  1da8:047e  MOV AX,0x1
  1da8:0481  JMP 0x1000:df06 ; -> LAB_1da8_0486
  1da8:0483  MOV AX,0xffff
  1da8:0486  MOV word ptr [BP + -0xc],AX
  1da8:0489  MOV AX,word ptr [BP + 0xa]
  1da8:048c  SUB AX,word ptr [BP + 0x6]
  1da8:048f  MOV word ptr [BP + -0x2],AX
  1da8:0492  MOV AX,word ptr [BP + 0xc]
  1da8:0495  SUB AX,word ptr [BP + 0x8]
  1da8:0498  CWD
  1da8:0499  PUSH DX
  1da8:049a  PUSH AX
  1da8:049b  CALLF 0x1000:d467 ; -> Abs
  1da8:04a0  POP CX
  1da8:04a1  POP CX
  1da8:04a2  MOV word ptr [BP + -0x4],AX
  1da8:04a5  MOV AX,word ptr [BP + -0x4]
  1da8:04a8  SHL AX,0x1
  1da8:04aa  SUB AX,word ptr [BP + -0x2]
  1da8:04ad  MOV SI,AX
  1da8:04af  MOV AX,word ptr [BP + -0x4]
  1da8:04b2  SUB AX,word ptr [BP + -0x2]
  1da8:04b5  SHL AX,0x1
  1da8:04b7  MOV word ptr [BP + -0x6],AX
  1da8:04ba  MOV AX,word ptr [BP + -0x4]
  1da8:04bd  SHL AX,0x1
  1da8:04bf  MOV word ptr [BP + -0x8],AX
  1da8:04c2  MOV DI,word ptr [BP + 0x6]
  1da8:04c5  MOV AX,word ptr [BP + 0x8]
  1da8:04c8  MOV word ptr [BP + -0xe],AX
  1da8:04cb  MOV AL,byte ptr [BP + 0xe]
  1da8:04ce  PUSH AX
  1da8:04cf  PUSH word ptr [BP + -0xe]
  1da8:04d2  PUSH DI
  1da8:04d3  NOP
  1da8:04d4  PUSH CS
  1da8:04d5  CALL 0x1000:e6fe ; -> SPixF
  1da8:04d8  ADD SP,0x6
  1da8:04db  MOV AX,word ptr [BP + 0x6]
  1da8:04de  INC AX
  1da8:04df  MOV DI,AX
  1da8:04e1  JMP 0x1000:df86 ; -> LAB_1da8_0506
  1da8:04e3  OR SI,SI
  1da8:04e5  JL 0x1000:df72 ; -> LAB_1da8_04f2
  1da8:04e7  MOV AX,word ptr [BP + -0xc]
  1da8:04ea  ADD word ptr [BP + -0xe],AX
  1da8:04ed  ADD SI,word ptr [BP + -0x6]
  1da8:04f0  JMP 0x1000:df75 ; -> LAB_1da8_04f5
  1da8:04f2  ADD SI,word ptr [BP + -0x8]
  1da8:04f5  MOV AL,byte ptr [BP + 0xe]
  1da8:04f8  PUSH AX
  1da8:04f9  PUSH word ptr [BP + -0xe]
  1da8:04fc  PUSH DI
  1da8:04fd  NOP
  1da8:04fe  PUSH CS
  1da8:04ff  CALL 0x1000:e6fe ; -> SPixF
  1da8:0502  ADD SP,0x6
  1da8:0505  INC DI
  1da8:0506  CMP DI,word ptr [BP + 0xa]
  1da8:0509  JLE 0x1000:df63 ; -> LAB_1da8_04e3
  1da8:050b  POP DI
  1da8:050c  POP SI
  1da8:050d  MOV SP,BP
  1da8:050f  POP BP
  1da8:0510  RETF
;; ==== 1da8:0511 DFrame  ; DFrame(int, int, int, int, unsigned char)
  1da8:0511  PUSH BP
  1da8:0512  MOV BP,SP
  1da8:0514  PUSH SI
  1da8:0515  MOV AX,word ptr [BP + 0xa]
  1da8:0518  CMP AX,word ptr [BP + 0x6]
  1da8:051b  JGE 0x1000:dfaf ; -> LAB_1da8_052f
  1da8:051d  PUSH SS
  1da8:051e  LEA AX,[BP + 0xa]
  1da8:0521  PUSH AX
  1da8:0522  PUSH SS
  1da8:0523  LEA AX,[BP + 0x6]
  1da8:0526  PUSH AX
  1da8:0527  CALLF 0x1000:d3a3 ; -> Swap
  1da8:052c  ADD SP,0x8
  1da8:052f  MOV AX,word ptr [BP + 0xc]
  1da8:0532  CMP AX,word ptr [BP + 0x8]
  1da8:0535  JGE 0x1000:dfc9 ; -> LAB_1da8_0549
  1da8:0537  PUSH SS
  1da8:0538  LEA AX,[BP + 0xc]
  1da8:053b  PUSH AX
  1da8:053c  PUSH SS
  1da8:053d  LEA AX,[BP + 0x8]
  1da8:0540  PUSH AX
  1da8:0541  CALLF 0x1000:d3a3 ; -> Swap
  1da8:0546  ADD SP,0x8
  1da8:0549  MOV SI,word ptr [BP + 0x6]
  1da8:054c  JMP 0x1000:dfef ; -> LAB_1da8_056f
  1da8:054e  MOV AL,byte ptr [BP + 0xe]
  1da8:0551  PUSH AX
  1da8:0552  PUSH word ptr [BP + 0x8]
  1da8:0555  PUSH SI
  1da8:0556  NOP
  1da8:0557  PUSH CS
  1da8:0558  CALL 0x1000:e6fe ; -> SPixF
  1da8:055b  ADD SP,0x6
  1da8:055e  MOV AL,byte ptr [BP + 0xe]
  1da8:0561  PUSH AX
  1da8:0562  PUSH word ptr [BP + 0xc]
  1da8:0565  PUSH SI
  1da8:0566  NOP
  1da8:0567  PUSH CS
  1da8:0568  CALL 0x1000:e6fe ; -> SPixF
  1da8:056b  ADD SP,0x6
  1da8:056e  INC SI
  1da8:056f  CMP SI,word ptr [BP + 0xa]
  1da8:0572  JLE 0x1000:dfce ; -> LAB_1da8_054e
  1da8:0574  MOV SI,word ptr [BP + 0x8]
  1da8:0577  JMP 0x1000:e01a ; -> LAB_1da8_059a
  1da8:0579  MOV AL,byte ptr [BP + 0xe]
  1da8:057c  PUSH AX
  1da8:057d  PUSH SI
  1da8:057e  PUSH word ptr [BP + 0x6]
  1da8:0581  NOP
  1da8:0582  PUSH CS
  1da8:0583  CALL 0x1000:e6fe ; -> SPixF
  1da8:0586  ADD SP,0x6
  1da8:0589  MOV AL,byte ptr [BP + 0xe]
  1da8:058c  PUSH AX
  1da8:058d  PUSH SI
  1da8:058e  PUSH word ptr [BP + 0xa]
  1da8:0591  NOP
  1da8:0592  PUSH CS
  1da8:0593  CALL 0x1000:e6fe ; -> SPixF
  1da8:0596  ADD SP,0x6
  1da8:0599  INC SI
  1da8:059a  CMP SI,word ptr [BP + 0xc]
  1da8:059d  JLE 0x1000:dff9 ; -> LAB_1da8_0579
  1da8:059f  POP SI
  1da8:05a0  POP BP
  1da8:05a1  RETF
;; ==== 1da8:05a2 DBox  ; DBox(int, int, int, int, unsigned char)
  1da8:05a2  PUSH BP
  1da8:05a3  MOV BP,SP
  1da8:05a5  PUSH SI
  1da8:05a6  PUSH DI
  1da8:05a7  MOV AX,word ptr [BP + 0xa]
  1da8:05aa  CMP AX,word ptr [BP + 0x6]
  1da8:05ad  JGE 0x1000:e041 ; -> LAB_1da8_05c1
  1da8:05af  PUSH SS
  1da8:05b0  LEA AX,[BP + 0xa]
  1da8:05b3  PUSH AX
  1da8:05b4  PUSH SS
  1da8:05b5  LEA AX,[BP + 0x6]
  1da8:05b8  PUSH AX
  1da8:05b9  CALLF 0x1000:d3a3 ; -> Swap
  1da8:05be  ADD SP,0x8
  1da8:05c1  MOV AX,word ptr [BP + 0xc]
  1da8:05c4  CMP AX,word ptr [BP + 0x8]
  1da8:05c7  JGE 0x1000:e05b ; -> LAB_1da8_05db
  1da8:05c9  PUSH SS
  1da8:05ca  LEA AX,[BP + 0xc]
  1da8:05cd  PUSH AX
  1da8:05ce  PUSH SS
  1da8:05cf  LEA AX,[BP + 0x8]
  1da8:05d2  PUSH AX
  1da8:05d3  CALLF 0x1000:d3a3 ; -> Swap
  1da8:05d8  ADD SP,0x8
  1da8:05db  MOV AX,[0x5e56] ; -> VPX2
  1da8:05de  CWD
  1da8:05df  PUSH DX
  1da8:05e0  PUSH AX
  1da8:05e1  MOV AX,[0x5e52] ; -> VPX1
  1da8:05e4  CWD
  1da8:05e5  PUSH DX
  1da8:05e6  PUSH AX
  1da8:05e7  MOV AX,word ptr [BP + 0x6]
  1da8:05ea  CWD
  1da8:05eb  PUSH DX
  1da8:05ec  PUSH AX
  1da8:05ed  CALLF 0x1000:d357 ; -> BoundBy
  1da8:05f2  ADD SP,0xc
  1da8:05f5  MOV word ptr [BP + 0x6],AX
  1da8:05f8  MOV AX,[0x5e56] ; -> VPX2
  1da8:05fb  CWD
  1da8:05fc  PUSH DX
  1da8:05fd  PUSH AX
  1da8:05fe  MOV AX,[0x5e52] ; -> VPX1
  1da8:0601  CWD
  1da8:0602  PUSH DX
  1da8:0603  PUSH AX
  1da8:0604  MOV AX,word ptr [BP + 0xa]
  1da8:0607  CWD
  1da8:0608  PUSH DX
  1da8:0609  PUSH AX
  1da8:060a  CALLF 0x1000:d357 ; -> BoundBy
  1da8:060f  ADD SP,0xc
  1da8:0612  MOV word ptr [BP + 0xa],AX
  1da8:0615  MOV AX,[0x5e58] ; -> VPY2
  1da8:0618  CWD
  1da8:0619  PUSH DX
  1da8:061a  PUSH AX
  1da8:061b  MOV AX,[0x5e54] ; -> VPY1
  1da8:061e  CWD
  1da8:061f  PUSH DX
  1da8:0620  PUSH AX
  1da8:0621  MOV AX,word ptr [BP + 0x8]
  1da8:0624  CWD
  1da8:0625  PUSH DX
  1da8:0626  PUSH AX
  1da8:0627  CALLF 0x1000:d357 ; -> BoundBy
  1da8:062c  ADD SP,0xc
  1da8:062f  MOV word ptr [BP + 0x8],AX
  1da8:0632  MOV AX,[0x5e58] ; -> VPY2
  1da8:0635  CWD
  1da8:0636  PUSH DX
  1da8:0637  PUSH AX
  1da8:0638  MOV AX,[0x5e54] ; -> VPY1
  1da8:063b  CWD
  1da8:063c  PUSH DX
  1da8:063d  PUSH AX
  1da8:063e  MOV AX,word ptr [BP + 0xc]
  1da8:0641  CWD
  1da8:0642  PUSH DX
  1da8:0643  PUSH AX
  1da8:0644  CALLF 0x1000:d357 ; -> BoundBy
  1da8:0649  ADD SP,0xc
  1da8:064c  MOV word ptr [BP + 0xc],AX
  1da8:064f  MOV SI,word ptr [BP + 0x8]
  1da8:0652  JMP 0x1000:e0ee ; -> LAB_1da8_066e
  1da8:0654  MOV DI,word ptr [BP + 0x6]
  1da8:0657  JMP 0x1000:e0e8 ; -> LAB_1da8_0668
  1da8:0659  MOV AL,byte ptr [BP + 0xe]
  1da8:065c  PUSH AX
  1da8:065d  PUSH SI
  1da8:065e  PUSH DI
  1da8:065f  CALLF 0x1000:02ad ; -> SPixA
  1da8:0664  ADD SP,0x6
  1da8:0667  INC DI
  1da8:0668  CMP DI,word ptr [BP + 0xa]
  1da8:066b  JLE 0x1000:e0d9 ; -> LAB_1da8_0659
  1da8:066d  INC SI
  1da8:066e  CMP SI,word ptr [BP + 0xc]
  1da8:0671  JLE 0x1000:e0d4 ; -> LAB_1da8_0654
  1da8:0673  POP DI
  1da8:0674  POP SI
  1da8:0675  POP BP
  1da8:0676  RETF
;; ==== 1da8:0677 DFill  ; DFill(int, int, unsigned char)
  1da8:0677  PUSH BP
  1da8:0678  MOV BP,SP
  1da8:067a  SUB SP,0x8
  1da8:067d  PUSH SI
  1da8:067e  PUSH DI
  1da8:067f  MOV DI,word ptr [BP + 0x8]
  1da8:0682  PUSH DI
  1da8:0683  PUSH word ptr [BP + 0x6]
  1da8:0686  NOP
  1da8:0687  PUSH CS
  1da8:0688  CALL 0x1000:e755 ; -> GPixF
  1da8:068b  POP CX
  1da8:068c  POP CX
  1da8:068d  MOV byte ptr [BP + -0x1],AL
  1da8:0690  MOV AL,byte ptr [BP + -0x1]
  1da8:0693  CMP AL,byte ptr [BP + 0xa]
  1da8:0696  JNZ 0x1000:e11b ; -> LAB_1da8_069b
  1da8:0698  JMP 0x1000:e205 ; -> LAB_1da8_0785
  1da8:069b  MOV AX,word ptr [BP + 0x6]
  1da8:069e  MOV word ptr [BP + -0x6],AX
  1da8:06a1  MOV AX,word ptr [BP + 0x6]
  1da8:06a4  MOV word ptr [BP + -0x8],AX
  1da8:06a7  MOV SI,word ptr [BP + 0x6]
  1da8:06aa  JMP 0x1000:e13e ; -> LAB_1da8_06be
  1da8:06ac  MOV AL,byte ptr [BP + 0xa]
  1da8:06af  PUSH AX
  1da8:06b0  PUSH DI
  1da8:06b1  PUSH SI
  1da8:06b2  NOP
  1da8:06b3  PUSH CS
  1da8:06b4  CALL 0x1000:e6fe ; -> SPixF
  1da8:06b7  ADD SP,0x6
  1da8:06ba  MOV word ptr [BP + -0x6],SI
  1da8:06bd  DEC SI
  1da8:06be  PUSH DI
  1da8:06bf  PUSH SI
  1da8:06c0  NOP
  1da8:06c1  PUSH CS
  1da8:06c2  CALL 0x1000:e755 ; -> GPixF
  1da8:06c5  POP CX
  1da8:06c6  POP CX
  1da8:06c7  CMP AL,byte ptr [BP + -0x1]
  1da8:06ca  JNZ 0x1000:e152 ; -> LAB_1da8_06d2
  1da8:06cc  CMP SI,word ptr [0x5e52] ; -> VPX1
  1da8:06d0  JGE 0x1000:e12c ; -> LAB_1da8_06ac
  1da8:06d2  MOV AX,word ptr [BP + 0x6]
  1da8:06d5  CMP AX,word ptr [0x5e56] ; -> VPX2
  1da8:06d9  JGE 0x1000:e189 ; -> LAB_1da8_0709
  1da8:06db  MOV AX,word ptr [BP + 0x6]
  1da8:06de  INC AX
  1da8:06df  MOV SI,AX
  1da8:06e1  JMP 0x1000:e175 ; -> LAB_1da8_06f5
  1da8:06e3  MOV AL,byte ptr [BP + 0xa]
  1da8:06e6  PUSH AX
  1da8:06e7  PUSH DI
  1da8:06e8  PUSH SI
  1da8:06e9  NOP
  1da8:06ea  PUSH CS
  1da8:06eb  CALL 0x1000:e6fe ; -> SPixF
  1da8:06ee  ADD SP,0x6
  1da8:06f1  MOV word ptr [BP + -0x8],SI
  1da8:06f4  INC SI
  1da8:06f5  PUSH DI
  1da8:06f6  PUSH SI
  1da8:06f7  NOP
  1da8:06f8  PUSH CS
  1da8:06f9  CALL 0x1000:e755 ; -> GPixF
  1da8:06fc  POP CX
  1da8:06fd  POP CX
  1da8:06fe  CMP AL,byte ptr [BP + -0x1]
  1da8:0701  JNZ 0x1000:e189 ; -> LAB_1da8_0709
  1da8:0703  CMP SI,word ptr [0x5e56] ; -> VPX2
  1da8:0707  JLE 0x1000:e163 ; -> LAB_1da8_06e3
  1da8:0709  CMP DI,word ptr [0x5e54] ; -> VPY1
  1da8:070d  JLE 0x1000:e1c7 ; -> LAB_1da8_0747
  1da8:070f  MOV AX,word ptr [BP + -0x6]
  1da8:0712  MOV word ptr [BP + -0x4],AX
  1da8:0715  JMP 0x1000:e1bf ; -> LAB_1da8_073f
  1da8:0717  MOV AX,DI
  1da8:0719  DEC AX
  1da8:071a  PUSH AX
  1da8:071b  PUSH word ptr [BP + -0x4]
  1da8:071e  NOP
  1da8:071f  PUSH CS
  1da8:0720  CALL 0x1000:e755 ; -> GPixF
  1da8:0723  POP CX
  1da8:0724  POP CX
  1da8:0725  CMP AL,byte ptr [BP + -0x1]
  1da8:0728  JNZ 0x1000:e1bc ; -> LAB_1da8_073c
  1da8:072a  MOV AL,byte ptr [BP + 0xa]
  1da8:072d  PUSH AX
  1da8:072e  MOV AX,DI
  1da8:0730  DEC AX
  1da8:0731  PUSH AX
  1da8:0732  PUSH word ptr [BP + -0x4]
  1da8:0735  PUSH CS
  1da8:0736  CALL 0x1000:e0f7 ; -> DFill
  1da8:0739  ADD SP,0x6
  1da8:073c  INC word ptr [BP + -0x4]
  1da8:073f  MOV AX,word ptr [BP + -0x4]
  1da8:0742  CMP AX,word ptr [BP + -0x8]
  1da8:0745  JLE 0x1000:e197 ; -> LAB_1da8_0717
  1da8:0747  CMP DI,word ptr [0x5e58] ; -> VPY2
  1da8:074b  JGE 0x1000:e205 ; -> LAB_1da8_0785
  1da8:074d  MOV AX,word ptr [BP + -0x6]
  1da8:0750  MOV word ptr [BP + -0x4],AX
  1da8:0753  JMP 0x1000:e1fd ; -> LAB_1da8_077d
  1da8:0755  MOV AX,DI
  1da8:0757  INC AX
  1da8:0758  PUSH AX
  1da8:0759  PUSH word ptr [BP + -0x4]
  1da8:075c  NOP
  1da8:075d  PUSH CS
  1da8:075e  CALL 0x1000:e755 ; -> GPixF
  1da8:0761  POP CX
  1da8:0762  POP CX
  1da8:0763  CMP AL,byte ptr [BP + -0x1]
  1da8:0766  JNZ 0x1000:e1fa ; -> LAB_1da8_077a
  1da8:0768  MOV AL,byte ptr [BP + 0xa]
  1da8:076b  PUSH AX
  1da8:076c  MOV AX,DI
  1da8:076e  INC AX
  1da8:076f  PUSH AX
  1da8:0770  PUSH word ptr [BP + -0x4]
  1da8:0773  PUSH CS
  1da8:0774  CALL 0x1000:e0f7 ; -> DFill
  1da8:0777  ADD SP,0x6
  1da8:077a  INC word ptr [BP + -0x4]
  1da8:077d  MOV AX,word ptr [BP + -0x4]
  1da8:0780  CMP AX,word ptr [BP + -0x8]
  1da8:0783  JLE 0x1000:e1d5 ; -> LAB_1da8_0755
  1da8:0785  POP DI
  1da8:0786  POP SI
  1da8:0787  MOV SP,BP
  1da8:0789  POP BP
  1da8:078a  RETF
;; ==== 1da8:078b ClPage  ; ClPage()
  1da8:078b  PUSH BP
  1da8:078c  MOV BP,SP
  1da8:078e  MOV AL,0x0
  1da8:0790  PUSH AX
  1da8:0791  MOV AX,0xc7
  1da8:0794  PUSH AX
  1da8:0795  MOV AX,0x13f
  1da8:0798  PUSH AX
  1da8:0799  XOR AX,AX
  1da8:079b  PUSH AX
  1da8:079c  XOR AX,AX
  1da8:079e  PUSH AX
  1da8:079f  PUSH CS
  1da8:07a0  CALL 0x1000:e022 ; -> DBox
  1da8:07a3  ADD SP,0xa
  1da8:07a6  POP BP
  1da8:07a7  RETF
;; ==== 1da8:07a8 DefFont  ; DefFont()
  1da8:07a8  PUSH BP
  1da8:07a9  MOV BP,SP
  1da8:07ab  PUSH SI
  1da8:07ac  PUSH DI
  1da8:07ad  XOR SI,SI
  1da8:07af  JMP 0x1000:e28e ; -> LAB_1da8_080e
  1da8:07b1  MOV BX,SI
  1da8:07b3  SHL BX,0x1
  1da8:07b5  SHL BX,0x1
  1da8:07b7  MOV word ptr [BX + 0x5e5c],0x0 ; -> DAT_2729_5e5c
  1da8:07bd  MOV word ptr [BX + 0x5e5a],0x0 ; -> FnBas
  1da8:07c3  XOR DI,DI
  1da8:07c5  JMP 0x1000:e288 ; -> LAB_1da8_0808
  1da8:07c7  MOV BX,SI
  1da8:07c9  SHL BX,0x1
  1da8:07cb  SHL BX,0x1
  1da8:07cd  MOV AX,word ptr [BX + 0x5e5c] ; -> DAT_2729_5e5c
  1da8:07d1  MOV DX,word ptr [BX + 0x5e5a] ; -> FnBas
  1da8:07d5  SHL DX,0x1
  1da8:07d7  RCL AX,0x1
  1da8:07d9  MOV BX,SI
  1da8:07db  SHL BX,0x1
  1da8:07dd  SHL BX,0x1
  1da8:07df  MOV word ptr [BX + 0x5e5c],AX ; -> DAT_2729_5e5c
  1da8:07e3  MOV word ptr [BX + 0x5e5a],DX ; -> FnBas
  1da8:07e7  MOV BX,SI
  1da8:07e9  SHL BX,0x1
  1da8:07eb  SHL BX,0x1
  1da8:07ed  LES BX,[BX + 0x5ee7] ; -> DAT_2729_5ee7
  1da8:07f1  CMP byte ptr ES:[BX + DI],0x20 ; -> s_nn_x_x_x_xx_x_x_x_x_xx_2729_5f70+3
  1da8:07f5  JZ 0x1000:e287 ; -> LAB_1da8_0807
  1da8:07f7  MOV BX,SI
  1da8:07f9  SHL BX,0x1
  1da8:07fb  SHL BX,0x1
  1da8:07fd  OR word ptr [BX + 0x5e5a],0x1 ; -> FnBas
  1da8:0802  OR word ptr [BX + 0x5e5c],0x0 ; -> DAT_2729_5e5c
  1da8:0807  INC DI
  1da8:0808  CMP DI,0x20
  1da8:080b  JL 0x1000:e247 ; -> LAB_1da8_07c7
  1da8:080d  INC SI
  1da8:080e  CMP SI,0x23
  1da8:0811  JL 0x1000:e231 ; -> LAB_1da8_07b1
  1da8:0813  MOV byte ptr [0x5ee6],0x1 ; -> FntDef
  1da8:0818  POP DI
  1da8:0819  POP SI
  1da8:081a  POP BP
  1da8:081b  RETF
;; ==== 1da8:081c COut  ; COut(unsigned char, int, int, unsigned char, int)
  1da8:081c  PUSH BP
  1da8:081d  MOV BP,SP
  1da8:081f  SUB SP,0x4
  1da8:0822  PUSH SI
  1da8:0823  PUSH DI
  1da8:0824  MOV AL,[0x5ee6] ; -> FntDef
  1da8:0827  MOV AH,0x0
  1da8:0829  OR AX,AX
  1da8:082b  JNZ 0x1000:e2b1 ; -> LAB_1da8_0831
  1da8:082d  PUSH CS
  1da8:082e  CALL 0x1000:e228 ; -> DefFont
  1da8:0831  XOR AX,AX
  1da8:0833  MOV DX,0x7a
  1da8:0836  PUSH AX
  1da8:0837  PUSH DX
  1da8:0838  XOR AX,AX
  1da8:083a  MOV DX,0x61
  1da8:083d  PUSH AX
  1da8:083e  PUSH DX
  1da8:083f  MOV AL,byte ptr [BP + 0x6]
  1da8:0842  MOV AH,0x0
  1da8:0844  CWD
  1da8:0845  PUSH DX
  1da8:0846  PUSH AX
  1da8:0847  CALLF 0x1000:d326 ; -> Inside
  1da8:084c  ADD SP,0xc
  1da8:084f  OR AL,AL
  1da8:0851  JZ 0x1000:e2db ; -> LAB_1da8_085b
  1da8:0853  MOV AL,byte ptr [BP + 0x6]
  1da8:0856  ADD AL,0xe0
  1da8:0858  MOV byte ptr [BP + 0x6],AL
  1da8:085b  CMP byte ptr [BP + 0x6],0x7c
  1da8:085f  JNZ 0x1000:e2e5 ; -> LAB_1da8_0865
  1da8:0861  MOV byte ptr [BP + 0x6],0x26
  1da8:0865  CMP byte ptr [BP + 0x6],0x84
  1da8:0869  JZ 0x1000:e2f1 ; -> LAB_1da8_0871
  1da8:086b  CMP byte ptr [BP + 0x6],0x8e
  1da8:086f  JNZ 0x1000:e2f5 ; -> LAB_1da8_0875
  1da8:0871  MOV byte ptr [BP + 0x6],0x63
  1da8:0875  CMP byte ptr [BP + 0x6],0x94
  1da8:0879  JZ 0x1000:e301 ; -> LAB_1da8_0881
  1da8:087b  CMP byte ptr [BP + 0x6],0x99
  1da8:087f  JNZ 0x1000:e305 ; -> LAB_1da8_0885
  1da8:0881  MOV byte ptr [BP + 0x6],0x64
  1da8:0885  CMP byte ptr [BP + 0x6],0x81
  1da8:0889  JZ 0x1000:e311 ; -> LAB_1da8_0891
  1da8:088b  CMP byte ptr [BP + 0x6],0x9a
  1da8:088f  JNZ 0x1000:e315 ; -> LAB_1da8_0895
  1da8:0891  MOV byte ptr [BP + 0x6],0x65
  1da8:0895  CMP byte ptr [BP + 0x6],0xf8
  1da8:0899  JNZ 0x1000:e31f ; -> LAB_1da8_089f
  1da8:089b  MOV byte ptr [BP + 0x6],0x40
  1da8:089f  XOR AX,AX
  1da8:08a1  MOV DX,0x65
  1da8:08a4  PUSH AX
  1da8:08a5  PUSH DX
  1da8:08a6  XOR AX,AX
  1da8:08a8  MOV DX,0x20
  1da8:08ab  PUSH AX
  1da8:08ac  PUSH DX
  1da8:08ad  MOV AL,byte ptr [BP + 0x6]
  1da8:08b0  MOV AH,0x0
  1da8:08b2  CWD
  1da8:08b3  PUSH DX
  1da8:08b4  PUSH AX
  1da8:08b5  CALLF 0x1000:d326 ; -> Inside
  1da8:08ba  ADD SP,0xc
  1da8:08bd  OR AL,AL
  1da8:08bf  JNZ 0x1000:e344 ; -> LAB_1da8_08c4
  1da8:08c1  JMP 0x1000:e44b ; -> LAB_1da8_09cb
  1da8:08c4  MOV AL,byte ptr [BP + 0x6]
  1da8:08c7  ADD AL,0xe0
  1da8:08c9  MOV byte ptr [BP + 0x6],AL
  1da8:08cc  XOR SI,SI
  1da8:08ce  JMP 0x1000:e416 ; -> LAB_1da8_0996
  1da8:08d1  MOV AL,byte ptr [BP + 0x6]
  1da8:08d4  MOV AH,0x0
  1da8:08d6  MOV BX,0xa
  1da8:08d9  CWD
  1da8:08da  IDIV BX
  1da8:08dc  MOV DX,0x5
  1da8:08df  IMUL DX
  1da8:08e1  ADD AX,SI
  1da8:08e3  SHL AX,0x1
  1da8:08e5  SHL AX,0x1
  1da8:08e7  MOV BX,AX
  1da8:08e9  MOV AX,word ptr [BX + 0x5e5c] ; -> DAT_2729_5e5c
  1da8:08ed  MOV DX,word ptr [BX + 0x5e5a] ; -> FnBas
  1da8:08f1  MOV word ptr [BP + -0x2],AX
  1da8:08f4  MOV word ptr [BP + -0x4],DX
  1da8:08f7  MOV AL,byte ptr [BP + 0x6]
  1da8:08fa  MOV AH,0x0
  1da8:08fc  MOV BX,0xa
  1da8:08ff  CWD
  1da8:0900  IDIV BX
  1da8:0902  MOV AX,0x9
  1da8:0905  SUB AX,DX
  1da8:0907  MOV DX,0x3
  1da8:090a  IMUL DX
  1da8:090c  MOV DX,word ptr [BP + -0x2]
  1da8:090f  PUSH AX
  1da8:0910  MOV AX,word ptr [BP + -0x4]
  1da8:0913  POP CX
  1da8:0914  CALLF 0x1000:164a ; -> LXURSH@
  1da8:0919  MOV word ptr [BP + -0x2],DX
  1da8:091c  MOV word ptr [BP + -0x4],AX
  1da8:091f  XOR DI,DI
  1da8:0921  JMP 0x1000:e410 ; -> LAB_1da8_0990
  1da8:0923  MOV AX,word ptr [BP + -0x2]
  1da8:0926  MOV DX,word ptr [BP + -0x4]
  1da8:0929  AND DX,0x1
  1da8:092c  AND AX,0x0
  1da8:092f  OR DX,AX
  1da8:0931  JZ 0x1000:e3ce ; -> LAB_1da8_094e
  1da8:0933  MOV AL,byte ptr [BP + 0xc]
  1da8:0936  PUSH AX
  1da8:0937  MOV AX,word ptr [BP + 0xa]
  1da8:093a  ADD AX,SI
  1da8:093c  PUSH AX
  1da8:093d  MOV AX,word ptr [BP + 0x8]
  1da8:0940  ADD AX,0x2
  1da8:0943  SUB AX,DI
  1da8:0945  PUSH AX
  1da8:0946  NOP
  1da8:0947  PUSH CS
  1da8:0948  CALL 0x1000:e6fe ; -> SPixF
  1da8:094b  ADD SP,0x6
  1da8:094e  MOV AX,word ptr [BP + -0x2]
  1da8:0951  MOV DX,word ptr [BP + -0x4]
  1da8:0954  AND DX,0x1
  1da8:0957  AND AX,0x0
  1da8:095a  OR DX,AX
  1da8:095c  JNZ 0x1000:e3ff ; -> LAB_1da8_097f
  1da8:095e  CMP word ptr [BP + 0xe],0x0
  1da8:0962  JL 0x1000:e3ff ; -> LAB_1da8_097f
  1da8:0964  MOV AL,byte ptr [BP + 0xe]
  1da8:0967  PUSH AX
  1da8:0968  MOV AX,word ptr [BP + 0xa]
  1da8:096b  ADD AX,SI
  1da8:096d  PUSH AX
  1da8:096e  MOV AX,word ptr [BP + 0x8]
  1da8:0971  ADD AX,0x2
  1da8:0974  SUB AX,DI
  1da8:0976  PUSH AX
  1da8:0977  NOP
  1da8:0978  PUSH CS
  1da8:0979  CALL 0x1000:e6fe ; -> SPixF
  1da8:097c  ADD SP,0x6
  1da8:097f  MOV AX,word ptr [BP + -0x2]
  1da8:0982  MOV DX,word ptr [BP + -0x4]
  1da8:0985  SHR AX,0x1
  1da8:0987  RCR DX,0x1
  1da8:0989  MOV word ptr [BP + -0x2],AX
  1da8:098c  MOV word ptr [BP + -0x4],DX
  1da8:098f  INC DI
  1da8:0990  CMP DI,0x3
  1da8:0993  JL 0x1000:e3a3 ; -> LAB_1da8_0923
  1da8:0995  INC SI
  1da8:0996  CMP SI,0x5
  1da8:0999  JGE 0x1000:e41e ; -> LAB_1da8_099e
  1da8:099b  JMP 0x1000:e351 ; -> LAB_1da8_08d1
  1da8:099e  CMP word ptr [BP + 0xe],0x0
  1da8:09a2  JL 0x1000:e447 ; -> LAB_1da8_09c7
  1da8:09a4  MOV AL,byte ptr [BP + 0xe]
  1da8:09a7  PUSH AX
  1da8:09a8  MOV AX,word ptr [BP + 0xa]
  1da8:09ab  ADD AX,0x4
  1da8:09ae  PUSH AX
  1da8:09af  MOV AX,word ptr [BP + 0x8]
  1da8:09b2  ADD AX,0x3
  1da8:09b5  PUSH AX
  1da8:09b6  PUSH word ptr [BP + 0xa]
  1da8:09b9  MOV AX,word ptr [BP + 0x8]
  1da8:09bc  ADD AX,0x3
  1da8:09bf  PUSH AX
  1da8:09c0  PUSH CS
  1da8:09c1  CALL 0x1000:df91 ; -> DFrame
  1da8:09c4  ADD SP,0xa
  1da8:09c7  MOV AL,0x1
  1da8:09c9  JMP 0x1000:e44f ; -> LAB_1da8_09cf
  1da8:09cb  MOV AL,0x0
  1da8:09cd  JMP 0x1000:e449 ; -> LAB_1da8_09c9
  1da8:09cf  POP DI
  1da8:09d0  POP SI
  1da8:09d1  MOV SP,BP
  1da8:09d3  POP BP
  1da8:09d4  RETF
;; ==== 1da8:09d5 CSLen  ; CSLen(unsigned char*)
  1da8:09d5  PUSH BP
  1da8:09d6  MOV BP,SP
  1da8:09d8  PUSH SI
  1da8:09d9  XOR SI,SI
  1da8:09db  MOV AX,word ptr [BP + 0x6]
  1da8:09de  OR AX,word ptr [BP + 0x8]
  1da8:09e1  JNZ 0x1000:e467 ; -> LAB_1da8_09e7
  1da8:09e3  XOR AX,AX
  1da8:09e5  JMP 0x1000:e49a ; -> LAB_1da8_0a1a
  1da8:09e7  JMP 0x1000:e488 ; -> LAB_1da8_0a08
  1da8:09e9  LES BX,[BP + 0x6]
  1da8:09ec  CMP byte ptr ES:[BX],0x80
  1da8:09f0  JZ 0x1000:e47b ; -> LAB_1da8_09fb
  1da8:09f2  LES BX,[BP + 0x6]
  1da8:09f5  CMP byte ptr ES:[BX],0xe8
  1da8:09f9  JNZ 0x1000:e481 ; -> LAB_1da8_0a01
  1da8:09fb  ADD word ptr [BP + 0x6],0x2
  1da8:09ff  JMP 0x1000:e488 ; -> LAB_1da8_0a08
  1da8:0a01  LES BX,[BP + 0x6]
  1da8:0a04  INC word ptr [BP + 0x6]
  1da8:0a07  INC SI
  1da8:0a08  LES BX,[BP + 0x6]
  1da8:0a0b  CMP byte ptr ES:[BX],0x0
  1da8:0a0f  JZ 0x1000:e496 ; -> LAB_1da8_0a16
  1da8:0a11  CMP SI,0x50
  1da8:0a14  JL 0x1000:e469 ; -> LAB_1da8_09e9
  1da8:0a16  MOV AX,SI
  1da8:0a18  JMP 0x1000:e465 ; -> LAB_1da8_09e5
  1da8:0a1a  POP SI
  1da8:0a1b  POP BP
  1da8:0a1c  RETF
;; ==== 1da8:0a1d SOut  ; SOut(unsigned char*, int, int, unsigned char, int, unsigned char)
  1da8:0a1d  PUSH BP
  1da8:0a1e  MOV BP,SP
  1da8:0a20  PUSH SI
  1da8:0a21  PUSH DI
  1da8:0a22  MOV SI,word ptr [BP + 0xa]
  1da8:0a25  XOR DI,DI
  1da8:0a27  CMP byte ptr [BP + 0x12],0x0
  1da8:0a2b  JZ 0x1000:e4e4 ; -> LAB_1da8_0a64
  1da8:0a2d  PUSH word ptr [BP + 0x8]
  1da8:0a30  PUSH word ptr [BP + 0x6]
  1da8:0a33  PUSH CS
  1da8:0a34  CALL 0x1000:e455 ; -> CSLen
  1da8:0a37  POP CX
  1da8:0a38  POP CX
  1da8:0a39  PUSH AX
  1da8:0a3a  CMP byte ptr [BP + 0x12],0x2
  1da8:0a3e  JNZ 0x1000:e4c5 ; -> LAB_1da8_0a45
  1da8:0a40  MOV AX,0x1
  1da8:0a43  JMP 0x1000:e4c7 ; -> LAB_1da8_0a47
  1da8:0a45  XOR AX,AX
  1da8:0a47  SHL AX,0x1
  1da8:0a49  ADD AX,0x2
  1da8:0a4c  MOV DX,AX
  1da8:0a4e  POP AX
  1da8:0a4f  IMUL DX
  1da8:0a51  PUSH AX
  1da8:0a52  CMP byte ptr [BP + 0x12],0x2
  1da8:0a56  JNZ 0x1000:e4dd ; -> LAB_1da8_0a5d
  1da8:0a58  MOV AX,0x1
  1da8:0a5b  JMP 0x1000:e4df ; -> LAB_1da8_0a5f
  1da8:0a5d  XOR AX,AX
  1da8:0a5f  POP DX
  1da8:0a60  SUB AX,DX
  1da8:0a62  ADD SI,AX
  1da8:0a64  JMP 0x1000:e51d ; -> LAB_1da8_0a9d
  1da8:0a66  LES BX,[BP + 0x6]
  1da8:0a69  CMP byte ptr ES:[BX],0x80
  1da8:0a6d  JNZ 0x1000:e4fd ; -> LAB_1da8_0a7d
  1da8:0a6f  INC word ptr [BP + 0x6]
  1da8:0a72  LES BX,[BP + 0x6]
  1da8:0a75  MOV AL,byte ptr ES:[BX]
  1da8:0a78  MOV byte ptr [BP + 0xe],AL
  1da8:0a7b  JMP 0x1000:e519 ; -> LAB_1da8_0a99
  1da8:0a7d  PUSH word ptr [BP + 0x10]
  1da8:0a80  MOV AL,byte ptr [BP + 0xe]
  1da8:0a83  PUSH AX
  1da8:0a84  PUSH word ptr [BP + 0xc]
  1da8:0a87  PUSH SI
  1da8:0a88  LES BX,[BP + 0x6]
  1da8:0a8b  MOV AL,byte ptr ES:[BX]
  1da8:0a8e  PUSH AX
  1da8:0a8f  PUSH CS
  1da8:0a90  CALL 0x1000:e29c ; -> COut
  1da8:0a93  ADD SP,0xa
  1da8:0a96  ADD SI,0x4
  1da8:0a99  INC word ptr [BP + 0x6]
  1da8:0a9c  INC DI
  1da8:0a9d  LES BX,[BP + 0x6]
  1da8:0aa0  CMP byte ptr ES:[BX],0x0
  1da8:0aa4  JZ 0x1000:e52b ; -> LAB_1da8_0aab
  1da8:0aa6  CMP DI,0x50
  1da8:0aa9  JL 0x1000:e4e6 ; -> LAB_1da8_0a66
  1da8:0aab  POP DI
  1da8:0aac  POP SI
  1da8:0aad  POP BP
  1da8:0aae  RETF
;; ==== 1da8:0aaf SOutS  ; SOutS(unsigned char*, int, int, unsigned char, unsigned char, unsigned char)
  1da8:0aaf  PUSH BP
  1da8:0ab0  MOV BP,SP
  1da8:0ab2  PUSH SI
  1da8:0ab3  PUSH DI
  1da8:0ab4  MOV SI,word ptr [BP + 0xa]
  1da8:0ab7  MOV DI,word ptr [BP + 0xc]
  1da8:0aba  MOV AL,byte ptr [BP + 0x12]
  1da8:0abd  PUSH AX
  1da8:0abe  MOV AX,0xffff
  1da8:0ac1  PUSH AX
  1da8:0ac2  MOV AL,byte ptr [BP + 0x10]
  1da8:0ac5  PUSH AX
  1da8:0ac6  MOV AX,DI
  1da8:0ac8  INC AX
  1da8:0ac9  PUSH AX
  1da8:0aca  MOV AX,SI
  1da8:0acc  INC AX
  1da8:0acd  PUSH AX
  1da8:0ace  PUSH word ptr [BP + 0x8]
  1da8:0ad1  PUSH word ptr [BP + 0x6]
  1da8:0ad4  PUSH CS
  1da8:0ad5  CALL 0x1000:e49d ; -> SOut
  1da8:0ad8  ADD SP,0xe
  1da8:0adb  MOV AL,byte ptr [BP + 0x12]
  1da8:0ade  PUSH AX
  1da8:0adf  MOV AX,0xffff
  1da8:0ae2  PUSH AX
  1da8:0ae3  MOV AL,byte ptr [BP + 0xe]
  1da8:0ae6  PUSH AX
  1da8:0ae7  PUSH DI
  1da8:0ae8  PUSH SI
  1da8:0ae9  PUSH word ptr [BP + 0x8]
  1da8:0aec  PUSH word ptr [BP + 0x6]
  1da8:0aef  PUSH CS
  1da8:0af0  CALL 0x1000:e49d ; -> SOut
  1da8:0af3  ADD SP,0xe
  1da8:0af6  POP DI
  1da8:0af7  POP SI
  1da8:0af8  POP BP
  1da8:0af9  RETF
;; ==== 1da8:0afa TOut  ; TOut(unsigned char*, int, int, unsigned char, int, unsigned char)
  1da8:0afa  PUSH BP
  1da8:0afb  MOV BP,SP
  1da8:0afd  SUB SP,0x4
  1da8:0b00  PUSH SI
  1da8:0b01  PUSH DI
  1da8:0b02  MOV DI,word ptr [BP + 0xa]
  1da8:0b05  MOV SI,word ptr [BP + 0xc]
  1da8:0b08  MOV AX,word ptr [BP + 0x8]
  1da8:0b0b  MOV DX,word ptr [BP + 0x6]
  1da8:0b0e  MOV word ptr [BP + -0x2],AX
  1da8:0b11  MOV word ptr [BP + -0x4],DX
  1da8:0b14  JMP 0x1000:e5da ; -> LAB_1da8_0b5a
  1da8:0b16  LES BX,[BP + -0x4]
  1da8:0b19  CMP byte ptr ES:[BX],0x7c
  1da8:0b1d  JNZ 0x1000:e5d7 ; -> LAB_1da8_0b57
  1da8:0b1f  LES BX,[BP + -0x4]
  1da8:0b22  MOV byte ptr ES:[BX],0x0
  1da8:0b26  MOV AL,byte ptr [BP + 0x12]
  1da8:0b29  PUSH AX
  1da8:0b2a  PUSH word ptr [BP + 0x10]
  1da8:0b2d  MOV AL,byte ptr [BP + 0xe]
  1da8:0b30  PUSH AX
  1da8:0b31  PUSH SI
  1da8:0b32  PUSH DI
  1da8:0b33  PUSH word ptr [BP + 0x8]
  1da8:0b36  PUSH word ptr [BP + 0x6]
  1da8:0b39  PUSH CS
  1da8:0b3a  CALL 0x1000:e49d ; -> SOut
  1da8:0b3d  ADD SP,0xe
  1da8:0b40  LES BX,[BP + -0x4]
  1da8:0b43  MOV byte ptr ES:[BX],0x7c
  1da8:0b47  ADD SI,0x6
  1da8:0b4a  MOV AX,word ptr [BP + -0x2]
  1da8:0b4d  MOV DX,word ptr [BP + -0x4]
  1da8:0b50  INC DX
  1da8:0b51  MOV word ptr [BP + 0x8],AX
  1da8:0b54  MOV word ptr [BP + 0x6],DX
  1da8:0b57  INC word ptr [BP + -0x4]
  1da8:0b5a  LES BX,[BP + -0x4]
  1da8:0b5d  CMP byte ptr ES:[BX],0x0
  1da8:0b61  JNZ 0x1000:e596 ; -> LAB_1da8_0b16
  1da8:0b63  MOV AL,byte ptr [BP + 0x12]
  1da8:0b66  PUSH AX
  1da8:0b67  PUSH word ptr [BP + 0x10]
  1da8:0b6a  MOV AL,byte ptr [BP + 0xe]
  1da8:0b6d  PUSH AX
  1da8:0b6e  PUSH SI
  1da8:0b6f  PUSH DI
  1da8:0b70  PUSH word ptr [BP + 0x8]
  1da8:0b73  PUSH word ptr [BP + 0x6]
  1da8:0b76  PUSH CS
  1da8:0b77  CALL 0x1000:e49d ; -> SOut
  1da8:0b7a  ADD SP,0xe
  1da8:0b7d  POP DI
  1da8:0b7e  POP SI
  1da8:0b7f  MOV SP,BP
  1da8:0b81  POP BP
  1da8:0b82  RETF
;; ==== 1da8:0b83 TOutS  ; TOutS(unsigned char*, int, int, unsigned char, int, unsigned char)
  1da8:0b83  PUSH BP
  1da8:0b84  MOV BP,SP
  1da8:0b86  SUB SP,0x4
  1da8:0b89  PUSH SI
  1da8:0b8a  PUSH DI
  1da8:0b8b  MOV DI,word ptr [BP + 0xa]
  1da8:0b8e  MOV SI,word ptr [BP + 0xc]
  1da8:0b91  MOV AX,word ptr [BP + 0x8]
  1da8:0b94  MOV DX,word ptr [BP + 0x6]
  1da8:0b97  MOV word ptr [BP + -0x2],AX
  1da8:0b9a  MOV word ptr [BP + -0x4],DX
  1da8:0b9d  JMP 0x1000:e664 ; -> LAB_1da8_0be4
  1da8:0b9f  LES BX,[BP + -0x4]
  1da8:0ba2  CMP byte ptr ES:[BX],0x7c
  1da8:0ba6  JNZ 0x1000:e661 ; -> LAB_1da8_0be1
  1da8:0ba8  LES BX,[BP + -0x4]
  1da8:0bab  MOV byte ptr ES:[BX],0x0
  1da8:0baf  MOV AL,byte ptr [BP + 0x12]
  1da8:0bb2  PUSH AX
  1da8:0bb3  MOV AL,byte ptr [BP + 0x10]
  1da8:0bb6  PUSH AX
  1da8:0bb7  MOV AL,byte ptr [BP + 0xe]
  1da8:0bba  PUSH AX
  1da8:0bbb  PUSH SI
  1da8:0bbc  PUSH DI
  1da8:0bbd  PUSH word ptr [BP + 0x8]
  1da8:0bc0  PUSH word ptr [BP + 0x6]
  1da8:0bc3  PUSH CS
  1da8:0bc4  CALL 0x1000:e52f ; -> SOutS
  1da8:0bc7  ADD SP,0xe
  1da8:0bca  LES BX,[BP + -0x4]
  1da8:0bcd  MOV byte ptr ES:[BX],0x7c
  1da8:0bd1  ADD SI,0x6
  1da8:0bd4  MOV AX,word ptr [BP + -0x2]
  1da8:0bd7  MOV DX,word ptr [BP + -0x4]
  1da8:0bda  INC DX
  1da8:0bdb  MOV word ptr [BP + 0x8],AX
  1da8:0bde  MOV word ptr [BP + 0x6],DX
  1da8:0be1  INC word ptr [BP + -0x4]
  1da8:0be4  LES BX,[BP + -0x4]
  1da8:0be7  CMP byte ptr ES:[BX],0x0
  1da8:0beb  JNZ 0x1000:e61f ; -> LAB_1da8_0b9f
  1da8:0bed  MOV AL,byte ptr [BP + 0x12]
  1da8:0bf0  PUSH AX
  1da8:0bf1  MOV AL,byte ptr [BP + 0x10]
  1da8:0bf4  PUSH AX
  1da8:0bf5  MOV AL,byte ptr [BP + 0xe]
  1da8:0bf8  PUSH AX
  1da8:0bf9  PUSH SI
  1da8:0bfa  PUSH DI
  1da8:0bfb  PUSH word ptr [BP + 0x8]
  1da8:0bfe  PUSH word ptr [BP + 0x6]
  1da8:0c01  PUSH CS
  1da8:0c02  CALL 0x1000:e52f ; -> SOutS
  1da8:0c05  ADD SP,0xe
  1da8:0c08  POP DI
  1da8:0c09  POP SI
  1da8:0c0a  MOV SP,BP
  1da8:0c0c  POP BP
  1da8:0c0d  RETF
;; ==== 1da8:0c0e TOutSt  ; TOutSt(unsigned char*, int*, int*)
  1da8:0c0e  PUSH BP
  1da8:0c0f  MOV BP,SP
  1da8:0c11  PUSH SI
  1da8:0c12  XOR SI,SI
  1da8:0c14  LES BX,[BP + 0xa]
  1da8:0c17  MOV word ptr ES:[BX],0x0
  1da8:0c1c  LES BX,[BP + 0xe]
  1da8:0c1f  MOV word ptr ES:[BX],0x1
  1da8:0c24  JMP 0x1000:e6c9 ; -> LAB_1da8_0c49
  1da8:0c26  INC SI
  1da8:0c27  LES BX,[BP + 0xa]
  1da8:0c2a  CMP word ptr ES:[BX],SI
  1da8:0c2d  JGE 0x1000:e6b5 ; -> LAB_1da8_0c35
  1da8:0c2f  LES BX,[BP + 0xa]
  1da8:0c32  MOV word ptr ES:[BX],SI
  1da8:0c35  LES BX,[BP + 0x6]
  1da8:0c38  CMP byte ptr ES:[BX],0x7c
  1da8:0c3c  JNZ 0x1000:e6c6 ; -> LAB_1da8_0c46
  1da8:0c3e  XOR SI,SI
  1da8:0c40  LES BX,[BP + 0xe]
  1da8:0c43  INC word ptr ES:[BX]
  1da8:0c46  INC word ptr [BP + 0x6]
  1da8:0c49  LES BX,[BP + 0x6]
  1da8:0c4c  CMP byte ptr ES:[BX],0x0
  1da8:0c50  JNZ 0x1000:e6a6 ; -> LAB_1da8_0c26
  1da8:0c52  POP SI
  1da8:0c53  POP BP
  1da8:0c54  RETF
;; ==== 1da8:0c55 FUN_1da8_0c55
  1da8:0c55  PUSH BP
  1da8:0c56  MOV BP,SP
  1da8:0c58  MOV AX,[0x5e46] ; -> MaxX
  1da8:0c5b  MOV [0x5e4e],AX ; -> MxVPX2
  1da8:0c5e  MOV AX,[0x5e48] ; -> MaxY
  1da8:0c61  MOV [0x5e50],AX ; -> MxVPY2
  1da8:0c64  MOV AX,[0x5e4a] ; -> MxVPX1
  1da8:0c67  MOV [0x5e52],AX ; -> VPX1
  1da8:0c6a  MOV AX,[0x5e4c] ; -> MxVPY1
  1da8:0c6d  MOV [0x5e54],AX ; -> VPY1
  1da8:0c70  MOV AX,[0x5e4e] ; -> MxVPX2
  1da8:0c73  MOV [0x5e56],AX ; -> VPX2
  1da8:0c76  MOV AX,[0x5e50] ; -> MxVPY2
  1da8:0c79  MOV [0x5e58],AX ; -> VPY2
  1da8:0c7c  POP BP
  1da8:0c7d  RETF
;; ==== 1da8:0c7e SPixF  ; SPixF(int, int, unsigned char)
  1da8:0c7e  PUSH BP
  1da8:0c7f  MOV BP,SP
  1da8:0c81  PUSH SI
  1da8:0c82  PUSH DI
  1da8:0c83  MOV SI,word ptr [BP + 0x6]
  1da8:0c86  MOV DI,word ptr [BP + 0x8]
  1da8:0c89  MOV AX,[0x5e56] ; -> VPX2
  1da8:0c8c  CWD
  1da8:0c8d  PUSH DX
  1da8:0c8e  PUSH AX
  1da8:0c8f  MOV AX,[0x5e52] ; -> VPX1
  1da8:0c92  CWD
  1da8:0c93  PUSH DX
  1da8:0c94  PUSH AX
  1da8:0c95  MOV AX,SI
  1da8:0c97  CWD
  1da8:0c98  PUSH DX
  1da8:0c99  PUSH AX
  1da8:0c9a  CALLF 0x1000:d326 ; -> Inside
  1da8:0c9f  ADD SP,0xc
  1da8:0ca2  OR AL,AL
  1da8:0ca4  JZ 0x1000:e751 ; -> LAB_1da8_0cd1
  1da8:0ca6  MOV AX,[0x5e58] ; -> VPY2
  1da8:0ca9  CWD
  1da8:0caa  PUSH DX
  1da8:0cab  PUSH AX
  1da8:0cac  MOV AX,[0x5e54] ; -> VPY1
  1da8:0caf  CWD
  1da8:0cb0  PUSH DX
  1da8:0cb1  PUSH AX
  1da8:0cb2  MOV AX,DI
  1da8:0cb4  CWD
  1da8:0cb5  PUSH DX
  1da8:0cb6  PUSH AX
  1da8:0cb7  CALLF 0x1000:d326 ; -> Inside
  1da8:0cbc  ADD SP,0xc
  1da8:0cbf  OR AL,AL
  1da8:0cc1  JZ 0x1000:e751 ; -> LAB_1da8_0cd1
  1da8:0cc3  MOV AL,byte ptr [BP + 0xa]
  1da8:0cc6  PUSH AX
  1da8:0cc7  PUSH DI
  1da8:0cc8  PUSH SI
  1da8:0cc9  CALLF 0x1000:02ad ; -> SPixA
  1da8:0cce  ADD SP,0x6
  1da8:0cd1  POP DI
  1da8:0cd2  POP SI
  1da8:0cd3  POP BP
  1da8:0cd4  RETF
;; ==== 1da8:0cd5 GPixF  ; GPixF(int, int)
  1da8:0cd5  PUSH BP
  1da8:0cd6  MOV BP,SP
  1da8:0cd8  PUSH SI
  1da8:0cd9  PUSH DI
  1da8:0cda  MOV SI,word ptr [BP + 0x6]
  1da8:0cdd  MOV DI,word ptr [BP + 0x8]
  1da8:0ce0  MOV AX,[0x5e4e] ; -> MxVPX2
  1da8:0ce3  CWD
  1da8:0ce4  PUSH DX
  1da8:0ce5  PUSH AX
  1da8:0ce6  MOV AX,[0x5e4a] ; -> MxVPX1
  1da8:0ce9  CWD
  1da8:0cea  PUSH DX
  1da8:0ceb  PUSH AX
  1da8:0cec  MOV AX,SI
  1da8:0cee  CWD
  1da8:0cef  PUSH DX
  1da8:0cf0  PUSH AX
  1da8:0cf1  CALLF 0x1000:d326 ; -> Inside
  1da8:0cf6  ADD SP,0xc
  1da8:0cf9  OR AL,AL
  1da8:0cfb  JZ 0x1000:e7a5 ; -> LAB_1da8_0d25
  1da8:0cfd  MOV AX,[0x5e50] ; -> MxVPY2
  1da8:0d00  CWD
  1da8:0d01  PUSH DX
  1da8:0d02  PUSH AX
  1da8:0d03  MOV AX,[0x5e4c] ; -> MxVPY1
  1da8:0d06  CWD
  1da8:0d07  PUSH DX
  1da8:0d08  PUSH AX
  1da8:0d09  MOV AX,DI
  1da8:0d0b  CWD
  1da8:0d0c  PUSH DX
  1da8:0d0d  PUSH AX
  1da8:0d0e  CALLF 0x1000:d326 ; -> Inside
  1da8:0d13  ADD SP,0xc
  1da8:0d16  OR AL,AL
  1da8:0d18  JZ 0x1000:e7a5 ; -> LAB_1da8_0d25
  1da8:0d1a  PUSH DI
  1da8:0d1b  PUSH SI
  1da8:0d1c  CALLF 0x1000:02dd ; -> GPixA
  1da8:0d21  POP CX
  1da8:0d22  POP CX
  1da8:0d23  JMP 0x1000:e7a9 ; -> LAB_1da8_0d29
  1da8:0d25  MOV AL,0x0
  1da8:0d27  JMP 0x1000:e7a3 ; -> LAB_1da8_0d23
  1da8:0d29  POP DI
  1da8:0d2a  POP SI
  1da8:0d2b  POP BP
  1da8:0d2c  RETF
