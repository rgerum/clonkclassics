;; ==== 1e7a:000d InitMouse  ; InitMouse()
  1e7a:000d  ENTER 0x10,0x0
  1e7a:0011  MOV word ptr [BP + -0x10],0x0
  1e7a:0016  PUSH SS
  1e7a:0017  LEA AX,[BP + -0x10]
  1e7a:001a  PUSH AX
  1e7a:001b  PUSH SS
  1e7a:001c  LEA AX,[BP + -0x10]
  1e7a:001f  PUSH AX
  1e7a:0020  PUSH 0x33
  1e7a:0022  CALLF 0x1000:2b90 ; -> int86
  1e7a:0027  ADD SP,0xa
  1e7a:002a  CMP word ptr [BP + -0x10],-0x1
  1e7a:002e  JNZ 0x1000:e7da ; -> LAB_1e7a_003a
  1e7a:0030  MOV byte ptr [0x7b74],0x1 ; -> MSON
  1e7a:0035  MOV AX,word ptr [BP + -0xe]
  1e7a:0038  JMP 0x1000:e7e3 ; -> LAB_1e7a_0043
  1e7a:003a  MOV byte ptr [0x7b74],0x0 ; -> MSON
  1e7a:003f  XOR AX,AX
  1e7a:0041  JMP 0x1000:e7d8 ; -> LAB_1e7a_0038
  1e7a:0043  LEAVE
  1e7a:0044  RETF
;; ==== 1e7a:0045 Mousebut  ; Mousebut()
  1e7a:0045  ENTER 0x10,0x0
  1e7a:0049  CMP byte ptr [0x7b74],0x0 ; -> MSON
  1e7a:004e  JZ 0x1000:e80e ; -> LAB_1e7a_006e
  1e7a:0050  MOV word ptr [BP + -0x10],0x3
  1e7a:0055  PUSH SS
  1e7a:0056  LEA AX,[BP + -0x10]
  1e7a:0059  PUSH AX
  1e7a:005a  PUSH SS
  1e7a:005b  LEA AX,[BP + -0x10]
  1e7a:005e  PUSH AX
  1e7a:005f  PUSH 0x33
  1e7a:0061  CALLF 0x1000:2b90 ; -> int86
  1e7a:0066  ADD SP,0xa
  1e7a:0069  MOV AL,byte ptr [BP + -0xe]
  1e7a:006c  JMP 0x1000:e812 ; -> LAB_1e7a_0072
  1e7a:006e  MOV AL,0x0
  1e7a:0070  JMP 0x1000:e80c ; -> LAB_1e7a_006c
  1e7a:0072  LEAVE
  1e7a:0073  RETF
;; ==== 1e7a:0074 MouseX  ; MouseX()
  1e7a:0074  ENTER 0x10,0x0
  1e7a:0078  CMP byte ptr [0x7b74],0x0 ; -> MSON
  1e7a:007d  JZ 0x1000:e83f ; -> LAB_1e7a_009f
  1e7a:007f  MOV word ptr [BP + -0x10],0x3
  1e7a:0084  PUSH SS
  1e7a:0085  LEA AX,[BP + -0x10]
  1e7a:0088  PUSH AX
  1e7a:0089  PUSH SS
  1e7a:008a  LEA AX,[BP + -0x10]
  1e7a:008d  PUSH AX
  1e7a:008e  PUSH 0x33
  1e7a:0090  CALLF 0x1000:2b90 ; -> int86
  1e7a:0095  ADD SP,0xa
  1e7a:0098  MOV AX,word ptr [BP + -0xc]
  1e7a:009b  SHR AX,0x1
  1e7a:009d  JMP 0x1000:e843 ; -> LAB_1e7a_00a3
  1e7a:009f  XOR AX,AX
  1e7a:00a1  JMP 0x1000:e83d ; -> LAB_1e7a_009d
  1e7a:00a3  LEAVE
  1e7a:00a4  RETF
;; ==== 1e7a:00a5 MouseY  ; MouseY()
  1e7a:00a5  ENTER 0x10,0x0
  1e7a:00a9  CMP byte ptr [0x7b74],0x0 ; -> MSON
  1e7a:00ae  JZ 0x1000:e86e ; -> LAB_1e7a_00ce
  1e7a:00b0  MOV word ptr [BP + -0x10],0x3
  1e7a:00b5  PUSH SS
  1e7a:00b6  LEA AX,[BP + -0x10]
  1e7a:00b9  PUSH AX
  1e7a:00ba  PUSH SS
  1e7a:00bb  LEA AX,[BP + -0x10]
  1e7a:00be  PUSH AX
  1e7a:00bf  PUSH 0x33
  1e7a:00c1  CALLF 0x1000:2b90 ; -> int86
  1e7a:00c6  ADD SP,0xa
  1e7a:00c9  MOV AX,word ptr [BP + -0xa]
  1e7a:00cc  JMP 0x1000:e872 ; -> LAB_1e7a_00d2
  1e7a:00ce  XOR AX,AX
  1e7a:00d0  JMP 0x1000:e86c ; -> LAB_1e7a_00cc
  1e7a:00d2  LEAVE
  1e7a:00d3  RETF
;; ==== 1e7a:00d4 DefCBA  ; DefCBA(int)
  1e7a:00d4  ENTER 0x8,0x0
  1e7a:00d8  MOV word ptr [BP + -0x6],0x0
  1e7a:00dd  JMP 0x1000:e8cf ; -> LAB_1e7a_012f
  1e7a:00df  MOV BX,word ptr [BP + -0x6]
  1e7a:00e2  MOV byte ptr [BX + 0x7b6a],0x0
  1e7a:00e7  MOV BX,word ptr [BP + 0x6]
  1e7a:00ea  SHL BX,0x3
  1e7a:00ed  ADD BX,word ptr [BP + -0x6]
  1e7a:00f0  SHL BX,0x2
  1e7a:00f3  MOV AX,word ptr [BX + 0x7b78]
  1e7a:00f7  MOV DX,word ptr [BX + 0x7b76]
  1e7a:00fb  MOV word ptr [BP + -0x2],AX
  1e7a:00fe  MOV word ptr [BP + -0x4],DX
  1e7a:0101  MOV word ptr [BP + -0x8],0x0
  1e7a:0106  JMP 0x1000:e8c6 ; -> LAB_1e7a_0126
  1e7a:0108  MOV BX,word ptr [BP + -0x6]
  1e7a:010b  SHL byte ptr [BX + 0x7b6a],0x1
  1e7a:010f  LES BX,[BP + -0x4]
  1e7a:0112  ADD BX,word ptr [BP + -0x8]
  1e7a:0115  CMP byte ptr ES:[BX],0x20
  1e7a:0119  JZ 0x1000:e8c3 ; -> LAB_1e7a_0123
  1e7a:011b  MOV BX,word ptr [BP + -0x6]
  1e7a:011e  OR byte ptr [BX + 0x7b6a],0x1
  1e7a:0123  INC word ptr [BP + -0x8]
  1e7a:0126  CMP word ptr [BP + -0x8],0x8
  1e7a:012a  JL 0x1000:e8a8 ; -> LAB_1e7a_0108
  1e7a:012c  INC word ptr [BP + -0x6]
  1e7a:012f  CMP word ptr [BP + -0x6],0x8
  1e7a:0133  JL 0x1000:e87f ; -> LAB_1e7a_00df
  1e7a:0135  MOV byte ptr [0x7b72],0x3 ; -> CBAX
  1e7a:013a  MOV byte ptr [0x7b73],0x3 ; -> CBAY
  1e7a:013f  MOV BX,word ptr [BP + 0x6]
  1e7a:0142  DEC BX
  1e7a:0143  CMP BX,0x7
  1e7a:0146  JA 0x1000:e91d ; -> LAB_1e7a_017d
  1e7a:0148  SHL BX,0x1
  1e7a:014a  JMP word ptr CS:[BX + 0x17f] ; -> caseD_1 ; -> caseD_2 ; -> caseD_3 ; -> caseD_4 ; -> caseD_5 ; -> caseD_6 ; -> caseD_7 ; -> caseD_8
  1e7a:017d  LEAVE
  1e7a:017e  RETF
;; ==== 1e7a:018f DrawMouse  ; DrawMouse(int, int)
  1e7a:018f  ENTER 0x4,0x0
  1e7a:0193  MOV byte ptr [BP + -0x1],0x0
  1e7a:0197  JMP 0x1000:e9c5 ; -> LAB_1e7a_0225
  1e7a:019a  MOV AL,byte ptr [BP + -0x1]
  1e7a:019d  MOV AH,0x0
  1e7a:019f  MOV BX,AX
  1e7a:01a1  MOV AL,byte ptr [BX + 0x7b6a]
  1e7a:01a5  MOV byte ptr [BP + -0x3],AL
  1e7a:01a8  MOV byte ptr [BP + -0x2],0x0
  1e7a:01ac  JMP 0x1000:e9bc ; -> LAB_1e7a_021c
  1e7a:01ae  TEST byte ptr [BP + -0x3],0x80
  1e7a:01b2  JZ 0x1000:e9b6 ; -> LAB_1e7a_0216
  1e7a:01b4  MOV AL,[0x6420] ; -> MC2
  1e7a:01b7  PUSH AX
  1e7a:01b8  MOV AL,byte ptr [BP + -0x1]
  1e7a:01bb  MOV AH,0x0
  1e7a:01bd  MOV DX,word ptr [BP + 0x8]
  1e7a:01c0  ADD DX,AX
  1e7a:01c2  MOV AL,[0x7b73] ; -> CBAY
  1e7a:01c5  MOV AH,0x0
  1e7a:01c7  SUB DX,AX
  1e7a:01c9  INC DX
  1e7a:01ca  PUSH DX
  1e7a:01cb  MOV AL,byte ptr [BP + -0x2]
  1e7a:01ce  MOV AH,0x0
  1e7a:01d0  MOV DX,word ptr [BP + 0x6]
  1e7a:01d3  ADD DX,AX
  1e7a:01d5  MOV AL,[0x7b72] ; -> CBAX
  1e7a:01d8  MOV AH,0x0
  1e7a:01da  SUB DX,AX
  1e7a:01dc  INC DX
  1e7a:01dd  PUSH DX
  1e7a:01de  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:01e3  ADD SP,0x6
  1e7a:01e6  MOV AL,[0x641f] ; -> MC1
  1e7a:01e9  PUSH AX
  1e7a:01ea  MOV AL,byte ptr [BP + -0x1]
  1e7a:01ed  MOV AH,0x0
  1e7a:01ef  MOV DX,word ptr [BP + 0x8]
  1e7a:01f2  ADD DX,AX
  1e7a:01f4  MOV AL,[0x7b73] ; -> CBAY
  1e7a:01f7  MOV AH,0x0
  1e7a:01f9  SUB DX,AX
  1e7a:01fb  PUSH DX
  1e7a:01fc  MOV AL,byte ptr [BP + -0x2]
  1e7a:01ff  MOV AH,0x0
  1e7a:0201  MOV DX,word ptr [BP + 0x6]
  1e7a:0204  ADD DX,AX
  1e7a:0206  MOV AL,[0x7b72] ; -> CBAX
  1e7a:0209  MOV AH,0x0
  1e7a:020b  SUB DX,AX
  1e7a:020d  PUSH DX
  1e7a:020e  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:0213  ADD SP,0x6
  1e7a:0216  SHL byte ptr [BP + -0x3],0x1
  1e7a:0219  INC byte ptr [BP + -0x2]
  1e7a:021c  CMP byte ptr [BP + -0x2],0x8
  1e7a:0220  JC 0x1000:e94e ; -> LAB_1e7a_01ae
  1e7a:0222  INC byte ptr [BP + -0x1]
  1e7a:0225  CMP byte ptr [BP + -0x1],0x8
  1e7a:0229  JNC 0x1000:e9ce ; -> LAB_1e7a_022e
  1e7a:022b  JMP 0x1000:e93a ; -> LAB_1e7a_019a
  1e7a:022e  LEAVE
  1e7a:022f  RETF
;; ==== 1e7a:0230 DrawRFrame  ; DrawRFrame(int, int, int, int, unsigned char)
  1e7a:0230  ENTER 0x6,0x0
  1e7a:0234  MOV word ptr [BP + -0x2],DS
  1e7a:0237  MOV word ptr [BP + -0x4],0x7ce6
  1e7a:023c  MOV AX,word ptr [BP + 0x6]
  1e7a:023f  MOV word ptr [BP + -0x6],AX
  1e7a:0242  JMP 0x1000:ea1a ; -> LAB_1e7a_027a
  1e7a:0244  PUSH word ptr [BP + 0x8]
  1e7a:0247  PUSH word ptr [BP + -0x6]
  1e7a:024a  CALLF 0x1000:e755 ; -> GPixF
  1e7a:024f  ADD SP,0x4
  1e7a:0252  LES BX,[BP + -0x4]
  1e7a:0255  MOV byte ptr ES:[BX],AL ; -> RFBackBuf
  1e7a:0258  INC word ptr [BP + -0x4]
  1e7a:025b  MOV AX,word ptr [BP + 0x8]
  1e7a:025e  ADD AX,word ptr [BP + 0xc]
  1e7a:0261  DEC AX
  1e7a:0262  PUSH AX
  1e7a:0263  PUSH word ptr [BP + -0x6]
  1e7a:0266  CALLF 0x1000:e755 ; -> GPixF
  1e7a:026b  ADD SP,0x4
  1e7a:026e  LES BX,[BP + -0x4]
  1e7a:0271  MOV byte ptr ES:[BX],AL ; -> DAT_2729_7ce7
  1e7a:0274  INC word ptr [BP + -0x4]
  1e7a:0277  INC word ptr [BP + -0x6]
  1e7a:027a  MOV AX,word ptr [BP + 0x6]
  1e7a:027d  ADD AX,word ptr [BP + 0xa]
  1e7a:0280  DEC AX
  1e7a:0281  CMP AX,word ptr [BP + -0x6]
  1e7a:0284  JGE 0x1000:e9e4 ; -> LAB_1e7a_0244
  1e7a:0286  MOV AX,word ptr [BP + 0x8]
  1e7a:0289  INC AX
  1e7a:028a  MOV word ptr [BP + -0x6],AX
  1e7a:028d  JMP 0x1000:ea65 ; -> LAB_1e7a_02c5
  1e7a:028f  PUSH word ptr [BP + -0x6]
  1e7a:0292  PUSH word ptr [BP + 0x6]
  1e7a:0295  CALLF 0x1000:e755 ; -> GPixF
  1e7a:029a  ADD SP,0x4
  1e7a:029d  LES BX,[BP + -0x4]
  1e7a:02a0  MOV byte ptr ES:[BX],AL ; -> RFBackBuf
  1e7a:02a3  INC word ptr [BP + -0x4]
  1e7a:02a6  PUSH word ptr [BP + -0x6]
  1e7a:02a9  MOV AX,word ptr [BP + 0x6]
  1e7a:02ac  ADD AX,word ptr [BP + 0xa]
  1e7a:02af  DEC AX
  1e7a:02b0  PUSH AX
  1e7a:02b1  CALLF 0x1000:e755 ; -> GPixF
  1e7a:02b6  ADD SP,0x4
  1e7a:02b9  LES BX,[BP + -0x4]
  1e7a:02bc  MOV byte ptr ES:[BX],AL ; -> DAT_2729_7ce7
  1e7a:02bf  INC word ptr [BP + -0x4]
  1e7a:02c2  INC word ptr [BP + -0x6]
  1e7a:02c5  MOV AX,word ptr [BP + 0x8]
  1e7a:02c8  ADD AX,word ptr [BP + 0xc]
  1e7a:02cb  ADD AX,0xfffe
  1e7a:02ce  CMP AX,word ptr [BP + -0x6]
  1e7a:02d1  JGE 0x1000:ea2f ; -> LAB_1e7a_028f
  1e7a:02d3  MOV AX,word ptr [BP + 0x6]
  1e7a:02d6  MOV word ptr [BP + -0x6],AX
  1e7a:02d9  JMP 0x1000:eaa7 ; -> LAB_1e7a_0307
  1e7a:02db  MOV AL,byte ptr [BP + 0xe]
  1e7a:02de  PUSH AX
  1e7a:02df  PUSH word ptr [BP + 0x8]
  1e7a:02e2  PUSH word ptr [BP + -0x6]
  1e7a:02e5  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:02ea  ADD SP,0x6
  1e7a:02ed  MOV AL,byte ptr [BP + 0xe]
  1e7a:02f0  PUSH AX
  1e7a:02f1  MOV AX,word ptr [BP + 0x8]
  1e7a:02f4  ADD AX,word ptr [BP + 0xc]
  1e7a:02f7  DEC AX
  1e7a:02f8  PUSH AX
  1e7a:02f9  PUSH word ptr [BP + -0x6]
  1e7a:02fc  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:0301  ADD SP,0x6
  1e7a:0304  INC word ptr [BP + -0x6]
  1e7a:0307  MOV AX,word ptr [BP + 0x6]
  1e7a:030a  ADD AX,word ptr [BP + 0xa]
  1e7a:030d  DEC AX
  1e7a:030e  CMP AX,word ptr [BP + -0x6]
  1e7a:0311  JGE 0x1000:ea7b ; -> LAB_1e7a_02db
  1e7a:0313  MOV AX,word ptr [BP + 0x8]
  1e7a:0316  INC AX
  1e7a:0317  MOV word ptr [BP + -0x6],AX
  1e7a:031a  JMP 0x1000:eae8 ; -> LAB_1e7a_0348
  1e7a:031c  MOV AL,byte ptr [BP + 0xe]
  1e7a:031f  PUSH AX
  1e7a:0320  PUSH word ptr [BP + -0x6]
  1e7a:0323  PUSH word ptr [BP + 0x6]
  1e7a:0326  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:032b  ADD SP,0x6
  1e7a:032e  MOV AL,byte ptr [BP + 0xe]
  1e7a:0331  PUSH AX
  1e7a:0332  PUSH word ptr [BP + -0x6]
  1e7a:0335  MOV AX,word ptr [BP + 0x6]
  1e7a:0338  ADD AX,word ptr [BP + 0xa]
  1e7a:033b  DEC AX
  1e7a:033c  PUSH AX
  1e7a:033d  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:0342  ADD SP,0x6
  1e7a:0345  INC word ptr [BP + -0x6]
  1e7a:0348  MOV AX,word ptr [BP + 0x8]
  1e7a:034b  ADD AX,word ptr [BP + 0xc]
  1e7a:034e  ADD AX,0xfffe
  1e7a:0351  CMP AX,word ptr [BP + -0x6]
  1e7a:0354  JGE 0x1000:eabc ; -> LAB_1e7a_031c
  1e7a:0356  LEAVE
  1e7a:0357  RETF
;; ==== 1e7a:0358 RemoveRFrame  ; RemoveRFrame(int, int, int, int)
  1e7a:0358  ENTER 0x6,0x0
  1e7a:035c  MOV word ptr [BP + -0x2],DS
  1e7a:035f  MOV word ptr [BP + -0x4],0x7ce6
  1e7a:0364  MOV AX,word ptr [BP + 0x6]
  1e7a:0367  MOV word ptr [BP + -0x6],AX
  1e7a:036a  JMP 0x1000:eb44 ; -> LAB_1e7a_03a4
  1e7a:036c  LES BX,[BP + -0x4]
  1e7a:036f  MOV AL,byte ptr ES:[BX] ; -> RFBackBuf
  1e7a:0372  PUSH AX
  1e7a:0373  PUSH word ptr [BP + 0x8]
  1e7a:0376  PUSH word ptr [BP + -0x6]
  1e7a:0379  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:037e  ADD SP,0x6
  1e7a:0381  INC word ptr [BP + -0x4]
  1e7a:0384  LES BX,[BP + -0x4]
  1e7a:0387  MOV AL,byte ptr ES:[BX] ; -> DAT_2729_7ce7
  1e7a:038a  PUSH AX
  1e7a:038b  MOV AX,word ptr [BP + 0x8]
  1e7a:038e  ADD AX,word ptr [BP + 0xc]
  1e7a:0391  DEC AX
  1e7a:0392  PUSH AX
  1e7a:0393  PUSH word ptr [BP + -0x6]
  1e7a:0396  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:039b  ADD SP,0x6
  1e7a:039e  INC word ptr [BP + -0x4]
  1e7a:03a1  INC word ptr [BP + -0x6]
  1e7a:03a4  MOV AX,word ptr [BP + 0x6]
  1e7a:03a7  ADD AX,word ptr [BP + 0xa]
  1e7a:03aa  DEC AX
  1e7a:03ab  CMP AX,word ptr [BP + -0x6]
  1e7a:03ae  JGE 0x1000:eb0c ; -> LAB_1e7a_036c
  1e7a:03b0  MOV AX,word ptr [BP + 0x8]
  1e7a:03b3  INC AX
  1e7a:03b4  MOV word ptr [BP + -0x6],AX
  1e7a:03b7  JMP 0x1000:eb91 ; -> LAB_1e7a_03f1
  1e7a:03b9  LES BX,[BP + -0x4]
  1e7a:03bc  MOV AL,byte ptr ES:[BX] ; -> RFBackBuf
  1e7a:03bf  PUSH AX
  1e7a:03c0  PUSH word ptr [BP + -0x6]
  1e7a:03c3  PUSH word ptr [BP + 0x6]
  1e7a:03c6  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:03cb  ADD SP,0x6
  1e7a:03ce  INC word ptr [BP + -0x4]
  1e7a:03d1  LES BX,[BP + -0x4]
  1e7a:03d4  MOV AL,byte ptr ES:[BX] ; -> DAT_2729_7ce7
  1e7a:03d7  PUSH AX
  1e7a:03d8  PUSH word ptr [BP + -0x6]
  1e7a:03db  MOV AX,word ptr [BP + 0x6]
  1e7a:03de  ADD AX,word ptr [BP + 0xa]
  1e7a:03e1  DEC AX
  1e7a:03e2  PUSH AX
  1e7a:03e3  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:03e8  ADD SP,0x6
  1e7a:03eb  INC word ptr [BP + -0x4]
  1e7a:03ee  INC word ptr [BP + -0x6]
  1e7a:03f1  MOV AX,word ptr [BP + 0x8]
  1e7a:03f4  ADD AX,word ptr [BP + 0xc]
  1e7a:03f7  ADD AX,0xfffe
  1e7a:03fa  CMP AX,word ptr [BP + -0x6]
  1e7a:03fd  JGE 0x1000:eb59 ; -> LAB_1e7a_03b9
  1e7a:03ff  LEAVE
  1e7a:0400  RETF
;; ==== 1e7a:0401 RFramePlacement  ; RFramePlacement(int, int, int, int, int*, int*, int, int, int, int, unsigned char)
  1e7a:0401  ENTER 0x4,0x0
  1e7a:0405  PUSH CS
  1e7a:0406  CALL 0x1000:e814 ; -> MouseX
  1e7a:0409  MOV word ptr [BP + -0x2],AX
  1e7a:040c  PUSH CS
  1e7a:040d  CALL 0x1000:e845 ; -> MouseY
  1e7a:0410  MOV word ptr [BP + -0x4],AX
  1e7a:0413  MOV AX,word ptr [BP + 0x1a]
  1e7a:0416  SUB AX,word ptr [BP + 0x6]
  1e7a:0419  CWD
  1e7a:041a  PUSH DX
  1e7a:041b  PUSH AX
  1e7a:041c  MOV AX,word ptr [BP + 0x16]
  1e7a:041f  CWD
  1e7a:0420  PUSH DX
  1e7a:0421  PUSH AX
  1e7a:0422  MOV AX,word ptr [BP + -0x2]
  1e7a:0425  ADD AX,word ptr [BP + 0xa]
  1e7a:0428  CWD
  1e7a:0429  PUSH DX
  1e7a:042a  PUSH AX
  1e7a:042b  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:0430  ADD SP,0xc
  1e7a:0433  LES BX,[BP + 0xe]
  1e7a:0436  MOV word ptr ES:[BX],AX
  1e7a:0439  MOV AX,word ptr [BP + 0x1c]
  1e7a:043c  SUB AX,word ptr [BP + 0x8]
  1e7a:043f  CWD
  1e7a:0440  PUSH DX
  1e7a:0441  PUSH AX
  1e7a:0442  MOV AX,word ptr [BP + 0x18]
  1e7a:0445  CWD
  1e7a:0446  PUSH DX
  1e7a:0447  PUSH AX
  1e7a:0448  MOV AX,word ptr [BP + -0x4]
  1e7a:044b  ADD AX,word ptr [BP + 0xc]
  1e7a:044e  CWD
  1e7a:044f  PUSH DX
  1e7a:0450  PUSH AX
  1e7a:0451  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:0456  ADD SP,0xc
  1e7a:0459  LES BX,[BP + 0x12]
  1e7a:045c  MOV word ptr ES:[BX],AX
  1e7a:045f  MOV AL,byte ptr [BP + 0x1e]
  1e7a:0462  PUSH AX
  1e7a:0463  PUSH word ptr [BP + 0x8]
  1e7a:0466  PUSH word ptr [BP + 0x6]
  1e7a:0469  LES BX,[BP + 0x12]
  1e7a:046c  PUSH word ptr ES:[BX]
  1e7a:046f  LES BX,[BP + 0xe]
  1e7a:0472  PUSH word ptr ES:[BX]
  1e7a:0475  PUSH CS
  1e7a:0476  CALL 0x1000:e9d0 ; -> DrawRFrame
  1e7a:0479  ADD SP,0xa
  1e7a:047c  JMP 0x1000:ec1e ; -> LAB_1e7a_047e
  1e7a:047e  PUSH CS
  1e7a:047f  CALL 0x1000:e7e5 ; -> Mousebut
  1e7a:0482  MOV AH,0x0
  1e7a:0484  OR AX,AX
  1e7a:0486  JNZ 0x1000:ec3a ; -> LAB_1e7a_049a
  1e7a:0488  PUSH CS
  1e7a:0489  CALL 0x1000:e814 ; -> MouseX
  1e7a:048c  CMP AX,word ptr [BP + -0x2]
  1e7a:048f  JNZ 0x1000:ec3a ; -> LAB_1e7a_049a
  1e7a:0491  PUSH CS
  1e7a:0492  CALL 0x1000:e845 ; -> MouseY
  1e7a:0495  CMP AX,word ptr [BP + -0x4]
  1e7a:0498  JZ 0x1000:ec1e ; -> LAB_1e7a_047e
  1e7a:049a  PUSH word ptr [BP + 0x8]
  1e7a:049d  PUSH word ptr [BP + 0x6]
  1e7a:04a0  LES BX,[BP + 0x12]
  1e7a:04a3  PUSH word ptr ES:[BX]
  1e7a:04a6  LES BX,[BP + 0xe]
  1e7a:04a9  PUSH word ptr ES:[BX]
  1e7a:04ac  PUSH CS
  1e7a:04ad  CALL 0x1000:eaf8 ; -> RemoveRFrame
  1e7a:04b0  ADD SP,0x8
  1e7a:04b3  PUSH CS
  1e7a:04b4  CALL 0x1000:e7e5 ; -> Mousebut
  1e7a:04b7  MOV AH,0x0
  1e7a:04b9  OR AX,AX
  1e7a:04bb  JNZ 0x1000:ec60 ; -> LAB_1e7a_04c0
  1e7a:04bd  JMP 0x1000:eba5 ; -> LAB_1e7a_0405
  1e7a:04c0  LEAVE
  1e7a:04c1  RETF
;; ==== 1e7a:04c2 RFrameMorph  ; RFrameMorph(int, int, int, int, int, int, int, int, unsigned char)
  1e7a:04c2  ENTER 0x8,0x0
  1e7a:04c6  MOV word ptr [BP + -0x2],0x0
  1e7a:04cb  JMP 0x1000:edae ; -> LAB_1e7a_060e
  1e7a:04ce  MOV AX,word ptr [BP + -0x2]
  1e7a:04d1  MOV word ptr [BP + -0x8],AX
  1e7a:04d4  INT 0x3b
  1e7a:04d6  INC SI
  1e7a:04d7  CLC
  1e7a:04d8  INT 0x35
  1e7a:04da  CALL 0x1000:274a ; -> LAB_1000_2749+1
  1e7a:04dd  LEAVE
  1e7a:04de  INT 0x34
  1e7a:04e0  INT1
  1e7a:060e  CMP word ptr [BP + -0x2],0xa
  1e7a:0612  JGE 0x1000:edb7 ; -> LAB_1e7a_0617
  1e7a:0614  JMP 0x1000:ec6e ; -> LAB_1e7a_04ce
  1e7a:0617  LEAVE
  1e7a:0618  RETF
;; ==== 1e7a:0619 RFrameSize  ; RFrameSize(int, int, int, int, int, int, int, int, int*, int*, unsigned char)
  1e7a:0619  ENTER 0x6,0x0
  1e7a:061d  PUSH CS
  1e7a:061e  CALL 0x1000:e7e5 ; -> Mousebut
  1e7a:0621  MOV byte ptr [BP + -0x5],AL
  1e7a:0624  PUSH CS
  1e7a:0625  CALL 0x1000:e814 ; -> MouseX
  1e7a:0628  MOV word ptr [BP + -0x2],AX
  1e7a:062b  PUSH CS
  1e7a:062c  CALL 0x1000:e845 ; -> MouseY
  1e7a:062f  MOV word ptr [BP + -0x4],AX
  1e7a:0632  MOV AX,word ptr [BP + 0xe]
  1e7a:0635  CWD
  1e7a:0636  PUSH DX
  1e7a:0637  PUSH AX
  1e7a:0638  MOV AX,word ptr [BP + 0xa]
  1e7a:063b  CWD
  1e7a:063c  PUSH DX
  1e7a:063d  PUSH AX
  1e7a:063e  MOV AX,0x2729
  1e7a:0641  MOV ES,AX
  1e7a:0643  MOV AX,ES:[0x5e46] ; -> MaxX
  1e7a:0647  CWD
  1e7a:0648  PUSH DX
  1e7a:0649  PUSH AX
  1e7a:064a  PUSH 0x0
  1e7a:064c  PUSH 0x0
  1e7a:064e  MOV AX,word ptr [BP + -0x2]
  1e7a:0651  ADD AX,word ptr [BP + 0x12]
  1e7a:0654  CWD
  1e7a:0655  PUSH DX
  1e7a:0656  PUSH AX
  1e7a:0657  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:065c  ADD SP,0xc
  1e7a:065f  PUSH AX
  1e7a:0660  MOV AX,word ptr [BP + 0x6]
  1e7a:0663  PUSH DX
  1e7a:0664  CWD
  1e7a:0665  POP BX
  1e7a:0666  POP CX
  1e7a:0667  SUB CX,AX
  1e7a:0669  SBB BX,DX
  1e7a:066b  ADD CX,0x1
  1e7a:066e  ADC BX,0x0
  1e7a:0671  PUSH BX
  1e7a:0672  PUSH CX
  1e7a:0673  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:0678  ADD SP,0xc
  1e7a:067b  LES BX,[BP + 0x16]
  1e7a:067e  MOV word ptr ES:[BX],AX
  1e7a:0681  MOV AX,word ptr [BP + 0x10]
  1e7a:0684  CWD
  1e7a:0685  PUSH DX
  1e7a:0686  PUSH AX
  1e7a:0687  MOV AX,word ptr [BP + 0xc]
  1e7a:068a  CWD
  1e7a:068b  PUSH DX
  1e7a:068c  PUSH AX
  1e7a:068d  MOV AX,0x2729
  1e7a:0690  MOV ES,AX
  1e7a:0692  MOV AX,ES:[0x5e48] ; -> MaxY
  1e7a:0696  CWD
  1e7a:0697  PUSH DX
  1e7a:0698  PUSH AX
  1e7a:0699  PUSH 0x0
  1e7a:069b  PUSH 0x0
  1e7a:069d  MOV AX,word ptr [BP + -0x4]
  1e7a:06a0  ADD AX,word ptr [BP + 0x14]
  1e7a:06a3  CWD
  1e7a:06a4  PUSH DX
  1e7a:06a5  PUSH AX
  1e7a:06a6  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:06ab  ADD SP,0xc
  1e7a:06ae  PUSH AX
  1e7a:06af  MOV AX,word ptr [BP + 0x8]
  1e7a:06b2  PUSH DX
  1e7a:06b3  CWD
  1e7a:06b4  POP BX
  1e7a:06b5  POP CX
  1e7a:06b6  SUB CX,AX
  1e7a:06b8  SBB BX,DX
  1e7a:06ba  ADD CX,0x1
  1e7a:06bd  ADC BX,0x0
  1e7a:06c0  PUSH BX
  1e7a:06c1  PUSH CX
  1e7a:06c2  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:06c7  ADD SP,0xc
  1e7a:06ca  LES BX,[BP + 0x1a]
  1e7a:06cd  MOV word ptr ES:[BX],AX
  1e7a:06d0  MOV AL,byte ptr [BP + 0x1e]
  1e7a:06d3  PUSH AX
  1e7a:06d4  LES BX,[BP + 0x1a]
  1e7a:06d7  PUSH word ptr ES:[BX]
  1e7a:06da  LES BX,[BP + 0x16]
  1e7a:06dd  PUSH word ptr ES:[BX]
  1e7a:06e0  PUSH word ptr [BP + 0x8]
  1e7a:06e3  PUSH word ptr [BP + 0x6]
  1e7a:06e6  PUSH CS
  1e7a:06e7  CALL 0x1000:e9d0 ; -> DrawRFrame
  1e7a:06ea  ADD SP,0xa
  1e7a:06ed  JMP 0x1000:ee8f ; -> LAB_1e7a_06ef
  1e7a:06ef  PUSH CS
  1e7a:06f0  CALL 0x1000:e7e5 ; -> Mousebut
  1e7a:06f3  CMP AL,byte ptr [BP + -0x5]
  1e7a:06f6  JNZ 0x1000:eeaa ; -> LAB_1e7a_070a
  1e7a:06f8  PUSH CS
  1e7a:06f9  CALL 0x1000:e814 ; -> MouseX
  1e7a:06fc  CMP AX,word ptr [BP + -0x2]
  1e7a:06ff  JNZ 0x1000:eeaa ; -> LAB_1e7a_070a
  1e7a:0701  PUSH CS
  1e7a:0702  CALL 0x1000:e845 ; -> MouseY
  1e7a:0705  CMP AX,word ptr [BP + -0x4]
  1e7a:0708  JZ 0x1000:ee8f ; -> LAB_1e7a_06ef
  1e7a:070a  LES BX,[BP + 0x1a]
  1e7a:070d  PUSH word ptr ES:[BX]
  1e7a:0710  LES BX,[BP + 0x16]
  1e7a:0713  PUSH word ptr ES:[BX]
  1e7a:0716  PUSH word ptr [BP + 0x8]
  1e7a:0719  PUSH word ptr [BP + 0x6]
  1e7a:071c  PUSH CS
  1e7a:071d  CALL 0x1000:eaf8 ; -> RemoveRFrame
  1e7a:0720  ADD SP,0x8
  1e7a:0723  PUSH CS
  1e7a:0724  CALL 0x1000:e7e5 ; -> Mousebut
  1e7a:0727  CMP AL,byte ptr [BP + -0x5]
  1e7a:072a  JNZ 0x1000:eecf ; -> LAB_1e7a_072f
  1e7a:072c  JMP 0x1000:edc4 ; -> LAB_1e7a_0624
  1e7a:072f  LEAVE
  1e7a:0730  RETF
;; ==== 1e7a:0731 DrawWindow  ; DrawWindow(int, int, int, int)
  1e7a:0731  PUSH BP
  1e7a:0732  MOV BP,SP
  1e7a:0734  MOV AL,[0x641b] ; -> WG1
  1e7a:0737  PUSH AX
  1e7a:0738  PUSH word ptr [BP + 0xc]
  1e7a:073b  PUSH word ptr [BP + 0xa]
  1e7a:073e  PUSH word ptr [BP + 0x8]
  1e7a:0741  PUSH word ptr [BP + 0x6]
  1e7a:0744  CALLF 0x1000:e022 ; -> DBox
  1e7a:0749  ADD SP,0xa
  1e7a:074c  MOV AL,[0x641a] ; -> WB2
  1e7a:074f  PUSH AX
  1e7a:0750  PUSH word ptr [BP + 0xc]
  1e7a:0753  PUSH word ptr [BP + 0xa]
  1e7a:0756  PUSH word ptr [BP + 0x8]
  1e7a:0759  PUSH word ptr [BP + 0x6]
  1e7a:075c  CALLF 0x1000:df91 ; -> DFrame
  1e7a:0761  ADD SP,0xa
  1e7a:0764  MOV AL,[0x6421] ; -> WS1
  1e7a:0767  PUSH AX
  1e7a:0768  MOV AX,word ptr [BP + 0xc]
  1e7a:076b  ADD AX,0x2
  1e7a:076e  PUSH AX
  1e7a:076f  MOV AX,word ptr [BP + 0xa]
  1e7a:0772  ADD AX,0x2
  1e7a:0775  PUSH AX
  1e7a:0776  MOV AX,word ptr [BP + 0xc]
  1e7a:0779  INC AX
  1e7a:077a  PUSH AX
  1e7a:077b  MOV AX,word ptr [BP + 0x6]
  1e7a:077e  ADD AX,0x2
  1e7a:0781  PUSH AX
  1e7a:0782  CALLF 0x1000:e022 ; -> DBox
  1e7a:0787  ADD SP,0xa
  1e7a:078a  MOV AL,[0x6421] ; -> WS1
  1e7a:078d  PUSH AX
  1e7a:078e  MOV AX,word ptr [BP + 0xc]
  1e7a:0791  ADD AX,0x2
  1e7a:0794  PUSH AX
  1e7a:0795  MOV AX,word ptr [BP + 0xa]
  1e7a:0798  ADD AX,0x2
  1e7a:079b  PUSH AX
  1e7a:079c  MOV AX,word ptr [BP + 0x8]
  1e7a:079f  ADD AX,0x2
  1e7a:07a2  PUSH AX
  1e7a:07a3  MOV AX,word ptr [BP + 0xa]
  1e7a:07a6  INC AX
  1e7a:07a7  PUSH AX
  1e7a:07a8  CALLF 0x1000:e022 ; -> DBox
  1e7a:07ad  ADD SP,0xa
  1e7a:07b0  MOV AL,[0x6419] ; -> WB1
  1e7a:07b3  PUSH AX
  1e7a:07b4  PUSH word ptr [BP + 0x8]
  1e7a:07b7  PUSH word ptr [BP + 0x6]
  1e7a:07ba  PUSH word ptr [BP + 0xc]
  1e7a:07bd  PUSH word ptr [BP + 0x6]
  1e7a:07c0  CALLF 0x1000:ddc7 ; -> DLine
  1e7a:07c5  ADD SP,0xa
  1e7a:07c8  MOV AL,[0x6419] ; -> WB1
  1e7a:07cb  PUSH AX
  1e7a:07cc  PUSH word ptr [BP + 0x8]
  1e7a:07cf  PUSH word ptr [BP + 0xa]
  1e7a:07d2  PUSH word ptr [BP + 0x8]
  1e7a:07d5  PUSH word ptr [BP + 0x6]
  1e7a:07d8  CALLF 0x1000:ddc7 ; -> DLine
  1e7a:07dd  ADD SP,0xa
  1e7a:07e0  POP BP
  1e7a:07e1  RETF
;; ==== 1e7a:07e2 DrawWindowT  ; DrawWindowT(int, int, int, int, char*)
  1e7a:07e2  PUSH BP
  1e7a:07e3  MOV BP,SP
  1e7a:07e5  PUSH word ptr [BP + 0xc]
  1e7a:07e8  PUSH word ptr [BP + 0xa]
  1e7a:07eb  PUSH word ptr [BP + 0x8]
  1e7a:07ee  PUSH word ptr [BP + 0x6]
  1e7a:07f1  PUSH CS
  1e7a:07f2  CALL 0x1000:eed1 ; -> DrawWindow
  1e7a:07f5  ADD SP,0x8
  1e7a:07f8  PUSH 0x1
  1e7a:07fa  PUSH -0x1
  1e7a:07fc  MOV AL,[0x641d] ; -> WT1
  1e7a:07ff  PUSH AX
  1e7a:0800  MOV AX,word ptr [BP + 0x8]
  1e7a:0803  ADD AX,0x3
  1e7a:0806  PUSH AX
  1e7a:0807  MOV AX,word ptr [BP + 0x6]
  1e7a:080a  ADD AX,word ptr [BP + 0xa]
  1e7a:080d  MOV BX,0x2
  1e7a:0810  CWD
  1e7a:0811  IDIV BX
  1e7a:0813  PUSH AX
  1e7a:0814  PUSH word ptr [BP + 0x10]
  1e7a:0817  PUSH word ptr [BP + 0xe]
  1e7a:081a  CALLF 0x1000:e49d ; -> SOut
  1e7a:081f  ADD SP,0xe
  1e7a:0822  MOV AL,[0x641d] ; -> WT1
  1e7a:0825  PUSH AX
  1e7a:0826  MOV AX,word ptr [BP + 0x8]
  1e7a:0829  ADD AX,0x9
  1e7a:082c  PUSH AX
  1e7a:082d  PUSH word ptr [BP + 0x10]
  1e7a:0830  PUSH word ptr [BP + 0xe]
  1e7a:0833  CALLF 0x1000:d695 ; -> SLen
  1e7a:0838  ADD SP,0x4
  1e7a:083b  SHL AX,0x1
  1e7a:083d  PUSH AX
  1e7a:083e  MOV AX,word ptr [BP + 0x6]
  1e7a:0841  ADD AX,word ptr [BP + 0xa]
  1e7a:0844  MOV BX,0x2
  1e7a:0847  CWD
  1e7a:0848  IDIV BX
  1e7a:084a  POP DX
  1e7a:084b  ADD AX,DX
  1e7a:084d  ADD AX,0xfffe
  1e7a:0850  PUSH AX
  1e7a:0851  MOV AX,word ptr [BP + 0x8]
  1e7a:0854  ADD AX,0x9
  1e7a:0857  PUSH AX
  1e7a:0858  PUSH word ptr [BP + 0x10]
  1e7a:085b  PUSH word ptr [BP + 0xe]
  1e7a:085e  CALLF 0x1000:d695 ; -> SLen
  1e7a:0863  ADD SP,0x4
  1e7a:0866  SHL AX,0x1
  1e7a:0868  PUSH AX
  1e7a:0869  MOV AX,word ptr [BP + 0x6]
  1e7a:086c  ADD AX,word ptr [BP + 0xa]
  1e7a:086f  MOV BX,0x2
  1e7a:0872  CWD
  1e7a:0873  IDIV BX
  1e7a:0875  POP DX
  1e7a:0876  SUB AX,DX
  1e7a:0878  PUSH AX
  1e7a:0879  CALLF 0x1000:ddc7 ; -> DLine
  1e7a:087e  ADD SP,0xa
  1e7a:0881  POP BP
  1e7a:0882  RETF
;; ==== 1e7a:0883 ReserveIcons  ; ReserveIcons(int, int*)
  1e7a:0883  ENTER 0x4,0x0
  1e7a:0887  MOV word ptr [BP + -0x2],0x0
  1e7a:088c  JMP 0x1000:f0c6 ; -> LAB_1e7a_0926
  1e7a:088f  MOV AX,word ptr [BP + -0x2]
  1e7a:0892  SHL AX,0x1
  1e7a:0894  LES BX,[BP + 0x8]
  1e7a:0897  ADD BX,AX
  1e7a:0899  MOV word ptr ES:[BX],0xffff
  1e7a:089e  MOV word ptr [BP + -0x4],0x0
  1e7a:08a3  JMP 0x1000:f071 ; -> LAB_1e7a_08d1
  1e7a:08a5  MOV BX,word ptr [BP + -0x4]
  1e7a:08a8  IMUL BX,BX,0x29
  1e7a:08ab  CMP word ptr [BX + 0x6429],0x0
  1e7a:08b0  JGE 0x1000:f06e ; -> LAB_1e7a_08ce
  1e7a:08b2  MOV AX,word ptr [BP + -0x2]
  1e7a:08b5  SHL AX,0x1
  1e7a:08b7  LES BX,[BP + 0x8]
  1e7a:08ba  ADD BX,AX
  1e7a:08bc  MOV AX,word ptr [BP + -0x4]
  1e7a:08bf  MOV word ptr ES:[BX],AX
  1e7a:08c2  MOV BX,word ptr [BP + -0x4]
  1e7a:08c5  IMUL BX,BX,0x29
  1e7a:08c8  MOV word ptr [BX + 0x6429],0x64
  1e7a:08ce  INC word ptr [BP + -0x4]
  1e7a:08d1  CMP word ptr [BP + -0x4],0x64
  1e7a:08d5  JGE 0x1000:f087 ; -> LAB_1e7a_08e7
  1e7a:08d7  MOV AX,word ptr [BP + -0x2]
  1e7a:08da  SHL AX,0x1
  1e7a:08dc  LES BX,[BP + 0x8]
  1e7a:08df  ADD BX,AX
  1e7a:08e1  CMP word ptr ES:[BX],-0x1
  1e7a:08e5  JZ 0x1000:f045 ; -> LAB_1e7a_08a5
  1e7a:08e7  MOV AX,word ptr [BP + -0x2]
  1e7a:08ea  SHL AX,0x1
  1e7a:08ec  LES BX,[BP + 0x8]
  1e7a:08ef  ADD BX,AX
  1e7a:08f1  CMP word ptr ES:[BX],-0x1
  1e7a:08f5  JNZ 0x1000:f0c3 ; -> LAB_1e7a_0923
  1e7a:08f7  MOV word ptr [BP + -0x4],0x0
  1e7a:08fc  JMP 0x1000:f0b7 ; -> LAB_1e7a_0917
  1e7a:08fe  MOV AX,word ptr [BP + -0x4]
  1e7a:0901  SHL AX,0x1
  1e7a:0903  LES BX,[BP + 0x8]
  1e7a:0906  ADD BX,AX
  1e7a:0908  MOV BX,word ptr ES:[BX]
  1e7a:090b  IMUL BX,BX,0x29
  1e7a:090e  MOV word ptr [BX + 0x6429],0xffff
  1e7a:0914  INC word ptr [BP + -0x4]
  1e7a:0917  MOV AX,word ptr [BP + -0x4]
  1e7a:091a  CMP AX,word ptr [BP + -0x2]
  1e7a:091d  JL 0x1000:f09e ; -> LAB_1e7a_08fe
  1e7a:091f  MOV AL,0x0
  1e7a:0921  JMP 0x1000:f0fd ; -> LAB_1e7a_095d
  1e7a:0923  INC word ptr [BP + -0x2]
  1e7a:0926  MOV AX,word ptr [BP + -0x2]
  1e7a:0929  CMP AX,word ptr [BP + 0x6]
  1e7a:092c  JGE 0x1000:f0d1 ; -> LAB_1e7a_0931
  1e7a:092e  JMP 0x1000:f02f ; -> LAB_1e7a_088f
  1e7a:0931  MOV word ptr [BP + -0x2],0x0
  1e7a:0936  JMP 0x1000:f0f1 ; -> LAB_1e7a_0951
  1e7a:0938  MOV AX,word ptr [BP + -0x2]
  1e7a:093b  SHL AX,0x1
  1e7a:093d  LES BX,[BP + 0x8]
  1e7a:0940  ADD BX,AX
  1e7a:0942  MOV BX,word ptr ES:[BX]
  1e7a:0945  IMUL BX,BX,0x29
  1e7a:0948  MOV word ptr [BX + 0x6429],0xffff
  1e7a:094e  INC word ptr [BP + -0x2]
  1e7a:0951  MOV AX,word ptr [BP + -0x2]
  1e7a:0954  CMP AX,word ptr [BP + 0x6]
  1e7a:0957  JL 0x1000:f0d8 ; -> LAB_1e7a_0938
  1e7a:0959  MOV AL,0x1
  1e7a:095b  JMP 0x1000:f0c1 ; -> LAB_1e7a_0921
  1e7a:095d  LEAVE
  1e7a:095e  RETF
;; ==== 1e7a:095f SetIcon  ; SetIcon(int, int, int, int, int, char*, unsigned char)
  1e7a:095f  PUSH BP
  1e7a:0960  MOV BP,SP
  1e7a:0962  MOV BX,word ptr [BP + 0x6]
  1e7a:0965  IMUL BX,BX,0x29
  1e7a:0968  CMP word ptr [BX + 0x6429],0x0
  1e7a:096d  JL 0x1000:f113 ; -> LAB_1e7a_0973
  1e7a:096f  MOV AL,0x0
  1e7a:0971  JMP 0x1000:f17e ; -> LAB_1e7a_09de
  1e7a:0973  MOV BX,word ptr [BP + 0x6]
  1e7a:0976  IMUL BX,BX,0x29
  1e7a:0979  MOV AX,word ptr [BP + 0x8]
  1e7a:097c  MOV word ptr [BX + 0x6429],AX
  1e7a:0980  MOV BX,word ptr [BP + 0x6]
  1e7a:0983  IMUL BX,BX,0x29
  1e7a:0986  MOV AX,word ptr [BP + 0xa]
  1e7a:0989  MOV word ptr [BX + 0x642b],AX
  1e7a:098d  MOV BX,word ptr [BP + 0x6]
  1e7a:0990  IMUL BX,BX,0x29
  1e7a:0993  MOV AX,word ptr [BP + 0xc]
  1e7a:0996  MOV word ptr [BX + 0x642d],AX
  1e7a:099a  MOV BX,word ptr [BP + 0x6]
  1e7a:099d  IMUL BX,BX,0x29
  1e7a:09a0  MOV AX,word ptr [BP + 0xe]
  1e7a:09a3  MOV word ptr [BX + 0x642f],AX
  1e7a:09a7  MOV BX,word ptr [BP + 0x6]
  1e7a:09aa  IMUL BX,BX,0x29
  1e7a:09ad  MOV AL,byte ptr [BP + 0x14]
  1e7a:09b0  MOV byte ptr [BX + 0x6450],AL
  1e7a:09b4  MOV BX,word ptr [BP + 0x6]
  1e7a:09b7  IMUL BX,BX,0x29
  1e7a:09ba  MOV byte ptr [BX + 0x6451],0x0
  1e7a:09bf  PUSH 0x1e
  1e7a:09c1  MOV AX,word ptr [BP + 0x6]
  1e7a:09c4  IMUL AX,AX,0x29
  1e7a:09c7  ADD AX,0x6431
  1e7a:09ca  PUSH DS
  1e7a:09cb  PUSH AX
  1e7a:09cc  PUSH word ptr [BP + 0x12]
  1e7a:09cf  PUSH word ptr [BP + 0x10]
  1e7a:09d2  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:09d7  ADD SP,0xa
  1e7a:09da  MOV AL,0x1
  1e7a:09dc  JMP 0x1000:f111 ; -> LAB_1e7a_0971
  1e7a:09de  POP BP
  1e7a:09df  RETF
;; ==== 1e7a:09e0 DrawIcon  ; DrawIcon(int)
  1e7a:09e0  ENTER 0x2,0x0
  1e7a:09e4  MOV BX,word ptr [BP + 0x6]
  1e7a:09e7  IMUL BX,BX,0x29
  1e7a:09ea  MOV AL,byte ptr [BX + 0x6451]
  1e7a:09ee  MOV byte ptr [BP + -0x1],AL
  1e7a:09f1  MOV BX,word ptr [BP + 0x6]
  1e7a:09f4  IMUL BX,BX,0x29
  1e7a:09f7  MOV AL,byte ptr [BX + 0x6431]
  1e7a:09fb  CBW
  1e7a:09fc  OR AX,AX
  1e7a:09fe  JNZ 0x1000:f1a3 ; -> LAB_1e7a_0a03
  1e7a:0a00  JMP 0x1000:f325 ; -> LAB_1e7a_0b85
  1e7a:0a03  CMP byte ptr [BP + -0x1],0x0
  1e7a:0a07  JZ 0x1000:f1ae ; -> LAB_1e7a_0a0e
  1e7a:0a09  MOV AL,[0x641c] ; -> WG2
  1e7a:0a0c  JMP 0x1000:f1b1 ; -> LAB_1e7a_0a11
  1e7a:0a0e  MOV AL,[0x641b] ; -> WG1
  1e7a:0a11  PUSH AX
  1e7a:0a12  MOV BX,word ptr [BP + 0x6]
  1e7a:0a15  IMUL BX,BX,0x29
  1e7a:0a18  MOV AX,word ptr [BX + 0x642b]
  1e7a:0a1c  ADD AX,0x6
  1e7a:0a1f  PUSH AX
  1e7a:0a20  MOV BX,word ptr [BP + 0x6]
  1e7a:0a23  IMUL BX,BX,0x29
  1e7a:0a26  MOV AX,word ptr [BX + 0x6429]
  1e7a:0a2a  MOV BX,word ptr [BP + 0x6]
  1e7a:0a2d  IMUL BX,BX,0x29
  1e7a:0a30  ADD AX,word ptr [BX + 0x642d]
  1e7a:0a34  PUSH AX
  1e7a:0a35  MOV BX,word ptr [BP + 0x6]
  1e7a:0a38  IMUL BX,BX,0x29
  1e7a:0a3b  PUSH word ptr [BX + 0x642b]
  1e7a:0a3f  MOV BX,word ptr [BP + 0x6]
  1e7a:0a42  IMUL BX,BX,0x29
  1e7a:0a45  PUSH word ptr [BX + 0x6429]
  1e7a:0a49  CALLF 0x1000:e022 ; -> DBox
  1e7a:0a4e  ADD SP,0xa
  1e7a:0a51  CMP byte ptr [BP + -0x1],0x0
  1e7a:0a55  JZ 0x1000:f1fc ; -> LAB_1e7a_0a5c
  1e7a:0a57  MOV AL,[0x6419] ; -> WB1
  1e7a:0a5a  JMP 0x1000:f1ff ; -> LAB_1e7a_0a5f
  1e7a:0a5c  MOV AL,[0x641a] ; -> WB2
  1e7a:0a5f  PUSH AX
  1e7a:0a60  MOV BX,word ptr [BP + 0x6]
  1e7a:0a63  IMUL BX,BX,0x29
  1e7a:0a66  MOV AX,word ptr [BX + 0x642b]
  1e7a:0a6a  MOV BX,word ptr [BP + 0x6]
  1e7a:0a6d  IMUL BX,BX,0x29
  1e7a:0a70  ADD AX,word ptr [BX + 0x642f]
  1e7a:0a74  PUSH AX
  1e7a:0a75  MOV BX,word ptr [BP + 0x6]
  1e7a:0a78  IMUL BX,BX,0x29
  1e7a:0a7b  MOV AX,word ptr [BX + 0x6429]
  1e7a:0a7f  MOV BX,word ptr [BP + 0x6]
  1e7a:0a82  IMUL BX,BX,0x29
  1e7a:0a85  ADD AX,word ptr [BX + 0x642d]
  1e7a:0a89  PUSH AX
  1e7a:0a8a  MOV BX,word ptr [BP + 0x6]
  1e7a:0a8d  IMUL BX,BX,0x29
  1e7a:0a90  PUSH word ptr [BX + 0x642b]
  1e7a:0a94  MOV BX,word ptr [BP + 0x6]
  1e7a:0a97  IMUL BX,BX,0x29
  1e7a:0a9a  PUSH word ptr [BX + 0x6429]
  1e7a:0a9e  CALLF 0x1000:df91 ; -> DFrame
  1e7a:0aa3  ADD SP,0xa
  1e7a:0aa6  CMP byte ptr [BP + -0x1],0x0
  1e7a:0aaa  JZ 0x1000:f251 ; -> LAB_1e7a_0ab1
  1e7a:0aac  MOV AL,[0x641a] ; -> WB2
  1e7a:0aaf  JMP 0x1000:f254 ; -> LAB_1e7a_0ab4
  1e7a:0ab1  MOV AL,[0x6419] ; -> WB1
  1e7a:0ab4  PUSH AX
  1e7a:0ab5  MOV BX,word ptr [BP + 0x6]
  1e7a:0ab8  IMUL BX,BX,0x29
  1e7a:0abb  PUSH word ptr [BX + 0x642b]
  1e7a:0abf  MOV BX,word ptr [BP + 0x6]
  1e7a:0ac2  IMUL BX,BX,0x29
  1e7a:0ac5  PUSH word ptr [BX + 0x6429]
  1e7a:0ac9  MOV BX,word ptr [BP + 0x6]
  1e7a:0acc  IMUL BX,BX,0x29
  1e7a:0acf  MOV AX,word ptr [BX + 0x642b]
  1e7a:0ad3  ADD AX,0x6
  1e7a:0ad6  PUSH AX
  1e7a:0ad7  MOV BX,word ptr [BP + 0x6]
  1e7a:0ada  IMUL BX,BX,0x29
  1e7a:0add  PUSH word ptr [BX + 0x6429]
  1e7a:0ae1  CALLF 0x1000:ddc7 ; -> DLine
  1e7a:0ae6  ADD SP,0xa
  1e7a:0ae9  CMP byte ptr [BP + -0x1],0x0
  1e7a:0aed  JZ 0x1000:f294 ; -> LAB_1e7a_0af4
  1e7a:0aef  MOV AL,[0x641a] ; -> WB2
  1e7a:0af2  JMP 0x1000:f297 ; -> LAB_1e7a_0af7
  1e7a:0af4  MOV AL,[0x6419] ; -> WB1
  1e7a:0af7  PUSH AX
  1e7a:0af8  MOV BX,word ptr [BP + 0x6]
  1e7a:0afb  IMUL BX,BX,0x29
  1e7a:0afe  PUSH word ptr [BX + 0x642b]
  1e7a:0b02  MOV BX,word ptr [BP + 0x6]
  1e7a:0b05  IMUL BX,BX,0x29
  1e7a:0b08  MOV AX,word ptr [BX + 0x6429]
  1e7a:0b0c  MOV BX,word ptr [BP + 0x6]
  1e7a:0b0f  IMUL BX,BX,0x29
  1e7a:0b12  ADD AX,word ptr [BX + 0x642d]
  1e7a:0b16  PUSH AX
  1e7a:0b17  MOV BX,word ptr [BP + 0x6]
  1e7a:0b1a  IMUL BX,BX,0x29
  1e7a:0b1d  PUSH word ptr [BX + 0x642b]
  1e7a:0b21  MOV BX,word ptr [BP + 0x6]
  1e7a:0b24  IMUL BX,BX,0x29
  1e7a:0b27  PUSH word ptr [BX + 0x6429]
  1e7a:0b2b  CALLF 0x1000:ddc7 ; -> DLine
  1e7a:0b30  ADD SP,0xa
  1e7a:0b33  PUSH 0x1
  1e7a:0b35  PUSH -0x1
  1e7a:0b37  CMP byte ptr [BP + -0x1],0x0
  1e7a:0b3b  JZ 0x1000:f2e2 ; -> LAB_1e7a_0b42
  1e7a:0b3d  MOV AL,[0x641e] ; -> WT2
  1e7a:0b40  JMP 0x1000:f2e5 ; -> LAB_1e7a_0b45
  1e7a:0b42  MOV AL,[0x641d] ; -> WT1
  1e7a:0b45  PUSH AX
  1e7a:0b46  MOV BX,word ptr [BP + 0x6]
  1e7a:0b49  IMUL BX,BX,0x29
  1e7a:0b4c  MOV AX,word ptr [BX + 0x642b]
  1e7a:0b50  INC AX
  1e7a:0b51  PUSH AX
  1e7a:0b52  MOV BX,word ptr [BP + 0x6]
  1e7a:0b55  IMUL BX,BX,0x29
  1e7a:0b58  MOV AX,word ptr [BX + 0x6429]
  1e7a:0b5c  MOV BX,word ptr [BP + 0x6]
  1e7a:0b5f  IMUL BX,BX,0x29
  1e7a:0b62  PUSH AX
  1e7a:0b63  MOV AX,word ptr [BX + 0x642d]
  1e7a:0b67  MOV BX,0x2
  1e7a:0b6a  CWD
  1e7a:0b6b  IDIV BX
  1e7a:0b6d  POP DX
  1e7a:0b6e  ADD DX,AX
  1e7a:0b70  INC DX
  1e7a:0b71  PUSH DX
  1e7a:0b72  PUSH DS
  1e7a:0b73  MOV AX,word ptr [BP + 0x6]
  1e7a:0b76  IMUL AX,AX,0x29
  1e7a:0b79  ADD AX,0x6431
  1e7a:0b7c  PUSH AX
  1e7a:0b7d  CALLF 0x1000:e49d ; -> SOut
  1e7a:0b82  ADD SP,0xe
  1e7a:0b85  LEAVE
  1e7a:0b86  RETF
;; ==== 1e7a:0b87 PressIcon  ; PressIcon(int)
  1e7a:0b87  PUSH BP
  1e7a:0b88  MOV BP,SP
  1e7a:0b8a  MOV BX,word ptr [BP + 0x6]
  1e7a:0b8d  IMUL BX,BX,0x29
  1e7a:0b90  CMP word ptr [BX + 0x6429],0x0
  1e7a:0b95  JL 0x1000:f35a ; -> LAB_1e7a_0bba
  1e7a:0b97  MOV BX,word ptr [BP + 0x6]
  1e7a:0b9a  IMUL BX,BX,0x29
  1e7a:0b9d  MOV AL,byte ptr [BX + 0x6451]
  1e7a:0ba1  MOV AH,0x0
  1e7a:0ba3  OR AX,AX
  1e7a:0ba5  JNZ 0x1000:f35a ; -> LAB_1e7a_0bba
  1e7a:0ba7  MOV BX,word ptr [BP + 0x6]
  1e7a:0baa  IMUL BX,BX,0x29
  1e7a:0bad  MOV byte ptr [BX + 0x6451],0x1
  1e7a:0bb2  PUSH word ptr [BP + 0x6]
  1e7a:0bb5  PUSH CS
  1e7a:0bb6  CALL 0x1000:f180 ; -> DrawIcon
  1e7a:0bb9  POP CX
  1e7a:0bba  POP BP
  1e7a:0bbb  RETF
;; ==== 1e7a:0bbc ReleaseIcon  ; ReleaseIcon(int)
  1e7a:0bbc  PUSH BP
  1e7a:0bbd  MOV BP,SP
  1e7a:0bbf  MOV BX,word ptr [BP + 0x6]
  1e7a:0bc2  IMUL BX,BX,0x29
  1e7a:0bc5  CMP word ptr [BX + 0x6429],0x0
  1e7a:0bca  JL 0x1000:f38c ; -> LAB_1e7a_0bec
  1e7a:0bcc  MOV BX,word ptr [BP + 0x6]
  1e7a:0bcf  IMUL BX,BX,0x29
  1e7a:0bd2  CMP byte ptr [BX + 0x6451],0x0
  1e7a:0bd7  JZ 0x1000:f38c ; -> LAB_1e7a_0bec
  1e7a:0bd9  MOV BX,word ptr [BP + 0x6]
  1e7a:0bdc  IMUL BX,BX,0x29
  1e7a:0bdf  MOV byte ptr [BX + 0x6451],0x0
  1e7a:0be4  PUSH word ptr [BP + 0x6]
  1e7a:0be7  PUSH CS
  1e7a:0be8  CALL 0x1000:f180 ; -> DrawIcon
  1e7a:0beb  POP CX
  1e7a:0bec  POP BP
  1e7a:0bed  RETF
;; ==== 1e7a:0bee CreateIcon  ; CreateIcon(int, int, int, int, char*)
  1e7a:0bee  PUSH BP
  1e7a:0bef  MOV BP,SP
  1e7a:0bf1  PUSH 0x0
  1e7a:0bf3  PUSH 0x64
  1e7a:0bf5  PUSH 0x0
  1e7a:0bf7  PUSH 0x0
  1e7a:0bf9  MOV AX,word ptr [BP + 0x6]
  1e7a:0bfc  CWD
  1e7a:0bfd  PUSH DX
  1e7a:0bfe  PUSH AX
  1e7a:0bff  CALLF 0x1000:d326 ; -> Inside
  1e7a:0c04  ADD SP,0xc
  1e7a:0c07  OR AL,AL
  1e7a:0c09  JZ 0x1000:f3d4 ; -> LAB_1e7a_0c34
  1e7a:0c0b  PUSH 0x1
  1e7a:0c0d  PUSH word ptr [BP + 0x10]
  1e7a:0c10  PUSH word ptr [BP + 0xe]
  1e7a:0c13  PUSH 0x6
  1e7a:0c15  PUSH word ptr [BP + 0xc]
  1e7a:0c18  PUSH word ptr [BP + 0xa]
  1e7a:0c1b  PUSH word ptr [BP + 0x8]
  1e7a:0c1e  PUSH word ptr [BP + 0x6]
  1e7a:0c21  PUSH CS
  1e7a:0c22  CALL 0x1000:f0ff ; -> SetIcon
  1e7a:0c25  ADD SP,0x10
  1e7a:0c28  OR AL,AL
  1e7a:0c2a  JZ 0x1000:f3d4 ; -> LAB_1e7a_0c34
  1e7a:0c2c  PUSH word ptr [BP + 0x6]
  1e7a:0c2f  PUSH CS
  1e7a:0c30  CALL 0x1000:f180 ; -> DrawIcon
  1e7a:0c33  POP CX
  1e7a:0c34  POP BP
  1e7a:0c35  RETF
;; ==== 1e7a:0c36 DestroyIcon  ; DestroyIcon(int)
  1e7a:0c36  PUSH BP
  1e7a:0c37  MOV BP,SP
  1e7a:0c39  MOV BX,word ptr [BP + 0x6]
  1e7a:0c3c  IMUL BX,BX,0x29
  1e7a:0c3f  CMP word ptr [BX + 0x6429],0x0
  1e7a:0c44  JL 0x1000:f3f2 ; -> LAB_1e7a_0c52
  1e7a:0c46  MOV BX,word ptr [BP + 0x6]
  1e7a:0c49  IMUL BX,BX,0x29
  1e7a:0c4c  MOV word ptr [BX + 0x6429],0xffff
  1e7a:0c52  POP BP
  1e7a:0c53  RETF
;; ==== 1e7a:0c54 CreateZone  ; CreateZone(int, int, int, int, int, unsigned char)
  1e7a:0c54  PUSH BP
  1e7a:0c55  MOV BP,SP
  1e7a:0c57  PUSH 0x0
  1e7a:0c59  PUSH 0x64
  1e7a:0c5b  PUSH 0x0
  1e7a:0c5d  PUSH 0x0
  1e7a:0c5f  MOV AX,word ptr [BP + 0x6]
  1e7a:0c62  CWD
  1e7a:0c63  PUSH DX
  1e7a:0c64  PUSH AX
  1e7a:0c65  CALLF 0x1000:d326 ; -> Inside
  1e7a:0c6a  ADD SP,0xc
  1e7a:0c6d  OR AL,AL
  1e7a:0c6f  JZ 0x1000:f42f ; -> LAB_1e7a_0c8f
  1e7a:0c71  MOV AL,byte ptr [BP + 0x10]
  1e7a:0c74  PUSH AX
  1e7a:0c75  PUSH DS
  1e7a:0c76  PUSH -0x7c0b
  1e7a:0c79  PUSH word ptr [BP + 0xe]
  1e7a:0c7c  PUSH word ptr [BP + 0xc]
  1e7a:0c7f  PUSH word ptr [BP + 0xa]
  1e7a:0c82  PUSH word ptr [BP + 0x8]
  1e7a:0c85  PUSH word ptr [BP + 0x6]
  1e7a:0c88  PUSH CS
  1e7a:0c89  CALL 0x1000:f0ff ; -> SetIcon
  1e7a:0c8c  ADD SP,0x10
  1e7a:0c8f  POP BP
  1e7a:0c90  RETF
;; ==== 1e7a:0c91 SetFlag  ; SetFlag(int, int, int, unsigned char*, char*)
  1e7a:0c91  ENTER 0x2,0x0
  1e7a:0c95  MOV BX,word ptr [BP + 0x6]
  1e7a:0c98  IMUL BX,BX,0x29
  1e7a:0c9b  CMP word ptr [BX + 0x742d],0x0
  1e7a:0ca0  JL 0x1000:f447 ; -> LAB_1e7a_0ca7
  1e7a:0ca2  MOV AL,0x0
  1e7a:0ca4  JMP 0x1000:f514 ; -> LAB_1e7a_0d74
  1e7a:0ca7  MOV BX,word ptr [BP + 0x6]
  1e7a:0caa  IMUL BX,BX,0x29
  1e7a:0cad  MOV word ptr [BX + 0x742d],0xffff
  1e7a:0cb3  MOV BX,word ptr [BP + 0x6]
  1e7a:0cb6  IMUL BX,BX,0x29
  1e7a:0cb9  MOV word ptr [BX + 0x7435],0xffff
  1e7a:0cbf  MOV word ptr [BP + -0x2],0x0
  1e7a:0cc4  JMP 0x1000:f483 ; -> LAB_1e7a_0ce3
  1e7a:0cc6  MOV BX,word ptr [BP + -0x2]
  1e7a:0cc9  IMUL BX,BX,0x29
  1e7a:0ccc  CMP word ptr [BX + 0x6429],0x0
  1e7a:0cd1  JGE 0x1000:f480 ; -> LAB_1e7a_0ce0
  1e7a:0cd3  MOV BX,word ptr [BP + 0x6]
  1e7a:0cd6  IMUL BX,BX,0x29
  1e7a:0cd9  MOV AX,word ptr [BP + -0x2]
  1e7a:0cdc  MOV word ptr [BX + 0x7435],AX
  1e7a:0ce0  INC word ptr [BP + -0x2]
  1e7a:0ce3  CMP word ptr [BP + -0x2],0x64
  1e7a:0ce7  JGE 0x1000:f496 ; -> LAB_1e7a_0cf6
  1e7a:0ce9  MOV BX,word ptr [BP + 0x6]
  1e7a:0cec  IMUL BX,BX,0x29
  1e7a:0cef  CMP word ptr [BX + 0x7435],-0x1
  1e7a:0cf4  JZ 0x1000:f466 ; -> LAB_1e7a_0cc6
  1e7a:0cf6  MOV BX,word ptr [BP + 0x6]
  1e7a:0cf9  IMUL BX,BX,0x29
  1e7a:0cfc  CMP word ptr [BX + 0x7435],-0x1
  1e7a:0d01  JNZ 0x1000:f4a5 ; -> LAB_1e7a_0d05
  1e7a:0d03  JMP 0x1000:f442 ; -> LAB_1e7a_0ca2
  1e7a:0d05  MOV BX,word ptr [BP + 0x6]
  1e7a:0d08  IMUL BX,BX,0x29
  1e7a:0d0b  MOV AX,word ptr [BP + 0x8]
  1e7a:0d0e  MOV word ptr [BX + 0x742d],AX
  1e7a:0d12  MOV BX,word ptr [BP + 0x6]
  1e7a:0d15  IMUL BX,BX,0x29
  1e7a:0d18  MOV AX,word ptr [BP + 0xa]
  1e7a:0d1b  MOV word ptr [BX + 0x742f],AX
  1e7a:0d1f  MOV BX,word ptr [BP + 0x6]
  1e7a:0d22  IMUL BX,BX,0x29
  1e7a:0d25  MOV AX,word ptr [BP + 0xe]
  1e7a:0d28  MOV DX,word ptr [BP + 0xc]
  1e7a:0d2b  MOV word ptr [BX + 0x7433],AX
  1e7a:0d2f  MOV word ptr [BX + 0x7431],DX
  1e7a:0d33  PUSH 0x1e
  1e7a:0d35  MOV AX,word ptr [BP + 0x6]
  1e7a:0d38  IMUL AX,AX,0x29
  1e7a:0d3b  ADD AX,0x7437
  1e7a:0d3e  PUSH DS
  1e7a:0d3f  PUSH AX
  1e7a:0d40  PUSH word ptr [BP + 0x12]
  1e7a:0d43  PUSH word ptr [BP + 0x10]
  1e7a:0d46  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:0d4b  ADD SP,0xa
  1e7a:0d4e  PUSH 0x1
  1e7a:0d50  PUSH DS
  1e7a:0d51  PUSH -0x7c0a
  1e7a:0d54  PUSH 0x6
  1e7a:0d56  PUSH 0x6
  1e7a:0d58  PUSH word ptr [BP + 0xa]
  1e7a:0d5b  PUSH word ptr [BP + 0x8]
  1e7a:0d5e  MOV BX,word ptr [BP + 0x6]
  1e7a:0d61  IMUL BX,BX,0x29
  1e7a:0d64  PUSH word ptr [BX + 0x7435]
  1e7a:0d68  PUSH CS
  1e7a:0d69  CALL 0x1000:f0ff ; -> SetIcon
  1e7a:0d6c  ADD SP,0x10
  1e7a:0d6f  MOV AL,0x1
  1e7a:0d71  JMP 0x1000:f444 ; -> LAB_1e7a_0ca4
  1e7a:0d74  LEAVE
  1e7a:0d75  RETF
;; ==== 1e7a:0d76 DrawFlag  ; DrawFlag(int, unsigned char)
  1e7a:0d76  PUSH BP
  1e7a:0d77  MOV BP,SP
  1e7a:0d79  CMP byte ptr [BP + 0x8],0x0
  1e7a:0d7d  JZ 0x1000:f554 ; -> LAB_1e7a_0db4
  1e7a:0d7f  PUSH 0x0
  1e7a:0d81  PUSH -0x1
  1e7a:0d83  MOV AL,[0x641d] ; -> WT1
  1e7a:0d86  PUSH AX
  1e7a:0d87  MOV BX,word ptr [BP + 0x6]
  1e7a:0d8a  IMUL BX,BX,0x29
  1e7a:0d8d  MOV AX,word ptr [BX + 0x742f]
  1e7a:0d91  INC AX
  1e7a:0d92  PUSH AX
  1e7a:0d93  MOV BX,word ptr [BP + 0x6]
  1e7a:0d96  IMUL BX,BX,0x29
  1e7a:0d99  MOV AX,word ptr [BX + 0x742d]
  1e7a:0d9d  ADD AX,0x9
  1e7a:0da0  PUSH AX
  1e7a:0da1  PUSH DS
  1e7a:0da2  MOV AX,word ptr [BP + 0x6]
  1e7a:0da5  IMUL AX,AX,0x29
  1e7a:0da8  ADD AX,0x7437
  1e7a:0dab  PUSH AX
  1e7a:0dac  CALLF 0x1000:e49d ; -> SOut
  1e7a:0db1  ADD SP,0xe
  1e7a:0db4  MOV AL,[0x641d] ; -> WT1
  1e7a:0db7  PUSH AX
  1e7a:0db8  MOV BX,word ptr [BP + 0x6]
  1e7a:0dbb  IMUL BX,BX,0x29
  1e7a:0dbe  MOV AX,word ptr [BX + 0x742f]
  1e7a:0dc2  ADD AX,0x6
  1e7a:0dc5  PUSH AX
  1e7a:0dc6  MOV BX,word ptr [BP + 0x6]
  1e7a:0dc9  IMUL BX,BX,0x29
  1e7a:0dcc  MOV AX,word ptr [BX + 0x742d]
  1e7a:0dd0  ADD AX,0x6
  1e7a:0dd3  PUSH AX
  1e7a:0dd4  MOV BX,word ptr [BP + 0x6]
  1e7a:0dd7  IMUL BX,BX,0x29
  1e7a:0dda  PUSH word ptr [BX + 0x742f]
  1e7a:0dde  MOV BX,word ptr [BP + 0x6]
  1e7a:0de1  IMUL BX,BX,0x29
  1e7a:0de4  PUSH word ptr [BX + 0x742d]
  1e7a:0de8  CALLF 0x1000:df91 ; -> DFrame
  1e7a:0ded  ADD SP,0xa
  1e7a:0df0  MOV AL,[0x641b] ; -> WG1
  1e7a:0df3  PUSH AX
  1e7a:0df4  MOV BX,word ptr [BP + 0x6]
  1e7a:0df7  IMUL BX,BX,0x29
  1e7a:0dfa  MOV AX,word ptr [BX + 0x742f]
  1e7a:0dfe  ADD AX,0x5
  1e7a:0e01  PUSH AX
  1e7a:0e02  MOV BX,word ptr [BP + 0x6]
  1e7a:0e05  IMUL BX,BX,0x29
  1e7a:0e08  MOV AX,word ptr [BX + 0x742d]
  1e7a:0e0c  ADD AX,0x5
  1e7a:0e0f  PUSH AX
  1e7a:0e10  MOV BX,word ptr [BP + 0x6]
  1e7a:0e13  IMUL BX,BX,0x29
  1e7a:0e16  MOV AX,word ptr [BX + 0x742f]
  1e7a:0e1a  INC AX
  1e7a:0e1b  PUSH AX
  1e7a:0e1c  MOV BX,word ptr [BP + 0x6]
  1e7a:0e1f  IMUL BX,BX,0x29
  1e7a:0e22  MOV AX,word ptr [BX + 0x742d]
  1e7a:0e26  INC AX
  1e7a:0e27  PUSH AX
  1e7a:0e28  CALLF 0x1000:e022 ; -> DBox
  1e7a:0e2d  ADD SP,0xa
  1e7a:0e30  MOV BX,word ptr [BP + 0x6]
  1e7a:0e33  IMUL BX,BX,0x29
  1e7a:0e36  LES BX,[BX + 0x7431]
  1e7a:0e3a  CMP byte ptr ES:[BX],0x0
  1e7a:0e3e  JZ 0x1000:f658 ; -> LAB_1e7a_0eb8
  1e7a:0e40  MOV AL,[0x6424] ; -> CRD
  1e7a:0e43  PUSH AX
  1e7a:0e44  MOV BX,word ptr [BP + 0x6]
  1e7a:0e47  IMUL BX,BX,0x29
  1e7a:0e4a  MOV AX,word ptr [BX + 0x742f]
  1e7a:0e4e  ADD AX,0x6
  1e7a:0e51  PUSH AX
  1e7a:0e52  MOV BX,word ptr [BP + 0x6]
  1e7a:0e55  IMUL BX,BX,0x29
  1e7a:0e58  MOV AX,word ptr [BX + 0x742d]
  1e7a:0e5c  ADD AX,0x6
  1e7a:0e5f  PUSH AX
  1e7a:0e60  MOV BX,word ptr [BP + 0x6]
  1e7a:0e63  IMUL BX,BX,0x29
  1e7a:0e66  PUSH word ptr [BX + 0x742f]
  1e7a:0e6a  MOV BX,word ptr [BP + 0x6]
  1e7a:0e6d  IMUL BX,BX,0x29
  1e7a:0e70  PUSH word ptr [BX + 0x742d]
  1e7a:0e74  CALLF 0x1000:ddc7 ; -> DLine
  1e7a:0e79  ADD SP,0xa
  1e7a:0e7c  MOV AL,[0x6424] ; -> CRD
  1e7a:0e7f  PUSH AX
  1e7a:0e80  MOV BX,word ptr [BP + 0x6]
  1e7a:0e83  IMUL BX,BX,0x29
  1e7a:0e86  MOV AX,word ptr [BX + 0x742f]
  1e7a:0e8a  ADD AX,0x6
  1e7a:0e8d  PUSH AX
  1e7a:0e8e  MOV BX,word ptr [BP + 0x6]
  1e7a:0e91  IMUL BX,BX,0x29
  1e7a:0e94  PUSH word ptr [BX + 0x742d]
  1e7a:0e98  MOV BX,word ptr [BP + 0x6]
  1e7a:0e9b  IMUL BX,BX,0x29
  1e7a:0e9e  PUSH word ptr [BX + 0x742f]
  1e7a:0ea2  MOV BX,word ptr [BP + 0x6]
  1e7a:0ea5  IMUL BX,BX,0x29
  1e7a:0ea8  MOV AX,word ptr [BX + 0x742d]
  1e7a:0eac  ADD AX,0x6
  1e7a:0eaf  PUSH AX
  1e7a:0eb0  CALLF 0x1000:ddc7 ; -> DLine
  1e7a:0eb5  ADD SP,0xa
  1e7a:0eb8  POP BP
  1e7a:0eb9  RETF
;; ==== 1e7a:0eba DestroyFlag  ; DestroyFlag(int)
  1e7a:0eba  PUSH BP
  1e7a:0ebb  MOV BP,SP
  1e7a:0ebd  MOV BX,word ptr [BP + 0x6]
  1e7a:0ec0  IMUL BX,BX,0x29
  1e7a:0ec3  CMP word ptr [BX + 0x742d],0x0
  1e7a:0ec8  JL 0x1000:f685 ; -> LAB_1e7a_0ee5
  1e7a:0eca  MOV BX,word ptr [BP + 0x6]
  1e7a:0ecd  IMUL BX,BX,0x29
  1e7a:0ed0  MOV word ptr [BX + 0x742d],0xffff
  1e7a:0ed6  MOV BX,word ptr [BP + 0x6]
  1e7a:0ed9  IMUL BX,BX,0x29
  1e7a:0edc  PUSH word ptr [BX + 0x7435]
  1e7a:0ee0  PUSH CS
  1e7a:0ee1  CALL 0x1000:f3d6 ; -> DestroyIcon
  1e7a:0ee4  POP CX
  1e7a:0ee5  POP BP
  1e7a:0ee6  RETF
;; ==== 1e7a:0ee7 CreateFlag  ; CreateFlag(int, int, int, unsigned char*, char*)
  1e7a:0ee7  PUSH BP
  1e7a:0ee8  MOV BP,SP
  1e7a:0eea  PUSH 0x0
  1e7a:0eec  PUSH 0xa
  1e7a:0eee  PUSH 0x0
  1e7a:0ef0  PUSH 0x0
  1e7a:0ef2  MOV AX,word ptr [BP + 0x6]
  1e7a:0ef5  CWD
  1e7a:0ef6  PUSH DX
  1e7a:0ef7  PUSH AX
  1e7a:0ef8  CALLF 0x1000:d326 ; -> Inside
  1e7a:0efd  ADD SP,0xc
  1e7a:0f00  OR AL,AL
  1e7a:0f02  JZ 0x1000:f6d0 ; -> LAB_1e7a_0f30
  1e7a:0f04  PUSH word ptr [BP + 0x12]
  1e7a:0f07  PUSH word ptr [BP + 0x10]
  1e7a:0f0a  PUSH word ptr [BP + 0xe]
  1e7a:0f0d  PUSH word ptr [BP + 0xc]
  1e7a:0f10  PUSH word ptr [BP + 0xa]
  1e7a:0f13  PUSH word ptr [BP + 0x8]
  1e7a:0f16  PUSH word ptr [BP + 0x6]
  1e7a:0f19  PUSH CS
  1e7a:0f1a  CALL 0x1000:f431 ; -> SetFlag
  1e7a:0f1d  ADD SP,0xe
  1e7a:0f20  OR AL,AL
  1e7a:0f22  JZ 0x1000:f6d0 ; -> LAB_1e7a_0f30
  1e7a:0f24  PUSH 0x1
  1e7a:0f26  PUSH word ptr [BP + 0x6]
  1e7a:0f29  PUSH CS
  1e7a:0f2a  CALL 0x1000:f516 ; -> DrawFlag
  1e7a:0f2d  ADD SP,0x4
  1e7a:0f30  POP BP
  1e7a:0f31  RETF
;; ==== 1e7a:0f32 SetValB  ; SetValB(int, int, int, int, int, int, int*, char*, unsigned char)
  1e7a:0f32  ENTER 0x2,0x0
  1e7a:0f36  MOV BX,word ptr [BP + 0x6]
  1e7a:0f39  IMUL BX,BX,0x32
  1e7a:0f3c  CMP word ptr [BX + 0x75c7],0x0
  1e7a:0f41  JL 0x1000:f6e8 ; -> LAB_1e7a_0f48
  1e7a:0f43  MOV AL,0x0
  1e7a:0f45  JMP 0x1000:f87a ; -> LAB_1e7a_10da
  1e7a:0f48  MOV BX,word ptr [BP + 0x6]
  1e7a:0f4b  IMUL BX,BX,0x32
  1e7a:0f4e  MOV word ptr [BX + 0x75c7],0xffff
  1e7a:0f54  MOV BX,word ptr [BP + 0x6]
  1e7a:0f57  IMUL BX,BX,0x32
  1e7a:0f5a  MOV word ptr [BX + 0x75f4],0xffff
  1e7a:0f60  MOV BX,word ptr [BP + 0x6]
  1e7a:0f63  IMUL BX,BX,0x32
  1e7a:0f66  MOV word ptr [BX + 0x75f6],0xffff
  1e7a:0f6c  MOV word ptr [BP + -0x2],0x0
  1e7a:0f71  JMP 0x1000:f730 ; -> LAB_1e7a_0f90
  1e7a:0f73  MOV BX,word ptr [BP + -0x2]
  1e7a:0f76  IMUL BX,BX,0x29
  1e7a:0f79  CMP word ptr [BX + 0x6429],0x0
  1e7a:0f7e  JGE 0x1000:f72d ; -> LAB_1e7a_0f8d
  1e7a:0f80  MOV BX,word ptr [BP + 0x6]
  1e7a:0f83  IMUL BX,BX,0x32
  1e7a:0f86  MOV AX,word ptr [BP + -0x2]
  1e7a:0f89  MOV word ptr [BX + 0x75f4],AX
  1e7a:0f8d  INC word ptr [BP + -0x2]
  1e7a:0f90  CMP word ptr [BP + -0x2],0x64
  1e7a:0f94  JGE 0x1000:f743 ; -> LAB_1e7a_0fa3
  1e7a:0f96  MOV BX,word ptr [BP + 0x6]
  1e7a:0f99  IMUL BX,BX,0x32
  1e7a:0f9c  CMP word ptr [BX + 0x75f4],-0x1
  1e7a:0fa1  JZ 0x1000:f713 ; -> LAB_1e7a_0f73
  1e7a:0fa3  MOV word ptr [BP + -0x2],0x0
  1e7a:0fa8  JMP 0x1000:f776 ; -> LAB_1e7a_0fd6
  1e7a:0faa  MOV BX,word ptr [BP + -0x2]
  1e7a:0fad  IMUL BX,BX,0x29
  1e7a:0fb0  CMP word ptr [BX + 0x6429],0x0
  1e7a:0fb5  JGE 0x1000:f773 ; -> LAB_1e7a_0fd3
  1e7a:0fb7  MOV BX,word ptr [BP + 0x6]
  1e7a:0fba  IMUL BX,BX,0x32
  1e7a:0fbd  MOV AX,word ptr [BX + 0x75f4]
  1e7a:0fc1  CMP AX,word ptr [BP + -0x2]
  1e7a:0fc4  JZ 0x1000:f773 ; -> LAB_1e7a_0fd3
  1e7a:0fc6  MOV BX,word ptr [BP + 0x6]
  1e7a:0fc9  IMUL BX,BX,0x32
  1e7a:0fcc  MOV AX,word ptr [BP + -0x2]
  1e7a:0fcf  MOV word ptr [BX + 0x75f6],AX
  1e7a:0fd3  INC word ptr [BP + -0x2]
  1e7a:0fd6  CMP word ptr [BP + -0x2],0x64
  1e7a:0fda  JGE 0x1000:f789 ; -> LAB_1e7a_0fe9
  1e7a:0fdc  MOV BX,word ptr [BP + 0x6]
  1e7a:0fdf  IMUL BX,BX,0x32
  1e7a:0fe2  CMP word ptr [BX + 0x75f6],-0x1
  1e7a:0fe7  JZ 0x1000:f74a ; -> LAB_1e7a_0faa
  1e7a:0fe9  MOV BX,word ptr [BP + 0x6]
  1e7a:0fec  IMUL BX,BX,0x32
  1e7a:0fef  CMP word ptr [BX + 0x75f4],-0x1
  1e7a:0ff4  JZ 0x1000:f7a3 ; -> LAB_1e7a_1003
  1e7a:0ff6  MOV BX,word ptr [BP + 0x6]
  1e7a:0ff9  IMUL BX,BX,0x32
  1e7a:0ffc  CMP word ptr [BX + 0x75f6],-0x1
  1e7a:1001  JNZ 0x1000:f7a6 ; -> LAB_1e7a_1006
  1e7a:1003  JMP 0x1000:f6e3 ; -> LAB_1e7a_0f43
  1e7a:1006  MOV BX,word ptr [BP + 0x6]
  1e7a:1009  IMUL BX,BX,0x32
  1e7a:100c  MOV AX,word ptr [BP + 0x8]
  1e7a:100f  MOV word ptr [BX + 0x75c7],AX
  1e7a:1013  MOV BX,word ptr [BP + 0x6]
  1e7a:1016  IMUL BX,BX,0x32
  1e7a:1019  MOV AX,word ptr [BP + 0xa]
  1e7a:101c  MOV word ptr [BX + 0x75c9],AX
  1e7a:1020  MOV BX,word ptr [BP + 0x6]
  1e7a:1023  IMUL BX,BX,0x32
  1e7a:1026  MOV AX,word ptr [BP + 0xc]
  1e7a:1029  MOV word ptr [BX + 0x75cb],AX
  1e7a:102d  MOV BX,word ptr [BP + 0x6]
  1e7a:1030  IMUL BX,BX,0x32
  1e7a:1033  MOV AX,word ptr [BP + 0xe]
  1e7a:1036  MOV word ptr [BX + 0x75cd],AX
  1e7a:103a  MOV BX,word ptr [BP + 0x6]
  1e7a:103d  IMUL BX,BX,0x32
  1e7a:1040  MOV AX,word ptr [BP + 0x10]
  1e7a:1043  MOV word ptr [BX + 0x75cf],AX
  1e7a:1047  MOV BX,word ptr [BP + 0x6]
  1e7a:104a  IMUL BX,BX,0x32
  1e7a:104d  MOV AX,word ptr [BP + 0x14]
  1e7a:1050  MOV DX,word ptr [BP + 0x12]
  1e7a:1053  MOV word ptr [BX + 0x75d3],AX
  1e7a:1057  MOV word ptr [BX + 0x75d1],DX
  1e7a:105b  MOV BX,word ptr [BP + 0x6]
  1e7a:105e  IMUL BX,BX,0x32
  1e7a:1061  MOV AL,byte ptr [BP + 0x1a]
  1e7a:1064  MOV byte ptr [BX + 0x75f8],AL
  1e7a:1068  PUSH 0x1e
  1e7a:106a  MOV AX,word ptr [BP + 0x6]
  1e7a:106d  IMUL AX,AX,0x32
  1e7a:1070  ADD AX,0x75d5
  1e7a:1073  PUSH DS
  1e7a:1074  PUSH AX
  1e7a:1075  PUSH word ptr [BP + 0x18]
  1e7a:1078  PUSH word ptr [BP + 0x16]
  1e7a:107b  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:1080  ADD SP,0xa
  1e7a:1083  PUSH 0x1
  1e7a:1085  PUSH DS
  1e7a:1086  PUSH -0x7c09
  1e7a:1089  PUSH 0x6
  1e7a:108b  PUSH 0x6
  1e7a:108d  MOV AX,word ptr [BP + 0xa]
  1e7a:1090  ADD AX,0x10
  1e7a:1093  PUSH AX
  1e7a:1094  MOV AX,word ptr [BP + 0x8]
  1e7a:1097  ADD AX,0xd
  1e7a:109a  PUSH AX
  1e7a:109b  MOV BX,word ptr [BP + 0x6]
  1e7a:109e  IMUL BX,BX,0x32
  1e7a:10a1  PUSH word ptr [BX + 0x75f4]
  1e7a:10a5  PUSH CS
  1e7a:10a6  CALL 0x1000:f0ff ; -> SetIcon
  1e7a:10a9  ADD SP,0x10
  1e7a:10ac  PUSH 0x1
  1e7a:10ae  PUSH DS
  1e7a:10af  PUSH -0x7c07
  1e7a:10b2  PUSH 0x6
  1e7a:10b4  PUSH 0x6
  1e7a:10b6  MOV AX,word ptr [BP + 0xa]
  1e7a:10b9  ADD AX,0x10
  1e7a:10bc  PUSH AX
  1e7a:10bd  MOV AX,word ptr [BP + 0x8]
  1e7a:10c0  ADD AX,0x15
  1e7a:10c3  PUSH AX
  1e7a:10c4  MOV BX,word ptr [BP + 0x6]
  1e7a:10c7  IMUL BX,BX,0x32
  1e7a:10ca  PUSH word ptr [BX + 0x75f6]
  1e7a:10ce  PUSH CS
  1e7a:10cf  CALL 0x1000:f0ff ; -> SetIcon
  1e7a:10d2  ADD SP,0x10
  1e7a:10d5  MOV AL,0x1
  1e7a:10d7  JMP 0x1000:f6e5 ; -> LAB_1e7a_0f45
  1e7a:10da  LEAVE
  1e7a:10db  RETF
;; ==== 1e7a:10dc DrawValB  ; DrawValB(int, unsigned char)
  1e7a:10dc  ENTER 0x64,0x0
  1e7a:10e0  CMP byte ptr [BP + 0x8],0x0
  1e7a:10e4  JNZ 0x1000:f889 ; -> LAB_1e7a_10e9
  1e7a:10e6  JMP 0x1000:f9d6 ; -> LAB_1e7a_1236
  1e7a:10e9  MOV BX,word ptr [BP + 0x6]
  1e7a:10ec  IMUL BX,BX,0x32
  1e7a:10ef  CMP byte ptr [BX + 0x75f8],0x0
  1e7a:10f4  JZ 0x1000:f8b4 ; -> LAB_1e7a_1114
  1e7a:10f6  PUSH 0x0
  1e7a:10f8  PUSH -0x1
  1e7a:10fa  MOV AL,[0x641d] ; -> WT1
  1e7a:10fd  PUSH AX
  1e7a:10fe  MOV BX,word ptr [BP + 0x6]
  1e7a:1101  IMUL BX,BX,0x32
  1e7a:1104  PUSH word ptr [BX + 0x75c9]
  1e7a:1108  MOV BX,word ptr [BP + 0x6]
  1e7a:110b  IMUL BX,BX,0x32
  1e7a:110e  PUSH word ptr [BX + 0x75c7]
  1e7a:1112  JMP 0x1000:f8d4 ; -> LAB_1e7a_1134
  1e7a:1114  PUSH 0x2
  1e7a:1116  PUSH -0x1
  1e7a:1118  MOV AL,[0x641d] ; -> WT1
  1e7a:111b  PUSH AX
  1e7a:111c  MOV BX,word ptr [BP + 0x6]
  1e7a:111f  IMUL BX,BX,0x32
  1e7a:1122  PUSH word ptr [BX + 0x75c9]
  1e7a:1126  MOV BX,word ptr [BP + 0x6]
  1e7a:1129  IMUL BX,BX,0x32
  1e7a:112c  MOV AX,word ptr [BX + 0x75c7]
  1e7a:1130  ADD AX,0x1b
  1e7a:1133  PUSH AX
  1e7a:1134  PUSH DS
  1e7a:1135  MOV AX,word ptr [BP + 0x6]
  1e7a:1138  IMUL AX,AX,0x32
  1e7a:113b  ADD AX,0x75d5
  1e7a:113e  PUSH AX
  1e7a:113f  CALLF 0x1000:e49d ; -> SOut
  1e7a:1144  ADD SP,0xe
  1e7a:1147  MOV AL,[0x641a] ; -> WB2
  1e7a:114a  PUSH AX
  1e7a:114b  MOV BX,word ptr [BP + 0x6]
  1e7a:114e  IMUL BX,BX,0x32
  1e7a:1151  MOV AX,word ptr [BX + 0x75c9]
  1e7a:1155  ADD AX,0xe
  1e7a:1158  PUSH AX
  1e7a:1159  MOV BX,word ptr [BP + 0x6]
  1e7a:115c  IMUL BX,BX,0x32
  1e7a:115f  MOV AX,word ptr [BX + 0x75c7]
  1e7a:1163  ADD AX,0x1b
  1e7a:1166  PUSH AX
  1e7a:1167  MOV BX,word ptr [BP + 0x6]
  1e7a:116a  IMUL BX,BX,0x32
  1e7a:116d  MOV AX,word ptr [BX + 0x75c9]
  1e7a:1171  ADD AX,0x6
  1e7a:1174  PUSH AX
  1e7a:1175  MOV BX,word ptr [BP + 0x6]
  1e7a:1178  IMUL BX,BX,0x32
  1e7a:117b  PUSH word ptr [BX + 0x75c7]
  1e7a:117f  CALLF 0x1000:df91 ; -> DFrame
  1e7a:1184  ADD SP,0xa
  1e7a:1187  MOV AL,[0x6419] ; -> WB1
  1e7a:118a  PUSH AX
  1e7a:118b  MOV BX,word ptr [BP + 0x6]
  1e7a:118e  IMUL BX,BX,0x32
  1e7a:1191  MOV AX,word ptr [BX + 0x75c9]
  1e7a:1195  ADD AX,0xd
  1e7a:1198  PUSH AX
  1e7a:1199  MOV BX,word ptr [BP + 0x6]
  1e7a:119c  IMUL BX,BX,0x32
  1e7a:119f  MOV AX,word ptr [BX + 0x75c7]
  1e7a:11a3  ADD AX,0x1a
  1e7a:11a6  PUSH AX
  1e7a:11a7  MOV BX,word ptr [BP + 0x6]
  1e7a:11aa  IMUL BX,BX,0x32
  1e7a:11ad  MOV AX,word ptr [BX + 0x75c9]
  1e7a:11b1  ADD AX,0x7
  1e7a:11b4  PUSH AX
  1e7a:11b5  MOV BX,word ptr [BP + 0x6]
  1e7a:11b8  IMUL BX,BX,0x32
  1e7a:11bb  MOV AX,word ptr [BX + 0x75c7]
  1e7a:11bf  INC AX
  1e7a:11c0  PUSH AX
  1e7a:11c1  CALLF 0x1000:e022 ; -> DBox
  1e7a:11c6  ADD SP,0xa
  1e7a:11c9  MOV BX,word ptr [BP + 0x6]
  1e7a:11cc  IMUL BX,BX,0x32
  1e7a:11cf  LES BX,[BX + 0x75d1]
  1e7a:11d3  PUSH word ptr ES:[BX]
  1e7a:11d6  PUSH DS
  1e7a:11d7  PUSH -0x7c05
  1e7a:11da  PUSH SS
  1e7a:11db  LEA AX,[BP + -0x64]
  1e7a:11de  PUSH AX
  1e7a:11df  CALLF 0x1000:4333 ; -> sprintf
  1e7a:11e4  ADD SP,0xa
  1e7a:11e7  PUSH 0x2
  1e7a:11e9  PUSH -0x1
  1e7a:11eb  MOV AL,[0x641d] ; -> WT1
  1e7a:11ee  PUSH AX
  1e7a:11ef  MOV BX,word ptr [BP + 0x6]
  1e7a:11f2  IMUL BX,BX,0x32
  1e7a:11f5  MOV AX,word ptr [BX + 0x75c9]
  1e7a:11f9  ADD AX,0x8
  1e7a:11fc  PUSH AX
  1e7a:11fd  MOV BX,word ptr [BP + 0x6]
  1e7a:1200  IMUL BX,BX,0x32
  1e7a:1203  MOV AX,word ptr [BX + 0x75c7]
  1e7a:1207  ADD AX,0x1a
  1e7a:120a  PUSH AX
  1e7a:120b  PUSH SS
  1e7a:120c  LEA AX,[BP + -0x64]
  1e7a:120f  PUSH AX
  1e7a:1210  CALLF 0x1000:e49d ; -> SOut
  1e7a:1215  ADD SP,0xe
  1e7a:1218  MOV BX,word ptr [BP + 0x6]
  1e7a:121b  IMUL BX,BX,0x32
  1e7a:121e  PUSH word ptr [BX + 0x75f4]
  1e7a:1222  PUSH CS
  1e7a:1223  CALL 0x1000:f180 ; -> DrawIcon
  1e7a:1226  POP CX
  1e7a:1227  MOV BX,word ptr [BP + 0x6]
  1e7a:122a  IMUL BX,BX,0x32
  1e7a:122d  PUSH word ptr [BX + 0x75f6]
  1e7a:1231  PUSH CS
  1e7a:1232  CALL 0x1000:f180 ; -> DrawIcon
  1e7a:1235  POP CX
  1e7a:1236  MOV AL,[0x6419] ; -> WB1
  1e7a:1239  PUSH AX
  1e7a:123a  MOV BX,word ptr [BP + 0x6]
  1e7a:123d  IMUL BX,BX,0x32
  1e7a:1240  MOV AX,word ptr [BX + 0x75c9]
  1e7a:1244  ADD AX,0xd
  1e7a:1247  PUSH AX
  1e7a:1248  MOV BX,word ptr [BP + 0x6]
  1e7a:124b  IMUL BX,BX,0x32
  1e7a:124e  MOV AX,word ptr [BX + 0x75c7]
  1e7a:1252  ADD AX,0x1a
  1e7a:1255  PUSH AX
  1e7a:1256  MOV BX,word ptr [BP + 0x6]
  1e7a:1259  IMUL BX,BX,0x32
  1e7a:125c  MOV AX,word ptr [BX + 0x75c9]
  1e7a:1260  ADD AX,0x7
  1e7a:1263  PUSH AX
  1e7a:1264  MOV BX,word ptr [BP + 0x6]
  1e7a:1267  IMUL BX,BX,0x32
  1e7a:126a  MOV AX,word ptr [BX + 0x75c7]
  1e7a:126e  INC AX
  1e7a:126f  PUSH AX
  1e7a:1270  CALLF 0x1000:e022 ; -> DBox
  1e7a:1275  ADD SP,0xa
  1e7a:1278  MOV BX,word ptr [BP + 0x6]
  1e7a:127b  IMUL BX,BX,0x32
  1e7a:127e  LES BX,[BX + 0x75d1]
  1e7a:1282  PUSH word ptr ES:[BX]
  1e7a:1285  PUSH DS
  1e7a:1286  PUSH -0x7c02
  1e7a:1289  PUSH SS
  1e7a:128a  LEA AX,[BP + -0x64]
  1e7a:128d  PUSH AX
  1e7a:128e  CALLF 0x1000:4333 ; -> sprintf
  1e7a:1293  ADD SP,0xa
  1e7a:1296  PUSH 0x2
  1e7a:1298  PUSH -0x1
  1e7a:129a  MOV AL,[0x641d] ; -> WT1
  1e7a:129d  PUSH AX
  1e7a:129e  MOV BX,word ptr [BP + 0x6]
  1e7a:12a1  IMUL BX,BX,0x32
  1e7a:12a4  MOV AX,word ptr [BX + 0x75c9]
  1e7a:12a8  ADD AX,0x8
  1e7a:12ab  PUSH AX
  1e7a:12ac  MOV BX,word ptr [BP + 0x6]
  1e7a:12af  IMUL BX,BX,0x32
  1e7a:12b2  MOV AX,word ptr [BX + 0x75c7]
  1e7a:12b6  ADD AX,0x19
  1e7a:12b9  PUSH AX
  1e7a:12ba  PUSH SS
  1e7a:12bb  LEA AX,[BP + -0x64]
  1e7a:12be  PUSH AX
  1e7a:12bf  CALLF 0x1000:e49d ; -> SOut
  1e7a:12c4  ADD SP,0xe
  1e7a:12c7  LEAVE
  1e7a:12c8  RETF
;; ==== 1e7a:12c9 CreateValB  ; CreateValB(int, int, int, int, int, int, int*, char*, unsigned char)
  1e7a:12c9  PUSH BP
  1e7a:12ca  MOV BP,SP
  1e7a:12cc  PUSH 0x0
  1e7a:12ce  PUSH 0xa
  1e7a:12d0  PUSH 0x0
  1e7a:12d2  PUSH 0x0
  1e7a:12d4  MOV AX,word ptr [BP + 0x6]
  1e7a:12d7  CWD
  1e7a:12d8  PUSH DX
  1e7a:12d9  PUSH AX
  1e7a:12da  CALLF 0x1000:d326 ; -> Inside
  1e7a:12df  ADD SP,0xc
  1e7a:12e2  OR AL,AL
  1e7a:12e4  JZ 0x1000:fabf ; -> LAB_1e7a_131f
  1e7a:12e6  MOV AL,byte ptr [BP + 0x1a]
  1e7a:12e9  PUSH AX
  1e7a:12ea  PUSH word ptr [BP + 0x18]
  1e7a:12ed  PUSH word ptr [BP + 0x16]
  1e7a:12f0  PUSH word ptr [BP + 0x14]
  1e7a:12f3  PUSH word ptr [BP + 0x12]
  1e7a:12f6  PUSH word ptr [BP + 0x10]
  1e7a:12f9  PUSH word ptr [BP + 0xe]
  1e7a:12fc  PUSH word ptr [BP + 0xc]
  1e7a:12ff  PUSH word ptr [BP + 0xa]
  1e7a:1302  PUSH word ptr [BP + 0x8]
  1e7a:1305  PUSH word ptr [BP + 0x6]
  1e7a:1308  PUSH CS
  1e7a:1309  CALL 0x1000:f6d2 ; -> SetValB
  1e7a:130c  ADD SP,0x16
  1e7a:130f  OR AL,AL
  1e7a:1311  JZ 0x1000:fabf ; -> LAB_1e7a_131f
  1e7a:1313  PUSH 0x1
  1e7a:1315  PUSH word ptr [BP + 0x6]
  1e7a:1318  PUSH CS
  1e7a:1319  CALL 0x1000:f87c ; -> DrawValB
  1e7a:131c  ADD SP,0x4
  1e7a:131f  POP BP
  1e7a:1320  RETF
;; ==== 1e7a:1321 DestroyValB  ; DestroyValB(int)
  1e7a:1321  PUSH BP
  1e7a:1322  MOV BP,SP
  1e7a:1324  MOV BX,word ptr [BP + 0x6]
  1e7a:1327  IMUL BX,BX,0x32
  1e7a:132a  CMP word ptr [BX + 0x75c7],0x0
  1e7a:132f  JL 0x1000:fafb ; -> LAB_1e7a_135b
  1e7a:1331  MOV BX,word ptr [BP + 0x6]
  1e7a:1334  IMUL BX,BX,0x32
  1e7a:1337  MOV word ptr [BX + 0x75c7],0xffff
  1e7a:133d  MOV BX,word ptr [BP + 0x6]
  1e7a:1340  IMUL BX,BX,0x32
  1e7a:1343  PUSH word ptr [BX + 0x75f4]
  1e7a:1347  PUSH CS
  1e7a:1348  CALL 0x1000:f3d6 ; -> DestroyIcon
  1e7a:134b  POP CX
  1e7a:134c  MOV BX,word ptr [BP + 0x6]
  1e7a:134f  IMUL BX,BX,0x32
  1e7a:1352  PUSH word ptr [BX + 0x75f6]
  1e7a:1356  PUSH CS
  1e7a:1357  CALL 0x1000:f3d6 ; -> DestroyIcon
  1e7a:135a  POP CX
  1e7a:135b  POP BP
  1e7a:135c  RETF
;; ==== 1e7a:135d SetLstB  ; SetLstB(int, int, int, int, int, int, int, int*, char*, char*, unsigned char*, int)
  1e7a:135d  ENTER 0xa,0x0
  1e7a:1361  MOV BX,word ptr [BP + 0x6]
  1e7a:1364  IMUL BX,BX,0x123
  1e7a:1368  CMP word ptr [BX + 0x77bb],0x0
  1e7a:136d  JL 0x1000:fb14 ; -> LAB_1e7a_1374
  1e7a:136f  MOV AL,0x0
  1e7a:1371  JMP 0x1000:fd37 ; -> LAB_1e7a_1597
  1e7a:1374  PUSH SS
  1e7a:1375  LEA AX,[BP + -0xa]
  1e7a:1378  PUSH AX
  1e7a:1379  PUSH 0x5
  1e7a:137b  PUSH CS
  1e7a:137c  CALL 0x1000:f023 ; -> ReserveIcons
  1e7a:137f  ADD SP,0x6
  1e7a:1382  MOV AH,0x0
  1e7a:1384  OR AX,AX
  1e7a:1386  JNZ 0x1000:fb2a ; -> LAB_1e7a_138a
  1e7a:1388  JMP 0x1000:fb0f ; -> LAB_1e7a_136f
  1e7a:138a  MOV BX,word ptr [BP + 0x6]
  1e7a:138d  IMUL BX,BX,0x123
  1e7a:1391  MOV AX,word ptr [BP + -0xa]
  1e7a:1394  MOV word ptr [BX + 0x77cb],AX
  1e7a:1398  MOV BX,word ptr [BP + 0x6]
  1e7a:139b  IMUL BX,BX,0x123
  1e7a:139f  MOV AX,word ptr [BP + -0x8]
  1e7a:13a2  MOV word ptr [BX + 0x77cd],AX
  1e7a:13a6  MOV BX,word ptr [BP + 0x6]
  1e7a:13a9  IMUL BX,BX,0x123
  1e7a:13ad  MOV AX,word ptr [BP + -0x6]
  1e7a:13b0  MOV word ptr [BX + 0x77cf],AX
  1e7a:13b4  MOV BX,word ptr [BP + 0x6]
  1e7a:13b7  IMUL BX,BX,0x123
  1e7a:13bb  MOV AX,word ptr [BP + -0x4]
  1e7a:13be  MOV word ptr [BX + 0x77d1],AX
  1e7a:13c2  MOV BX,word ptr [BP + 0x6]
  1e7a:13c5  IMUL BX,BX,0x123
  1e7a:13c9  MOV AX,word ptr [BP + -0x2]
  1e7a:13cc  MOV word ptr [BX + 0x77d5],AX
  1e7a:13d0  MOV BX,word ptr [BP + 0x6]
  1e7a:13d3  IMUL BX,BX,0x123
  1e7a:13d7  MOV AX,word ptr [BP + 0x8]
  1e7a:13da  MOV word ptr [BX + 0x77bb],AX
  1e7a:13de  MOV BX,word ptr [BP + 0x6]
  1e7a:13e1  IMUL BX,BX,0x123
  1e7a:13e5  MOV AX,word ptr [BP + 0xa]
  1e7a:13e8  MOV word ptr [BX + 0x77bd],AX
  1e7a:13ec  MOV BX,word ptr [BP + 0x6]
  1e7a:13ef  IMUL BX,BX,0x123
  1e7a:13f3  MOV AX,word ptr [BP + 0xc]
  1e7a:13f6  MOV word ptr [BX + 0x77bf],AX
  1e7a:13fa  MOV BX,word ptr [BP + 0x6]
  1e7a:13fd  IMUL BX,BX,0x123
  1e7a:1401  MOV AX,word ptr [BP + 0xe]
  1e7a:1404  MOV word ptr [BX + 0x77c1],AX
  1e7a:1408  MOV BX,word ptr [BP + 0x6]
  1e7a:140b  IMUL BX,BX,0x123
  1e7a:140f  MOV AX,word ptr [BP + 0x10]
  1e7a:1412  MOV word ptr [BX + 0x77c3],AX
  1e7a:1416  MOV BX,word ptr [BP + 0x6]
  1e7a:1419  IMUL BX,BX,0x123
  1e7a:141d  MOV AX,word ptr [BP + 0x16]
  1e7a:1420  MOV DX,word ptr [BP + 0x14]
  1e7a:1423  MOV word ptr [BX + 0x77c9],AX
  1e7a:1427  MOV word ptr [BX + 0x77c7],DX
  1e7a:142b  MOV BX,word ptr [BP + 0x6]
  1e7a:142e  IMUL BX,BX,0x123
  1e7a:1432  MOV AX,word ptr [BP + 0x12]
  1e7a:1435  MOV word ptr [BX + 0x77c5],AX
  1e7a:1439  PUSH 0xff
  1e7a:143c  MOV AX,word ptr [BP + 0x6]
  1e7a:143f  IMUL AX,AX,0x123
  1e7a:1443  ADD AX,0x77d7
  1e7a:1446  PUSH DS
  1e7a:1447  PUSH AX
  1e7a:1448  PUSH word ptr [BP + 0x1a]
  1e7a:144b  PUSH word ptr [BP + 0x18]
  1e7a:144e  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:1453  ADD SP,0xa
  1e7a:1456  MOV BX,word ptr [BP + 0x6]
  1e7a:1459  IMUL BX,BX,0x123
  1e7a:145d  MOV AX,word ptr [BP + 0x1e]
  1e7a:1460  MOV DX,word ptr [BP + 0x1c]
  1e7a:1463  MOV word ptr [BX + 0x78d8],AX
  1e7a:1467  MOV word ptr [BX + 0x78d6],DX
  1e7a:146b  MOV BX,word ptr [BP + 0x6]
  1e7a:146e  IMUL BX,BX,0x123
  1e7a:1472  MOV AX,word ptr [BP + 0x22]
  1e7a:1475  MOV DX,word ptr [BP + 0x20]
  1e7a:1478  MOV word ptr [BX + 0x78dc],AX
  1e7a:147c  MOV word ptr [BX + 0x78da],DX
  1e7a:1480  MOV BX,word ptr [BP + 0x6]
  1e7a:1483  IMUL BX,BX,0x123
  1e7a:1487  MOV AX,word ptr [BP + 0x24]
  1e7a:148a  MOV word ptr [BX + 0x77d3],AX
  1e7a:148e  PUSH 0x0
  1e7a:1490  PUSH DS
  1e7a:1491  PUSH -0x7bff
  1e7a:1494  PUSH 0x6
  1e7a:1496  PUSH 0x6
  1e7a:1498  MOV AX,word ptr [BP + 0xa]
  1e7a:149b  ADD AX,0x8
  1e7a:149e  PUSH AX
  1e7a:149f  MOV AX,word ptr [BP + 0xc]
  1e7a:14a2  SHL AX,0x2
  1e7a:14a5  MOV DX,word ptr [BP + 0x8]
  1e7a:14a8  ADD DX,AX
  1e7a:14aa  ADD DX,0x6
  1e7a:14ad  PUSH DX
  1e7a:14ae  MOV BX,word ptr [BP + 0x6]
  1e7a:14b1  IMUL BX,BX,0x123
  1e7a:14b5  PUSH word ptr [BX + 0x77cb]
  1e7a:14b9  PUSH CS
  1e7a:14ba  CALL 0x1000:f0ff ; -> SetIcon
  1e7a:14bd  ADD SP,0x10
  1e7a:14c0  PUSH 0x0
  1e7a:14c2  PUSH DS
  1e7a:14c3  PUSH -0x7bfd
  1e7a:14c6  PUSH 0x6
  1e7a:14c8  PUSH 0x6
  1e7a:14ca  MOV AX,word ptr [BP + 0xe]
  1e7a:14cd  IMUL AX,AX,0x6
  1e7a:14d0  MOV DX,word ptr [BP + 0xa]
  1e7a:14d3  ADD DX,AX
  1e7a:14d5  ADD DX,0x4
  1e7a:14d8  PUSH DX
  1e7a:14d9  MOV AX,word ptr [BP + 0xc]
  1e7a:14dc  SHL AX,0x2
  1e7a:14df  MOV DX,word ptr [BP + 0x8]
  1e7a:14e2  ADD DX,AX
  1e7a:14e4  ADD DX,0x6
  1e7a:14e7  PUSH DX
  1e7a:14e8  MOV BX,word ptr [BP + 0x6]
  1e7a:14eb  IMUL BX,BX,0x123
  1e7a:14ef  PUSH word ptr [BX + 0x77cd]
  1e7a:14f3  PUSH CS
  1e7a:14f4  CALL 0x1000:f0ff ; -> SetIcon
  1e7a:14f7  ADD SP,0x10
  1e7a:14fa  PUSH 0x0
  1e7a:14fc  MOV AX,word ptr [BP + 0xe]
  1e7a:14ff  IMUL AX,AX,0x6
  1e7a:1502  ADD AX,0xfff0
  1e7a:1505  PUSH AX
  1e7a:1506  PUSH 0x4
  1e7a:1508  MOV AX,word ptr [BP + 0xa]
  1e7a:150b  ADD AX,0x11
  1e7a:150e  PUSH AX
  1e7a:150f  MOV AX,word ptr [BP + 0xc]
  1e7a:1512  SHL AX,0x2
  1e7a:1515  MOV DX,word ptr [BP + 0x8]
  1e7a:1518  ADD DX,AX
  1e7a:151a  ADD DX,0x7
  1e7a:151d  PUSH DX
  1e7a:151e  MOV BX,word ptr [BP + 0x6]
  1e7a:1521  IMUL BX,BX,0x123
  1e7a:1525  PUSH word ptr [BX + 0x77cf]
  1e7a:1529  PUSH CS
  1e7a:152a  CALL 0x1000:f3f4 ; -> CreateZone
  1e7a:152d  ADD SP,0xc
  1e7a:1530  PUSH 0x0
  1e7a:1532  MOV AX,word ptr [BP + 0xe]
  1e7a:1535  IMUL AX,AX,0x6
  1e7a:1538  ADD AX,0xfffe
  1e7a:153b  PUSH AX
  1e7a:153c  MOV AX,word ptr [BP + 0xc]
  1e7a:153f  SHL AX,0x2
  1e7a:1542  ADD AX,0x2
  1e7a:1545  PUSH AX
  1e7a:1546  MOV AX,word ptr [BP + 0xa]
  1e7a:1549  ADD AX,0xa
  1e7a:154c  PUSH AX
  1e7a:154d  MOV AX,word ptr [BP + 0x8]
  1e7a:1550  INC AX
  1e7a:1551  PUSH AX
  1e7a:1552  MOV BX,word ptr [BP + 0x6]
  1e7a:1555  IMUL BX,BX,0x123
  1e7a:1559  PUSH word ptr [BX + 0x77d1]
  1e7a:155d  PUSH CS
  1e7a:155e  CALL 0x1000:f3f4 ; -> CreateZone
  1e7a:1561  ADD SP,0xc
  1e7a:1564  PUSH 0x0
  1e7a:1566  MOV AX,word ptr [BP + 0xe]
  1e7a:1569  IMUL AX,AX,0x6
  1e7a:156c  ADD AX,0xa
  1e7a:156f  PUSH AX
  1e7a:1570  MOV AX,word ptr [BP + 0xc]
  1e7a:1573  SHL AX,0x2
  1e7a:1576  ADD AX,0x4
  1e7a:1579  PUSH AX
  1e7a:157a  PUSH word ptr [BP + 0xa]
  1e7a:157d  PUSH word ptr [BP + 0x8]
  1e7a:1580  MOV BX,word ptr [BP + 0x6]
  1e7a:1583  IMUL BX,BX,0x123
  1e7a:1587  PUSH word ptr [BX + 0x77d5]
  1e7a:158b  PUSH CS
  1e7a:158c  CALL 0x1000:f3f4 ; -> CreateZone
  1e7a:158f  ADD SP,0xc
  1e7a:1592  MOV AL,0x1
  1e7a:1594  JMP 0x1000:fb11 ; -> LAB_1e7a_1371
  1e7a:1597  LEAVE
  1e7a:1598  RETF
;; ==== 1e7a:1599 DrawLstB  ; DrawLstB(int, unsigned char)
  1e7a:1599  ENTER 0x10a,0x0
  1e7a:159d  PUSH SI
  1e7a:159e  MOV BX,word ptr [BP + 0x6]
  1e7a:15a1  IMUL BX,BX,0x123
  1e7a:15a5  MOV AX,word ptr [BX + 0x77bb]
  1e7a:15a9  MOV word ptr [BP + -0x4],AX
  1e7a:15ac  MOV BX,word ptr [BP + 0x6]
  1e7a:15af  IMUL BX,BX,0x123
  1e7a:15b3  MOV AX,word ptr [BX + 0x77bd]
  1e7a:15b7  MOV word ptr [BP + -0x6],AX
  1e7a:15ba  MOV BX,word ptr [BP + 0x6]
  1e7a:15bd  IMUL BX,BX,0x123
  1e7a:15c1  MOV AX,word ptr [BX + 0x77bf]
  1e7a:15c5  MOV word ptr [BP + -0x8],AX
  1e7a:15c8  MOV BX,word ptr [BP + 0x6]
  1e7a:15cb  IMUL BX,BX,0x123
  1e7a:15cf  MOV AX,word ptr [BX + 0x77c1]
  1e7a:15d3  MOV word ptr [BP + -0xa],AX
  1e7a:15d6  CMP byte ptr [BP + 0x8],0x0
  1e7a:15da  JNZ 0x1000:fd7f ; -> LAB_1e7a_15df
  1e7a:15dc  JMP 0x1000:fed5 ; -> LAB_1e7a_1735
  1e7a:15df  MOV BX,word ptr [BP + 0x6]
  1e7a:15e2  IMUL BX,BX,0x123
  1e7a:15e6  CMP byte ptr [BX + 0x77d7],0x0
  1e7a:15eb  JZ 0x1000:fe0b ; -> LAB_1e7a_166b
  1e7a:15ed  MOV AL,[0x6419] ; -> WB1
  1e7a:15f0  PUSH AX
  1e7a:15f1  MOV AX,word ptr [BP + -0x6]
  1e7a:15f4  ADD AX,0x7
  1e7a:15f7  PUSH AX
  1e7a:15f8  MOV AX,word ptr [BP + -0x8]
  1e7a:15fb  SHL AX,0x2
  1e7a:15fe  MOV DX,word ptr [BP + -0x4]
  1e7a:1601  ADD DX,AX
  1e7a:1603  ADD DX,0x3
  1e7a:1606  PUSH DX
  1e7a:1607  MOV AX,word ptr [BP + -0x6]
  1e7a:160a  INC AX
  1e7a:160b  PUSH AX
  1e7a:160c  MOV AX,word ptr [BP + -0x4]
  1e7a:160f  INC AX
  1e7a:1610  PUSH AX
  1e7a:1611  CALLF 0x1000:e022 ; -> DBox
  1e7a:1616  ADD SP,0xa
  1e7a:1619  MOV AL,[0x641d] ; -> WT1
  1e7a:161c  PUSH AX
  1e7a:161d  MOV AX,word ptr [BP + -0x6]
  1e7a:1620  ADD AX,0x8
  1e7a:1623  PUSH AX
  1e7a:1624  MOV AX,word ptr [BP + -0x8]
  1e7a:1627  SHL AX,0x2
  1e7a:162a  MOV DX,word ptr [BP + -0x4]
  1e7a:162d  ADD DX,AX
  1e7a:162f  ADD DX,0x4
  1e7a:1632  PUSH DX
  1e7a:1633  PUSH word ptr [BP + -0x6]
  1e7a:1636  PUSH word ptr [BP + -0x4]
  1e7a:1639  CALLF 0x1000:df91 ; -> DFrame
  1e7a:163e  ADD SP,0xa
  1e7a:1641  PUSH 0x0
  1e7a:1643  PUSH -0x1
  1e7a:1645  MOV AL,[0x641d] ; -> WT1
  1e7a:1648  PUSH AX
  1e7a:1649  MOV AX,word ptr [BP + -0x6]
  1e7a:164c  ADD AX,0x2
  1e7a:164f  PUSH AX
  1e7a:1650  MOV AX,word ptr [BP + -0x4]
  1e7a:1653  ADD AX,0x2
  1e7a:1656  PUSH AX
  1e7a:1657  PUSH DS
  1e7a:1658  MOV AX,word ptr [BP + 0x6]
  1e7a:165b  IMUL AX,AX,0x123
  1e7a:165f  ADD AX,0x77d7
  1e7a:1662  PUSH AX
  1e7a:1663  CALLF 0x1000:e49d ; -> SOut
  1e7a:1668  ADD SP,0xe
  1e7a:166b  MOV AL,[0x6419] ; -> WB1
  1e7a:166e  PUSH AX
  1e7a:166f  MOV AX,word ptr [BP + -0xa]
  1e7a:1672  IMUL AX,AX,0x6
  1e7a:1675  MOV DX,word ptr [BP + -0x6]
  1e7a:1678  ADD DX,AX
  1e7a:167a  ADD DX,0x9
  1e7a:167d  PUSH DX
  1e7a:167e  MOV AX,word ptr [BP + -0x8]
  1e7a:1681  SHL AX,0x2
  1e7a:1684  MOV DX,word ptr [BP + -0x4]
  1e7a:1687  ADD DX,AX
  1e7a:1689  ADD DX,0x3
  1e7a:168c  PUSH DX
  1e7a:168d  MOV AX,word ptr [BP + -0x6]
  1e7a:1690  ADD AX,0x9
  1e7a:1693  PUSH AX
  1e7a:1694  MOV AX,word ptr [BP + -0x4]
  1e7a:1697  INC AX
  1e7a:1698  PUSH AX
  1e7a:1699  CALLF 0x1000:e022 ; -> DBox
  1e7a:169e  ADD SP,0xa
  1e7a:16a1  MOV AL,[0x641d] ; -> WT1
  1e7a:16a4  PUSH AX
  1e7a:16a5  MOV AX,word ptr [BP + -0xa]
  1e7a:16a8  IMUL AX,AX,0x6
  1e7a:16ab  MOV DX,word ptr [BP + -0x6]
  1e7a:16ae  ADD DX,AX
  1e7a:16b0  ADD DX,0xa
  1e7a:16b3  PUSH DX
  1e7a:16b4  MOV AX,word ptr [BP + -0x8]
  1e7a:16b7  SHL AX,0x2
  1e7a:16ba  MOV DX,word ptr [BP + -0x4]
  1e7a:16bd  ADD DX,AX
  1e7a:16bf  ADD DX,0x4
  1e7a:16c2  PUSH DX
  1e7a:16c3  MOV AX,word ptr [BP + -0x6]
  1e7a:16c6  ADD AX,0x8
  1e7a:16c9  PUSH AX
  1e7a:16ca  PUSH word ptr [BP + -0x4]
  1e7a:16cd  CALLF 0x1000:df91 ; -> DFrame
  1e7a:16d2  ADD SP,0xa
  1e7a:16d5  MOV AL,[0x641d] ; -> WT1
  1e7a:16d8  PUSH AX
  1e7a:16d9  MOV AX,word ptr [BP + -0xa]
  1e7a:16dc  IMUL AX,AX,0x6
  1e7a:16df  MOV DX,word ptr [BP + -0x6]
  1e7a:16e2  ADD DX,AX
  1e7a:16e4  ADD DX,0x2
  1e7a:16e7  PUSH DX
  1e7a:16e8  MOV AX,word ptr [BP + -0x8]
  1e7a:16eb  SHL AX,0x2
  1e7a:16ee  MOV DX,word ptr [BP + -0x4]
  1e7a:16f1  ADD DX,AX
  1e7a:16f3  ADD DX,0xc
  1e7a:16f6  PUSH DX
  1e7a:16f7  MOV AX,word ptr [BP + -0x6]
  1e7a:16fa  ADD AX,0x10
  1e7a:16fd  PUSH AX
  1e7a:16fe  MOV AX,word ptr [BP + -0x8]
  1e7a:1701  SHL AX,0x2
  1e7a:1704  MOV DX,word ptr [BP + -0x4]
  1e7a:1707  ADD DX,AX
  1e7a:1709  ADD DX,0x6
  1e7a:170c  PUSH DX
  1e7a:170d  CALLF 0x1000:df91 ; -> DFrame
  1e7a:1712  ADD SP,0xa
  1e7a:1715  MOV BX,word ptr [BP + 0x6]
  1e7a:1718  IMUL BX,BX,0x123
  1e7a:171c  PUSH word ptr [BX + 0x77cb]
  1e7a:1720  PUSH CS
  1e7a:1721  CALL 0x1000:f180 ; -> DrawIcon
  1e7a:1724  POP CX
  1e7a:1725  MOV BX,word ptr [BP + 0x6]
  1e7a:1728  IMUL BX,BX,0x123
  1e7a:172c  PUSH word ptr [BX + 0x77cd]
  1e7a:1730  PUSH CS
  1e7a:1731  CALL 0x1000:f180 ; -> DrawIcon
  1e7a:1734  POP CX
  1e7a:1735  MOV word ptr [BP + -0x2],0x0
  1e7a:173a  JMP 0x1000:fffe ; -> LAB_1e7a_185e
  1e7a:185e  MOV AX,word ptr [BP + -0x2]
  1e7a:1861  CMP AX,word ptr [BP + -0xa]
  1e7a:1864  JGE 0x2000:0009 ; -> LAB_1e7a_1869
  1e7a:1866  JMP 0x2000:fedd ; -> FUN_2729_8c4d
  1e7a:1869  MOV AL,[0x6419] ; -> WB1
  1e7a:186c  PUSH AX
  1e7a:186d  MOV AX,word ptr [BP + -0xa]
  1e7a:1870  IMUL AX,AX,0x6
  1e7a:1873  MOV DX,word ptr [BP + -0x6]
  1e7a:1876  ADD DX,AX
  1e7a:1878  INC DX
  1e7a:1879  PUSH DX
  1e7a:187a  MOV AX,word ptr [BP + -0x8]
  1e7a:187d  SHL AX,0x2
  1e7a:1880  MOV DX,word ptr [BP + -0x4]
  1e7a:1883  ADD DX,AX
  1e7a:1885  ADD DX,0xb
  1e7a:1888  PUSH DX
  1e7a:1889  MOV AX,word ptr [BP + -0x6]
  1e7a:188c  ADD AX,0x11
  1e7a:188f  PUSH AX
  1e7a:1890  MOV AX,word ptr [BP + -0x8]
  1e7a:1893  SHL AX,0x2
  1e7a:1896  MOV DX,word ptr [BP + -0x4]
  1e7a:1899  ADD DX,AX
  1e7a:189b  ADD DX,0x7
  1e7a:189e  PUSH DX
  1e7a:189f  CALLF 0x1000:e022 ; -> DBox
  1e7a:18a4  ADD SP,0xa
  1e7a:18a7  MOV BX,word ptr [BP + 0x6]
  1e7a:18aa  IMUL BX,BX,0x123
  1e7a:18ae  CMP word ptr [BX + 0x77c3],0x0
  1e7a:18b3  JG 0x2000:0058 ; -> LAB_1e7a_18b8
  1e7a:18b5  JMP 0x2000:0120 ; -> LAB_1e7a_1980
  1e7a:18b8  MOV AL,[0x641a] ; -> WB2
  1e7a:18bb  PUSH AX
  1e7a:18bc  MOV AX,word ptr [BP + -0xa]
  1e7a:18bf  IMUL AX,AX,0x6
  1e7a:18c2  ADD AX,0xfff0
  1e7a:18c5  CWD
  1e7a:18c6  PUSH DX
  1e7a:18c7  PUSH AX
  1e7a:18c8  PUSH 0x0
  1e7a:18ca  PUSH 0x0
  1e7a:18cc  MOV AX,word ptr [BP + -0xa]
  1e7a:18cf  IMUL word ptr [BP + -0xa]
  1e7a:18d2  IMUL AX,AX,0x6
  1e7a:18d5  MOV BX,word ptr [BP + 0x6]
  1e7a:18d8  IMUL BX,BX,0x123
  1e7a:18dc  CWD
  1e7a:18dd  IDIV word ptr [BX + 0x77c3]
  1e7a:18e1  PUSH AX
  1e7a:18e2  MOV AX,word ptr [BP + -0xa]
  1e7a:18e5  SHL AX,0x4
  1e7a:18e8  MOV BX,word ptr [BP + 0x6]
  1e7a:18eb  IMUL BX,BX,0x123
  1e7a:18ef  CWD
  1e7a:18f0  IDIV word ptr [BX + 0x77c3]
  1e7a:18f4  MOV DX,AX
  1e7a:18f6  POP AX
  1e7a:18f7  SUB AX,DX
  1e7a:18f9  CWD
  1e7a:18fa  PUSH DX
  1e7a:18fb  PUSH AX
  1e7a:18fc  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:1901  ADD SP,0xc
  1e7a:1904  PUSH AX
  1e7a:1905  MOV AX,word ptr [BP + -0xa]
  1e7a:1908  IMUL AX,AX,0x6
  1e7a:190b  ADD AX,0xfff0
  1e7a:190e  MOV BX,word ptr [BP + 0x6]
  1e7a:1911  IMUL BX,BX,0x123
  1e7a:1915  IMUL word ptr [BX + 0x77c5]
  1e7a:1919  MOV BX,word ptr [BP + 0x6]
  1e7a:191c  IMUL BX,BX,0x123
  1e7a:1920  CWD
  1e7a:1921  IDIV word ptr [BX + 0x77c3]
  1e7a:1925  MOV DX,word ptr [BP + -0x6]
  1e7a:1928  ADD DX,AX
  1e7a:192a  POP AX
  1e7a:192b  ADD DX,AX
  1e7a:192d  ADD DX,0x11
  1e7a:1930  PUSH DX
  1e7a:1931  MOV AX,word ptr [BP + -0x8]
  1e7a:1934  SHL AX,0x2
  1e7a:1937  MOV DX,word ptr [BP + -0x4]
  1e7a:193a  ADD DX,AX
  1e7a:193c  ADD DX,0xb
  1e7a:193f  PUSH DX
  1e7a:1940  MOV AX,word ptr [BP + -0xa]
  1e7a:1943  IMUL AX,AX,0x6
  1e7a:1946  ADD AX,0xfff0
  1e7a:1949  MOV BX,word ptr [BP + 0x6]
  1e7a:194c  IMUL BX,BX,0x123
  1e7a:1950  IMUL word ptr [BX + 0x77c5]
  1e7a:1954  MOV BX,word ptr [BP + 0x6]
  1e7a:1957  IMUL BX,BX,0x123
  1e7a:195b  CWD
  1e7a:195c  IDIV word ptr [BX + 0x77c3]
  1e7a:1960  MOV DX,word ptr [BP + -0x6]
  1e7a:1963  ADD DX,AX
  1e7a:1965  ADD DX,0x11
  1e7a:1968  PUSH DX
  1e7a:1969  MOV AX,word ptr [BP + -0x8]
  1e7a:196c  SHL AX,0x2
  1e7a:196f  MOV DX,word ptr [BP + -0x4]
  1e7a:1972  ADD DX,AX
  1e7a:1974  ADD DX,0x7
  1e7a:1977  PUSH DX
  1e7a:1978  CALLF 0x1000:e022 ; -> DBox
  1e7a:197d  ADD SP,0xa
  1e7a:1980  POP SI
  1e7a:1981  LEAVE
  1e7a:1982  RETF
;; ==== 1e7a:1983 CreateLstB  ; CreateLstB(int, int, int, int, int, int, int, int*, char*, char*, unsigned char*, int)
  1e7a:1983  PUSH BP
  1e7a:1984  MOV BP,SP
  1e7a:1986  PUSH 0x0
  1e7a:1988  PUSH 0x3
  1e7a:198a  PUSH 0x0
  1e7a:198c  PUSH 0x0
  1e7a:198e  MOV AX,word ptr [BP + 0x6]
  1e7a:1991  CWD
  1e7a:1992  PUSH DX
  1e7a:1993  PUSH AX
  1e7a:1994  CALLF 0x1000:d326 ; -> Inside
  1e7a:1999  ADD SP,0xc
  1e7a:199c  OR AL,AL
  1e7a:199e  JZ 0x2000:0187 ; -> LAB_1e7a_19e7
  1e7a:19a0  PUSH word ptr [BP + 0x24]
  1e7a:19a3  PUSH word ptr [BP + 0x22]
  1e7a:19a6  PUSH word ptr [BP + 0x20]
  1e7a:19a9  PUSH word ptr [BP + 0x1e]
  1e7a:19ac  PUSH word ptr [BP + 0x1c]
  1e7a:19af  PUSH word ptr [BP + 0x1a]
  1e7a:19b2  PUSH word ptr [BP + 0x18]
  1e7a:19b5  PUSH word ptr [BP + 0x16]
  1e7a:19b8  PUSH word ptr [BP + 0x14]
  1e7a:19bb  PUSH word ptr [BP + 0x12]
  1e7a:19be  PUSH word ptr [BP + 0x10]
  1e7a:19c1  PUSH word ptr [BP + 0xe]
  1e7a:19c4  PUSH word ptr [BP + 0xc]
  1e7a:19c7  PUSH word ptr [BP + 0xa]
  1e7a:19ca  PUSH word ptr [BP + 0x8]
  1e7a:19cd  PUSH word ptr [BP + 0x6]
  1e7a:19d0  PUSH CS
  1e7a:19d1  CALL 0x2000:fafd ; -> FUN_2729_886d
  1e7a:19d4  ADD SP,0x20
  1e7a:19d7  OR AL,AL
  1e7a:19d9  JZ 0x2000:0187 ; -> LAB_1e7a_19e7
  1e7a:19db  PUSH 0x1
  1e7a:19dd  PUSH word ptr [BP + 0x6]
  1e7a:19e0  PUSH CS
  1e7a:19e1  CALL 0x2000:fd39 ; -> FUN_2729_8aa9
  1e7a:19e4  ADD SP,0x4
  1e7a:19e7  POP BP
  1e7a:19e8  RETF
;; ==== 1e7a:19e9 DestroyLstB  ; DestroyLstB(int)
  1e7a:19e9  PUSH BP
  1e7a:19ea  MOV BP,SP
  1e7a:19ec  MOV BX,word ptr [BP + 0x6]
  1e7a:19ef  IMUL BX,BX,0x123
  1e7a:19f3  CMP word ptr [BX + 0x77bb],0x0
  1e7a:19f8  JL 0x2000:01c7 ; -> LAB_1e7a_1a27
  1e7a:19fa  MOV BX,word ptr [BP + 0x6]
  1e7a:19fd  IMUL BX,BX,0x123
  1e7a:1a01  MOV word ptr [BX + 0x77bb],0xffff
  1e7a:1a07  MOV BX,word ptr [BP + 0x6]
  1e7a:1a0a  IMUL BX,BX,0x123
  1e7a:1a0e  PUSH word ptr [BX + 0x77cb]
  1e7a:1a12  PUSH CS
  1e7a:1a13  CALL 0x2000:f3d6 ; -> FUN_2729_8146
  1e7a:1a16  POP CX
  1e7a:1a17  MOV BX,word ptr [BP + 0x6]
  1e7a:1a1a  IMUL BX,BX,0x123
  1e7a:1a1e  PUSH word ptr [BX + 0x77cd]
  1e7a:1a22  PUSH CS
  1e7a:1a23  CALL 0x2000:f3d6 ; -> FUN_2729_8146
  1e7a:1a26  POP CX
  1e7a:1a27  POP BP
  1e7a:1a28  RETF
;; ==== 1e7a:1a29 SetTxtB  ; SetTxtB(int, int, int, int, int, char*)
  1e7a:1a29  ENTER 0x2,0x0
  1e7a:1a2d  MOV BX,word ptr [BP + 0x6]
  1e7a:1a30  IMUL BX,BX,0xe
  1e7a:1a33  CMP word ptr [BX + 0x7b24],0x0
  1e7a:1a38  JL 0x2000:01df ; -> LAB_1e7a_1a3f
  1e7a:1a3a  MOV AL,0x0
  1e7a:1a3c  JMP 0x2000:02c1 ; -> LAB_1e7a_1b21
  1e7a:1a3f  MOV BX,word ptr [BP + 0x6]
  1e7a:1a42  IMUL BX,BX,0xe
  1e7a:1a45  MOV word ptr [BX + 0x7b24],0xffff
  1e7a:1a4b  MOV BX,word ptr [BP + 0x6]
  1e7a:1a4e  IMUL BX,BX,0xe
  1e7a:1a51  MOV word ptr [BX + 0x7b2c],0xffff
  1e7a:1a57  MOV word ptr [BP + -0x2],0x0
  1e7a:1a5c  JMP 0x2000:021b ; -> LAB_1e7a_1a7b
  1e7a:1a5e  MOV BX,word ptr [BP + -0x2]
  1e7a:1a61  IMUL BX,BX,0x29
  1e7a:1a64  CMP word ptr [BX + 0x6429],0x0
  1e7a:1a69  JGE 0x2000:0218 ; -> LAB_1e7a_1a78
  1e7a:1a6b  MOV BX,word ptr [BP + 0x6]
  1e7a:1a6e  IMUL BX,BX,0xe
  1e7a:1a71  MOV AX,word ptr [BP + -0x2]
  1e7a:1a74  MOV word ptr [BX + 0x7b2c],AX
  1e7a:1a78  INC word ptr [BP + -0x2]
  1e7a:1a7b  CMP word ptr [BP + -0x2],0x64
  1e7a:1a7f  JGE 0x2000:022e ; -> LAB_1e7a_1a8e
  1e7a:1a81  MOV BX,word ptr [BP + 0x6]
  1e7a:1a84  IMUL BX,BX,0xe
  1e7a:1a87  CMP word ptr [BX + 0x7b2c],-0x1
  1e7a:1a8c  JZ 0x2000:01fe ; -> LAB_1e7a_1a5e
  1e7a:1a8e  MOV BX,word ptr [BP + 0x6]
  1e7a:1a91  IMUL BX,BX,0xe
  1e7a:1a94  CMP word ptr [BX + 0x7b2c],-0x1
  1e7a:1a99  JNZ 0x2000:023d ; -> LAB_1e7a_1a9d
  1e7a:1a9b  JMP 0x2000:01da ; -> LAB_1e7a_1a3a
  1e7a:1a9d  MOV BX,word ptr [BP + 0x6]
  1e7a:1aa0  IMUL BX,BX,0xe
  1e7a:1aa3  MOV AX,word ptr [BP + 0x8]
  1e7a:1aa6  MOV word ptr [BX + 0x7b24],AX
  1e7a:1aaa  MOV BX,word ptr [BP + 0x6]
  1e7a:1aad  IMUL BX,BX,0xe
  1e7a:1ab0  MOV AX,word ptr [BP + 0xa]
  1e7a:1ab3  MOV word ptr [BX + 0x7b26],AX
  1e7a:1ab7  MOV BX,word ptr [BP + 0x6]
  1e7a:1aba  IMUL BX,BX,0xe
  1e7a:1abd  MOV AX,word ptr [BP + 0xc]
  1e7a:1ac0  MOV word ptr [BX + 0x7b28],AX
  1e7a:1ac4  MOV AX,word ptr [BP + 0xc]
  1e7a:1ac7  DEC AX
  1e7a:1ac8  CWD
  1e7a:1ac9  PUSH DX
  1e7a:1aca  PUSH AX
  1e7a:1acb  MOV AX,word ptr [BP + 0xe]
  1e7a:1ace  CWD
  1e7a:1acf  PUSH DX
  1e7a:1ad0  PUSH AX
  1e7a:1ad1  CALLF 0x1000:d3ee ; -> Min
  1e7a:1ad6  ADD SP,0x8
  1e7a:1ad9  MOV BX,word ptr [BP + 0x6]
  1e7a:1adc  IMUL BX,BX,0xe
  1e7a:1adf  MOV word ptr [BX + 0x7b2a],AX
  1e7a:1ae3  MOV BX,word ptr [BP + 0x6]
  1e7a:1ae6  IMUL BX,BX,0xe
  1e7a:1ae9  MOV AX,word ptr [BP + 0x12]
  1e7a:1aec  MOV DX,word ptr [BP + 0x10]
  1e7a:1aef  MOV word ptr [BX + 0x7b30],AX
  1e7a:1af3  MOV word ptr [BX + 0x7b2e],DX
  1e7a:1af7  PUSH 0x1
  1e7a:1af9  PUSH 0x9
  1e7a:1afb  MOV AX,word ptr [BP + 0xc]
  1e7a:1afe  SHL AX,0x2
  1e7a:1b01  ADD AX,0x2
  1e7a:1b04  PUSH AX
  1e7a:1b05  PUSH word ptr [BP + 0xa]
  1e7a:1b08  PUSH word ptr [BP + 0x8]
  1e7a:1b0b  MOV BX,word ptr [BP + 0x6]
  1e7a:1b0e  IMUL BX,BX,0xe
  1e7a:1b11  PUSH word ptr [BX + 0x7b2c]
  1e7a:1b15  PUSH CS
  1e7a:1b16  CALL 0x2000:f3f4 ; -> LAB_2729_8163+1
  1e7a:1b19  ADD SP,0xc
  1e7a:1b1c  MOV AL,0x1
  1e7a:1b1e  JMP 0x2000:01dc ; -> LAB_1e7a_1a3c
  1e7a:1b21  LEAVE
  1e7a:1b22  RETF
;; ==== 1e7a:1b23 DrawTxtB  ; DrawTxtB(int, unsigned char)
  1e7a:1b23  PUSH BP
  1e7a:1b24  MOV BP,SP
  1e7a:1b26  CMP byte ptr [BP + 0x8],0x0
  1e7a:1b2a  JNZ 0x2000:02cf ; -> LAB_1e7a_1b2f
  1e7a:1b2c  JMP 0x2000:0367 ; -> LAB_1e7a_1bc7
  1e7a:1b2f  MOV AL,[0x641a] ; -> WB2
  1e7a:1b32  PUSH AX
  1e7a:1b33  MOV BX,word ptr [BP + 0x6]
  1e7a:1b36  IMUL BX,BX,0xe
  1e7a:1b39  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1b3d  ADD AX,0x9
  1e7a:1b40  PUSH AX
  1e7a:1b41  MOV BX,word ptr [BP + 0x6]
  1e7a:1b44  IMUL BX,BX,0xe
  1e7a:1b47  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1b4b  MOV BX,word ptr [BP + 0x6]
  1e7a:1b4e  IMUL BX,BX,0xe
  1e7a:1b51  MOV DX,word ptr [BX + 0x7b28]
  1e7a:1b55  SHL DX,0x2
  1e7a:1b58  ADD AX,DX
  1e7a:1b5a  ADD AX,0x2
  1e7a:1b5d  PUSH AX
  1e7a:1b5e  MOV BX,word ptr [BP + 0x6]
  1e7a:1b61  IMUL BX,BX,0xe
  1e7a:1b64  PUSH word ptr [BX + 0x7b26]
  1e7a:1b68  MOV BX,word ptr [BP + 0x6]
  1e7a:1b6b  IMUL BX,BX,0xe
  1e7a:1b6e  PUSH word ptr [BX + 0x7b24]
  1e7a:1b72  CALLF 0x1000:df91 ; -> DFrame
  1e7a:1b77  ADD SP,0xa
  1e7a:1b7a  MOV AL,[0x6419] ; -> WB1
  1e7a:1b7d  PUSH AX
  1e7a:1b7e  MOV BX,word ptr [BP + 0x6]
  1e7a:1b81  IMUL BX,BX,0xe
  1e7a:1b84  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1b88  ADD AX,0x8
  1e7a:1b8b  PUSH AX
  1e7a:1b8c  MOV BX,word ptr [BP + 0x6]
  1e7a:1b8f  IMUL BX,BX,0xe
  1e7a:1b92  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1b96  MOV BX,word ptr [BP + 0x6]
  1e7a:1b99  IMUL BX,BX,0xe
  1e7a:1b9c  MOV DX,word ptr [BX + 0x7b28]
  1e7a:1ba0  SHL DX,0x2
  1e7a:1ba3  ADD AX,DX
  1e7a:1ba5  INC AX
  1e7a:1ba6  PUSH AX
  1e7a:1ba7  MOV BX,word ptr [BP + 0x6]
  1e7a:1baa  IMUL BX,BX,0xe
  1e7a:1bad  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1bb1  INC AX
  1e7a:1bb2  PUSH AX
  1e7a:1bb3  MOV BX,word ptr [BP + 0x6]
  1e7a:1bb6  IMUL BX,BX,0xe
  1e7a:1bb9  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1bbd  INC AX
  1e7a:1bbe  PUSH AX
  1e7a:1bbf  CALLF 0x1000:e022 ; -> DBox
  1e7a:1bc4  ADD SP,0xa
  1e7a:1bc7  PUSH 0x0
  1e7a:1bc9  MOV AL,[0x6419] ; -> WB1
  1e7a:1bcc  MOV AH,0x0
  1e7a:1bce  PUSH AX
  1e7a:1bcf  MOV AL,[0x641d] ; -> WT1
  1e7a:1bd2  PUSH AX
  1e7a:1bd3  MOV BX,word ptr [BP + 0x6]
  1e7a:1bd6  IMUL BX,BX,0xe
  1e7a:1bd9  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1bdd  ADD AX,0x2
  1e7a:1be0  PUSH AX
  1e7a:1be1  MOV BX,word ptr [BP + 0x6]
  1e7a:1be4  IMUL BX,BX,0xe
  1e7a:1be7  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1beb  ADD AX,0x2
  1e7a:1bee  PUSH AX
  1e7a:1bef  MOV BX,word ptr [BP + 0x6]
  1e7a:1bf2  IMUL BX,BX,0xe
  1e7a:1bf5  PUSH word ptr [BX + 0x7b30]
  1e7a:1bf9  PUSH word ptr [BX + 0x7b2e]
  1e7a:1bfd  CALLF 0x1000:e49d ; -> SOut
  1e7a:1c02  ADD SP,0xe
  1e7a:1c05  MOV BX,word ptr [BP + 0x6]
  1e7a:1c08  IMUL BX,BX,0xe
  1e7a:1c0b  PUSH word ptr [BX + 0x7b30]
  1e7a:1c0f  PUSH word ptr [BX + 0x7b2e]
  1e7a:1c13  CALLF 0x1000:d695 ; -> SLen
  1e7a:1c18  ADD SP,0x4
  1e7a:1c1b  MOV BX,word ptr [BP + 0x6]
  1e7a:1c1e  IMUL BX,BX,0xe
  1e7a:1c21  CMP AX,word ptr [BX + 0x7b28]
  1e7a:1c25  JGE 0x2000:0433 ; -> LAB_1e7a_1c93
  1e7a:1c27  MOV AL,[0x6419] ; -> WB1
  1e7a:1c2a  PUSH AX
  1e7a:1c2b  MOV BX,word ptr [BP + 0x6]
  1e7a:1c2e  IMUL BX,BX,0xe
  1e7a:1c31  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1c35  ADD AX,0x6
  1e7a:1c38  PUSH AX
  1e7a:1c39  MOV BX,word ptr [BP + 0x6]
  1e7a:1c3c  IMUL BX,BX,0xe
  1e7a:1c3f  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1c43  MOV BX,word ptr [BP + 0x6]
  1e7a:1c46  IMUL BX,BX,0xe
  1e7a:1c49  MOV DX,word ptr [BX + 0x7b28]
  1e7a:1c4d  SHL DX,0x2
  1e7a:1c50  ADD AX,DX
  1e7a:1c52  INC AX
  1e7a:1c53  PUSH AX
  1e7a:1c54  MOV BX,word ptr [BP + 0x6]
  1e7a:1c57  IMUL BX,BX,0xe
  1e7a:1c5a  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1c5e  ADD AX,0x2
  1e7a:1c61  PUSH AX
  1e7a:1c62  MOV BX,word ptr [BP + 0x6]
  1e7a:1c65  IMUL BX,BX,0xe
  1e7a:1c68  PUSH word ptr [BX + 0x7b30]
  1e7a:1c6c  PUSH word ptr [BX + 0x7b2e]
  1e7a:1c70  CALLF 0x1000:d695 ; -> SLen
  1e7a:1c75  ADD SP,0x4
  1e7a:1c78  SHL AX,0x2
  1e7a:1c7b  MOV BX,word ptr [BP + 0x6]
  1e7a:1c7e  IMUL BX,BX,0xe
  1e7a:1c81  MOV DX,word ptr [BX + 0x7b24]
  1e7a:1c85  ADD DX,AX
  1e7a:1c87  ADD DX,0x2
  1e7a:1c8a  PUSH DX
  1e7a:1c8b  CALLF 0x1000:e022 ; -> DBox
  1e7a:1c90  ADD SP,0xa
  1e7a:1c93  MOV AL,[0x6419] ; -> WB1
  1e7a:1c96  PUSH AX
  1e7a:1c97  MOV BX,word ptr [BP + 0x6]
  1e7a:1c9a  IMUL BX,BX,0xe
  1e7a:1c9d  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1ca1  ADD AX,0x7
  1e7a:1ca4  PUSH AX
  1e7a:1ca5  MOV BX,word ptr [BP + 0x6]
  1e7a:1ca8  IMUL BX,BX,0xe
  1e7a:1cab  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1caf  MOV BX,word ptr [BP + 0x6]
  1e7a:1cb2  IMUL BX,BX,0xe
  1e7a:1cb5  MOV DX,word ptr [BX + 0x7b28]
  1e7a:1cb9  SHL DX,0x2
  1e7a:1cbc  ADD AX,DX
  1e7a:1cbe  INC AX
  1e7a:1cbf  PUSH AX
  1e7a:1cc0  MOV BX,word ptr [BP + 0x6]
  1e7a:1cc3  IMUL BX,BX,0xe
  1e7a:1cc6  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1cca  ADD AX,0x7
  1e7a:1ccd  PUSH AX
  1e7a:1cce  MOV BX,word ptr [BP + 0x6]
  1e7a:1cd1  IMUL BX,BX,0xe
  1e7a:1cd4  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1cd8  ADD AX,0x2
  1e7a:1cdb  PUSH AX
  1e7a:1cdc  CALLF 0x1000:df91 ; -> DFrame
  1e7a:1ce1  ADD SP,0xa
  1e7a:1ce4  MOV BX,word ptr [BP + 0x6]
  1e7a:1ce7  IMUL BX,BX,0xe
  1e7a:1cea  CMP word ptr [BX + 0x7b2a],0x0
  1e7a:1cef  JL 0x2000:04f3 ; -> LAB_1e7a_1d53
  1e7a:1cf1  MOV AL,[0x641a] ; -> WB2
  1e7a:1cf4  PUSH AX
  1e7a:1cf5  MOV BX,word ptr [BP + 0x6]
  1e7a:1cf8  IMUL BX,BX,0xe
  1e7a:1cfb  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1cff  ADD AX,0x7
  1e7a:1d02  PUSH AX
  1e7a:1d03  MOV BX,word ptr [BP + 0x6]
  1e7a:1d06  IMUL BX,BX,0xe
  1e7a:1d09  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1d0d  MOV BX,word ptr [BP + 0x6]
  1e7a:1d10  IMUL BX,BX,0xe
  1e7a:1d13  MOV DX,word ptr [BX + 0x7b2a]
  1e7a:1d17  SHL DX,0x2
  1e7a:1d1a  ADD AX,DX
  1e7a:1d1c  ADD AX,0x4
  1e7a:1d1f  PUSH AX
  1e7a:1d20  MOV BX,word ptr [BP + 0x6]
  1e7a:1d23  IMUL BX,BX,0xe
  1e7a:1d26  MOV AX,word ptr [BX + 0x7b26]
  1e7a:1d2a  ADD AX,0x7
  1e7a:1d2d  PUSH AX
  1e7a:1d2e  MOV BX,word ptr [BP + 0x6]
  1e7a:1d31  IMUL BX,BX,0xe
  1e7a:1d34  MOV AX,word ptr [BX + 0x7b24]
  1e7a:1d38  MOV BX,word ptr [BP + 0x6]
  1e7a:1d3b  IMUL BX,BX,0xe
  1e7a:1d3e  MOV DX,word ptr [BX + 0x7b2a]
  1e7a:1d42  SHL DX,0x2
  1e7a:1d45  ADD AX,DX
  1e7a:1d47  ADD AX,0x2
  1e7a:1d4a  PUSH AX
  1e7a:1d4b  CALLF 0x1000:df91 ; -> DFrame
  1e7a:1d50  ADD SP,0xa
  1e7a:1d53  POP BP
  1e7a:1d54  RETF
;; ==== 1e7a:1d55 CreateTxtB  ; CreateTxtB(int, int, int, int, int, char*)
  1e7a:1d55  PUSH BP
  1e7a:1d56  MOV BP,SP
  1e7a:1d58  PUSH 0x0
  1e7a:1d5a  PUSH 0x5
  1e7a:1d5c  PUSH 0x0
  1e7a:1d5e  PUSH 0x0
  1e7a:1d60  MOV AX,word ptr [BP + 0x6]
  1e7a:1d63  CWD
  1e7a:1d64  PUSH DX
  1e7a:1d65  PUSH AX
  1e7a:1d66  CALLF 0x1000:d326 ; -> Inside
  1e7a:1d6b  ADD SP,0xc
  1e7a:1d6e  OR AL,AL
  1e7a:1d70  JZ 0x2000:053e ; -> LAB_1e7a_1d9e
  1e7a:1d72  PUSH word ptr [BP + 0x12]
  1e7a:1d75  PUSH word ptr [BP + 0x10]
  1e7a:1d78  PUSH word ptr [BP + 0xe]
  1e7a:1d7b  PUSH word ptr [BP + 0xc]
  1e7a:1d7e  PUSH word ptr [BP + 0xa]
  1e7a:1d81  PUSH word ptr [BP + 0x8]
  1e7a:1d84  PUSH word ptr [BP + 0x6]
  1e7a:1d87  PUSH CS
  1e7a:1d88  CALL 0x2000:01c9 ; -> SetTxtB
  1e7a:1d8b  ADD SP,0xe
  1e7a:1d8e  OR AL,AL
  1e7a:1d90  JZ 0x2000:053e ; -> LAB_1e7a_1d9e
  1e7a:1d92  PUSH 0x1
  1e7a:1d94  PUSH word ptr [BP + 0x6]
  1e7a:1d97  PUSH CS
  1e7a:1d98  CALL 0x2000:02c3 ; -> DrawTxtB
  1e7a:1d9b  ADD SP,0x4
  1e7a:1d9e  POP BP
  1e7a:1d9f  RETF
;; ==== 1e7a:1da0 DestroyTxtB  ; DestroyTxtB(int)
  1e7a:1da0  PUSH BP
  1e7a:1da1  MOV BP,SP
  1e7a:1da3  MOV BX,word ptr [BP + 0x6]
  1e7a:1da6  IMUL BX,BX,0xe
  1e7a:1da9  CMP word ptr [BX + 0x7b24],0x0
  1e7a:1dae  JL 0x2000:055c ; -> LAB_1e7a_1dbc
  1e7a:1db0  MOV BX,word ptr [BP + 0x6]
  1e7a:1db3  IMUL BX,BX,0xe
  1e7a:1db6  MOV word ptr [BX + 0x7b24],0xffff
  1e7a:1dbc  POP BP
  1e7a:1dbd  RETF
;; ==== 1e7a:1dbe ClearIcons  ; ClearIcons()
  1e7a:1dbe  ENTER 0x2,0x0
  1e7a:1dc2  MOV word ptr [BP + -0x2],0x0
  1e7a:1dc7  JMP 0x2000:0574 ; -> LAB_1e7a_1dd4
  1e7a:1dc9  PUSH word ptr [BP + -0x2]
  1e7a:1dcc  PUSH CS
  1e7a:1dcd  CALL 0x2000:f3d6 ; -> FUN_2729_8146
  1e7a:1dd0  POP CX
  1e7a:1dd1  INC word ptr [BP + -0x2]
  1e7a:1dd4  CMP word ptr [BP + -0x2],0x64
  1e7a:1dd8  JL 0x2000:0569 ; -> LAB_1e7a_1dc9
  1e7a:1dda  MOV word ptr [BP + -0x2],0x0
  1e7a:1ddf  JMP 0x2000:058c ; -> LAB_1e7a_1dec
  1e7a:1de1  PUSH word ptr [BP + -0x2]
  1e7a:1de4  PUSH CS
  1e7a:1de5  CALL 0x2000:f65a ; -> FUN_2729_83ca
  1e7a:1de8  POP CX
  1e7a:1de9  INC word ptr [BP + -0x2]
  1e7a:1dec  CMP word ptr [BP + -0x2],0xa
  1e7a:1df0  JL 0x2000:0581 ; -> LAB_1e7a_1de1
  1e7a:1df2  MOV word ptr [BP + -0x2],0x0
  1e7a:1df7  JMP 0x2000:05a4 ; -> LAB_1e7a_1e04
  1e7a:1df9  PUSH word ptr [BP + -0x2]
  1e7a:1dfc  PUSH CS
  1e7a:1dfd  CALL 0x2000:fac1 ; -> FUN_2729_8831
  1e7a:1e00  POP CX
  1e7a:1e01  INC word ptr [BP + -0x2]
  1e7a:1e04  CMP word ptr [BP + -0x2],0xa
  1e7a:1e08  JL 0x2000:0599 ; -> LAB_1e7a_1df9
  1e7a:1e0a  MOV word ptr [BP + -0x2],0x0
  1e7a:1e0f  JMP 0x2000:05bc ; -> LAB_1e7a_1e1c
  1e7a:1e11  PUSH word ptr [BP + -0x2]
  1e7a:1e14  PUSH CS
  1e7a:1e15  CALL 0x2000:0189 ; -> DestroyLstB
  1e7a:1e18  POP CX
  1e7a:1e19  INC word ptr [BP + -0x2]
  1e7a:1e1c  CMP word ptr [BP + -0x2],0x3
  1e7a:1e20  JL 0x2000:05b1 ; -> LAB_1e7a_1e11
  1e7a:1e22  MOV word ptr [BP + -0x2],0x0
  1e7a:1e27  JMP 0x2000:05d4 ; -> LAB_1e7a_1e34
  1e7a:1e29  PUSH word ptr [BP + -0x2]
  1e7a:1e2c  PUSH CS
  1e7a:1e2d  CALL 0x2000:0540 ; -> DestroyTxtB
  1e7a:1e30  POP CX
  1e7a:1e31  INC word ptr [BP + -0x2]
  1e7a:1e34  CMP word ptr [BP + -0x2],0x5
  1e7a:1e38  JL 0x2000:05c9 ; -> LAB_1e7a_1e29
  1e7a:1e3a  LEAVE
  1e7a:1e3b  RETF
;; ==== 1e7a:1e3c InCom  ; InCom(unsigned char)
  1e7a:1e3c  ENTER 0x5e,0x0
  1e7a:1e40  MOV byte ptr [BP + -0x2],0x0
  1e7a:1e44  MOV byte ptr [BP + -0x1],0x0
  1e7a:1e48  PUSH CS
  1e7a:1e49  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:1e4c  MOV AH,0x0
  1e7a:1e4e  MOV word ptr [BP + -0x4],AX
  1e7a:1e51  PUSH CS
  1e7a:1e52  CALL 0x2000:e814 ; -> FUN_2729_7584
  1e7a:1e55  MOV word ptr [BP + -0x8],AX
  1e7a:1e58  PUSH CS
  1e7a:1e59  CALL 0x2000:e845 ; -> FUN_2729_75b5
  1e7a:1e5c  MOV word ptr [BP + -0x6],AX
  1e7a:1e5f  PUSH CS
  1e7a:1e60  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:1e63  OR AL,AL
  1e7a:1e65  JZ 0x2000:0623 ; -> LAB_1e7a_1e83
  1e7a:1e67  PUSH word ptr [BP + 0x8]
  1e7a:1e6a  PUSH word ptr [BP + 0x6]
  1e7a:1e6d  LEA AX,[BP + -0x8]
  1e7a:1e70  PUSH SS
  1e7a:1e71  PUSH AX
  1e7a:1e72  MOV CX,0x8
  1e7a:1e75  CALLF 0x1000:1516 ; -> SCOPY@
  1e7a:1e7a  MOV DX,word ptr [BP + 0x8]
  1e7a:1e7d  MOV AX,word ptr [BP + 0x6]
  1e7a:1e80  JMP 0x2000:0760 ; -> LAB_1e7a_1fc0
  1e7a:1e83  PUSH CS
  1e7a:1e84  CALL 0x2000:e814 ; -> FUN_2729_7584
  1e7a:1e87  MOV word ptr [BP + -0x8],AX
  1e7a:1e8a  PUSH CS
  1e7a:1e8b  CALL 0x2000:e845 ; -> FUN_2729_75b5
  1e7a:1e8e  MOV word ptr [BP + -0x6],AX
  1e7a:1e91  MOV word ptr [BP + -0xc],0x0
  1e7a:1e96  JMP 0x2000:0680 ; -> LAB_1e7a_1ee0
  1e7a:1e98  MOV word ptr [BP + -0xa],0x0
  1e7a:1e9d  JMP 0x2000:0677 ; -> LAB_1e7a_1ed7
  1e7a:1e9f  MOV AL,[0x7b73] ; -> CBAY
  1e7a:1ea2  MOV AH,0x0
  1e7a:1ea4  MOV DX,word ptr [BP + -0x6]
  1e7a:1ea7  ADD DX,word ptr [BP + -0xc]
  1e7a:1eaa  SUB DX,AX
  1e7a:1eac  PUSH DX
  1e7a:1ead  MOV AL,[0x7b72] ; -> CBAX
  1e7a:1eb0  MOV AH,0x0
  1e7a:1eb2  MOV DX,word ptr [BP + -0x8]
  1e7a:1eb5  ADD DX,word ptr [BP + -0xa]
  1e7a:1eb8  SUB DX,AX
  1e7a:1eba  PUSH DX
  1e7a:1ebb  CALLF 0x1000:e755 ; -> GPixF
  1e7a:1ec0  ADD SP,0x4
  1e7a:1ec3  MOV BX,word ptr [BP + -0xc]
  1e7a:1ec6  IMUL BX,BX,0x9
  1e7a:1ec9  ADD BX,word ptr [BP + -0xa]
  1e7a:1ecc  LEA DX,[BP + -0x5e]
  1e7a:1ecf  ADD BX,DX
  1e7a:1ed1  MOV byte ptr SS:[BX],AL
  1e7a:1ed4  INC word ptr [BP + -0xa]
  1e7a:1ed7  CMP word ptr [BP + -0xa],0x9
  1e7a:1edb  JL 0x2000:063f ; -> LAB_1e7a_1e9f
  1e7a:1edd  INC word ptr [BP + -0xc]
  1e7a:1ee0  CMP word ptr [BP + -0xc],0x9
  1e7a:1ee4  JL 0x2000:0638 ; -> LAB_1e7a_1e98
  1e7a:1ee6  PUSH word ptr [BP + -0x6]
  1e7a:1ee9  PUSH word ptr [BP + -0x8]
  1e7a:1eec  PUSH CS
  1e7a:1eed  CALL 0x2000:e92f ; -> FUN_2729_769f
  1e7a:1ef0  ADD SP,0x4
  1e7a:1ef3  JMP 0x2000:0695 ; -> LAB_1e7a_1ef5
  1e7a:1ef5  PUSH CS
  1e7a:1ef6  CALL 0x2000:e814 ; -> FUN_2729_7584
  1e7a:1ef9  CMP AX,word ptr [BP + -0x8]
  1e7a:1efc  JNZ 0x2000:06ba ; -> LAB_1e7a_1f1a
  1e7a:1efe  PUSH CS
  1e7a:1eff  CALL 0x2000:e845 ; -> FUN_2729_75b5
  1e7a:1f02  CMP AX,word ptr [BP + -0x6]
  1e7a:1f05  JNZ 0x2000:06ba ; -> LAB_1e7a_1f1a
  1e7a:1f07  PUSH CS
  1e7a:1f08  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:1f0b  MOV AH,0x0
  1e7a:1f0d  OR AX,AX
  1e7a:1f0f  JNZ 0x2000:06ba ; -> LAB_1e7a_1f1a
  1e7a:1f11  CALLF 0x1000:2d11 ; -> kbhit
  1e7a:1f16  OR AX,AX
  1e7a:1f18  JZ 0x2000:0695 ; -> LAB_1e7a_1ef5
  1e7a:1f1a  MOV word ptr [BP + -0xc],0x0
  1e7a:1f1f  JMP 0x2000:070a ; -> LAB_1e7a_1f6a
  1e7a:1f21  MOV word ptr [BP + -0xa],0x0
  1e7a:1f26  JMP 0x2000:0701 ; -> LAB_1e7a_1f61
  1e7a:1f28  MOV BX,word ptr [BP + -0xc]
  1e7a:1f2b  IMUL BX,BX,0x9
  1e7a:1f2e  ADD BX,word ptr [BP + -0xa]
  1e7a:1f31  LEA AX,[BP + -0x5e]
  1e7a:1f34  ADD BX,AX
  1e7a:1f36  MOV AL,byte ptr SS:[BX]
  1e7a:1f39  PUSH AX
  1e7a:1f3a  MOV AL,[0x7b73] ; -> CBAY
  1e7a:1f3d  MOV AH,0x0
  1e7a:1f3f  MOV DX,word ptr [BP + -0x6]
  1e7a:1f42  ADD DX,word ptr [BP + -0xc]
  1e7a:1f45  SUB DX,AX
  1e7a:1f47  PUSH DX
  1e7a:1f48  MOV AL,[0x7b72] ; -> CBAX
  1e7a:1f4b  MOV AH,0x0
  1e7a:1f4d  MOV DX,word ptr [BP + -0x8]
  1e7a:1f50  ADD DX,word ptr [BP + -0xa]
  1e7a:1f53  SUB DX,AX
  1e7a:1f55  PUSH DX
  1e7a:1f56  CALLF 0x1000:e6fe ; -> SPixF
  1e7a:1f5b  ADD SP,0x6
  1e7a:1f5e  INC word ptr [BP + -0xa]
  1e7a:1f61  CMP word ptr [BP + -0xa],0x9
  1e7a:1f65  JL 0x2000:06c8 ; -> LAB_1e7a_1f28
  1e7a:1f67  INC word ptr [BP + -0xc]
  1e7a:1f6a  CMP word ptr [BP + -0xc],0x9
  1e7a:1f6e  JL 0x2000:06c1 ; -> LAB_1e7a_1f21
  1e7a:1f70  PUSH CS
  1e7a:1f71  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:1f74  MOV AH,0x0
  1e7a:1f76  OR AX,AX
  1e7a:1f78  JNZ 0x2000:0726 ; -> LAB_1e7a_1f86
  1e7a:1f7a  CALLF 0x1000:2d11 ; -> kbhit
  1e7a:1f7f  OR AX,AX
  1e7a:1f81  JNZ 0x2000:0726 ; -> LAB_1e7a_1f86
  1e7a:1f83  JMP 0x2000:0623 ; -> LAB_1e7a_1e83
  1e7a:1f86  PUSH CS
  1e7a:1f87  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:1f8a  MOV AH,0x0
  1e7a:1f8c  MOV word ptr [BP + -0x4],AX
  1e7a:1f8f  CMP word ptr [BP + -0x4],0x0
  1e7a:1f93  JNZ 0x2000:074d ; -> LAB_1e7a_1fad
  1e7a:1f95  CALLF 0x1000:2a9b ; -> getch
  1e7a:1f9a  MOV byte ptr [BP + -0x2],AL
  1e7a:1f9d  MOV AL,byte ptr [BP + -0x2]
  1e7a:1fa0  CBW
  1e7a:1fa1  OR AX,AX
  1e7a:1fa3  JNZ 0x2000:074d ; -> LAB_1e7a_1fad
  1e7a:1fa5  CALLF 0x1000:2a9b ; -> getch
  1e7a:1faa  MOV byte ptr [BP + -0x1],AL
  1e7a:1fad  CMP byte ptr [BP + 0xa],0x0
  1e7a:1fb1  JZ 0x2000:075d ; -> LAB_1e7a_1fbd
  1e7a:1fb3  JMP 0x2000:0755 ; -> LAB_1e7a_1fb5
  1e7a:1fb5  PUSH CS
  1e7a:1fb6  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:1fb9  OR AL,AL
  1e7a:1fbb  JNZ 0x2000:0755 ; -> LAB_1e7a_1fb5
  1e7a:1fbd  JMP 0x2000:0607 ; -> LAB_1e7a_1e67
  1e7a:1fc0  LEAVE
  1e7a:1fc1  RETF
;; ==== 1e7a:1fc2 IconHit  ; IconHit(int, int, int)
  1e7a:1fc2  PUSH BP
  1e7a:1fc3  MOV BP,SP
  1e7a:1fc5  MOV BX,word ptr [BP + 0x6]
  1e7a:1fc8  IMUL BX,BX,0x29
  1e7a:1fcb  CMP word ptr [BX + 0x6429],0x0
  1e7a:1fd0  JL 0x2000:07e2 ; -> LAB_1e7a_2042
  1e7a:1fd2  MOV BX,word ptr [BP + 0x6]
  1e7a:1fd5  IMUL BX,BX,0x29
  1e7a:1fd8  MOV AX,word ptr [BX + 0x6429]
  1e7a:1fdc  MOV BX,word ptr [BP + 0x6]
  1e7a:1fdf  IMUL BX,BX,0x29
  1e7a:1fe2  ADD AX,word ptr [BX + 0x642d]
  1e7a:1fe6  CWD
  1e7a:1fe7  PUSH DX
  1e7a:1fe8  PUSH AX
  1e7a:1fe9  MOV BX,word ptr [BP + 0x6]
  1e7a:1fec  IMUL BX,BX,0x29
  1e7a:1fef  MOV AX,word ptr [BX + 0x6429]
  1e7a:1ff3  CWD
  1e7a:1ff4  PUSH DX
  1e7a:1ff5  PUSH AX
  1e7a:1ff6  MOV AX,word ptr [BP + 0x8]
  1e7a:1ff9  CWD
  1e7a:1ffa  PUSH DX
  1e7a:1ffb  PUSH AX
  1e7a:1ffc  CALLF 0x1000:d326 ; -> Inside
  1e7a:2001  ADD SP,0xc
  1e7a:2004  OR AL,AL
  1e7a:2006  JZ 0x2000:07e2 ; -> LAB_1e7a_2042
  1e7a:2008  MOV BX,word ptr [BP + 0x6]
  1e7a:200b  IMUL BX,BX,0x29
  1e7a:200e  MOV AX,word ptr [BX + 0x642b]
  1e7a:2012  MOV BX,word ptr [BP + 0x6]
  1e7a:2015  IMUL BX,BX,0x29
  1e7a:2018  ADD AX,word ptr [BX + 0x642f]
  1e7a:201c  CWD
  1e7a:201d  PUSH DX
  1e7a:201e  PUSH AX
  1e7a:201f  MOV BX,word ptr [BP + 0x6]
  1e7a:2022  IMUL BX,BX,0x29
  1e7a:2025  MOV AX,word ptr [BX + 0x642b]
  1e7a:2029  CWD
  1e7a:202a  PUSH DX
  1e7a:202b  PUSH AX
  1e7a:202c  MOV AX,word ptr [BP + 0xa]
  1e7a:202f  CWD
  1e7a:2030  PUSH DX
  1e7a:2031  PUSH AX
  1e7a:2032  CALLF 0x1000:d326 ; -> Inside
  1e7a:2037  ADD SP,0xc
  1e7a:203a  OR AL,AL
  1e7a:203c  JZ 0x2000:07e2 ; -> LAB_1e7a_2042
  1e7a:203e  MOV AL,0x1
  1e7a:2040  JMP 0x2000:07e6 ; -> LAB_1e7a_2046
  1e7a:2042  MOV AL,0x0
  1e7a:2044  JMP 0x2000:07e0 ; -> LAB_1e7a_2040
  1e7a:2046  POP BP
  1e7a:2047  RETF
;; ==== 1e7a:2048 IconIn  ; IconIn(int, int)
  1e7a:2048  ENTER 0x2,0x0
  1e7a:204c  MOV word ptr [BP + -0x2],0x0
  1e7a:2051  JMP 0x2000:080f ; -> LAB_1e7a_206f
  1e7a:2053  PUSH word ptr [BP + 0x8]
  1e7a:2056  PUSH word ptr [BP + 0x6]
  1e7a:2059  PUSH word ptr [BP + -0x2]
  1e7a:205c  PUSH CS
  1e7a:205d  CALL 0x2000:0762 ; -> IconHit
  1e7a:2060  ADD SP,0x6
  1e7a:2063  OR AL,AL
  1e7a:2065  JZ 0x2000:080c ; -> LAB_1e7a_206c
  1e7a:2067  MOV AX,word ptr [BP + -0x2]
  1e7a:206a  JMP 0x2000:081a ; -> LAB_1e7a_207a
  1e7a:206c  INC word ptr [BP + -0x2]
  1e7a:206f  CMP word ptr [BP + -0x2],0x64
  1e7a:2073  JL 0x2000:07f3 ; -> LAB_1e7a_2053
  1e7a:2075  MOV AX,0xffff
  1e7a:2078  JMP 0x2000:080a ; -> LAB_1e7a_206a
  1e7a:207a  LEAVE
  1e7a:207b  RETF
;; ==== 1e7a:207c NextIcDwn  ; NextIcDwn(int*)
  1e7a:207c  PUSH BP
  1e7a:207d  MOV BP,SP
  1e7a:207f  LES BX,[BP + 0x6]
  1e7a:2082  DEC word ptr ES:[BX]
  1e7a:2085  LES BX,[BP + 0x6]
  1e7a:2088  CMP word ptr ES:[BX],0x0
  1e7a:208c  JGE 0x2000:0836 ; -> LAB_1e7a_2096
  1e7a:208e  LES BX,[BP + 0x6]
  1e7a:2091  MOV word ptr ES:[BX],0x63
  1e7a:2096  LES BX,[BP + 0x6]
  1e7a:2099  MOV BX,word ptr ES:[BX]
  1e7a:209c  IMUL BX,BX,0x29
  1e7a:209f  CMP word ptr [BX + 0x6429],0x0
  1e7a:20a4  JL 0x2000:081f ; -> LAB_1e7a_207f
  1e7a:20a6  LES BX,[BP + 0x6]
  1e7a:20a9  MOV BX,word ptr ES:[BX]
  1e7a:20ac  IMUL BX,BX,0x29
  1e7a:20af  CMP byte ptr [BX + 0x6450],0x0
  1e7a:20b4  JZ 0x2000:081f ; -> LAB_1e7a_207f
  1e7a:20b6  POP BP
  1e7a:20b7  RETF
;; ==== 1e7a:20b8 NextIcUp  ; NextIcUp(int*)
  1e7a:20b8  PUSH BP
  1e7a:20b9  MOV BP,SP
  1e7a:20bb  LES BX,[BP + 0x6]
  1e7a:20be  INC word ptr ES:[BX]
  1e7a:20c1  LES BX,[BP + 0x6]
  1e7a:20c4  CMP word ptr ES:[BX],0x64
  1e7a:20c8  JL 0x2000:0872 ; -> LAB_1e7a_20d2
  1e7a:20ca  LES BX,[BP + 0x6]
  1e7a:20cd  MOV word ptr ES:[BX],0x0
  1e7a:20d2  LES BX,[BP + 0x6]
  1e7a:20d5  MOV BX,word ptr ES:[BX]
  1e7a:20d8  IMUL BX,BX,0x29
  1e7a:20db  CMP word ptr [BX + 0x6429],0x0
  1e7a:20e0  JL 0x2000:085b ; -> LAB_1e7a_20bb
  1e7a:20e2  LES BX,[BP + 0x6]
  1e7a:20e5  MOV BX,word ptr ES:[BX]
  1e7a:20e8  IMUL BX,BX,0x29
  1e7a:20eb  CMP byte ptr [BX + 0x6450],0x0
  1e7a:20f0  JZ 0x2000:085b ; -> LAB_1e7a_20bb
  1e7a:20f2  POP BP
  1e7a:20f3  RETF
;; ==== 1e7a:20f4 MarkIcon  ; MarkIcon(int)
  1e7a:20f4  PUSH BP
  1e7a:20f5  MOV BP,SP
  1e7a:20f7  MOV AL,[0x641d] ; -> WT1
  1e7a:20fa  PUSH AX
  1e7a:20fb  MOV BX,word ptr [BP + 0x6]
  1e7a:20fe  IMUL BX,BX,0x29
  1e7a:2101  MOV AX,word ptr [BX + 0x642b]
  1e7a:2105  MOV BX,word ptr [BP + 0x6]
  1e7a:2108  IMUL BX,BX,0x29
  1e7a:210b  ADD AX,word ptr [BX + 0x642f]
  1e7a:210f  INC AX
  1e7a:2110  PUSH AX
  1e7a:2111  MOV BX,word ptr [BP + 0x6]
  1e7a:2114  IMUL BX,BX,0x29
  1e7a:2117  MOV AX,word ptr [BX + 0x6429]
  1e7a:211b  MOV BX,word ptr [BP + 0x6]
  1e7a:211e  IMUL BX,BX,0x29
  1e7a:2121  ADD AX,word ptr [BX + 0x642d]
  1e7a:2125  INC AX
  1e7a:2126  PUSH AX
  1e7a:2127  MOV BX,word ptr [BP + 0x6]
  1e7a:212a  IMUL BX,BX,0x29
  1e7a:212d  MOV AX,word ptr [BX + 0x642b]
  1e7a:2131  DEC AX
  1e7a:2132  PUSH AX
  1e7a:2133  MOV BX,word ptr [BP + 0x6]
  1e7a:2136  IMUL BX,BX,0x29
  1e7a:2139  MOV AX,word ptr [BX + 0x6429]
  1e7a:213d  DEC AX
  1e7a:213e  PUSH AX
  1e7a:213f  CALLF 0x1000:df91 ; -> DFrame
  1e7a:2144  ADD SP,0xa
  1e7a:2147  POP BP
  1e7a:2148  RETF
;; ==== 1e7a:2149 UnmarkIcon  ; UnmarkIcon(int)
  1e7a:2149  PUSH BP
  1e7a:214a  MOV BP,SP
  1e7a:214c  MOV AL,[0x641b] ; -> WG1
  1e7a:214f  PUSH AX
  1e7a:2150  MOV BX,word ptr [BP + 0x6]
  1e7a:2153  IMUL BX,BX,0x29
  1e7a:2156  MOV AX,word ptr [BX + 0x642b]
  1e7a:215a  MOV BX,word ptr [BP + 0x6]
  1e7a:215d  IMUL BX,BX,0x29
  1e7a:2160  ADD AX,word ptr [BX + 0x642f]
  1e7a:2164  INC AX
  1e7a:2165  PUSH AX
  1e7a:2166  MOV BX,word ptr [BP + 0x6]
  1e7a:2169  IMUL BX,BX,0x29
  1e7a:216c  MOV AX,word ptr [BX + 0x6429]
  1e7a:2170  MOV BX,word ptr [BP + 0x6]
  1e7a:2173  IMUL BX,BX,0x29
  1e7a:2176  ADD AX,word ptr [BX + 0x642d]
  1e7a:217a  INC AX
  1e7a:217b  PUSH AX
  1e7a:217c  MOV BX,word ptr [BP + 0x6]
  1e7a:217f  IMUL BX,BX,0x29
  1e7a:2182  MOV AX,word ptr [BX + 0x642b]
  1e7a:2186  DEC AX
  1e7a:2187  PUSH AX
  1e7a:2188  MOV BX,word ptr [BP + 0x6]
  1e7a:218b  IMUL BX,BX,0x29
  1e7a:218e  MOV AX,word ptr [BX + 0x6429]
  1e7a:2192  DEC AX
  1e7a:2193  PUSH AX
  1e7a:2194  CALLF 0x1000:df91 ; -> DFrame
  1e7a:2199  ADD SP,0xa
  1e7a:219c  POP BP
  1e7a:219d  RETF
;; ==== 1e7a:219e UnmarkAllTxtB  ; UnmarkAllTxtB()
  1e7a:219e  ENTER 0x2,0x0
  1e7a:21a2  MOV word ptr [BP + -0x2],0x0
  1e7a:21a7  JMP 0x2000:09aa ; -> LAB_1e7a_220a
  1e7a:21a9  MOV BX,word ptr [BP + -0x2]
  1e7a:21ac  IMUL BX,BX,0xe
  1e7a:21af  CMP word ptr [BX + 0x7b24],0x0
  1e7a:21b4  JL 0x2000:09a7 ; -> LAB_1e7a_2207
  1e7a:21b6  MOV AL,[0x6419] ; -> WB1
  1e7a:21b9  PUSH AX
  1e7a:21ba  MOV BX,word ptr [BP + -0x2]
  1e7a:21bd  IMUL BX,BX,0xe
  1e7a:21c0  MOV AX,word ptr [BX + 0x7b26]
  1e7a:21c4  ADD AX,0x7
  1e7a:21c7  PUSH AX
  1e7a:21c8  MOV BX,word ptr [BP + -0x2]
  1e7a:21cb  IMUL BX,BX,0xe
  1e7a:21ce  MOV AX,word ptr [BX + 0x7b24]
  1e7a:21d2  MOV BX,word ptr [BP + -0x2]
  1e7a:21d5  IMUL BX,BX,0xe
  1e7a:21d8  MOV DX,word ptr [BX + 0x7b28]
  1e7a:21dc  SHL DX,0x2
  1e7a:21df  ADD AX,DX
  1e7a:21e1  INC AX
  1e7a:21e2  PUSH AX
  1e7a:21e3  MOV BX,word ptr [BP + -0x2]
  1e7a:21e6  IMUL BX,BX,0xe
  1e7a:21e9  MOV AX,word ptr [BX + 0x7b26]
  1e7a:21ed  ADD AX,0x7
  1e7a:21f0  PUSH AX
  1e7a:21f1  MOV BX,word ptr [BP + -0x2]
  1e7a:21f4  IMUL BX,BX,0xe
  1e7a:21f7  MOV AX,word ptr [BX + 0x7b24]
  1e7a:21fb  ADD AX,0x2
  1e7a:21fe  PUSH AX
  1e7a:21ff  CALLF 0x1000:df91 ; -> DFrame
  1e7a:2204  ADD SP,0xa
  1e7a:2207  INC word ptr [BP + -0x2]
  1e7a:220a  CMP word ptr [BP + -0x2],0x5
  1e7a:220e  JL 0x2000:0949 ; -> LAB_1e7a_21a9
  1e7a:2210  LEAVE
  1e7a:2211  RETF
;; ==== 1e7a:2212 NextTxtBUp  ; NextTxtBUp(int*)
  1e7a:2212  PUSH BP
  1e7a:2213  MOV BP,SP
  1e7a:2215  LES BX,[BP + 0x6]
  1e7a:2218  INC word ptr ES:[BX]
  1e7a:221b  LES BX,[BP + 0x6]
  1e7a:221e  CMP word ptr ES:[BX],0x5
  1e7a:2222  JL 0x2000:09cc ; -> LAB_1e7a_222c
  1e7a:2224  LES BX,[BP + 0x6]
  1e7a:2227  MOV word ptr ES:[BX],0x0
  1e7a:222c  LES BX,[BP + 0x6]
  1e7a:222f  MOV BX,word ptr ES:[BX]
  1e7a:2232  IMUL BX,BX,0xe
  1e7a:2235  CMP word ptr [BX + 0x7b24],0x0
  1e7a:223a  JL 0x2000:09b5 ; -> LAB_1e7a_2215
  1e7a:223c  POP BP
  1e7a:223d  RETF
;; ==== 1e7a:223e IcIncom  ; IcIncom(int*, char*, char*)
  1e7a:223e  ENTER 0xa,0x0
  1e7a:2242  PUSH 0x1
  1e7a:2244  PUSH CS
  1e7a:2245  CALL 0x2000:e874 ; -> FUN_2729_75e4
  1e7a:2248  POP CX
  1e7a:2249  LES BX,[BP + 0x6]
  1e7a:224c  CMP word ptr ES:[BX],-0x1
  1e7a:2250  JZ 0x2000:09fd ; -> LAB_1e7a_225d
  1e7a:2252  LES BX,[BP + 0x6]
  1e7a:2255  PUSH word ptr ES:[BX]
  1e7a:2258  PUSH CS
  1e7a:2259  CALL 0x2000:0894 ; -> MarkIcon
  1e7a:225c  POP CX
  1e7a:225d  MOV word ptr [BP + -0xa],0xfffd
  1e7a:2262  PUSH 0x0
  1e7a:2264  PUSH SS
  1e7a:2265  LEA AX,[BP + -0x8]
  1e7a:2268  PUSH AX
  1e7a:2269  PUSH CS
  1e7a:226a  CALL 0x2000:05dc ; -> InCom
  1e7a:226d  ADD SP,0x6
  1e7a:2270  LES BX,[BP + 0xa]
  1e7a:2273  MOV AL,byte ptr [BP + -0x2]
  1e7a:2276  MOV byte ptr ES:[BX],AL
  1e7a:2279  LES BX,[BP + 0xe]
  1e7a:227c  MOV AL,byte ptr [BP + -0x1]
  1e7a:227f  MOV byte ptr ES:[BX],AL
  1e7a:2282  CMP word ptr [BP + -0x4],0x1
  1e7a:2286  JNZ 0x2000:0a51 ; -> LAB_1e7a_22b1
  1e7a:2288  PUSH word ptr [BP + -0x6]
  1e7a:228b  PUSH word ptr [BP + -0x8]
  1e7a:228e  PUSH CS
  1e7a:228f  CALL 0x2000:07e8 ; -> IconIn
  1e7a:2292  ADD SP,0x4
  1e7a:2295  MOV word ptr [BP + -0xa],AX
  1e7a:2298  CMP word ptr [BP + -0xa],-0x1
  1e7a:229c  JNZ 0x2000:0a43 ; -> LAB_1e7a_22a3
  1e7a:229e  MOV word ptr [BP + -0xa],0xfffe
  1e7a:22a3  CMP word ptr [BP + -0xa],-0x2
  1e7a:22a7  JZ 0x2000:0a51 ; -> LAB_1e7a_22b1
  1e7a:22a9  PUSH word ptr [BP + -0xa]
  1e7a:22ac  PUSH CS
  1e7a:22ad  CALL 0x2000:f327 ; -> FUN_2729_8097
  1e7a:22b0  POP CX
  1e7a:22b1  CMP byte ptr [BP + -0x2],0x1b
  1e7a:22b5  JNZ 0x2000:0a5c ; -> LAB_1e7a_22bc
  1e7a:22b7  MOV word ptr [BP + -0xa],0xffff
  1e7a:22bc  CMP byte ptr [BP + -0x2],0xd
  1e7a:22c0  JNZ 0x2000:0a6b ; -> LAB_1e7a_22cb
  1e7a:22c2  LES BX,[BP + 0x6]
  1e7a:22c5  MOV AX,word ptr ES:[BX]
  1e7a:22c8  MOV word ptr [BP + -0xa],AX
  1e7a:22cb  CMP byte ptr [BP + -0x1],0x48
  1e7a:22cf  JNZ 0x2000:0aa2 ; -> LAB_1e7a_2302
  1e7a:22d1  LES BX,[BP + 0x6]
  1e7a:22d4  CMP word ptr ES:[BX],-0x1
  1e7a:22d8  JZ 0x2000:0aa2 ; -> LAB_1e7a_2302
  1e7a:22da  LES BX,[BP + 0x6]
  1e7a:22dd  PUSH word ptr ES:[BX]
  1e7a:22e0  PUSH CS
  1e7a:22e1  CALL 0x2000:08e9 ; -> UnmarkIcon
  1e7a:22e4  POP CX
  1e7a:22e5  PUSH word ptr [BP + 0x8]
  1e7a:22e8  PUSH word ptr [BP + 0x6]
  1e7a:22eb  PUSH CS
  1e7a:22ec  CALL 0x2000:081c ; -> NextIcDwn
  1e7a:22ef  ADD SP,0x4
  1e7a:22f2  LES BX,[BP + 0x6]
  1e7a:22f5  PUSH word ptr ES:[BX]
  1e7a:22f8  PUSH CS
  1e7a:22f9  CALL 0x2000:0894 ; -> MarkIcon
  1e7a:22fc  POP CX
  1e7a:22fd  MOV word ptr [BP + -0xa],0xfffe
  1e7a:2302  CMP byte ptr [BP + -0x1],0x50
  1e7a:2306  JNZ 0x2000:0ad9 ; -> LAB_1e7a_2339
  1e7a:2308  LES BX,[BP + 0x6]
  1e7a:230b  CMP word ptr ES:[BX],-0x1
  1e7a:230f  JZ 0x2000:0ad9 ; -> LAB_1e7a_2339
  1e7a:2311  LES BX,[BP + 0x6]
  1e7a:2314  PUSH word ptr ES:[BX]
  1e7a:2317  PUSH CS
  1e7a:2318  CALL 0x2000:08e9 ; -> UnmarkIcon
  1e7a:231b  POP CX
  1e7a:231c  PUSH word ptr [BP + 0x8]
  1e7a:231f  PUSH word ptr [BP + 0x6]
  1e7a:2322  PUSH CS
  1e7a:2323  CALL 0x2000:0858 ; -> NextIcUp
  1e7a:2326  ADD SP,0x4
  1e7a:2329  LES BX,[BP + 0x6]
  1e7a:232c  PUSH word ptr ES:[BX]
  1e7a:232f  PUSH CS
  1e7a:2330  CALL 0x2000:0894 ; -> MarkIcon
  1e7a:2333  POP CX
  1e7a:2334  MOV word ptr [BP + -0xa],0xfffe
  1e7a:2339  CMP byte ptr [BP + -0x1],0x3b
  1e7a:233d  JNZ 0x2000:0af2 ; -> LAB_1e7a_2352
  1e7a:233f  MOV AL,[0x7b75] ; -> HelpRunning
  1e7a:2342  MOV AH,0x0
  1e7a:2344  OR AX,AX
  1e7a:2346  JNZ 0x2000:0af2 ; -> LAB_1e7a_2352
  1e7a:2348  NOP
  1e7a:2349  PUSH CS
  1e7a:234a  CALL 0x2000:2d37 ; -> Help
  1e7a:234d  MOV word ptr [BP + -0xa],0xfffc
  1e7a:2352  CMP word ptr [BP + -0xa],-0x2
  1e7a:2356  JNZ 0x2000:0b02 ; -> LAB_1e7a_2362
  1e7a:2358  JMP 0x2000:0afa ; -> LAB_1e7a_235a
  1e7a:235a  PUSH CS
  1e7a:235b  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:235e  OR AL,AL
  1e7a:2360  JNZ 0x2000:0afa ; -> LAB_1e7a_235a
  1e7a:2362  CMP word ptr [BP + -0xa],-0x2
  1e7a:2366  JNZ 0x2000:0b0b ; -> LAB_1e7a_236b
  1e7a:2368  JMP 0x2000:09fd ; -> LAB_1e7a_225d
  1e7a:236b  MOV AX,word ptr [BP + -0xa]
  1e7a:236e  JMP 0x2000:0b10 ; -> LAB_1e7a_2370
  1e7a:2370  LEAVE
  1e7a:2371  RETF
;; ==== 1e7a:2372 EIcIncom  ; EIcIncom(int*, void(*)(void)*)
  1e7a:2372  ENTER 0xc,0x0
  1e7a:2376  PUSH SI
  1e7a:2377  MOV word ptr [BP + -0x2],0xfffe
  1e7a:237c  MOV word ptr [BP + -0xa],0xffff
  1e7a:2381  MOV word ptr [BP + -0xc],0x0
  1e7a:2386  MOV AX,word ptr [BP + 0x6]
  1e7a:2389  OR AX,word ptr [BP + 0x8]
  1e7a:238c  JNZ 0x2000:0b37 ; -> LAB_1e7a_2397
  1e7a:238e  LEA AX,[BP + -0xc]
  1e7a:2391  MOV word ptr [BP + 0x8],SS
  1e7a:2394  MOV word ptr [BP + 0x6],AX
  1e7a:2397  PUSH CS
  1e7a:2398  CALL 0x2000:093e ; -> UnmarkAllTxtB
  1e7a:239b  MOV word ptr [BP + -0x6],0x0
  1e7a:23a0  JMP 0x2000:0b71 ; -> LAB_1e7a_23d1
  1e7a:23a2  MOV BX,word ptr [BP + -0x6]
  1e7a:23a5  IMUL BX,BX,0xe
  1e7a:23a8  CMP word ptr [BX + 0x7b24],0x0
  1e7a:23ad  JL 0x2000:0b6e ; -> LAB_1e7a_23ce
  1e7a:23af  MOV BX,word ptr [BP + -0x6]
  1e7a:23b2  IMUL BX,BX,0xe
  1e7a:23b5  CMP word ptr [BX + 0x7b2a],0x0
  1e7a:23ba  JL 0x2000:0b6e ; -> LAB_1e7a_23ce
  1e7a:23bc  MOV AX,word ptr [BP + -0x6]
  1e7a:23bf  MOV word ptr [BP + -0xa],AX
  1e7a:23c2  PUSH 0x0
  1e7a:23c4  PUSH word ptr [BP + -0xa]
  1e7a:23c7  PUSH CS
  1e7a:23c8  CALL 0x2000:02c3 ; -> DrawTxtB
  1e7a:23cb  ADD SP,0x4
  1e7a:23ce  INC word ptr [BP + -0x6]
  1e7a:23d1  CMP word ptr [BP + -0x6],0x5
  1e7a:23d5  JGE 0x2000:0b7d ; -> LAB_1e7a_23dd
  1e7a:23d7  CMP word ptr [BP + -0xa],-0x1
  1e7a:23db  JZ 0x2000:0b42 ; -> LAB_1e7a_23a2
  1e7a:23dd  MOV AL,0x1
  1e7a:23df  MOV byte ptr [BP + -0x8],AL
  1e7a:23e2  MOV byte ptr [BP + -0x7],AL
  1e7a:23e5  PUSH SS
  1e7a:23e6  LEA AX,[BP + -0x8]
  1e7a:23e9  PUSH AX
  1e7a:23ea  PUSH SS
  1e7a:23eb  LEA AX,[BP + -0x7]
  1e7a:23ee  PUSH AX
  1e7a:23ef  PUSH word ptr [BP + 0x8]
  1e7a:23f2  PUSH word ptr [BP + 0x6]
  1e7a:23f5  PUSH CS
  1e7a:23f6  CALL 0x2000:09de ; -> IcIncom
  1e7a:23f9  ADD SP,0xc
  1e7a:23fc  MOV word ptr [BP + -0x2],AX
  1e7a:23ff  CMP word ptr [BP + -0x2],0x0
  1e7a:2403  JGE 0x2000:0ba8 ; -> LAB_1e7a_2408
  1e7a:2405  JMP 0x2000:10c9 ; -> LAB_1e7a_2929
  1e7a:2408  MOV word ptr [BP + -0x6],0x0
  1e7a:240d  JMP 0x2000:0c17 ; -> LAB_1e7a_2477
  1e7a:240f  MOV BX,word ptr [BP + -0x6]
  1e7a:2412  IMUL BX,BX,0x29
  1e7a:2415  CMP word ptr [BX + 0x742d],0x0
  1e7a:241a  JL 0x2000:0c14 ; -> LAB_1e7a_2474
  1e7a:241c  MOV BX,word ptr [BP + -0x6]
  1e7a:241f  IMUL BX,BX,0x29
  1e7a:2422  MOV AX,word ptr [BX + 0x7435]
  1e7a:2426  CMP AX,word ptr [BP + -0x2]
  1e7a:2429  JNZ 0x2000:0c14 ; -> LAB_1e7a_2474
  1e7a:242b  MOV BX,word ptr [BP + -0x6]
  1e7a:242e  IMUL BX,BX,0x29
  1e7a:2431  LES BX,[BX + 0x7431]
  1e7a:2435  CMP byte ptr ES:[BX],0x0
  1e7a:2439  JZ 0x2000:0beb ; -> LAB_1e7a_244b
  1e7a:243b  MOV BX,word ptr [BP + -0x6]
  1e7a:243e  IMUL BX,BX,0x29
  1e7a:2441  LES BX,[BX + 0x7431]
  1e7a:2445  MOV byte ptr ES:[BX],0x0
  1e7a:2449  JMP 0x2000:0bf9 ; -> LAB_1e7a_2459
  1e7a:244b  MOV BX,word ptr [BP + -0x6]
  1e7a:244e  IMUL BX,BX,0x29
  1e7a:2451  LES BX,[BX + 0x7431]
  1e7a:2455  MOV byte ptr ES:[BX],0x1
  1e7a:2459  PUSH 0x0
  1e7a:245b  PUSH word ptr [BP + -0x6]
  1e7a:245e  PUSH CS
  1e7a:245f  CALL 0x2000:f516 ; -> LAB_2729_8285+1
  1e7a:2462  ADD SP,0x4
  1e7a:2465  MOV word ptr [BP + -0x2],0xfffe
  1e7a:246a  JMP 0x2000:0c0c ; -> LAB_1e7a_246c
  1e7a:246c  PUSH CS
  1e7a:246d  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2470  OR AL,AL
  1e7a:2472  JNZ 0x2000:0c0c ; -> LAB_1e7a_246c
  1e7a:2474  INC word ptr [BP + -0x6]
  1e7a:2477  CMP word ptr [BP + -0x6],0xa
  1e7a:247b  JL 0x2000:0baf ; -> LAB_1e7a_240f
  1e7a:247d  MOV word ptr [BP + -0x6],0x0
  1e7a:2482  JMP 0x2000:0d3a ; -> LAB_1e7a_259a
  1e7a:2485  MOV BX,word ptr [BP + -0x6]
  1e7a:2488  IMUL BX,BX,0x32
  1e7a:248b  CMP word ptr [BX + 0x75c7],0x0
  1e7a:2490  JGE 0x2000:0c35 ; -> LAB_1e7a_2495
  1e7a:2492  JMP 0x2000:0d37 ; -> LAB_1e7a_2597
  1e7a:2495  MOV BX,word ptr [BP + -0x6]
  1e7a:2498  IMUL BX,BX,0x32
  1e7a:249b  MOV AX,word ptr [BX + 0x75f4]
  1e7a:249f  CMP AX,word ptr [BP + -0x2]
  1e7a:24a2  JNZ 0x2000:0cb6 ; -> LAB_1e7a_2516
  1e7a:24a4  JMP 0x2000:0ca8 ; -> LAB_1e7a_2508
  1e7a:24a6  MOV BX,word ptr [BP + -0x6]
  1e7a:24a9  IMUL BX,BX,0x32
  1e7a:24ac  MOV AX,word ptr [BX + 0x75cd]
  1e7a:24b0  CWD
  1e7a:24b1  PUSH DX
  1e7a:24b2  PUSH AX
  1e7a:24b3  MOV BX,word ptr [BP + -0x6]
  1e7a:24b6  IMUL BX,BX,0x32
  1e7a:24b9  MOV AX,word ptr [BX + 0x75cb]
  1e7a:24bd  CWD
  1e7a:24be  PUSH DX
  1e7a:24bf  PUSH AX
  1e7a:24c0  MOV BX,word ptr [BP + -0x6]
  1e7a:24c3  IMUL BX,BX,0x32
  1e7a:24c6  LES BX,[BX + 0x75d1]
  1e7a:24ca  MOV AX,word ptr ES:[BX]
  1e7a:24cd  MOV BX,word ptr [BP + -0x6]
  1e7a:24d0  IMUL BX,BX,0x32
  1e7a:24d3  ADD AX,word ptr [BX + 0x75cf]
  1e7a:24d7  CWD
  1e7a:24d8  PUSH DX
  1e7a:24d9  PUSH AX
  1e7a:24da  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:24df  ADD SP,0xc
  1e7a:24e2  MOV BX,word ptr [BP + -0x6]
  1e7a:24e5  IMUL BX,BX,0x32
  1e7a:24e8  LES BX,[BX + 0x75d1]
  1e7a:24ec  MOV word ptr ES:[BX],AX
  1e7a:24ef  PUSH 0x0
  1e7a:24f1  PUSH word ptr [BP + -0x6]
  1e7a:24f4  PUSH CS
  1e7a:24f5  CALL 0x2000:f87c ; -> LAB_2729_85ea+2
  1e7a:24f8  ADD SP,0x4
  1e7a:24fb  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2500  PUSH 0x64
  1e7a:2502  CALLF 0x1000:24a3 ; -> delay
  1e7a:2507  POP CX
  1e7a:2508  PUSH CS
  1e7a:2509  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:250c  OR AL,AL
  1e7a:250e  JNZ 0x2000:0c46 ; -> LAB_1e7a_24a6
  1e7a:2510  CMP word ptr [BP + -0x2],-0x2
  1e7a:2514  JNZ 0x2000:0c46 ; -> LAB_1e7a_24a6
  1e7a:2516  MOV BX,word ptr [BP + -0x6]
  1e7a:2519  IMUL BX,BX,0x32
  1e7a:251c  MOV AX,word ptr [BX + 0x75f6]
  1e7a:2520  CMP AX,word ptr [BP + -0x2]
  1e7a:2523  JNZ 0x2000:0d37 ; -> LAB_1e7a_2597
  1e7a:2525  JMP 0x2000:0d29 ; -> LAB_1e7a_2589
  1e7a:2527  MOV BX,word ptr [BP + -0x6]
  1e7a:252a  IMUL BX,BX,0x32
  1e7a:252d  MOV AX,word ptr [BX + 0x75cd]
  1e7a:2531  CWD
  1e7a:2532  PUSH DX
  1e7a:2533  PUSH AX
  1e7a:2534  MOV BX,word ptr [BP + -0x6]
  1e7a:2537  IMUL BX,BX,0x32
  1e7a:253a  MOV AX,word ptr [BX + 0x75cb]
  1e7a:253e  CWD
  1e7a:253f  PUSH DX
  1e7a:2540  PUSH AX
  1e7a:2541  MOV BX,word ptr [BP + -0x6]
  1e7a:2544  IMUL BX,BX,0x32
  1e7a:2547  LES BX,[BX + 0x75d1]
  1e7a:254b  MOV AX,word ptr ES:[BX]
  1e7a:254e  MOV BX,word ptr [BP + -0x6]
  1e7a:2551  IMUL BX,BX,0x32
  1e7a:2554  SUB AX,word ptr [BX + 0x75cf]
  1e7a:2558  CWD
  1e7a:2559  PUSH DX
  1e7a:255a  PUSH AX
  1e7a:255b  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:2560  ADD SP,0xc
  1e7a:2563  MOV BX,word ptr [BP + -0x6]
  1e7a:2566  IMUL BX,BX,0x32
  1e7a:2569  LES BX,[BX + 0x75d1]
  1e7a:256d  MOV word ptr ES:[BX],AX
  1e7a:2570  PUSH 0x0
  1e7a:2572  PUSH word ptr [BP + -0x6]
  1e7a:2575  PUSH CS
  1e7a:2576  CALL 0x2000:f87c ; -> LAB_2729_85ea+2
  1e7a:2579  ADD SP,0x4
  1e7a:257c  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2581  PUSH 0x64
  1e7a:2583  CALLF 0x1000:24a3 ; -> delay
  1e7a:2588  POP CX
  1e7a:2589  PUSH CS
  1e7a:258a  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:258d  OR AL,AL
  1e7a:258f  JNZ 0x2000:0cc7 ; -> LAB_1e7a_2527
  1e7a:2591  CMP word ptr [BP + -0x2],-0x2
  1e7a:2595  JNZ 0x2000:0cc7 ; -> LAB_1e7a_2527
  1e7a:2597  INC word ptr [BP + -0x6]
  1e7a:259a  CMP word ptr [BP + -0x6],0xa
  1e7a:259e  JGE 0x2000:0d43 ; -> LAB_1e7a_25a3
  1e7a:25a0  JMP 0x2000:0c25 ; -> LAB_1e7a_2485
  1e7a:25a3  MOV word ptr [BP + -0x6],0x0
  1e7a:25a8  JMP 0x2000:0fdb ; -> LAB_1e7a_283b
  1e7a:25ab  MOV BX,word ptr [BP + -0x6]
  1e7a:25ae  IMUL BX,BX,0x123
  1e7a:25b2  CMP word ptr [BX + 0x77bb],0x0
  1e7a:25b7  JGE 0x2000:0d5c ; -> LAB_1e7a_25bc
  1e7a:25b9  JMP 0x2000:0fd8 ; -> LAB_1e7a_2838
  1e7a:25bc  MOV BX,word ptr [BP + -0x6]
  1e7a:25bf  IMUL BX,BX,0x123
  1e7a:25c3  MOV AX,word ptr [BX + 0x77cb]
  1e7a:25c7  CMP AX,word ptr [BP + -0x2]
  1e7a:25ca  JNZ 0x2000:0dae ; -> LAB_1e7a_260e
  1e7a:25cc  JMP 0x2000:0da0 ; -> LAB_1e7a_2600
  1e7a:25ce  MOV BX,word ptr [BP + -0x6]
  1e7a:25d1  IMUL BX,BX,0x123
  1e7a:25d5  CMP word ptr [BX + 0x77c5],0x0
  1e7a:25da  JLE 0x2000:0d93 ; -> LAB_1e7a_25f3
  1e7a:25dc  MOV BX,word ptr [BP + -0x6]
  1e7a:25df  IMUL BX,BX,0x123
  1e7a:25e3  DEC word ptr [BX + 0x77c5]
  1e7a:25e7  PUSH 0x0
  1e7a:25e9  PUSH word ptr [BP + -0x6]
  1e7a:25ec  PUSH CS
  1e7a:25ed  CALL 0x2000:fd39 ; -> FUN_2729_8aa9
  1e7a:25f0  ADD SP,0x4
  1e7a:25f3  MOV word ptr [BP + -0x2],0xfffe
  1e7a:25f8  PUSH 0x64
  1e7a:25fa  CALLF 0x1000:24a3 ; -> delay
  1e7a:25ff  POP CX
  1e7a:2600  PUSH CS
  1e7a:2601  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2604  OR AL,AL
  1e7a:2606  JNZ 0x2000:0d6e ; -> LAB_1e7a_25ce
  1e7a:2608  CMP word ptr [BP + -0x2],-0x2
  1e7a:260c  JNZ 0x2000:0d6e ; -> LAB_1e7a_25ce
  1e7a:260e  MOV BX,word ptr [BP + -0x6]
  1e7a:2611  IMUL BX,BX,0x123
  1e7a:2615  MOV AX,word ptr [BX + 0x77cd]
  1e7a:2619  CMP AX,word ptr [BP + -0x2]
  1e7a:261c  JNZ 0x2000:0e15 ; -> LAB_1e7a_2675
  1e7a:261e  JMP 0x2000:0e07 ; -> LAB_1e7a_2667
  1e7a:2620  MOV BX,word ptr [BP + -0x6]
  1e7a:2623  IMUL BX,BX,0x123
  1e7a:2627  MOV AX,word ptr [BX + 0x77c3]
  1e7a:262b  MOV BX,word ptr [BP + -0x6]
  1e7a:262e  IMUL BX,BX,0x123
  1e7a:2632  SUB AX,word ptr [BX + 0x77c1]
  1e7a:2636  MOV BX,word ptr [BP + -0x6]
  1e7a:2639  IMUL BX,BX,0x123
  1e7a:263d  CMP AX,word ptr [BX + 0x77c5]
  1e7a:2641  JLE 0x2000:0dfa ; -> LAB_1e7a_265a
  1e7a:2643  MOV BX,word ptr [BP + -0x6]
  1e7a:2646  IMUL BX,BX,0x123
  1e7a:264a  INC word ptr [BX + 0x77c5]
  1e7a:264e  PUSH 0x0
  1e7a:2650  PUSH word ptr [BP + -0x6]
  1e7a:2653  PUSH CS
  1e7a:2654  CALL 0x2000:fd39 ; -> FUN_2729_8aa9
  1e7a:2657  ADD SP,0x4
  1e7a:265a  MOV word ptr [BP + -0x2],0xfffe
  1e7a:265f  PUSH 0x64
  1e7a:2661  CALLF 0x1000:24a3 ; -> delay
  1e7a:2666  POP CX
  1e7a:2667  PUSH CS
  1e7a:2668  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:266b  OR AL,AL
  1e7a:266d  JNZ 0x2000:0dc0 ; -> LAB_1e7a_2620
  1e7a:266f  CMP word ptr [BP + -0x2],-0x2
  1e7a:2673  JNZ 0x2000:0dc0 ; -> LAB_1e7a_2620
  1e7a:2675  MOV BX,word ptr [BP + -0x6]
  1e7a:2678  IMUL BX,BX,0x123
  1e7a:267c  MOV AX,word ptr [BX + 0x77cf]
  1e7a:2680  CMP AX,word ptr [BP + -0x2]
  1e7a:2683  JZ 0x2000:0e28 ; -> LAB_1e7a_2688
  1e7a:2685  JMP 0x2000:0edc ; -> LAB_1e7a_273c
  1e7a:2688  MOV BX,word ptr [BP + -0x6]
  1e7a:268b  IMUL BX,BX,0x123
  1e7a:268f  MOV AX,word ptr [BX + 0x77c3]
  1e7a:2693  MOV BX,word ptr [BP + -0x6]
  1e7a:2696  IMUL BX,BX,0x123
  1e7a:269a  SUB AX,word ptr [BX + 0x77c1]
  1e7a:269e  CWD
  1e7a:269f  PUSH DX
  1e7a:26a0  PUSH AX
  1e7a:26a1  PUSH 0x0
  1e7a:26a3  PUSH 0x0
  1e7a:26a5  MOV BX,word ptr [BP + -0x6]
  1e7a:26a8  IMUL BX,BX,0x123
  1e7a:26ac  MOV AX,word ptr [BX + 0x77c3]
  1e7a:26b0  MOV BX,word ptr [BP + -0x6]
  1e7a:26b3  IMUL BX,BX,0x123
  1e7a:26b7  SUB AX,word ptr [BX + 0x77c1]
  1e7a:26bb  CWD
  1e7a:26bc  PUSH DX
  1e7a:26bd  PUSH AX
  1e7a:26be  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:26c3  ADD SP,0xc
  1e7a:26c6  PUSH DX
  1e7a:26c7  PUSH AX
  1e7a:26c8  PUSH 0x0
  1e7a:26ca  PUSH 0x0
  1e7a:26cc  PUSH CS
  1e7a:26cd  CALL 0x2000:e845 ; -> FUN_2729_75b5
  1e7a:26d0  MOV BX,word ptr [BP + -0x2]
  1e7a:26d3  IMUL BX,BX,0x29
  1e7a:26d6  SUB AX,word ptr [BX + 0x642b]
  1e7a:26da  MOV BX,word ptr [BP + -0x6]
  1e7a:26dd  IMUL BX,BX,0x123
  1e7a:26e1  PUSH AX
  1e7a:26e2  MOV AX,word ptr [BX + 0x77c3]
  1e7a:26e6  POP DX
  1e7a:26e7  IMUL DX
  1e7a:26e9  MOV BX,word ptr [BP + -0x2]
  1e7a:26ec  IMUL BX,BX,0x29
  1e7a:26ef  CWD
  1e7a:26f0  IDIV word ptr [BX + 0x642f]
  1e7a:26f4  MOV BX,word ptr [BP + -0x6]
  1e7a:26f7  IMUL BX,BX,0x123
  1e7a:26fb  PUSH AX
  1e7a:26fc  MOV AX,word ptr [BX + 0x77c1]
  1e7a:2700  MOV BX,0x2
  1e7a:2703  CWD
  1e7a:2704  IDIV BX
  1e7a:2706  MOV DX,AX
  1e7a:2708  POP AX
  1e7a:2709  SUB AX,DX
  1e7a:270b  CWD
  1e7a:270c  PUSH DX
  1e7a:270d  PUSH AX
  1e7a:270e  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:2713  ADD SP,0xc
  1e7a:2716  MOV BX,word ptr [BP + -0x6]
  1e7a:2719  IMUL BX,BX,0x123
  1e7a:271d  MOV word ptr [BX + 0x77c5],AX
  1e7a:2721  PUSH 0x0
  1e7a:2723  PUSH word ptr [BP + -0x6]
  1e7a:2726  PUSH CS
  1e7a:2727  CALL 0x2000:fd39 ; -> FUN_2729_8aa9
  1e7a:272a  ADD SP,0x4
  1e7a:272d  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2732  JMP 0x2000:0ed4 ; -> LAB_1e7a_2734
  1e7a:2734  PUSH CS
  1e7a:2735  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2738  OR AL,AL
  1e7a:273a  JNZ 0x2000:0ed4 ; -> LAB_1e7a_2734
  1e7a:273c  MOV BX,word ptr [BP + -0x6]
  1e7a:273f  IMUL BX,BX,0x123
  1e7a:2743  MOV AX,word ptr [BX + 0x77d1]
  1e7a:2747  CMP AX,word ptr [BP + -0x2]
  1e7a:274a  JZ 0x2000:0eef ; -> LAB_1e7a_274f
  1e7a:274c  JMP 0x2000:0fb9 ; -> LAB_1e7a_2819
  1e7a:274f  MOV AX,word ptr [BP + -0x2]
  1e7a:2752  MOV word ptr [BP + -0x4],AX
  1e7a:2755  MOV word ptr [BP + -0x2],0xfffe
  1e7a:275a  PUSH CS
  1e7a:275b  CALL 0x2000:e845 ; -> FUN_2729_75b5
  1e7a:275e  MOV BX,word ptr [BP + -0x4]
  1e7a:2761  IMUL BX,BX,0x29
  1e7a:2764  SUB AX,word ptr [BX + 0x642b]
  1e7a:2768  MOV BX,0x6
  1e7a:276b  CWD
  1e7a:276c  IDIV BX
  1e7a:276e  MOV BX,word ptr [BP + -0x6]
  1e7a:2771  IMUL BX,BX,0x123
  1e7a:2775  ADD AX,word ptr [BX + 0x77c5]
  1e7a:2779  MOV BX,word ptr [BP + -0x6]
  1e7a:277c  IMUL BX,BX,0x123
  1e7a:2780  CMP AX,word ptr [BX + 0x77c3]
  1e7a:2784  JL 0x2000:0f29 ; -> LAB_1e7a_2789
  1e7a:2786  JMP 0x2000:0faf ; -> LAB_1e7a_280f
  1e7a:2789  MOV BX,word ptr [BP + -0x6]
  1e7a:278c  IMUL BX,BX,0x123
  1e7a:2790  CMP word ptr [BX + 0x77d3],0x0
  1e7a:2795  JL 0x2000:0f76 ; -> LAB_1e7a_27d6
  1e7a:2797  PUSH CS
  1e7a:2798  CALL 0x2000:e845 ; -> FUN_2729_75b5
  1e7a:279b  MOV BX,word ptr [BP + -0x4]
  1e7a:279e  IMUL BX,BX,0x29
  1e7a:27a1  SUB AX,word ptr [BX + 0x642b]
  1e7a:27a5  MOV BX,0x6
  1e7a:27a8  CWD
  1e7a:27a9  IDIV BX
  1e7a:27ab  MOV BX,word ptr [BP + -0x6]
  1e7a:27ae  IMUL BX,BX,0x123
  1e7a:27b2  ADD AX,word ptr [BX + 0x77c5]
  1e7a:27b6  MOV BX,word ptr [BP + -0x6]
  1e7a:27b9  IMUL BX,BX,0x123
  1e7a:27bd  LES BX,[BX + 0x77c7]
  1e7a:27c1  CMP AX,word ptr ES:[BX]
  1e7a:27c4  JNZ 0x2000:0f76 ; -> LAB_1e7a_27d6
  1e7a:27c6  MOV BX,word ptr [BP + -0x6]
  1e7a:27c9  IMUL BX,BX,0x123
  1e7a:27cd  MOV AX,word ptr [BX + 0x77d3]
  1e7a:27d1  MOV word ptr [BP + -0x2],AX
  1e7a:27d4  JMP 0x2000:0faf ; -> LAB_1e7a_280f
  1e7a:27d6  PUSH CS
  1e7a:27d7  CALL 0x2000:e845 ; -> FUN_2729_75b5
  1e7a:27da  MOV BX,word ptr [BP + -0x4]
  1e7a:27dd  IMUL BX,BX,0x29
  1e7a:27e0  SUB AX,word ptr [BX + 0x642b]
  1e7a:27e4  MOV BX,0x6
  1e7a:27e7  CWD
  1e7a:27e8  IDIV BX
  1e7a:27ea  MOV BX,word ptr [BP + -0x6]
  1e7a:27ed  IMUL BX,BX,0x123
  1e7a:27f1  ADD AX,word ptr [BX + 0x77c5]
  1e7a:27f5  MOV BX,word ptr [BP + -0x6]
  1e7a:27f8  IMUL BX,BX,0x123
  1e7a:27fc  LES BX,[BX + 0x77c7]
  1e7a:2800  MOV word ptr ES:[BX],AX
  1e7a:2803  PUSH 0x0
  1e7a:2805  PUSH word ptr [BP + -0x6]
  1e7a:2808  PUSH CS
  1e7a:2809  CALL 0x2000:fd39 ; -> FUN_2729_8aa9
  1e7a:280c  ADD SP,0x4
  1e7a:280f  JMP 0x2000:0fb1 ; -> LAB_1e7a_2811
  1e7a:2811  PUSH CS
  1e7a:2812  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2815  OR AL,AL
  1e7a:2817  JNZ 0x2000:0fb1 ; -> LAB_1e7a_2811
  1e7a:2819  MOV BX,word ptr [BP + -0x6]
  1e7a:281c  IMUL BX,BX,0x123
  1e7a:2820  MOV AX,word ptr [BX + 0x77d5]
  1e7a:2824  CMP AX,word ptr [BP + -0x2]
  1e7a:2827  JNZ 0x2000:0fd8 ; -> LAB_1e7a_2838
  1e7a:2829  MOV word ptr [BP + -0x2],0xfffe
  1e7a:282e  JMP 0x2000:0fd0 ; -> LAB_1e7a_2830
  1e7a:2830  PUSH CS
  1e7a:2831  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2834  OR AL,AL
  1e7a:2836  JNZ 0x2000:0fd0 ; -> LAB_1e7a_2830
  1e7a:2838  INC word ptr [BP + -0x6]
  1e7a:283b  CMP word ptr [BP + -0x6],0x3
  1e7a:283f  JGE 0x2000:0fe4 ; -> LAB_1e7a_2844
  1e7a:2841  JMP 0x2000:0d4b ; -> LAB_1e7a_25ab
  1e7a:2844  MOV word ptr [BP + -0x6],0x0
  1e7a:2849  JMP 0x2000:10c0 ; -> LAB_1e7a_2920
  1e7a:284c  MOV BX,word ptr [BP + -0x6]
  1e7a:284f  IMUL BX,BX,0xe
  1e7a:2852  CMP word ptr [BX + 0x7b24],0x0
  1e7a:2857  JGE 0x2000:0ffc ; -> LAB_1e7a_285c
  1e7a:2859  JMP 0x2000:10bd ; -> LAB_1e7a_291d
  1e7a:285c  MOV BX,word ptr [BP + -0x6]
  1e7a:285f  IMUL BX,BX,0xe
  1e7a:2862  MOV AX,word ptr [BX + 0x7b2c]
  1e7a:2866  CMP AX,word ptr [BP + -0x2]
  1e7a:2869  JZ 0x2000:100e ; -> LAB_1e7a_286e
  1e7a:286b  JMP 0x2000:10bd ; -> LAB_1e7a_291d
  1e7a:286e  MOV AX,word ptr [BP + -0x6]
  1e7a:2871  MOV word ptr [BP + -0xa],AX
  1e7a:2874  PUSH CS
  1e7a:2875  CALL 0x2000:093e ; -> UnmarkAllTxtB
  1e7a:2878  MOV AL,byte ptr [BP + -0x7]
  1e7a:287b  CBW
  1e7a:287c  OR AX,AX
  1e7a:287e  JNZ 0x2000:1089 ; -> LAB_1e7a_28e9
  1e7a:2880  MOV AL,byte ptr [BP + -0x8]
  1e7a:2883  CBW
  1e7a:2884  OR AX,AX
  1e7a:2886  JNZ 0x2000:1089 ; -> LAB_1e7a_28e9
  1e7a:2888  MOV BX,word ptr [BP + -0x6]
  1e7a:288b  IMUL BX,BX,0xe
  1e7a:288e  MOV AX,word ptr [BX + 0x7b28]
  1e7a:2892  DEC AX
  1e7a:2893  CWD
  1e7a:2894  PUSH DX
  1e7a:2895  PUSH AX
  1e7a:2896  MOV BX,word ptr [BP + -0x6]
  1e7a:2899  IMUL BX,BX,0xe
  1e7a:289c  PUSH word ptr [BX + 0x7b30]
  1e7a:28a0  PUSH word ptr [BX + 0x7b2e]
  1e7a:28a4  CALLF 0x1000:d695 ; -> SLen
  1e7a:28a9  ADD SP,0x4
  1e7a:28ac  CWD
  1e7a:28ad  PUSH DX
  1e7a:28ae  PUSH AX
  1e7a:28af  CALLF 0x1000:d3ee ; -> Min
  1e7a:28b4  ADD SP,0x8
  1e7a:28b7  PUSH DX
  1e7a:28b8  PUSH AX
  1e7a:28b9  PUSH 0x0
  1e7a:28bb  PUSH 0x0
  1e7a:28bd  PUSH CS
  1e7a:28be  CALL 0x2000:e814 ; -> FUN_2729_7584
  1e7a:28c1  MOV BX,word ptr [BP + -0x2]
  1e7a:28c4  IMUL BX,BX,0x29
  1e7a:28c7  SUB AX,word ptr [BX + 0x6429]
  1e7a:28cb  ADD AX,0xfffe
  1e7a:28ce  MOV BX,0x4
  1e7a:28d1  CWD
  1e7a:28d2  IDIV BX
  1e7a:28d4  CWD
  1e7a:28d5  PUSH DX
  1e7a:28d6  PUSH AX
  1e7a:28d7  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:28dc  ADD SP,0xc
  1e7a:28df  MOV BX,word ptr [BP + -0x6]
  1e7a:28e2  IMUL BX,BX,0xe
  1e7a:28e5  MOV word ptr [BX + 0x7b2a],AX
  1e7a:28e9  MOV BX,word ptr [BP + -0x6]
  1e7a:28ec  IMUL BX,BX,0xe
  1e7a:28ef  CMP word ptr [BX + 0x7b2a],-0x1
  1e7a:28f4  JNZ 0x2000:10a2 ; -> LAB_1e7a_2902
  1e7a:28f6  MOV BX,word ptr [BP + -0x6]
  1e7a:28f9  IMUL BX,BX,0xe
  1e7a:28fc  MOV word ptr [BX + 0x7b2a],0x0
  1e7a:2902  PUSH 0x0
  1e7a:2904  PUSH word ptr [BP + -0x6]
  1e7a:2907  PUSH CS
  1e7a:2908  CALL 0x2000:02c3 ; -> DrawTxtB
  1e7a:290b  ADD SP,0x4
  1e7a:290e  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2913  JMP 0x2000:10b5 ; -> LAB_1e7a_2915
  1e7a:2915  PUSH CS
  1e7a:2916  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2919  OR AL,AL
  1e7a:291b  JNZ 0x2000:10b5 ; -> LAB_1e7a_2915
  1e7a:291d  INC word ptr [BP + -0x6]
  1e7a:2920  CMP word ptr [BP + -0x6],0x5
  1e7a:2924  JGE 0x2000:10c9 ; -> LAB_1e7a_2929
  1e7a:2926  JMP 0x2000:0fec ; -> LAB_1e7a_284c
  1e7a:2929  CMP word ptr [BP + -0x2],-0x3
  1e7a:292d  JZ 0x2000:10d2 ; -> LAB_1e7a_2932
  1e7a:292f  JMP 0x2000:1321 ; -> LAB_1e7a_2b81
  1e7a:2932  CMP word ptr [BP + -0xa],0x0
  1e7a:2936  JGE 0x2000:10db ; -> LAB_1e7a_293b
  1e7a:2938  JMP 0x2000:131c ; -> LAB_1e7a_2b7c
  1e7a:293b  CMP byte ptr [BP + -0x8],0x4b
  1e7a:293f  JNZ 0x2000:10f0 ; -> LAB_1e7a_2950
  1e7a:2941  MOV BX,word ptr [BP + -0xa]
  1e7a:2944  IMUL BX,BX,0xe
  1e7a:2947  DEC word ptr [BX + 0x7b2a]
  1e7a:294b  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2950  CMP byte ptr [BP + -0x8],0x4d
  1e7a:2954  JNZ 0x2000:1105 ; -> LAB_1e7a_2965
  1e7a:2956  MOV BX,word ptr [BP + -0xa]
  1e7a:2959  IMUL BX,BX,0xe
  1e7a:295c  INC word ptr [BX + 0x7b2a]
  1e7a:2960  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2965  CMP byte ptr [BP + -0x8],0x47
  1e7a:2969  JNZ 0x2000:111c ; -> LAB_1e7a_297c
  1e7a:296b  MOV BX,word ptr [BP + -0xa]
  1e7a:296e  IMUL BX,BX,0xe
  1e7a:2971  MOV word ptr [BX + 0x7b2a],0x0
  1e7a:2977  MOV word ptr [BP + -0x2],0xfffe
  1e7a:297c  CMP byte ptr [BP + -0x8],0x4f
  1e7a:2980  JNZ 0x2000:1133 ; -> LAB_1e7a_2993
  1e7a:2982  MOV BX,word ptr [BP + -0xa]
  1e7a:2985  IMUL BX,BX,0xe
  1e7a:2988  MOV word ptr [BX + 0x7b2a],0x3e8
  1e7a:298e  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2993  CMP byte ptr [BP + -0x8],0x53
  1e7a:2997  JNZ 0x2000:119e ; -> LAB_1e7a_29fe
  1e7a:2999  MOV BX,word ptr [BP + -0xa]
  1e7a:299c  IMUL BX,BX,0xe
  1e7a:299f  PUSH word ptr [BX + 0x7b30]
  1e7a:29a3  PUSH word ptr [BX + 0x7b2e]
  1e7a:29a7  CALLF 0x1000:d695 ; -> SLen
  1e7a:29ac  ADD SP,0x4
  1e7a:29af  MOV BX,word ptr [BP + -0xa]
  1e7a:29b2  IMUL BX,BX,0xe
  1e7a:29b5  CMP AX,word ptr [BX + 0x7b2a]
  1e7a:29b9  JLE 0x2000:1199 ; -> LAB_1e7a_29f9
  1e7a:29bb  PUSH 0xff
  1e7a:29be  MOV BX,word ptr [BP + -0xa]
  1e7a:29c1  IMUL BX,BX,0xe
  1e7a:29c4  MOV AX,word ptr [BX + 0x7b2e]
  1e7a:29c8  MOV SI,word ptr [BP + -0xa]
  1e7a:29cb  IMUL SI,SI,0xe
  1e7a:29ce  ADD AX,word ptr [SI + 0x7b2a]
  1e7a:29d2  PUSH word ptr [BX + 0x7b30]
  1e7a:29d6  PUSH AX
  1e7a:29d7  MOV BX,word ptr [BP + -0xa]
  1e7a:29da  IMUL BX,BX,0xe
  1e7a:29dd  MOV AX,word ptr [BX + 0x7b2e]
  1e7a:29e1  MOV SI,word ptr [BP + -0xa]
  1e7a:29e4  IMUL SI,SI,0xe
  1e7a:29e7  ADD AX,word ptr [SI + 0x7b2a]
  1e7a:29eb  INC AX
  1e7a:29ec  PUSH word ptr [BX + 0x7b30]
  1e7a:29f0  PUSH AX
  1e7a:29f1  CALLF 0x1000:d709 ; -> SCopyB
  1e7a:29f6  ADD SP,0xa
  1e7a:29f9  MOV word ptr [BP + -0x2],0xfffe
  1e7a:29fe  CMP byte ptr [BP + -0x7],0x8
  1e7a:2a02  JNZ 0x2000:11fe ; -> LAB_1e7a_2a5e
  1e7a:2a04  MOV BX,word ptr [BP + -0xa]
  1e7a:2a07  IMUL BX,BX,0xe
  1e7a:2a0a  CMP word ptr [BX + 0x7b2a],0x0
  1e7a:2a0f  JLE 0x2000:11f9 ; -> LAB_1e7a_2a59
  1e7a:2a11  PUSH 0xff
  1e7a:2a14  MOV BX,word ptr [BP + -0xa]
  1e7a:2a17  IMUL BX,BX,0xe
  1e7a:2a1a  MOV AX,word ptr [BX + 0x7b2e]
  1e7a:2a1e  MOV SI,word ptr [BP + -0xa]
  1e7a:2a21  IMUL SI,SI,0xe
  1e7a:2a24  ADD AX,word ptr [SI + 0x7b2a]
  1e7a:2a28  DEC AX
  1e7a:2a29  PUSH word ptr [BX + 0x7b30]
  1e7a:2a2d  PUSH AX
  1e7a:2a2e  MOV BX,word ptr [BP + -0xa]
  1e7a:2a31  IMUL BX,BX,0xe
  1e7a:2a34  MOV AX,word ptr [BX + 0x7b2e]
  1e7a:2a38  MOV SI,word ptr [BP + -0xa]
  1e7a:2a3b  IMUL SI,SI,0xe
  1e7a:2a3e  ADD AX,word ptr [SI + 0x7b2a]
  1e7a:2a42  PUSH word ptr [BX + 0x7b30]
  1e7a:2a46  PUSH AX
  1e7a:2a47  CALLF 0x1000:d709 ; -> SCopyB
  1e7a:2a4c  ADD SP,0xa
  1e7a:2a4f  MOV BX,word ptr [BP + -0xa]
  1e7a:2a52  IMUL BX,BX,0xe
  1e7a:2a55  DEC word ptr [BX + 0x7b2a]
  1e7a:2a59  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2a5e  CMP byte ptr [BP + -0x7],0x9
  1e7a:2a62  JNZ 0x2000:1219 ; -> LAB_1e7a_2a79
  1e7a:2a64  PUSH CS
  1e7a:2a65  CALL 0x2000:093e ; -> UnmarkAllTxtB
  1e7a:2a68  PUSH SS
  1e7a:2a69  LEA AX,[BP + -0xa]
  1e7a:2a6c  PUSH AX
  1e7a:2a6d  PUSH CS
  1e7a:2a6e  CALL 0x2000:09b2 ; -> NextTxtBUp
  1e7a:2a71  ADD SP,0x4
  1e7a:2a74  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2a79  CMP word ptr [BP + -0x2],-0x3
  1e7a:2a7d  JZ 0x2000:1222 ; -> LAB_1e7a_2a82
  1e7a:2a7f  JMP 0x2000:12b6 ; -> LAB_1e7a_2b16
  1e7a:2a82  CMP byte ptr [BP + -0x7],0x0
  1e7a:2a86  JNZ 0x2000:122b ; -> LAB_1e7a_2a8b
  1e7a:2a88  JMP 0x2000:12b6 ; -> LAB_1e7a_2b16
  1e7a:2a8b  MOV BX,word ptr [BP + -0xa]
  1e7a:2a8e  IMUL BX,BX,0xe
  1e7a:2a91  PUSH word ptr [BX + 0x7b30]
  1e7a:2a95  PUSH word ptr [BX + 0x7b2e]
  1e7a:2a99  CALLF 0x1000:d695 ; -> SLen
  1e7a:2a9e  ADD SP,0x4
  1e7a:2aa1  MOV BX,word ptr [BP + -0xa]
  1e7a:2aa4  IMUL BX,BX,0xe
  1e7a:2aa7  CMP AX,word ptr [BX + 0x7b28]
  1e7a:2aab  JGE 0x2000:12b6 ; -> LAB_1e7a_2b16
  1e7a:2aad  PUSH 0xff
  1e7a:2ab0  MOV BX,word ptr [BP + -0xa]
  1e7a:2ab3  IMUL BX,BX,0xe
  1e7a:2ab6  MOV AX,word ptr [BX + 0x7b2e]
  1e7a:2aba  MOV SI,word ptr [BP + -0xa]
  1e7a:2abd  IMUL SI,SI,0xe
  1e7a:2ac0  ADD AX,word ptr [SI + 0x7b2a]
  1e7a:2ac4  INC AX
  1e7a:2ac5  PUSH word ptr [BX + 0x7b30]
  1e7a:2ac9  PUSH AX
  1e7a:2aca  MOV BX,word ptr [BP + -0xa]
  1e7a:2acd  IMUL BX,BX,0xe
  1e7a:2ad0  MOV AX,word ptr [BX + 0x7b2e]
  1e7a:2ad4  MOV SI,word ptr [BP + -0xa]
  1e7a:2ad7  IMUL SI,SI,0xe
  1e7a:2ada  ADD AX,word ptr [SI + 0x7b2a]
  1e7a:2ade  PUSH word ptr [BX + 0x7b30]
  1e7a:2ae2  PUSH AX
  1e7a:2ae3  CALLF 0x1000:d709 ; -> SCopyB
  1e7a:2ae8  ADD SP,0xa
  1e7a:2aeb  MOV BX,word ptr [BP + -0xa]
  1e7a:2aee  IMUL BX,BX,0xe
  1e7a:2af1  LES AX,[BX + 0x7b2e]
  1e7a:2af5  MOV BX,word ptr [BP + -0xa]
  1e7a:2af8  IMUL BX,BX,0xe
  1e7a:2afb  ADD AX,word ptr [BX + 0x7b2a]
  1e7a:2aff  MOV DL,byte ptr [BP + -0x7]
  1e7a:2b02  MOV BX,AX
  1e7a:2b04  MOV byte ptr ES:[BX],DL
  1e7a:2b07  MOV BX,word ptr [BP + -0xa]
  1e7a:2b0a  IMUL BX,BX,0xe
  1e7a:2b0d  INC word ptr [BX + 0x7b2a]
  1e7a:2b11  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2b16  CMP word ptr [BP + -0x2],-0x2
  1e7a:2b1a  JNZ 0x2000:131c ; -> LAB_1e7a_2b7c
  1e7a:2b1c  MOV BX,word ptr [BP + -0xa]
  1e7a:2b1f  IMUL BX,BX,0xe
  1e7a:2b22  MOV AX,word ptr [BX + 0x7b28]
  1e7a:2b26  DEC AX
  1e7a:2b27  CWD
  1e7a:2b28  PUSH DX
  1e7a:2b29  PUSH AX
  1e7a:2b2a  MOV BX,word ptr [BP + -0xa]
  1e7a:2b2d  IMUL BX,BX,0xe
  1e7a:2b30  PUSH word ptr [BX + 0x7b30]
  1e7a:2b34  PUSH word ptr [BX + 0x7b2e]
  1e7a:2b38  CALLF 0x1000:d695 ; -> SLen
  1e7a:2b3d  ADD SP,0x4
  1e7a:2b40  CWD
  1e7a:2b41  PUSH DX
  1e7a:2b42  PUSH AX
  1e7a:2b43  CALLF 0x1000:d3ee ; -> Min
  1e7a:2b48  ADD SP,0x8
  1e7a:2b4b  PUSH DX
  1e7a:2b4c  PUSH AX
  1e7a:2b4d  PUSH 0x0
  1e7a:2b4f  PUSH 0x0
  1e7a:2b51  MOV BX,word ptr [BP + -0xa]
  1e7a:2b54  IMUL BX,BX,0xe
  1e7a:2b57  MOV AX,word ptr [BX + 0x7b2a]
  1e7a:2b5b  CWD
  1e7a:2b5c  PUSH DX
  1e7a:2b5d  PUSH AX
  1e7a:2b5e  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:2b63  ADD SP,0xc
  1e7a:2b66  MOV BX,word ptr [BP + -0xa]
  1e7a:2b69  IMUL BX,BX,0xe
  1e7a:2b6c  MOV word ptr [BX + 0x7b2a],AX
  1e7a:2b70  PUSH 0x0
  1e7a:2b72  PUSH word ptr [BP + -0xa]
  1e7a:2b75  PUSH CS
  1e7a:2b76  CALL 0x2000:02c3 ; -> DrawTxtB
  1e7a:2b79  ADD SP,0x4
  1e7a:2b7c  MOV word ptr [BP + -0x2],0xfffe
  1e7a:2b81  JMP 0x2000:1323 ; -> LAB_1e7a_2b83
  1e7a:2b83  PUSH CS
  1e7a:2b84  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2b87  OR AL,AL
  1e7a:2b89  JNZ 0x2000:1323 ; -> LAB_1e7a_2b83
  1e7a:2b8b  MOV word ptr [BP + -0x6],0x0
  1e7a:2b90  JMP 0x2000:133d ; -> LAB_1e7a_2b9d
  1e7a:2b92  PUSH word ptr [BP + -0x6]
  1e7a:2b95  PUSH CS
  1e7a:2b96  CALL 0x2000:f35c ; -> FUN_2729_80cc
  1e7a:2b99  POP CX
  1e7a:2b9a  INC word ptr [BP + -0x6]
  1e7a:2b9d  CMP word ptr [BP + -0x6],0x64
  1e7a:2ba1  JL 0x2000:1332 ; -> LAB_1e7a_2b92
  1e7a:2ba3  MOV AX,word ptr [BP + 0xa]
  1e7a:2ba6  OR AX,word ptr [BP + 0xc]
  1e7a:2ba9  JZ 0x2000:134e ; -> LAB_1e7a_2bae
  1e7a:2bab  CALLF [BP + 0xa]
  1e7a:2bae  CMP word ptr [BP + -0x2],-0x2
  1e7a:2bb2  JNZ 0x2000:1357 ; -> LAB_1e7a_2bb7
  1e7a:2bb4  JMP 0x2000:0b7d ; -> LAB_1e7a_23dd
  1e7a:2bb7  MOV AX,word ptr [BP + -0x2]
  1e7a:2bba  JMP 0x2000:135c ; -> LAB_1e7a_2bbc
  1e7a:2bbc  POP SI
  1e7a:2bbd  LEAVE
  1e7a:2bbe  RETF
;; ==== 1e7a:2bbf AIcIncom  ; AIcIncom(unsigned char)
  1e7a:2bbf  ENTER 0xa,0x0
  1e7a:2bc3  MOV AL,byte ptr [BP + 0xa]
  1e7a:2bc6  MOV AH,0x0
  1e7a:2bc8  PUSH AX
  1e7a:2bc9  PUSH CS
  1e7a:2bca  CALL 0x2000:e874 ; -> FUN_2729_75e4
  1e7a:2bcd  POP CX
  1e7a:2bce  MOV word ptr [BP + -0xa],0xffff
  1e7a:2bd3  PUSH 0x0
  1e7a:2bd5  PUSH SS
  1e7a:2bd6  LEA AX,[BP + -0x8]
  1e7a:2bd9  PUSH AX
  1e7a:2bda  PUSH CS
  1e7a:2bdb  CALL 0x2000:05dc ; -> InCom
  1e7a:2bde  ADD SP,0x6
  1e7a:2be1  CMP word ptr [BP + -0x4],0x0
  1e7a:2be5  JZ 0x2000:13f5 ; -> LAB_1e7a_2c55
  1e7a:2be7  PUSH word ptr [BP + -0x6]
  1e7a:2bea  PUSH word ptr [BP + -0x8]
  1e7a:2bed  PUSH CS
  1e7a:2bee  CALL 0x2000:07e8 ; -> IconIn
  1e7a:2bf1  ADD SP,0x4
  1e7a:2bf4  MOV word ptr [BP + -0xa],AX
  1e7a:2bf7  CMP word ptr [BP + -0xa],-0x1
  1e7a:2bfb  JNZ 0x2000:13b4 ; -> LAB_1e7a_2c14
  1e7a:2bfd  CMP word ptr [BP + -0x4],0x1
  1e7a:2c01  JNZ 0x2000:13b2 ; -> LAB_1e7a_2c12
  1e7a:2c03  MOV word ptr [BP + -0xa],0xfffe
  1e7a:2c08  JMP 0x2000:13aa ; -> LAB_1e7a_2c0a
  1e7a:2c0a  PUSH CS
  1e7a:2c0b  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2c0e  OR AL,AL
  1e7a:2c10  JNZ 0x2000:13aa ; -> LAB_1e7a_2c0a
  1e7a:2c12  JMP 0x2000:13f5 ; -> LAB_1e7a_2c55
  1e7a:2c14  MOV BX,word ptr [BP + -0xa]
  1e7a:2c17  IMUL BX,BX,0x29
  1e7a:2c1a  CMP byte ptr [BX + 0x6431],0x0
  1e7a:2c1f  JZ 0x2000:13db ; -> LAB_1e7a_2c3b
  1e7a:2c21  PUSH word ptr [BP + -0xa]
  1e7a:2c24  PUSH CS
  1e7a:2c25  CALL 0x2000:f327 ; -> FUN_2729_8097
  1e7a:2c28  POP CX
  1e7a:2c29  JMP 0x2000:13cb ; -> LAB_1e7a_2c2b
  1e7a:2c2b  PUSH CS
  1e7a:2c2c  CALL 0x2000:e7e5 ; -> FUN_2729_7555
  1e7a:2c2f  OR AL,AL
  1e7a:2c31  JNZ 0x2000:13cb ; -> LAB_1e7a_2c2b
  1e7a:2c33  PUSH word ptr [BP + -0xa]
  1e7a:2c36  PUSH CS
  1e7a:2c37  CALL 0x2000:f35c ; -> FUN_2729_80cc
  1e7a:2c3a  POP CX
  1e7a:2c3b  MOV BX,word ptr [BP + -0xa]
  1e7a:2c3e  IMUL BX,BX,0x29
  1e7a:2c41  MOV AX,word ptr [BX + 0x6429]
  1e7a:2c45  SUB word ptr [BP + -0x8],AX
  1e7a:2c48  MOV BX,word ptr [BP + -0xa]
  1e7a:2c4b  IMUL BX,BX,0x29
  1e7a:2c4e  MOV AX,word ptr [BX + 0x642b]
  1e7a:2c52  SUB word ptr [BP + -0x6],AX
  1e7a:2c55  CMP word ptr [BP + -0xa],-0x2
  1e7a:2c59  JNZ 0x2000:13fe ; -> LAB_1e7a_2c5e
  1e7a:2c5b  JMP 0x2000:136e ; -> LAB_1e7a_2bce
  1e7a:2c5e  PUSH word ptr [BP + 0x8]
  1e7a:2c61  PUSH word ptr [BP + 0x6]
  1e7a:2c64  LEA AX,[BP + -0xa]
  1e7a:2c67  PUSH SS
  1e7a:2c68  PUSH AX
  1e7a:2c69  MOV CX,0xa
  1e7a:2c6c  CALLF 0x1000:1516 ; -> SCOPY@
  1e7a:2c71  MOV DX,word ptr [BP + 0x8]
  1e7a:2c74  MOV AX,word ptr [BP + 0x6]
  1e7a:2c77  JMP 0x2000:1419 ; -> LAB_1e7a_2c79
  1e7a:2c79  LEAVE
  1e7a:2c7a  RETF
;; ==== 1e7a:2c7b FormAlert  ; FormAlert(char*, char*, int)
  1e7a:2c7b  ENTER 0x34c,0x0
  1e7a:2c7f  MOV byte ptr [BP + -0x5],0x0
  1e7a:2c83  MOV byte ptr [BP + -0x6],0x0
  1e7a:2c87  MOV word ptr [BP + -0x8],0x0
  1e7a:2c8c  MOV word ptr [BP + -0xa],0x0
  1e7a:2c91  MOV word ptr [BP + -0xc],0x0
  1e7a:2c96  MOV AX,word ptr [BP + 0x8]
  1e7a:2c99  MOV DX,word ptr [BP + 0x6]
  1e7a:2c9c  MOV word ptr [BP + -0x2],AX
  1e7a:2c9f  MOV word ptr [BP + -0x4],DX
  1e7a:2ca2  JMP 0x2000:149c ; -> LAB_1e7a_2cfc
  1e7a:2ca4  LES BX,[BP + -0x4]
  1e7a:2ca7  CMP byte ptr ES:[BX],0x7c
  1e7a:2cab  JNZ 0x2000:1474 ; -> LAB_1e7a_2cd4
  1e7a:2cad  MOV AL,byte ptr [BP + -0x5]
  1e7a:2cb0  MOV AH,0x0
  1e7a:2cb2  IMUL AX,AX,0x50
  1e7a:2cb5  ADD AX,word ptr [BP + -0x8]
  1e7a:2cb8  LEA DX,[BP + 0xfcd2]
  1e7a:2cbc  ADD AX,DX
  1e7a:2cbe  MOV BX,AX
  1e7a:2cc0  MOV byte ptr SS:[BX],0x0
  1e7a:2cc4  MOV word ptr [BP + -0x8],0x0
  1e7a:2cc9  CMP byte ptr [BP + -0x5],0x9
  1e7a:2ccd  JNC 0x2000:1472 ; -> LAB_1e7a_2cd2
  1e7a:2ccf  INC byte ptr [BP + -0x5]
  1e7a:2cd2  JMP 0x2000:1499 ; -> LAB_1e7a_2cf9
  1e7a:2cd4  CMP word ptr [BP + -0x8],0x4f
  1e7a:2cd8  JGE 0x2000:1499 ; -> LAB_1e7a_2cf9
  1e7a:2cda  MOV AL,byte ptr [BP + -0x5]
  1e7a:2cdd  MOV AH,0x0
  1e7a:2cdf  IMUL AX,AX,0x50
  1e7a:2ce2  ADD AX,word ptr [BP + -0x8]
  1e7a:2ce5  LEA DX,[BP + 0xfcd2]
  1e7a:2ce9  ADD AX,DX
  1e7a:2ceb  LES BX,[BP + -0x4]
  1e7a:2cee  MOV DL,byte ptr ES:[BX]
  1e7a:2cf1  MOV BX,AX
  1e7a:2cf3  MOV byte ptr SS:[BX],DL
  1e7a:2cf6  INC word ptr [BP + -0x8]
  1e7a:2cf9  INC word ptr [BP + -0x4]
  1e7a:2cfc  LES BX,[BP + -0x4]
  1e7a:2cff  CMP byte ptr ES:[BX],0x0
  1e7a:2d03  JNZ 0x2000:1444 ; -> LAB_1e7a_2ca4
  1e7a:2d05  MOV AL,byte ptr [BP + -0x5]
  1e7a:2d08  MOV AH,0x0
  1e7a:2d0a  IMUL AX,AX,0x50
  1e7a:2d0d  ADD AX,word ptr [BP + -0x8]
  1e7a:2d10  LEA DX,[BP + 0xfcd2]
  1e7a:2d14  ADD AX,DX
  1e7a:2d16  MOV BX,AX
  1e7a:2d18  MOV byte ptr SS:[BX],0x0
  1e7a:2d1c  MOV word ptr [BP + -0x8],0x0
  1e7a:2d21  MOV AX,word ptr [BP + 0xc]
  1e7a:2d24  MOV DX,word ptr [BP + 0xa]
  1e7a:2d27  MOV word ptr [BP + -0x2],AX
  1e7a:2d2a  MOV word ptr [BP + -0x4],DX
  1e7a:2d2d  JMP 0x2000:1527 ; -> LAB_1e7a_2d87
  1e7a:2d2f  LES BX,[BP + -0x4]
  1e7a:2d32  CMP byte ptr ES:[BX],0x7c
  1e7a:2d36  JNZ 0x2000:14ff ; -> LAB_1e7a_2d5f
  1e7a:2d38  MOV AL,byte ptr [BP + -0x6]
  1e7a:2d3b  MOV AH,0x0
  1e7a:2d3d  IMUL AX,AX,0xa
  1e7a:2d40  ADD AX,word ptr [BP + -0x8]
  1e7a:2d43  LEA DX,[BP + 0xfcb4]
  1e7a:2d47  ADD AX,DX
  1e7a:2d49  MOV BX,AX
  1e7a:2d4b  MOV byte ptr SS:[BX],0x0
  1e7a:2d4f  MOV word ptr [BP + -0x8],0x0
  1e7a:2d54  CMP byte ptr [BP + -0x6],0x2
  1e7a:2d58  JNC 0x2000:14fd ; -> LAB_1e7a_2d5d
  1e7a:2d5a  INC byte ptr [BP + -0x6]
  1e7a:2d5d  JMP 0x2000:1524 ; -> LAB_1e7a_2d84
  1e7a:2d5f  CMP word ptr [BP + -0x8],0x9
  1e7a:2d63  JGE 0x2000:1524 ; -> LAB_1e7a_2d84
  1e7a:2d65  MOV AL,byte ptr [BP + -0x6]
  1e7a:2d68  MOV AH,0x0
  1e7a:2d6a  IMUL AX,AX,0xa
  1e7a:2d6d  ADD AX,word ptr [BP + -0x8]
  1e7a:2d70  LEA DX,[BP + 0xfcb4]
  1e7a:2d74  ADD AX,DX
  1e7a:2d76  LES BX,[BP + -0x4]
  1e7a:2d79  MOV DL,byte ptr ES:[BX]
  1e7a:2d7c  MOV BX,AX
  1e7a:2d7e  MOV byte ptr SS:[BX],DL
  1e7a:2d81  INC word ptr [BP + -0x8]
  1e7a:2d84  INC word ptr [BP + -0x4]
  1e7a:2d87  LES BX,[BP + -0x4]
  1e7a:2d8a  CMP byte ptr ES:[BX],0x0
  1e7a:2d8e  JNZ 0x2000:14cf ; -> LAB_1e7a_2d2f
  1e7a:2d90  MOV AL,byte ptr [BP + -0x6]
  1e7a:2d93  MOV AH,0x0
  1e7a:2d95  IMUL AX,AX,0xa
  1e7a:2d98  ADD AX,word ptr [BP + -0x8]
  1e7a:2d9b  LEA DX,[BP + 0xfcb4]
  1e7a:2d9f  ADD AX,DX
  1e7a:2da1  MOV BX,AX
  1e7a:2da3  MOV byte ptr SS:[BX],0x0
  1e7a:2da7  MOV word ptr [BP + -0x8],0x0
  1e7a:2dac  JMP 0x2000:157e ; -> LAB_1e7a_2dde
  1e7a:2dae  MOV AX,word ptr [BP + -0x8]
  1e7a:2db1  IMUL AX,AX,0x50
  1e7a:2db4  LEA DX,[BP + 0xfcd2]
  1e7a:2db8  ADD AX,DX
  1e7a:2dba  PUSH SS
  1e7a:2dbb  PUSH AX
  1e7a:2dbc  CALLF 0x1000:d695 ; -> SLen
  1e7a:2dc1  ADD SP,0x4
  1e7a:2dc4  SHL AX,0x2
  1e7a:2dc7  CWD
  1e7a:2dc8  PUSH DX
  1e7a:2dc9  PUSH AX
  1e7a:2dca  MOV AX,word ptr [BP + -0xa]
  1e7a:2dcd  CWD
  1e7a:2dce  PUSH DX
  1e7a:2dcf  PUSH AX
  1e7a:2dd0  CALLF 0x1000:d3c7 ; -> Max
  1e7a:2dd5  ADD SP,0x8
  1e7a:2dd8  MOV word ptr [BP + -0xa],AX
  1e7a:2ddb  INC word ptr [BP + -0x8]
  1e7a:2dde  MOV AL,byte ptr [BP + -0x5]
  1e7a:2de1  MOV AH,0x0
  1e7a:2de3  CMP AX,word ptr [BP + -0x8]
  1e7a:2de6  JGE 0x2000:154e ; -> LAB_1e7a_2dae
  1e7a:2de8  PUSH 0x0
  1e7a:2dea  PUSH 0xaa
  1e7a:2ded  MOV AX,word ptr [BP + -0xa]
  1e7a:2df0  ADD AX,0xa
  1e7a:2df3  CWD
  1e7a:2df4  PUSH DX
  1e7a:2df5  PUSH AX
  1e7a:2df6  CALLF 0x1000:d3c7 ; -> Max
  1e7a:2dfb  ADD SP,0x8
  1e7a:2dfe  MOV word ptr [BP + -0xa],AX
  1e7a:2e01  MOV AL,byte ptr [BP + -0x5]
  1e7a:2e04  MOV AH,0x0
  1e7a:2e06  INC AX
  1e7a:2e07  IMUL AX,AX,0x6
  1e7a:2e0a  ADD AX,0xd
  1e7a:2e0d  MOV word ptr [BP + -0xc],AX
  1e7a:2e10  MOV AX,word ptr [BP + -0xc]
  1e7a:2e13  MOV BX,0x2
  1e7a:2e16  CWD
  1e7a:2e17  IDIV BX
  1e7a:2e19  ADD AX,0x64
  1e7a:2e1c  PUSH AX
  1e7a:2e1d  MOV AX,word ptr [BP + -0xa]
  1e7a:2e20  MOV BX,0x2
  1e7a:2e23  CWD
  1e7a:2e24  IDIV BX
  1e7a:2e26  ADD AX,0xa0
  1e7a:2e29  PUSH AX
  1e7a:2e2a  MOV AX,word ptr [BP + -0xc]
  1e7a:2e2d  MOV BX,0x2
  1e7a:2e30  CWD
  1e7a:2e31  IDIV BX
  1e7a:2e33  MOV DX,0x63
  1e7a:2e36  SUB DX,AX
  1e7a:2e38  PUSH DX
  1e7a:2e39  MOV AX,word ptr [BP + -0xa]
  1e7a:2e3c  MOV BX,0x2
  1e7a:2e3f  CWD
  1e7a:2e40  IDIV BX
  1e7a:2e42  MOV DX,0x9f
  1e7a:2e45  SUB DX,AX
  1e7a:2e47  PUSH DX
  1e7a:2e48  PUSH CS
  1e7a:2e49  CALL 0x2000:eed1 ; -> FUN_2729_7c41
  1e7a:2e4c  ADD SP,0x8
  1e7a:2e4f  MOV word ptr [BP + -0x8],0x0
  1e7a:2e54  JMP 0x2000:1631 ; -> LAB_1e7a_2e91
  1e7a:2e56  PUSH 0x1
  1e7a:2e58  PUSH -0x1
  1e7a:2e5a  MOV AL,[0x641d] ; -> WT1
  1e7a:2e5d  PUSH AX
  1e7a:2e5e  MOV AX,word ptr [BP + -0xc]
  1e7a:2e61  MOV BX,0x2
  1e7a:2e64  CWD
  1e7a:2e65  IDIV BX
  1e7a:2e67  MOV DX,0x66
  1e7a:2e6a  SUB DX,AX
  1e7a:2e6c  MOV AX,word ptr [BP + -0x8]
  1e7a:2e6f  IMUL AX,AX,0x6
  1e7a:2e72  ADD DX,AX
  1e7a:2e74  PUSH DX
  1e7a:2e75  PUSH 0xa0
  1e7a:2e78  PUSH SS
  1e7a:2e79  MOV AX,word ptr [BP + -0x8]
  1e7a:2e7c  IMUL AX,AX,0x50
  1e7a:2e7f  LEA DX,[BP + 0xfcd2]
  1e7a:2e83  ADD AX,DX
  1e7a:2e85  PUSH AX
  1e7a:2e86  CALLF 0x1000:e49d ; -> SOut
  1e7a:2e8b  ADD SP,0xe
  1e7a:2e8e  INC word ptr [BP + -0x8]
  1e7a:2e91  MOV AL,byte ptr [BP + -0x5]
  1e7a:2e94  MOV AH,0x0
  1e7a:2e96  CMP AX,word ptr [BP + -0x8]
  1e7a:2e99  JGE 0x2000:15f6 ; -> LAB_1e7a_2e56
  1e7a:2e9b  PUSH CS
  1e7a:2e9c  CALL 0x2000:055e ; -> ClearIcons
  1e7a:2e9f  MOV word ptr [BP + -0x8],0x0
  1e7a:2ea4  JMP 0x2000:1687 ; -> LAB_1e7a_2ee7
  1e7a:2ea6  MOV AX,word ptr [BP + -0x8]
  1e7a:2ea9  IMUL AX,AX,0xa
  1e7a:2eac  LEA DX,[BP + 0xfcb4]
  1e7a:2eb0  ADD AX,DX
  1e7a:2eb2  PUSH SS
  1e7a:2eb3  PUSH AX
  1e7a:2eb4  PUSH 0x30
  1e7a:2eb6  MOV AX,word ptr [BP + -0xc]
  1e7a:2eb9  MOV BX,0x2
  1e7a:2ebc  CWD
  1e7a:2ebd  IDIV BX
  1e7a:2ebf  ADD AX,0x5b
  1e7a:2ec2  PUSH AX
  1e7a:2ec3  MOV AL,byte ptr [BP + -0x6]
  1e7a:2ec6  MOV AH,0x0
  1e7a:2ec8  INC AX
  1e7a:2ec9  IMUL AX,AX,0x19
  1e7a:2ecc  MOV DX,0xa0
  1e7a:2ecf  SUB DX,AX
  1e7a:2ed1  MOV AX,word ptr [BP + -0x8]
  1e7a:2ed4  IMUL AX,AX,0x32
  1e7a:2ed7  ADD DX,AX
  1e7a:2ed9  PUSH DX
  1e7a:2eda  PUSH word ptr [BP + -0x8]
  1e7a:2edd  PUSH CS
  1e7a:2ede  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:2ee1  ADD SP,0xc
  1e7a:2ee4  INC word ptr [BP + -0x8]
  1e7a:2ee7  MOV AL,byte ptr [BP + -0x6]
  1e7a:2eea  MOV AH,0x0
  1e7a:2eec  CMP AX,word ptr [BP + -0x8]
  1e7a:2eef  JGE 0x2000:1646 ; -> LAB_1e7a_2ea6
  1e7a:2ef1  PUSH 0x0
  1e7a:2ef3  PUSH 0x0
  1e7a:2ef5  PUSH SS
  1e7a:2ef6  LEA AX,[BP + 0xe]
  1e7a:2ef9  PUSH AX
  1e7a:2efa  PUSH CS
  1e7a:2efb  CALL 0x2000:0b12 ; -> EIcIncom
  1e7a:2efe  ADD SP,0x8
  1e7a:2f01  MOV word ptr [BP + -0xe],AX
  1e7a:2f04  CMP word ptr [BP + -0xe],-0x4
  1e7a:2f08  JNZ 0x2000:16ad ; -> LAB_1e7a_2f0d
  1e7a:2f0a  JMP 0x2000:15b0 ; -> LAB_1e7a_2e10
  1e7a:2f0d  MOV AX,word ptr [BP + -0xe]
  1e7a:2f10  JMP 0x2000:16b2 ; -> LAB_1e7a_2f12
  1e7a:2f12  LEAVE
  1e7a:2f13  RETF
;; ==== 1e7a:2f14 FormMenu  ; FormMenu(char*, char*, int)
  1e7a:2f14  ENTER 0x144,0x0
  1e7a:2f18  MOV byte ptr [BP + -0x5],0x0
  1e7a:2f1c  MOV word ptr [BP + -0x8],0x0
  1e7a:2f21  MOV word ptr [BP + -0xa],0x0
  1e7a:2f26  MOV word ptr [BP + -0xc],0x0
  1e7a:2f2b  MOV AX,word ptr [BP + 0xc]
  1e7a:2f2e  MOV DX,word ptr [BP + 0xa]
  1e7a:2f31  MOV word ptr [BP + -0x2],AX
  1e7a:2f34  MOV word ptr [BP + -0x4],DX
  1e7a:2f37  JMP 0x2000:1731 ; -> LAB_1e7a_2f91
  1e7a:2f39  LES BX,[BP + -0x4]
  1e7a:2f3c  CMP byte ptr ES:[BX],0x7c
  1e7a:2f40  JNZ 0x2000:1709 ; -> LAB_1e7a_2f69
  1e7a:2f42  MOV AL,byte ptr [BP + -0x5]
  1e7a:2f45  MOV AH,0x0
  1e7a:2f47  IMUL AX,AX,0x1f
  1e7a:2f4a  ADD AX,word ptr [BP + -0x8]
  1e7a:2f4d  LEA DX,[BP + 0xfebc]
  1e7a:2f51  ADD AX,DX
  1e7a:2f53  MOV BX,AX
  1e7a:2f55  MOV byte ptr SS:[BX],0x0
  1e7a:2f59  MOV word ptr [BP + -0x8],0x0
  1e7a:2f5e  CMP byte ptr [BP + -0x5],0x9
  1e7a:2f62  JNC 0x2000:1707 ; -> LAB_1e7a_2f67
  1e7a:2f64  INC byte ptr [BP + -0x5]
  1e7a:2f67  JMP 0x2000:172e ; -> LAB_1e7a_2f8e
  1e7a:2f69  CMP word ptr [BP + -0x8],0x1d
  1e7a:2f6d  JGE 0x2000:172e ; -> LAB_1e7a_2f8e
  1e7a:2f6f  MOV AL,byte ptr [BP + -0x5]
  1e7a:2f72  MOV AH,0x0
  1e7a:2f74  IMUL AX,AX,0x1f
  1e7a:2f77  ADD AX,word ptr [BP + -0x8]
  1e7a:2f7a  LEA DX,[BP + 0xfebc]
  1e7a:2f7e  ADD AX,DX
  1e7a:2f80  LES BX,[BP + -0x4]
  1e7a:2f83  MOV DL,byte ptr ES:[BX]
  1e7a:2f86  MOV BX,AX
  1e7a:2f88  MOV byte ptr SS:[BX],DL
  1e7a:2f8b  INC word ptr [BP + -0x8]
  1e7a:2f8e  INC word ptr [BP + -0x4]
  1e7a:2f91  LES BX,[BP + -0x4]
  1e7a:2f94  CMP byte ptr ES:[BX],0x0
  1e7a:2f98  JNZ 0x2000:16d9 ; -> LAB_1e7a_2f39
  1e7a:2f9a  MOV AL,byte ptr [BP + -0x5]
  1e7a:2f9d  MOV AH,0x0
  1e7a:2f9f  IMUL AX,AX,0x1f
  1e7a:2fa2  ADD AX,word ptr [BP + -0x8]
  1e7a:2fa5  LEA DX,[BP + 0xfebc]
  1e7a:2fa9  ADD AX,DX
  1e7a:2fab  MOV BX,AX
  1e7a:2fad  MOV byte ptr SS:[BX],0x0
  1e7a:2fb1  MOV word ptr [BP + -0x8],0x0
  1e7a:2fb6  JMP 0x2000:178b ; -> LAB_1e7a_2feb
  1e7a:2fb8  MOV AX,word ptr [BP + -0x8]
  1e7a:2fbb  IMUL AX,AX,0x1f
  1e7a:2fbe  LEA DX,[BP + 0xfebc]
  1e7a:2fc2  ADD AX,DX
  1e7a:2fc4  PUSH SS
  1e7a:2fc5  PUSH AX
  1e7a:2fc6  CALLF 0x1000:d695 ; -> SLen
  1e7a:2fcb  ADD SP,0x4
  1e7a:2fce  SHL AX,0x2
  1e7a:2fd1  ADD AX,0x14
  1e7a:2fd4  CWD
  1e7a:2fd5  PUSH DX
  1e7a:2fd6  PUSH AX
  1e7a:2fd7  MOV AX,word ptr [BP + -0xa]
  1e7a:2fda  CWD
  1e7a:2fdb  PUSH DX
  1e7a:2fdc  PUSH AX
  1e7a:2fdd  CALLF 0x1000:d3c7 ; -> Max
  1e7a:2fe2  ADD SP,0x8
  1e7a:2fe5  MOV word ptr [BP + -0xa],AX
  1e7a:2fe8  INC word ptr [BP + -0x8]
  1e7a:2feb  MOV AL,byte ptr [BP + -0x5]
  1e7a:2fee  MOV AH,0x0
  1e7a:2ff0  CMP AX,word ptr [BP + -0x8]
  1e7a:2ff3  JGE 0x2000:1758 ; -> LAB_1e7a_2fb8
  1e7a:2ff5  PUSH word ptr [BP + 0x8]
  1e7a:2ff8  PUSH word ptr [BP + 0x6]
  1e7a:2ffb  CALLF 0x1000:d695 ; -> SLen
  1e7a:3000  ADD SP,0x4
  1e7a:3003  SHL AX,0x2
  1e7a:3006  ADD AX,0xa
  1e7a:3009  CWD
  1e7a:300a  PUSH DX
  1e7a:300b  PUSH AX
  1e7a:300c  MOV AX,word ptr [BP + -0xa]
  1e7a:300f  CWD
  1e7a:3010  PUSH DX
  1e7a:3011  PUSH AX
  1e7a:3012  CALLF 0x1000:d3c7 ; -> Max
  1e7a:3017  ADD SP,0x8
  1e7a:301a  MOV word ptr [BP + -0xa],AX
  1e7a:301d  MOV AL,byte ptr [BP + -0x5]
  1e7a:3020  MOV AH,0x0
  1e7a:3022  INC AX
  1e7a:3023  SHL AX,0x3
  1e7a:3026  ADD AX,0x12
  1e7a:3029  MOV word ptr [BP + -0xc],AX
  1e7a:302c  MOV AX,word ptr [BP + -0xc]
  1e7a:302f  MOV BX,0x2
  1e7a:3032  CWD
  1e7a:3033  IDIV BX
  1e7a:3035  ADD AX,0x64
  1e7a:3038  PUSH AX
  1e7a:3039  MOV AX,word ptr [BP + -0xa]
  1e7a:303c  MOV BX,0x2
  1e7a:303f  CWD
  1e7a:3040  IDIV BX
  1e7a:3042  ADD AX,0xa0
  1e7a:3045  PUSH AX
  1e7a:3046  MOV AX,word ptr [BP + -0xc]
  1e7a:3049  MOV BX,0x2
  1e7a:304c  CWD
  1e7a:304d  IDIV BX
  1e7a:304f  MOV DX,0x63
  1e7a:3052  SUB DX,AX
  1e7a:3054  PUSH DX
  1e7a:3055  MOV AX,word ptr [BP + -0xa]
  1e7a:3058  MOV BX,0x2
  1e7a:305b  CWD
  1e7a:305c  IDIV BX
  1e7a:305e  MOV DX,0x9f
  1e7a:3061  SUB DX,AX
  1e7a:3063  PUSH DX
  1e7a:3064  PUSH CS
  1e7a:3065  CALL 0x2000:eed1 ; -> FUN_2729_7c41
  1e7a:3068  ADD SP,0x8
  1e7a:306b  PUSH 0x1
  1e7a:306d  PUSH -0x1
  1e7a:306f  MOV AL,[0x641d] ; -> WT1
  1e7a:3072  PUSH AX
  1e7a:3073  MOV AX,word ptr [BP + -0xc]
  1e7a:3076  MOV BX,0x2
  1e7a:3079  CWD
  1e7a:307a  IDIV BX
  1e7a:307c  MOV DX,0x68
  1e7a:307f  SUB DX,AX
  1e7a:3081  PUSH DX
  1e7a:3082  PUSH 0xa0
  1e7a:3085  PUSH word ptr [BP + 0x8]
  1e7a:3088  PUSH word ptr [BP + 0x6]
  1e7a:308b  CALLF 0x1000:e49d ; -> SOut
  1e7a:3090  ADD SP,0xe
  1e7a:3093  PUSH CS
  1e7a:3094  CALL 0x2000:055e ; -> ClearIcons
  1e7a:3097  MOV word ptr [BP + -0x8],0x0
  1e7a:309c  JMP 0x2000:1886 ; -> LAB_1e7a_30e6
  1e7a:309e  MOV AX,word ptr [BP + -0x8]
  1e7a:30a1  IMUL AX,AX,0x1f
  1e7a:30a4  LEA DX,[BP + 0xfebc]
  1e7a:30a8  ADD AX,DX
  1e7a:30aa  PUSH SS
  1e7a:30ab  PUSH AX
  1e7a:30ac  MOV AX,word ptr [BP + -0xa]
  1e7a:30af  ADD AX,0xfff6
  1e7a:30b2  PUSH AX
  1e7a:30b3  MOV AX,word ptr [BP + -0xc]
  1e7a:30b6  MOV BX,0x2
  1e7a:30b9  CWD
  1e7a:30ba  IDIV BX
  1e7a:30bc  MOV DX,0x72
  1e7a:30bf  SUB DX,AX
  1e7a:30c1  MOV AX,word ptr [BP + -0x8]
  1e7a:30c4  SHL AX,0x3
  1e7a:30c7  ADD DX,AX
  1e7a:30c9  PUSH DX
  1e7a:30ca  MOV AX,word ptr [BP + -0xa]
  1e7a:30cd  MOV BX,0x2
  1e7a:30d0  CWD
  1e7a:30d1  IDIV BX
  1e7a:30d3  MOV DX,0xa4
  1e7a:30d6  SUB DX,AX
  1e7a:30d8  PUSH DX
  1e7a:30d9  PUSH word ptr [BP + -0x8]
  1e7a:30dc  PUSH CS
  1e7a:30dd  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:30e0  ADD SP,0xc
  1e7a:30e3  INC word ptr [BP + -0x8]
  1e7a:30e6  MOV AL,byte ptr [BP + -0x5]
  1e7a:30e9  MOV AH,0x0
  1e7a:30eb  CMP AX,word ptr [BP + -0x8]
  1e7a:30ee  JGE 0x2000:183e ; -> LAB_1e7a_309e
  1e7a:30f0  PUSH 0x0
  1e7a:30f2  PUSH 0x0
  1e7a:30f4  PUSH SS
  1e7a:30f5  LEA AX,[BP + 0xe]
  1e7a:30f8  PUSH AX
  1e7a:30f9  PUSH CS
  1e7a:30fa  CALL 0x2000:0b12 ; -> EIcIncom
  1e7a:30fd  ADD SP,0x8
  1e7a:3100  MOV word ptr [BP + -0xe],AX
  1e7a:3103  CMP word ptr [BP + -0xe],-0x4
;; ==== 1e7a:3108 FUN_1e7a_3108
  1e7a:3108  ADD BP,CX
  1e7a:310a  AND BH,BH
  1e7a:310c  MOV AX,word ptr [BP + -0xe]
  1e7a:310f  JMP 0x2000:18b1 ; -> LAB_1e7a_3111
  1e7a:3111  LEAVE
  1e7a:3112  RETF
;; ==== 1e7a:3113 Message  ; Message(char*)
  1e7a:3113  PUSH BP
  1e7a:3114  MOV BP,SP
  1e7a:3116  PUSH 0x0
  1e7a:3118  MOV AL,[0x63f6] ; -> Language
  1e7a:311b  MOV AH,0x0
  1e7a:311d  SHL AX,0x4
  1e7a:3120  MOV BX,AX
  1e7a:3122  PUSH word ptr [BX + 0x63f9]
  1e7a:3126  PUSH word ptr [BX + 0x63f7]
  1e7a:312a  PUSH word ptr [BP + 0x8]
  1e7a:312d  PUSH word ptr [BP + 0x6]
  1e7a:3130  PUSH CS
  1e7a:3131  CALL 0x2000:141b ; -> FormAlert
  1e7a:3134  ADD SP,0xa
  1e7a:3137  POP BP
  1e7a:3138  RETF
;; ==== 1e7a:3139 Confirm  ; Confirm(char*)
  1e7a:3139  PUSH BP
  1e7a:313a  MOV BP,SP
  1e7a:313c  PUSH 0x0
  1e7a:313e  MOV AL,[0x63f6] ; -> Language
  1e7a:3141  MOV AH,0x0
  1e7a:3143  SHL AX,0x4
  1e7a:3146  MOV BX,AX
  1e7a:3148  PUSH word ptr [BX + 0x63fd]
  1e7a:314c  PUSH word ptr [BX + 0x63fb]
  1e7a:3150  PUSH word ptr [BP + 0x8]
  1e7a:3153  PUSH word ptr [BP + 0x6]
  1e7a:3156  PUSH CS
  1e7a:3157  CALL 0x2000:141b ; -> FormAlert
  1e7a:315a  ADD SP,0xa
  1e7a:315d  OR AX,AX
  1e7a:315f  JNZ 0x2000:1905 ; -> LAB_1e7a_3165
  1e7a:3161  MOV AL,0x1
  1e7a:3163  JMP 0x2000:1909 ; -> LAB_1e7a_3169
  1e7a:3165  MOV AL,0x0
  1e7a:3167  JMP 0x2000:1903 ; -> LAB_1e7a_3163
  1e7a:3169  POP BP
  1e7a:316a  RETF
;; ==== 1e7a:316b Decision  ; Decision(char*)
  1e7a:316b  PUSH BP
  1e7a:316c  MOV BP,SP
  1e7a:316e  PUSH 0x0
  1e7a:3170  MOV AL,[0x63f6] ; -> Language
  1e7a:3173  MOV AH,0x0
  1e7a:3175  SHL AX,0x4
  1e7a:3178  MOV BX,AX
  1e7a:317a  PUSH word ptr [BX + 0x6401]
  1e7a:317e  PUSH word ptr [BX + 0x63ff]
  1e7a:3182  PUSH word ptr [BP + 0x8]
  1e7a:3185  PUSH word ptr [BP + 0x6]
  1e7a:3188  PUSH CS
  1e7a:3189  CALL 0x2000:141b ; -> FormAlert
  1e7a:318c  ADD SP,0xa
  1e7a:318f  OR AX,AX
  1e7a:3191  JNZ 0x2000:1937 ; -> LAB_1e7a_3197
  1e7a:3193  MOV AL,0x1
  1e7a:3195  JMP 0x2000:193b ; -> LAB_1e7a_319b
  1e7a:3197  MOV AL,0x0
  1e7a:3199  JMP 0x2000:1935 ; -> LAB_1e7a_3195
  1e7a:319b  POP BP
  1e7a:319c  RETF
;; ==== 1e7a:319d LineInput  ; LineInput(char*, char*, int)
  1e7a:319d  ENTER 0x4,0x0
  1e7a:31a1  PUSH 0x0
  1e7a:31a3  PUSH 0x5a
  1e7a:31a5  MOV AX,word ptr [BP + 0xe]
  1e7a:31a8  SHL AX,0x2
  1e7a:31ab  ADD AX,0x6
  1e7a:31ae  CWD
  1e7a:31af  PUSH DX
  1e7a:31b0  PUSH AX
  1e7a:31b1  PUSH word ptr [BP + 0x8]
  1e7a:31b4  PUSH word ptr [BP + 0x6]
  1e7a:31b7  CALLF 0x1000:d695 ; -> SLen
  1e7a:31bc  ADD SP,0x4
  1e7a:31bf  SHL AX,0x2
  1e7a:31c2  ADD AX,0x3
  1e7a:31c5  CWD
  1e7a:31c6  PUSH DX
  1e7a:31c7  PUSH AX
  1e7a:31c8  CALLF 0x1000:d3c7 ; -> Max
  1e7a:31cd  ADD SP,0x8
  1e7a:31d0  PUSH DX
  1e7a:31d1  PUSH AX
  1e7a:31d2  CALLF 0x1000:d3c7 ; -> Max
  1e7a:31d7  ADD SP,0x8
  1e7a:31da  MOV word ptr [BP + -0x2],AX
  1e7a:31dd  PUSH 0x72
  1e7a:31df  MOV AX,word ptr [BP + -0x2]
  1e7a:31e2  MOV BX,0x2
  1e7a:31e5  CWD
  1e7a:31e6  IDIV BX
  1e7a:31e8  MOV DX,0xa0
  1e7a:31eb  SUB DX,AX
  1e7a:31ed  ADD DX,word ptr [BP + -0x2]
  1e7a:31f0  PUSH DX
  1e7a:31f1  PUSH 0x55
  1e7a:31f3  MOV AX,word ptr [BP + -0x2]
  1e7a:31f6  MOV BX,0x2
  1e7a:31f9  CWD
  1e7a:31fa  IDIV BX
  1e7a:31fc  MOV DX,0xa0
  1e7a:31ff  SUB DX,AX
  1e7a:3201  PUSH DX
  1e7a:3202  PUSH CS
  1e7a:3203  CALL 0x2000:eed1 ; -> FUN_2729_7c41
  1e7a:3206  ADD SP,0x8
  1e7a:3209  PUSH 0x0
  1e7a:320b  PUSH -0x1
  1e7a:320d  MOV AL,[0x641d] ; -> WT1
  1e7a:3210  PUSH AX
  1e7a:3211  PUSH 0x57
  1e7a:3213  MOV AX,word ptr [BP + -0x2]
  1e7a:3216  MOV BX,0x2
  1e7a:3219  CWD
  1e7a:321a  IDIV BX
  1e7a:321c  MOV DX,0xa0
  1e7a:321f  SUB DX,AX
  1e7a:3221  ADD DX,0x2
  1e7a:3224  PUSH DX
  1e7a:3225  PUSH word ptr [BP + 0x8]
  1e7a:3228  PUSH word ptr [BP + 0x6]
  1e7a:322b  CALLF 0x1000:e49d ; -> SOut
  1e7a:3230  ADD SP,0xe
  1e7a:3233  PUSH CS
  1e7a:3234  CALL 0x2000:055e ; -> ClearIcons
  1e7a:3237  MOV AL,[0x63f6] ; -> Language
  1e7a:323a  MOV AH,0x0
  1e7a:323c  SHL AX,0x4
  1e7a:323f  MOV BX,AX
  1e7a:3241  PUSH word ptr [BX + 0x63f9]
  1e7a:3245  PUSH word ptr [BX + 0x63f7]
  1e7a:3249  PUSH 0x28
  1e7a:324b  PUSH 0x69
  1e7a:324d  MOV AX,word ptr [BP + -0x2]
  1e7a:3250  MOV BX,0x2
  1e7a:3253  CWD
  1e7a:3254  IDIV BX
  1e7a:3256  MOV DX,0xa0
  1e7a:3259  SUB DX,AX
  1e7a:325b  ADD DX,word ptr [BP + -0x2]
  1e7a:325e  ADD DX,-0x56
  1e7a:3261  PUSH DX
  1e7a:3262  PUSH 0x0
  1e7a:3264  PUSH CS
  1e7a:3265  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:3268  ADD SP,0xc
  1e7a:326b  MOV AL,[0x63f6] ; -> Language
  1e7a:326e  MOV AH,0x0
  1e7a:3270  SHL AX,0x4
  1e7a:3273  MOV BX,AX
  1e7a:3275  PUSH word ptr [BX + 0x6405]
  1e7a:3279  PUSH word ptr [BX + 0x6403]
  1e7a:327d  PUSH 0x28
  1e7a:327f  PUSH 0x69
  1e7a:3281  MOV AX,word ptr [BP + -0x2]
  1e7a:3284  MOV BX,0x2
  1e7a:3287  CWD
  1e7a:3288  IDIV BX
  1e7a:328a  MOV DX,0xa0
  1e7a:328d  SUB DX,AX
  1e7a:328f  ADD DX,word ptr [BP + -0x2]
  1e7a:3292  ADD DX,-0x2b
  1e7a:3295  PUSH DX
  1e7a:3296  PUSH 0x1
  1e7a:3298  PUSH CS
  1e7a:3299  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:329c  ADD SP,0xc
  1e7a:329f  PUSH word ptr [BP + 0xc]
  1e7a:32a2  PUSH word ptr [BP + 0xa]
  1e7a:32a5  PUSH 0x0
  1e7a:32a7  PUSH word ptr [BP + 0xe]
  1e7a:32aa  PUSH 0x5d
  1e7a:32ac  MOV AX,word ptr [BP + -0x2]
  1e7a:32af  MOV BX,0x2
  1e7a:32b2  CWD
  1e7a:32b3  IDIV BX
  1e7a:32b5  MOV DX,0xa0
  1e7a:32b8  SUB DX,AX
  1e7a:32ba  ADD DX,0x2
  1e7a:32bd  PUSH DX
  1e7a:32be  PUSH 0x0
  1e7a:32c0  PUSH CS
  1e7a:32c1  CALL 0x2000:04f5 ; -> CreateTxtB
  1e7a:32c4  ADD SP,0xe
  1e7a:32c7  PUSH 0x0
  1e7a:32c9  PUSH 0x0
  1e7a:32cb  PUSH 0x0
  1e7a:32cd  PUSH 0x0
  1e7a:32cf  PUSH CS
  1e7a:32d0  CALL 0x2000:0b12 ; -> EIcIncom
  1e7a:32d3  ADD SP,0x8
  1e7a:32d6  MOV word ptr [BP + -0x4],AX
  1e7a:32d9  CMP word ptr [BP + -0x4],-0x4
  1e7a:32dd  JNZ 0x2000:1a82 ; -> LAB_1e7a_32e2
  1e7a:32df  JMP 0x2000:197d ; -> LAB_1e7a_31dd
  1e7a:32e2  CMP word ptr [BP + -0x4],0x0
  1e7a:32e6  JNZ 0x2000:1a8c ; -> LAB_1e7a_32ec
  1e7a:32e8  MOV AL,0x1
  1e7a:32ea  JMP 0x2000:1a90 ; -> LAB_1e7a_32f0
  1e7a:32ec  MOV AL,0x0
  1e7a:32ee  JMP 0x2000:1a8a ; -> LAB_1e7a_32ea
  1e7a:32f0  LEAVE
  1e7a:32f1  RETF
;; ==== 1e7a:32f2 LineInput2  ; LineInput2(char*, char*, int)
  1e7a:32f2  ENTER 0x4,0x0
  1e7a:32f6  PUSH 0x0
  1e7a:32f8  PUSH 0x5a
  1e7a:32fa  MOV AX,word ptr [BP + 0xe]
  1e7a:32fd  SHL AX,0x2
  1e7a:3300  ADD AX,0x6
  1e7a:3303  CWD
  1e7a:3304  PUSH DX
  1e7a:3305  PUSH AX
  1e7a:3306  PUSH word ptr [BP + 0x8]
  1e7a:3309  PUSH word ptr [BP + 0x6]
  1e7a:330c  CALLF 0x1000:d695 ; -> SLen
  1e7a:3311  ADD SP,0x4
  1e7a:3314  SHL AX,0x2
  1e7a:3317  ADD AX,0x3
  1e7a:331a  CWD
  1e7a:331b  PUSH DX
  1e7a:331c  PUSH AX
  1e7a:331d  CALLF 0x1000:d3c7 ; -> Max
  1e7a:3322  ADD SP,0x8
  1e7a:3325  PUSH DX
  1e7a:3326  PUSH AX
  1e7a:3327  CALLF 0x1000:d3c7 ; -> Max
  1e7a:332c  ADD SP,0x8
  1e7a:332f  MOV word ptr [BP + -0x2],AX
  1e7a:3332  PUSH 0x72
  1e7a:3334  MOV AX,word ptr [BP + -0x2]
  1e7a:3337  MOV BX,0x2
  1e7a:333a  CWD
  1e7a:333b  IDIV BX
  1e7a:333d  MOV DX,0xa0
  1e7a:3340  SUB DX,AX
  1e7a:3342  ADD DX,word ptr [BP + -0x2]
  1e7a:3345  PUSH DX
  1e7a:3346  PUSH 0x55
  1e7a:3348  MOV AX,word ptr [BP + -0x2]
  1e7a:334b  MOV BX,0x2
  1e7a:334e  CWD
  1e7a:334f  IDIV BX
  1e7a:3351  MOV DX,0xa0
  1e7a:3354  SUB DX,AX
  1e7a:3356  PUSH DX
  1e7a:3357  PUSH CS
  1e7a:3358  CALL 0x2000:eed1 ; -> FUN_2729_7c41
  1e7a:335b  ADD SP,0x8
  1e7a:335e  PUSH 0x0
  1e7a:3360  PUSH -0x1
  1e7a:3362  MOV AL,[0x641d] ; -> WT1
  1e7a:3365  PUSH AX
  1e7a:3366  PUSH 0x57
  1e7a:3368  MOV AX,word ptr [BP + -0x2]
  1e7a:336b  MOV BX,0x2
  1e7a:336e  CWD
  1e7a:336f  IDIV BX
  1e7a:3371  MOV DX,0xa0
  1e7a:3374  SUB DX,AX
  1e7a:3376  ADD DX,0x2
  1e7a:3379  PUSH DX
  1e7a:337a  PUSH word ptr [BP + 0x8]
  1e7a:337d  PUSH word ptr [BP + 0x6]
  1e7a:3380  CALLF 0x1000:e49d ; -> SOut
  1e7a:3385  ADD SP,0xe
  1e7a:3388  PUSH CS
  1e7a:3389  CALL 0x2000:055e ; -> ClearIcons
  1e7a:338c  MOV AL,[0x63f6] ; -> Language
  1e7a:338f  MOV AH,0x0
  1e7a:3391  SHL AX,0x4
  1e7a:3394  MOV BX,AX
  1e7a:3396  PUSH word ptr [BX + 0x63f9]
  1e7a:339a  PUSH word ptr [BX + 0x63f7]
  1e7a:339e  PUSH 0x28
  1e7a:33a0  PUSH 0x69
  1e7a:33a2  MOV AX,word ptr [BP + -0x2]
  1e7a:33a5  MOV BX,0x2
  1e7a:33a8  CWD
  1e7a:33a9  IDIV BX
  1e7a:33ab  MOV DX,0xa0
  1e7a:33ae  SUB DX,AX
  1e7a:33b0  ADD DX,word ptr [BP + -0x2]
  1e7a:33b3  ADD DX,-0x2b
  1e7a:33b6  PUSH DX
  1e7a:33b7  PUSH 0x0
  1e7a:33b9  PUSH CS
  1e7a:33ba  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:33bd  ADD SP,0xc
  1e7a:33c0  PUSH word ptr [BP + 0xc]
  1e7a:33c3  PUSH word ptr [BP + 0xa]
  1e7a:33c6  PUSH 0x0
  1e7a:33c8  PUSH word ptr [BP + 0xe]
  1e7a:33cb  PUSH 0x5d
  1e7a:33cd  MOV AX,word ptr [BP + -0x2]
  1e7a:33d0  MOV BX,0x2
  1e7a:33d3  CWD
  1e7a:33d4  IDIV BX
  1e7a:33d6  MOV DX,0xa0
  1e7a:33d9  SUB DX,AX
  1e7a:33db  ADD DX,0x2
  1e7a:33de  PUSH DX
  1e7a:33df  PUSH 0x0
  1e7a:33e1  PUSH CS
  1e7a:33e2  CALL 0x2000:04f5 ; -> CreateTxtB
  1e7a:33e5  ADD SP,0xe
  1e7a:33e8  PUSH 0x0
  1e7a:33ea  PUSH 0x0
  1e7a:33ec  PUSH 0x0
  1e7a:33ee  PUSH 0x0
  1e7a:33f0  PUSH CS
  1e7a:33f1  CALL 0x2000:0b12 ; -> EIcIncom
  1e7a:33f4  ADD SP,0x8
  1e7a:33f7  MOV word ptr [BP + -0x4],AX
  1e7a:33fa  CMP word ptr [BP + -0x4],-0x4
  1e7a:33fe  JNZ 0x2000:1ba3 ; -> LAB_1e7a_3403
  1e7a:3400  JMP 0x2000:1ad2 ; -> LAB_1e7a_3332
  1e7a:3403  LEAVE
  1e7a:3404  RETF
;; ==== 1e7a:3405 CreatePBox  ; CreatePBox(unsigned char, char*)
  1e7a:3405  PUSH BP
  1e7a:3406  MOV BP,SP
  1e7a:3408  MOV AL,byte ptr [BP + 0x6]
  1e7a:340b  PUSH AX
  1e7a:340c  CALLF 0x1000:0308 ; -> LPage
  1e7a:3411  POP CX
  1e7a:3412  PUSH 0x6e
  1e7a:3414  PUSH 0x109
  1e7a:3417  PUSH 0x55
  1e7a:3419  PUSH 0x37
  1e7a:341b  PUSH CS
  1e7a:341c  CALL 0x2000:eed1 ; -> FUN_2729_7c41
  1e7a:341f  ADD SP,0x8
  1e7a:3422  PUSH 0x0
  1e7a:3424  PUSH -0x1
  1e7a:3426  MOV AL,[0x641d] ; -> WT1
  1e7a:3429  PUSH AX
  1e7a:342a  PUSH 0x5a
  1e7a:342c  PUSH 0x3c
  1e7a:342e  PUSH word ptr [BP + 0xa]
  1e7a:3431  PUSH word ptr [BP + 0x8]
  1e7a:3434  CALLF 0x1000:e49d ; -> SOut
  1e7a:3439  ADD SP,0xe
  1e7a:343c  MOV AL,[0x641d] ; -> WT1
  1e7a:343f  PUSH AX
  1e7a:3440  PUSH 0x69
  1e7a:3442  PUSH 0x104
  1e7a:3445  PUSH 0x64
  1e7a:3447  PUSH 0x3c
  1e7a:3449  CALLF 0x1000:df91 ; -> DFrame
  1e7a:344e  ADD SP,0xa
  1e7a:3451  MOV AL,[0x6419] ; -> WB1
  1e7a:3454  PUSH AX
  1e7a:3455  PUSH 0x68
  1e7a:3457  PUSH 0x103
  1e7a:345a  PUSH 0x65
  1e7a:345c  PUSH 0x3d
  1e7a:345e  CALLF 0x1000:e022 ; -> DBox
  1e7a:3463  ADD SP,0xa
  1e7a:3466  POP BP
  1e7a:3467  RETF
;; ==== 1e7a:3468 UpdatePBox  ; UpdatePBox(unsigned char, int)
  1e7a:3468  ENTER 0xa,0x0
  1e7a:346c  MOV AL,byte ptr [BP + 0x6]
  1e7a:346f  PUSH AX
  1e7a:3470  CALLF 0x1000:0308 ; -> LPage
  1e7a:3475  POP CX
  1e7a:3476  PUSH 0x0
  1e7a:3478  PUSH 0x64
  1e7a:347a  PUSH 0x0
  1e7a:347c  PUSH 0x0
  1e7a:347e  MOV AX,word ptr [BP + 0x8]
  1e7a:3481  CWD
  1e7a:3482  PUSH DX
  1e7a:3483  PUSH AX
  1e7a:3484  CALLF 0x1000:d357 ; -> BoundBy
  1e7a:3489  ADD SP,0xc
  1e7a:348c  MOV word ptr [BP + 0x8],AX
  1e7a:348f  PUSH word ptr [BP + 0x8]
  1e7a:3492  PUSH DS
  1e7a:3493  PUSH -0x7bfb
  1e7a:3496  PUSH SS
  1e7a:3497  LEA AX,[BP + -0xa]
  1e7a:349a  PUSH AX
  1e7a:349b  CALLF 0x1000:4333 ; -> sprintf
  1e7a:34a0  ADD SP,0xa
  1e7a:34a3  PUSH 0x2
  1e7a:34a5  MOV AL,[0x641b] ; -> WG1
  1e7a:34a8  MOV AH,0x0
  1e7a:34aa  PUSH AX
  1e7a:34ab  MOV AL,[0x641d] ; -> WT1
  1e7a:34ae  PUSH AX
  1e7a:34af  PUSH 0x5a
  1e7a:34b1  PUSH 0x104
  1e7a:34b4  PUSH SS
  1e7a:34b5  LEA AX,[BP + -0xa]
  1e7a:34b8  PUSH AX
  1e7a:34b9  CALLF 0x1000:e49d ; -> SOut
  1e7a:34be  ADD SP,0xe
  1e7a:34c1  MOV AL,[0x6424] ; -> CRD
  1e7a:34c4  PUSH AX
  1e7a:34c5  PUSH 0x68
  1e7a:34c7  PUSH 0x0
  1e7a:34c9  PUSH 0x103
  1e7a:34cc  MOV AX,word ptr [BP + 0x8]
  1e7a:34cf  SHL AX,0x1
  1e7a:34d1  ADD AX,0x3d
  1e7a:34d4  CWD
  1e7a:34d5  PUSH DX
  1e7a:34d6  PUSH AX
  1e7a:34d7  CALLF 0x1000:d3ee ; -> Min
  1e7a:34dc  ADD SP,0x8
  1e7a:34df  PUSH AX
  1e7a:34e0  PUSH 0x65
  1e7a:34e2  PUSH 0x3d
  1e7a:34e4  CALLF 0x1000:e022 ; -> DBox
  1e7a:34e9  ADD SP,0xa
  1e7a:34ec  LEAVE
  1e7a:34ed  RETF
;; ==== 1e7a:34ee DefColors  ; DefColors()
  1e7a:34ee  PUSH BP
  1e7a:34ef  MOV BP,SP
  1e7a:34f1  PUSH DS
  1e7a:34f2  PUSH -0x7f0e
  1e7a:34f5  PUSH 0x10
  1e7a:34f7  PUSH 0x0
  1e7a:34f9  CALLF 0x1000:daca ; -> SetDAC
  1e7a:34fe  ADD SP,0x8
  1e7a:3501  POP BP
  1e7a:3502  RETF
;; ==== 1e7a:3503 EmMessage  ; EmMessage(char*)
  1e7a:3503  PUSH BP
  1e7a:3504  MOV BP,SP
  1e7a:3506  PUSH 0x0
  1e7a:3508  CALLF 0x1000:0308 ; -> LPage
  1e7a:350d  POP CX
  1e7a:350e  PUSH 0x0
  1e7a:3510  CALLF 0x1000:0317 ; -> PPage
  1e7a:3515  POP CX
  1e7a:3516  PUSH CS
  1e7a:3517  CALL 0x2000:1c8e ; -> DefColors
  1e7a:351a  PUSH word ptr [BP + 0x8]
  1e7a:351d  PUSH word ptr [BP + 0x6]
  1e7a:3520  PUSH CS
  1e7a:3521  CALL 0x2000:18b3 ; -> Message
  1e7a:3524  ADD SP,0x4
  1e7a:3527  POP BP
  1e7a:3528  RETF
;; ==== 1e7a:3529 CheckLanguage  ; CheckLanguage()
  1e7a:3529  PUSH BP
  1e7a:352a  MOV BP,SP
  1e7a:352c  MOV AL,[0x63f6] ; -> Language
  1e7a:352f  JMP 0x2000:1cd1 ; -> LAB_1e7a_3531
  1e7a:3531  POP BP
  1e7a:3532  RETF
;; ==== 1e7a:3533 SetLanguage  ; SetLanguage(unsigned char)
  1e7a:3533  PUSH BP
  1e7a:3534  MOV BP,SP
  1e7a:3536  MOV AL,byte ptr [BP + 0x6]
  1e7a:3539  MOV [0x63f6],AL ; -> Language
  1e7a:353c  POP BP
  1e7a:353d  RETF
;; ==== 1e7a:353e DTAFirstEntry  ; DTAFirstEntry(char*, unsigned char)
  1e7a:353e  ENTER 0x18,0x0
  1e7a:3542  MOV byte ptr [BP + -0x17],0x4e
  1e7a:3546  MOV AL,byte ptr [BP + 0xa]
  1e7a:3549  MOV AH,0x0
  1e7a:354b  MOV word ptr [BP + -0x14],AX
  1e7a:354e  MOV AX,word ptr [BP + 0x8]
  1e7a:3551  MOV word ptr [BP + -0x2],AX
  1e7a:3554  MOV AX,word ptr [BP + 0x6]
  1e7a:3557  MOV word ptr [BP + -0x12],AX
  1e7a:355a  PUSH SS
  1e7a:355b  LEA AX,[BP + -0x8]
  1e7a:355e  PUSH AX
  1e7a:355f  PUSH SS
  1e7a:3560  LEA AX,[BP + -0x18]
  1e7a:3563  PUSH AX
  1e7a:3564  PUSH SS
  1e7a:3565  LEA AX,[BP + -0x18]
  1e7a:3568  PUSH AX
  1e7a:3569  CALLF 0x1000:2c88 ; -> intdosx
  1e7a:356e  ADD SP,0xc
  1e7a:3571  MOV AX,word ptr [BP + -0xc]
  1e7a:3574  NEG AX
  1e7a:3576  SBB AX,AX
  1e7a:3578  INC AX
  1e7a:3579  JMP 0x2000:1d1b ; -> LAB_1e7a_357b
  1e7a:357b  LEAVE
  1e7a:357c  RETF
;; ==== 1e7a:357d DTANextEntry  ; DTANextEntry()
  1e7a:357d  ENTER 0x10,0x0
  1e7a:3581  MOV byte ptr [BP + -0xf],0x4f
  1e7a:3585  PUSH SS
  1e7a:3586  LEA AX,[BP + -0x10]
  1e7a:3589  PUSH AX
  1e7a:358a  PUSH SS
  1e7a:358b  LEA AX,[BP + -0x10]
  1e7a:358e  PUSH AX
  1e7a:358f  CALLF 0x1000:2c5a ; -> intdos
  1e7a:3594  ADD SP,0x8
  1e7a:3597  MOV AX,word ptr [BP + -0x4]
  1e7a:359a  NEG AX
  1e7a:359c  SBB AX,AX
  1e7a:359e  INC AX
  1e7a:359f  JMP 0x2000:1d41 ; -> LAB_1e7a_35a1
  1e7a:35a1  LEAVE
  1e7a:35a2  RETF
;; ==== 1e7a:35a3 DTASet  ; DTASet(DTAENTRYTYPE*)
  1e7a:35a3  ENTER 0x18,0x0
  1e7a:35a7  MOV byte ptr [BP + -0x17],0x1a
  1e7a:35ab  MOV AX,word ptr [BP + 0x8]
  1e7a:35ae  MOV word ptr [BP + -0x2],AX
  1e7a:35b1  MOV AX,word ptr [BP + 0x6]
  1e7a:35b4  MOV word ptr [BP + -0x12],AX
  1e7a:35b7  PUSH SS
  1e7a:35b8  LEA AX,[BP + -0x8]
  1e7a:35bb  PUSH AX
  1e7a:35bc  PUSH SS
  1e7a:35bd  LEA AX,[BP + -0x18]
  1e7a:35c0  PUSH AX
  1e7a:35c1  PUSH SS
  1e7a:35c2  LEA AX,[BP + -0x18]
  1e7a:35c5  PUSH AX
  1e7a:35c6  CALLF 0x1000:2c88 ; -> intdosx
  1e7a:35cb  ADD SP,0xc
  1e7a:35ce  LEAVE
  1e7a:35cf  RETF
;; ==== 1e7a:35d0 GeneralPath  ; GeneralPath(char*)
  1e7a:35d0  ENTER 0x110,0x0
  1e7a:35d4  MOV byte ptr [BP + -0xd],0x0
  1e7a:35d8  MOV AX,word ptr [BP + 0x8]
  1e7a:35db  MOV DX,word ptr [BP + 0x6]
  1e7a:35de  MOV word ptr [BP + -0xa],AX
  1e7a:35e1  MOV word ptr [BP + -0xc],DX
  1e7a:35e4  JMP 0x2000:1d96 ; -> LAB_1e7a_35f6
  1e7a:35e6  LES BX,[BP + -0xc]
  1e7a:35e9  CMP byte ptr ES:[BX],0x5c
  1e7a:35ed  JNZ 0x2000:1d93 ; -> LAB_1e7a_35f3
  1e7a:35ef  MOV byte ptr [BP + -0xd],0x1
  1e7a:35f3  INC word ptr [BP + -0xc]
  1e7a:35f6  LES BX,[BP + -0xc]
  1e7a:35f9  CMP byte ptr ES:[BX],0x0
  1e7a:35fd  JNZ 0x2000:1d86 ; -> LAB_1e7a_35e6
  1e7a:35ff  MOV AL,byte ptr [BP + -0xd]
  1e7a:3602  MOV AH,0x0
  1e7a:3604  OR AX,AX
  1e7a:3606  JNZ 0x2000:1dc5 ; -> LAB_1e7a_3625
  1e7a:3608  PUSH 0x3
  1e7a:360a  PUSH word ptr [BP + 0x8]
  1e7a:360d  PUSH word ptr [BP + 0x6]
  1e7a:3610  PUSH DS
  1e7a:3611  PUSH -0x7bf5
  1e7a:3614  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3619  ADD SP,0xa
  1e7a:361c  MOV DX,word ptr [BP + 0x8]
  1e7a:361f  MOV AX,word ptr [BP + 0x6]
  1e7a:3622  JMP 0x2000:1e49 ; -> LAB_1e7a_36a9
  1e7a:3625  MOV AX,word ptr [BP + 0x8]
  1e7a:3628  MOV DX,word ptr [BP + 0x6]
  1e7a:362b  MOV word ptr [BP + -0x2],AX
  1e7a:362e  MOV word ptr [BP + -0x4],DX
  1e7a:3631  JMP 0x2000:1deb ; -> LAB_1e7a_364b
  1e7a:3633  LES BX,[BP + -0x4]
  1e7a:3636  CMP byte ptr ES:[BX],0x5c
  1e7a:363a  JNZ 0x2000:1de8 ; -> LAB_1e7a_3648
  1e7a:363c  MOV AX,word ptr [BP + -0x2]
  1e7a:363f  MOV DX,word ptr [BP + -0x4]
  1e7a:3642  MOV word ptr [BP + -0x6],AX
  1e7a:3645  MOV word ptr [BP + -0x8],DX
  1e7a:3648  INC word ptr [BP + -0x4]
  1e7a:364b  LES BX,[BP + -0x4]
  1e7a:364e  CMP byte ptr ES:[BX],0x0
  1e7a:3652  JNZ 0x2000:1dd3 ; -> LAB_1e7a_3633
  1e7a:3654  MOV word ptr [BP + -0x10],0x0
  1e7a:3659  JMP 0x2000:1e13 ; -> LAB_1e7a_3673
  1e7a:365b  LES BX,[BP + 0x6]
  1e7a:365e  ADD BX,word ptr [BP + -0x10]
  1e7a:3661  MOV AL,byte ptr ES:[BX]
  1e7a:3664  LEA DX,[BP + 0xfef0]
  1e7a:3668  MOV BX,word ptr [BP + -0x10]
  1e7a:366b  ADD BX,DX
  1e7a:366d  MOV byte ptr SS:[BX],AL
  1e7a:3670  INC word ptr [BP + -0x10]
  1e7a:3673  MOV AX,word ptr [BP + 0x6]
  1e7a:3676  ADD AX,word ptr [BP + -0x10]
  1e7a:3679  CMP AX,word ptr [BP + -0x8]
  1e7a:367c  JBE 0x2000:1dfb ; -> LAB_1e7a_365b
  1e7a:367e  PUSH 0x3
  1e7a:3680  LEA AX,[BP + 0xfef0]
  1e7a:3684  MOV DX,word ptr [BP + -0x10]
  1e7a:3687  ADD DX,AX
  1e7a:3689  PUSH SS
  1e7a:368a  PUSH DX
  1e7a:368b  PUSH DS
  1e7a:368c  PUSH -0x7bf1
  1e7a:368f  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3694  ADD SP,0xa
  1e7a:3697  PUSH 0xff
  1e7a:369a  PUSH word ptr [BP + 0x8]
  1e7a:369d  PUSH word ptr [BP + 0x6]
  1e7a:36a0  PUSH SS
  1e7a:36a1  LEA AX,[BP + 0xfef0]
  1e7a:36a5  PUSH AX
  1e7a:36a6  JMP 0x2000:1db4 ; -> LAB_1e7a_3614
  1e7a:36a9  LEAVE
  1e7a:36aa  RETF
;; ==== 1e7a:36ab DiskReadOK  ; DiskReadOK(char*)
  1e7a:36ab  ENTER 0x20,0x0
  1e7a:36af  LES BX,[BP + 0x6]
  1e7a:36b2  MOV AL,byte ptr ES:[BX]
  1e7a:36b5  CBW
  1e7a:36b6  ADD AX,0xffbf
  1e7a:36b9  MOV word ptr [BP + -0x10],AX
  1e7a:36bc  CMP word ptr [BP + -0x10],0x20
  1e7a:36c0  JL 0x2000:1e66 ; -> LAB_1e7a_36c6
  1e7a:36c2  SUB word ptr [BP + -0x10],0x20
  1e7a:36c6  CMP word ptr [BP + -0x10],0x1
  1e7a:36ca  JLE 0x2000:1e71 ; -> LAB_1e7a_36d1
  1e7a:36cc  MOV AL,0x1
  1e7a:36ce  JMP 0x2000:1ef3 ; -> LAB_1e7a_3753
  1e7a:36d1  PUSH 0x0
  1e7a:36d3  PUSH 0x200
  1e7a:36d6  PUSH SS
  1e7a:36d7  LEA AX,[BP + -0xc]
  1e7a:36da  PUSH AX
  1e7a:36db  CALLF 0x1000:d832 ; -> DOSAllocmem
  1e7a:36e0  ADD SP,0x8
  1e7a:36e3  MOV AH,0x0
  1e7a:36e5  OR AX,AX
  1e7a:36e7  JNZ 0x2000:1e8b ; -> LAB_1e7a_36eb
  1e7a:36e9  JMP 0x2000:1e6c ; -> LAB_1e7a_36cc
  1e7a:36eb  MOV word ptr [BP + -0xe],0x0
  1e7a:36f0  JMP 0x2000:1ed2 ; -> LAB_1e7a_3732
  1e7a:36f2  MOV word ptr [BP + -0x20],0x201
  1e7a:36f7  MOV word ptr [BP + -0x1c],0x1
  1e7a:36fc  MOV AX,word ptr [BP + -0x10]
  1e7a:36ff  MOV word ptr [BP + -0x1a],AX
  1e7a:3702  MOV AX,word ptr [BP + -0xc]
  1e7a:3705  MOV word ptr [BP + -0x1e],AX
  1e7a:3708  MOV AX,word ptr [BP + -0xa]
  1e7a:370b  MOV word ptr [BP + -0x8],AX
  1e7a:370e  PUSH SS
  1e7a:370f  LEA AX,[BP + -0x8]
  1e7a:3712  PUSH AX
  1e7a:3713  PUSH SS
  1e7a:3714  LEA AX,[BP + -0x20]
  1e7a:3717  PUSH AX
  1e7a:3718  PUSH SS
  1e7a:3719  LEA AX,[BP + -0x20]
  1e7a:371c  PUSH AX
  1e7a:371d  PUSH 0x13
  1e7a:371f  CALLF 0x1000:2bc1 ; -> int86x
  1e7a:3724  ADD SP,0xe
  1e7a:3727  CMP word ptr [BP + -0x20],0x1
  1e7a:372b  JNZ 0x2000:1ecf ; -> LAB_1e7a_372f
  1e7a:372d  JMP 0x2000:1ed8 ; -> LAB_1e7a_3738
  1e7a:372f  INC word ptr [BP + -0xe]
  1e7a:3732  CMP word ptr [BP + -0xe],0x6
  1e7a:3736  JL 0x2000:1e92 ; -> LAB_1e7a_36f2
  1e7a:3738  PUSH SS
  1e7a:3739  LEA AX,[BP + -0xc]
  1e7a:373c  PUSH AX
  1e7a:373d  CALLF 0x1000:d87d ; -> DOSFreemem
  1e7a:3742  ADD SP,0x4
  1e7a:3745  CMP word ptr [BP + -0xe],0x6
  1e7a:3749  JNZ 0x2000:1ef0 ; -> LAB_1e7a_3750
  1e7a:374b  MOV AL,0x0
  1e7a:374d  JMP 0x2000:1e6e ; -> LAB_1e7a_36ce
  1e7a:3750  JMP 0x2000:1e6c ; -> LAB_1e7a_36cc
  1e7a:3753  LEAVE
  1e7a:3754  RETF
;; ==== 1e7a:3755 SearchPath  ; SearchPath(char*, unsigned char, unsigned char*, unsigned char*, unsigned char, int, int&)
  1e7a:3755  ENTER 0x12c,0x0
  1e7a:3759  PUSH word ptr [BP + 0x8]
  1e7a:375c  PUSH word ptr [BP + 0x6]
  1e7a:375f  PUSH CS
  1e7a:3760  CALL 0x2000:1e4b ; -> DiskReadOK
  1e7a:3763  ADD SP,0x4
  1e7a:3766  MOV AH,0x0
  1e7a:3768  OR AX,AX
  1e7a:376a  JNZ 0x2000:1f11 ; -> LAB_1e7a_3771
  1e7a:376c  MOV AL,0x0
  1e7a:376e  JMP 0x2000:20b9 ; -> FUN_1e7a_3919
  1e7a:3771  PUSH 0xff
  1e7a:3774  PUSH SS
  1e7a:3775  LEA AX,[BP + 0xfed4]
  1e7a:3779  PUSH AX
  1e7a:377a  PUSH word ptr [BP + 0x8]
  1e7a:377d  PUSH word ptr [BP + 0x6]
  1e7a:3780  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3785  ADD SP,0xa
  1e7a:3788  LES BX,[BP + 0x18]
  1e7a:378b  MOV word ptr ES:[BX],0x0
  1e7a:3790  PUSH SS
  1e7a:3791  LEA AX,[BP + -0x2c]
  1e7a:3794  PUSH AX
  1e7a:3795  PUSH CS
  1e7a:3796  CALL 0x2000:1d43 ; -> DTASet
  1e7a:3799  ADD SP,0x4
  1e7a:379c  PUSH 0x1f
  1e7a:379e  PUSH SS
  1e7a:379f  LEA AX,[BP + 0xfed4]
  1e7a:37a3  PUSH AX
  1e7a:37a4  PUSH CS
  1e7a:37a5  CALL 0x2000:1d70 ; -> GeneralPath
  1e7a:37a8  ADD SP,0x4
  1e7a:37ab  PUSH DX
  1e7a:37ac  PUSH AX
  1e7a:37ad  PUSH CS
  1e7a:37ae  CALL 0x2000:1cde ; -> DTAFirstEntry
  1e7a:37b1  ADD SP,0x6
  1e7a:37b4  OR AL,AL
  1e7a:37b6  JZ 0x2000:1fb2 ; -> LAB_1e7a_3812
  1e7a:37b8  TEST byte ptr [BP + -0x17],0x10
  1e7a:37bc  JZ 0x2000:1f9f ; -> LAB_1e7a_37ff
  1e7a:37be  PUSH 0x20
  1e7a:37c0  MOV AL,byte ptr [BP + 0x14]
  1e7a:37c3  MOV AH,0x0
  1e7a:37c5  LES BX,[BP + 0x18]
  1e7a:37c8  IMUL word ptr ES:[BX]
  1e7a:37cb  MOV DX,word ptr [BP + 0xc]
  1e7a:37ce  ADD DX,AX
  1e7a:37d0  PUSH word ptr [BP + 0xe]
  1e7a:37d3  PUSH DX
  1e7a:37d4  PUSH SS
  1e7a:37d5  LEA AX,[BP + -0xe]
  1e7a:37d8  PUSH AX
  1e7a:37d9  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:37de  ADD SP,0xa
  1e7a:37e1  LES BX,[BP + 0x18]
  1e7a:37e4  PUSH ES
  1e7a:37e5  LES AX,[BP + 0x10]
  1e7a:37e8  MOV DX,ES
  1e7a:37ea  POP ES
  1e7a:37eb  ADD AX,word ptr ES:[BX]
  1e7a:37ee  MOV BL,byte ptr [0x6426] ; -> CBL
  1e7a:37f2  MOV ES,DX
  1e7a:37f4  XCHG AX,BX
  1e7a:37f6  MOV byte ptr ES:[BX],AL
  1e7a:37f9  LES BX,[BP + 0x18]
  1e7a:37fc  INC word ptr ES:[BX]
  1e7a:37ff  PUSH CS
  1e7a:3800  CALL 0x2000:1d1d ; -> DTANextEntry
  1e7a:3803  OR AL,AL
  1e7a:3805  JZ 0x2000:1fb2 ; -> LAB_1e7a_3812
  1e7a:3807  LES BX,[BP + 0x18]
  1e7a:380a  MOV AX,word ptr ES:[BX]
  1e7a:380d  CMP AX,word ptr [BP + 0x16]
  1e7a:3810  JL 0x2000:1f58 ; -> LAB_1e7a_37b8
  1e7a:3812  LES BX,[BP + 0x18]
  1e7a:3815  MOV AX,word ptr ES:[BX]
  1e7a:3818  CMP AX,word ptr [BP + 0x16]
  1e7a:381b  JL 0x2000:1fc0 ; -> LAB_1e7a_3820
  1e7a:381d  JMP 0x2000:20b4 ; -> LAB_1e7a_3914
  1e7a:3820  MOV AL,byte ptr [BP + 0xa]
  1e7a:3823  PUSH AX
  1e7a:3824  PUSH word ptr [BP + 0x8]
  1e7a:3827  PUSH word ptr [BP + 0x6]
  1e7a:382a  PUSH CS
  1e7a:382b  CALL 0x2000:1cde ; -> DTAFirstEntry
  1e7a:382e  ADD SP,0x6
  1e7a:3831  OR AL,AL
  1e7a:3833  JNZ 0x2000:1fd8 ; -> LAB_1e7a_3838
  1e7a:3835  JMP 0x2000:20b4 ; -> LAB_1e7a_3914
  1e7a:3838  MOV AL,byte ptr [BP + -0x17]
  1e7a:383b  MOV AH,0x0
  1e7a:383d  TEST AX,0x10
  1e7a:3840  JZ 0x2000:1fe5 ; -> LAB_1e7a_3845
  1e7a:3842  JMP 0x2000:209e ; -> LAB_1e7a_38fe
  1e7a:3845  PUSH 0x20
  1e7a:3847  MOV AL,byte ptr [BP + 0x14]
  1e7a:384a  MOV AH,0x0
  1e7a:384c  LES BX,[BP + 0x18]
  1e7a:384f  IMUL word ptr ES:[BX]
  1e7a:3852  MOV DX,word ptr [BP + 0xc]
  1e7a:3855  ADD DX,AX
  1e7a:3857  PUSH word ptr [BP + 0xe]
  1e7a:385a  PUSH DX
  1e7a:385b  PUSH SS
  1e7a:385c  LEA AX,[BP + -0xe]
  1e7a:385f  PUSH AX
  1e7a:3860  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3865  ADD SP,0xa
  1e7a:3868  LES BX,[BP + 0x18]
  1e7a:386b  PUSH ES
  1e7a:386c  LES AX,[BP + 0x10]
  1e7a:386f  MOV DX,ES
  1e7a:3871  POP ES
  1e7a:3872  ADD AX,word ptr ES:[BX]
  1e7a:3875  MOV BL,byte ptr [0x641d] ; -> WT1
  1e7a:3879  MOV ES,DX
  1e7a:387b  XCHG AX,BX
  1e7a:387d  MOV byte ptr ES:[BX],AL
  1e7a:3880  TEST byte ptr [BP + -0x17],0x1
  1e7a:3884  JZ 0x2000:203e ; -> LAB_1e7a_389e
  1e7a:3886  LES BX,[BP + 0x18]
  1e7a:3889  PUSH ES
  1e7a:388a  LES AX,[BP + 0x10]
;; ==== 1e7a:388d FUN_1e7a_388d
  1e7a:388d  MOV DX,ES
  1e7a:388f  POP ES
  1e7a:3890  ADD AX,word ptr ES:[BX]
  1e7a:3893  MOV BL,byte ptr [0x6425] ; -> CGN
  1e7a:3897  MOV ES,DX
  1e7a:3899  XCHG AX,BX
  1e7a:389b  MOV byte ptr ES:[BX],AL
  1e7a:389e  TEST byte ptr [BP + -0x17],0x2
  1e7a:38a2  JZ 0x2000:205c ; -> LAB_1e7a_38bc
  1e7a:38a4  LES BX,[BP + 0x18]
  1e7a:38a7  PUSH ES
  1e7a:38a8  LES AX,[BP + 0x10]
  1e7a:38ab  MOV DX,ES
  1e7a:38ad  POP ES
  1e7a:38ae  ADD AX,word ptr ES:[BX]
  1e7a:38b1  MOV BL,byte ptr [0x6428] ; -> CLB
  1e7a:38b5  MOV ES,DX
  1e7a:38b7  XCHG AX,BX
  1e7a:38b9  MOV byte ptr ES:[BX],AL
  1e7a:38bc  TEST byte ptr [BP + -0x17],0x4
  1e7a:38c0  JZ 0x2000:207a ; -> LAB_1e7a_38da
  1e7a:38c2  LES BX,[BP + 0x18]
  1e7a:38c5  PUSH ES
  1e7a:38c6  LES AX,[BP + 0x10]
  1e7a:38c9  MOV DX,ES
  1e7a:38cb  POP ES
  1e7a:38cc  ADD AX,word ptr ES:[BX]
  1e7a:38cf  MOV BL,byte ptr [0x6424] ; -> CRD
  1e7a:38d3  MOV ES,DX
  1e7a:38d5  XCHG AX,BX
  1e7a:38d7  MOV byte ptr ES:[BX],AL
  1e7a:38da  TEST byte ptr [BP + -0x17],0x8
  1e7a:38de  JZ 0x2000:2098 ; -> LAB_1e7a_38f8
  1e7a:38e0  LES BX,[BP + 0x18]
  1e7a:38e3  PUSH ES
  1e7a:38e4  LES AX,[BP + 0x10]
  1e7a:38e7  MOV DX,ES
  1e7a:38e9  POP ES
  1e7a:38ea  ADD AX,word ptr ES:[BX]
  1e7a:38ed  MOV BL,byte ptr [0x6427] ; -> CYL
  1e7a:38f1  MOV ES,DX
  1e7a:38f3  XCHG AX,BX
  1e7a:38f5  MOV byte ptr ES:[BX],AL
  1e7a:38f8  LES BX,[BP + 0x18]
  1e7a:38fb  INC word ptr ES:[BX]
  1e7a:38fe  PUSH CS
  1e7a:38ff  CALL 0x2000:1d1d ; -> DTANextEntry
  1e7a:3902  OR AL,AL
  1e7a:3904  JZ 0x2000:20b4 ; -> LAB_1e7a_3914
  1e7a:3906  LES BX,[BP + 0x18]
  1e7a:3909  MOV AX,word ptr ES:[BX]
  1e7a:390c  CMP AX,word ptr [BP + 0x16]
  1e7a:390f  JGE 0x2000:20b4 ; -> LAB_1e7a_3914
  1e7a:3911  JMP 0x2000:1fd8 ; -> LAB_1e7a_3838
  1e7a:3914  MOV AL,0x1
  1e7a:3916  JMP 0x2000:1f0e ; -> LAB_1e7a_376e
;; ==== 1e7a:3919 FUN_1e7a_3919
  1e7a:3919  LEAVE
  1e7a:391a  RETF
;; ==== 1e7a:391b FSClearUpPath  ; FSClearUpPath(char*)
  1e7a:391b  ENTER 0x108,0x0
  1e7a:391f  PUSH SI
  1e7a:3920  MOV word ptr [BP + -0x6],0x0
  1e7a:3925  MOV byte ptr [BP + -0x7],0x0
  1e7a:3929  MOV AX,word ptr [BP + 0x8]
  1e7a:392c  MOV DX,word ptr [BP + 0x6]
  1e7a:392f  MOV word ptr [BP + -0x2],AX
  1e7a:3932  MOV word ptr [BP + -0x4],DX
  1e7a:3935  JMP 0x2000:20da ; -> LAB_1e7a_393a
  1e7a:3937  INC word ptr [BP + -0x4]
  1e7a:393a  LES BX,[BP + -0x4]
  1e7a:393d  CMP byte ptr ES:[BX],0x0
  1e7a:3941  JNZ 0x2000:20d7 ; -> LAB_1e7a_3937
  1e7a:3943  JMP 0x2000:2140 ; -> LAB_1e7a_39a0
  1e7a:3945  LES BX,[BP + -0x4]
  1e7a:3948  CMP byte ptr ES:[BX],0x5c
  1e7a:394c  JNZ 0x2000:2125 ; -> LAB_1e7a_3985
  1e7a:394e  CMP byte ptr [BP + -0x7],0x0
  1e7a:3952  JBE 0x2000:20f7 ; -> LAB_1e7a_3957
  1e7a:3954  DEC byte ptr [BP + -0x7]
  1e7a:3957  MOV AX,word ptr [BP + -0x4]
  1e7a:395a  DEC AX
  1e7a:395b  CMP AX,word ptr [BP + 0x6]
  1e7a:395e  JC 0x2000:2125 ; -> LAB_1e7a_3985
  1e7a:3960  LES BX,[BP + -0x4]
  1e7a:3963  CMP byte ptr ES:[BX + -0x1],0x2e
  1e7a:3968  JNZ 0x2000:2125 ; -> LAB_1e7a_3985
  1e7a:396a  INC byte ptr [BP + -0x7]
  1e7a:396d  MOV AX,word ptr [BP + -0x4]
  1e7a:3970  ADD AX,0xfffe
  1e7a:3973  CMP AX,word ptr [BP + 0x6]
  1e7a:3976  JC 0x2000:2125 ; -> LAB_1e7a_3985
  1e7a:3978  LES BX,[BP + -0x4]
  1e7a:397b  CMP byte ptr ES:[BX + -0x2],0x2e
  1e7a:3980  JNZ 0x2000:2125 ; -> LAB_1e7a_3985
  1e7a:3982  INC byte ptr [BP + -0x7]
  1e7a:3985  CMP byte ptr [BP + -0x7],0x0
  1e7a:3989  JNZ 0x2000:2140 ; -> LAB_1e7a_39a0
  1e7a:398b  LEA AX,[BP + 0xfef8]
  1e7a:398f  MOV BX,word ptr [BP + -0x6]
  1e7a:3992  ADD BX,AX
  1e7a:3994  LES SI,[BP + -0x4]
  1e7a:3997  MOV AL,byte ptr ES:[SI]
  1e7a:399a  MOV byte ptr SS:[BX],AL
  1e7a:399d  INC word ptr [BP + -0x6]
  1e7a:39a0  DEC word ptr [BP + -0x4]
  1e7a:39a3  MOV AX,word ptr [BP + -0x4]
  1e7a:39a6  CMP AX,word ptr [BP + 0x6]
  1e7a:39a9  JNC 0x2000:20e5 ; -> LAB_1e7a_3945
  1e7a:39ab  DEC word ptr [BP + -0x6]
  1e7a:39ae  MOV AX,word ptr [BP + 0x8]
  1e7a:39b1  MOV DX,word ptr [BP + 0x6]
  1e7a:39b4  MOV word ptr [BP + -0x2],AX
  1e7a:39b7  MOV word ptr [BP + -0x4],DX
  1e7a:39ba  JMP 0x2000:2174 ; -> LAB_1e7a_39d4
  1e7a:39bc  LEA AX,[BP + 0xfef8]
  1e7a:39c0  MOV BX,word ptr [BP + -0x6]
  1e7a:39c3  ADD BX,AX
  1e7a:39c5  MOV AL,byte ptr SS:[BX]
  1e7a:39c8  LES BX,[BP + -0x4]
  1e7a:39cb  MOV byte ptr ES:[BX],AL
  1e7a:39ce  DEC word ptr [BP + -0x6]
  1e7a:39d1  INC word ptr [BP + -0x4]
  1e7a:39d4  CMP word ptr [BP + -0x6],0x0
  1e7a:39d8  JGE 0x2000:215c ; -> LAB_1e7a_39bc
  1e7a:39da  LES BX,[BP + -0x4]
  1e7a:39dd  MOV byte ptr ES:[BX],0x0
  1e7a:39e1  POP SI
  1e7a:39e2  LEAVE
  1e7a:39e3  RETF
;; ==== 1e7a:39e4 FSChangePath  ; FSChangePath(char*, char*)
  1e7a:39e4  ENTER 0x204,0x0
  1e7a:39e8  MOV word ptr [BP + -0x4],0xffff
  1e7a:39ed  MOV word ptr [BP + -0x2],0x0
  1e7a:39f2  JMP 0x2000:21a9 ; -> LAB_1e7a_3a09
  1e7a:39f4  LES BX,[BP + 0x6]
  1e7a:39f7  ADD BX,word ptr [BP + -0x2]
  1e7a:39fa  CMP byte ptr ES:[BX],0x5c
  1e7a:39fe  JNZ 0x2000:21a6 ; -> LAB_1e7a_3a06
  1e7a:3a00  MOV AX,word ptr [BP + -0x2]
  1e7a:3a03  MOV word ptr [BP + -0x4],AX
  1e7a:3a06  INC word ptr [BP + -0x2]
  1e7a:3a09  LES BX,[BP + 0x6]
  1e7a:3a0c  ADD BX,word ptr [BP + -0x2]
  1e7a:3a0f  CMP byte ptr ES:[BX],0x0
  1e7a:3a13  JNZ 0x2000:2194 ; -> LAB_1e7a_39f4
  1e7a:3a15  MOV word ptr [BP + -0x2],0x0
  1e7a:3a1a  JMP 0x2000:21d4 ; -> LAB_1e7a_3a34
  1e7a:3a1c  LES BX,[BP + 0x6]
  1e7a:3a1f  ADD BX,word ptr [BP + -0x2]
  1e7a:3a22  MOV AL,byte ptr ES:[BX]
  1e7a:3a25  LEA DX,[BP + 0xfefc]
  1e7a:3a29  MOV BX,word ptr [BP + -0x2]
  1e7a:3a2c  ADD BX,DX
  1e7a:3a2e  MOV byte ptr SS:[BX],AL
  1e7a:3a31  INC word ptr [BP + -0x2]
  1e7a:3a34  MOV AX,word ptr [BP + -0x2]
  1e7a:3a37  CMP AX,word ptr [BP + -0x4]
  1e7a:3a3a  JLE 0x2000:21bc ; -> LAB_1e7a_3a1c
  1e7a:3a3c  LEA AX,[BP + 0xfefc]
  1e7a:3a40  MOV BX,word ptr [BP + -0x2]
  1e7a:3a43  ADD BX,AX
  1e7a:3a45  MOV byte ptr SS:[BX],0x0
  1e7a:3a49  PUSH word ptr [BP + 0xc]
  1e7a:3a4c  PUSH word ptr [BP + 0xa]
  1e7a:3a4f  PUSH SS
  1e7a:3a50  LEA AX,[BP + 0xfefc]
  1e7a:3a54  PUSH AX
  1e7a:3a55  PUSH DS
  1e7a:3a56  PUSH -0x7bed
  1e7a:3a59  PUSH SS
  1e7a:3a5a  LEA AX,[BP + 0xfdfc]
  1e7a:3a5e  PUSH AX
  1e7a:3a5f  CALLF 0x1000:4333 ; -> sprintf
  1e7a:3a64  ADD SP,0x10
  1e7a:3a67  MOV word ptr [BP + -0x2],0x0
  1e7a:3a6c  JMP 0x2000:222d ; -> LAB_1e7a_3a8d
  1e7a:3a6e  MOV BX,word ptr [BP + -0x2]
  1e7a:3a71  ADD BX,word ptr [BP + -0x4]
  1e7a:3a74  MOV ES,word ptr [BP + 0x8]
  1e7a:3a77  ADD BX,word ptr [BP + 0x6]
  1e7a:3a7a  MOV AL,byte ptr ES:[BX + 0x1]
  1e7a:3a7e  LEA DX,[BP + 0xfefc]
  1e7a:3a82  MOV BX,word ptr [BP + -0x2]
  1e7a:3a85  ADD BX,DX
  1e7a:3a87  MOV byte ptr SS:[BX],AL
  1e7a:3a8a  INC word ptr [BP + -0x2]
  1e7a:3a8d  MOV BX,word ptr [BP + -0x2]
  1e7a:3a90  ADD BX,word ptr [BP + -0x4]
  1e7a:3a93  MOV ES,word ptr [BP + 0x8]
  1e7a:3a96  ADD BX,word ptr [BP + 0x6]
  1e7a:3a99  CMP byte ptr ES:[BX + 0x1],0x0
  1e7a:3a9e  JNZ 0x2000:220e ; -> LAB_1e7a_3a6e
  1e7a:3aa0  LEA AX,[BP + 0xfefc]
  1e7a:3aa4  MOV BX,word ptr [BP + -0x2]
  1e7a:3aa7  ADD BX,AX
  1e7a:3aa9  MOV byte ptr SS:[BX],0x0
  1e7a:3aad  PUSH SS
  1e7a:3aae  LEA AX,[BP + 0xfefc]
  1e7a:3ab2  PUSH AX
  1e7a:3ab3  PUSH SS
  1e7a:3ab4  LEA AX,[BP + 0xfdfc]
  1e7a:3ab8  PUSH AX
  1e7a:3ab9  PUSH DS
  1e7a:3aba  PUSH -0x7be7
  1e7a:3abd  PUSH word ptr [BP + 0x8]
  1e7a:3ac0  PUSH word ptr [BP + 0x6]
  1e7a:3ac3  CALLF 0x1000:4333 ; -> sprintf
  1e7a:3ac8  ADD SP,0x10
  1e7a:3acb  PUSH word ptr [BP + 0x8]
  1e7a:3ace  PUSH word ptr [BP + 0x6]
  1e7a:3ad1  PUSH CS
  1e7a:3ad2  CALL 0x2000:20bb ; -> FSClearUpPath
  1e7a:3ad5  ADD SP,0x4
  1e7a:3ad8  LEAVE
  1e7a:3ad9  RETF
;; ==== 1e7a:3ada AddPath  ; AddPath(char*, char*)
  1e7a:3ada  ENTER 0x204,0x0
  1e7a:3ade  MOV word ptr [BP + -0x4],0xffff
  1e7a:3ae3  MOV word ptr [BP + -0x2],0x0
  1e7a:3ae8  JMP 0x2000:229f ; -> LAB_1e7a_3aff
  1e7a:3aea  LES BX,[BP + 0xa]
  1e7a:3aed  ADD BX,word ptr [BP + -0x2]
  1e7a:3af0  CMP byte ptr ES:[BX],0x5c
  1e7a:3af4  JNZ 0x2000:229c ; -> LAB_1e7a_3afc
  1e7a:3af6  MOV AX,word ptr [BP + -0x2]
  1e7a:3af9  MOV word ptr [BP + -0x4],AX
  1e7a:3afc  INC word ptr [BP + -0x2]
  1e7a:3aff  LES BX,[BP + 0xa]
  1e7a:3b02  ADD BX,word ptr [BP + -0x2]
  1e7a:3b05  CMP byte ptr ES:[BX],0x0
  1e7a:3b09  JNZ 0x2000:228a ; -> LAB_1e7a_3aea
  1e7a:3b0b  MOV word ptr [BP + -0x2],0x0
  1e7a:3b10  JMP 0x2000:22ca ; -> LAB_1e7a_3b2a
  1e7a:3b12  LES BX,[BP + 0xa]
  1e7a:3b15  ADD BX,word ptr [BP + -0x2]
  1e7a:3b18  MOV AL,byte ptr ES:[BX]
  1e7a:3b1b  LEA DX,[BP + 0xfefc]
  1e7a:3b1f  MOV BX,word ptr [BP + -0x2]
  1e7a:3b22  ADD BX,DX
  1e7a:3b24  MOV byte ptr SS:[BX],AL
  1e7a:3b27  INC word ptr [BP + -0x2]
  1e7a:3b2a  MOV AX,word ptr [BP + -0x2]
  1e7a:3b2d  CMP AX,word ptr [BP + -0x4]
  1e7a:3b30  JLE 0x2000:22b2 ; -> LAB_1e7a_3b12
  1e7a:3b32  LEA AX,[BP + 0xfefc]
  1e7a:3b36  MOV BX,word ptr [BP + -0x2]
  1e7a:3b39  ADD BX,AX
  1e7a:3b3b  MOV byte ptr SS:[BX],0x0
  1e7a:3b3f  PUSH word ptr [BP + 0x8]
  1e7a:3b42  PUSH word ptr [BP + 0x6]
  1e7a:3b45  PUSH SS
  1e7a:3b46  LEA AX,[BP + 0xfefc]
  1e7a:3b4a  PUSH AX
  1e7a:3b4b  PUSH DS
  1e7a:3b4c  PUSH -0x7be2
  1e7a:3b4f  PUSH SS
  1e7a:3b50  LEA AX,[BP + 0xfdfc]
  1e7a:3b54  PUSH AX
  1e7a:3b55  CALLF 0x1000:4333 ; -> sprintf
  1e7a:3b5a  ADD SP,0x10
  1e7a:3b5d  PUSH SS
  1e7a:3b5e  LEA AX,[BP + 0xfdfc]
  1e7a:3b62  PUSH AX
  1e7a:3b63  PUSH DS
  1e7a:3b64  PUSH -0x7bdd
  1e7a:3b67  PUSH word ptr [BP + 0x8]
  1e7a:3b6a  PUSH word ptr [BP + 0x6]
  1e7a:3b6d  CALLF 0x1000:4333 ; -> sprintf
  1e7a:3b72  ADD SP,0xc
  1e7a:3b75  LEAVE
  1e7a:3b76  RETF
;; ==== 1e7a:3b77 EnforceExtension  ; EnforceExtension(char*, char*)
  1e7a:3b77  PUSH BP
  1e7a:3b78  MOV BP,SP
  1e7a:3b7a  JMP 0x2000:231f ; -> LAB_1e7a_3b7f
  1e7a:3b7c  INC word ptr [BP + 0x6]
  1e7a:3b7f  LES BX,[BP + 0x6]
  1e7a:3b82  CMP byte ptr ES:[BX],0x0
  1e7a:3b86  JZ 0x2000:2331 ; -> LAB_1e7a_3b91
  1e7a:3b88  LES BX,[BP + 0x6]
  1e7a:3b8b  CMP byte ptr ES:[BX],0x2e
  1e7a:3b8f  JNZ 0x2000:231c ; -> LAB_1e7a_3b7c
  1e7a:3b91  PUSH 0x4
  1e7a:3b93  PUSH word ptr [BP + 0x8]
  1e7a:3b96  PUSH word ptr [BP + 0x6]
  1e7a:3b99  PUSH word ptr [BP + 0xc]
  1e7a:3b9c  PUSH word ptr [BP + 0xa]
  1e7a:3b9f  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3ba4  ADD SP,0xa
  1e7a:3ba7  POP BP
  1e7a:3ba8  RETF
;; ==== 1e7a:3ba9 AddExtension  ; AddExtension(char*, char*)
  1e7a:3ba9  ENTER 0x6,0x0
  1e7a:3bad  MOV AX,word ptr [BP + 0x8]
  1e7a:3bb0  MOV DX,word ptr [BP + 0x6]
  1e7a:3bb3  MOV word ptr [BP + -0x2],AX
  1e7a:3bb6  MOV word ptr [BP + -0x4],DX
  1e7a:3bb9  MOV byte ptr [BP + -0x5],0x0
  1e7a:3bbd  JMP 0x2000:236e ; -> LAB_1e7a_3bce
  1e7a:3bbf  LES BX,[BP + -0x4]
  1e7a:3bc2  CMP byte ptr ES:[BX],0x2e
  1e7a:3bc6  JNZ 0x2000:236b ; -> LAB_1e7a_3bcb
  1e7a:3bc8  INC byte ptr [BP + -0x5]
  1e7a:3bcb  INC word ptr [BP + -0x4]
  1e7a:3bce  LES BX,[BP + -0x4]
  1e7a:3bd1  CMP byte ptr ES:[BX],0x0
  1e7a:3bd5  JNZ 0x2000:235f ; -> LAB_1e7a_3bbf
  1e7a:3bd7  MOV AL,byte ptr [BP + -0x5]
  1e7a:3bda  MOV AH,0x0
  1e7a:3bdc  OR AX,AX
  1e7a:3bde  JNZ 0x2000:2393 ; -> LAB_1e7a_3bf3
  1e7a:3be0  PUSH word ptr [BP + 0xc]
  1e7a:3be3  PUSH word ptr [BP + 0xa]
  1e7a:3be6  PUSH word ptr [BP + 0x8]
  1e7a:3be9  PUSH word ptr [BP + 0x6]
  1e7a:3bec  PUSH CS
  1e7a:3bed  CALL 0x2000:2317 ; -> EnforceExtension
  1e7a:3bf0  ADD SP,0x8
  1e7a:3bf3  LEAVE
  1e7a:3bf4  RETF
;; ==== 1e7a:3bf5 GetFileName  ; GetFileName(char*, char*)
  1e7a:3bf5  ENTER 0x4,0x0
  1e7a:3bf9  MOV AX,word ptr [BP + 0x8]
  1e7a:3bfc  MOV DX,word ptr [BP + 0x6]
  1e7a:3bff  MOV word ptr [BP + -0x2],AX
  1e7a:3c02  MOV word ptr [BP + -0x4],DX
  1e7a:3c05  LES BX,[BP + 0xa]
  1e7a:3c08  MOV byte ptr ES:[BX],0x0
  1e7a:3c0c  JMP 0x2000:23c7 ; -> LAB_1e7a_3c27
  1e7a:3c0e  LES BX,[BP + 0x6]
  1e7a:3c11  CMP byte ptr ES:[BX],0x5c
  1e7a:3c15  JNZ 0x2000:23c4 ; -> LAB_1e7a_3c24
  1e7a:3c17  MOV AX,word ptr [BP + 0x8]
  1e7a:3c1a  MOV DX,word ptr [BP + 0x6]
  1e7a:3c1d  INC DX
  1e7a:3c1e  MOV word ptr [BP + -0x2],AX
  1e7a:3c21  MOV word ptr [BP + -0x4],DX
  1e7a:3c24  INC word ptr [BP + 0x6]
  1e7a:3c27  LES BX,[BP + 0x6]
  1e7a:3c2a  CMP byte ptr ES:[BX],0x0
  1e7a:3c2e  JNZ 0x2000:23ae ; -> LAB_1e7a_3c0e
  1e7a:3c30  LES BX,[BP + -0x4]
  1e7a:3c33  CMP byte ptr ES:[BX],0x0
  1e7a:3c37  JZ 0x2000:23ef ; -> LAB_1e7a_3c4f
  1e7a:3c39  PUSH 0xd
  1e7a:3c3b  PUSH word ptr [BP + 0xc]
  1e7a:3c3e  PUSH word ptr [BP + 0xa]
  1e7a:3c41  PUSH word ptr [BP + -0x2]
  1e7a:3c44  PUSH word ptr [BP + -0x4]
  1e7a:3c47  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3c4c  ADD SP,0xa
  1e7a:3c4f  LEAVE
  1e7a:3c50  RETF
;; ==== 1e7a:3c51 GetFileName2  ; GetFileName2(char*, char*)
  1e7a:3c51  ENTER 0x4,0x0
  1e7a:3c55  MOV AX,word ptr [BP + 0x8]
  1e7a:3c58  MOV DX,word ptr [BP + 0x6]
  1e7a:3c5b  MOV word ptr [BP + -0x2],AX
  1e7a:3c5e  MOV word ptr [BP + -0x4],DX
  1e7a:3c61  LES BX,[BP + 0xa]
  1e7a:3c64  MOV byte ptr ES:[BX],0x0
  1e7a:3c68  JMP 0x2000:2423 ; -> LAB_1e7a_3c83
  1e7a:3c6a  LES BX,[BP + 0x6]
  1e7a:3c6d  CMP byte ptr ES:[BX],0x5c
  1e7a:3c71  JNZ 0x2000:2420 ; -> LAB_1e7a_3c80
  1e7a:3c73  MOV AX,word ptr [BP + 0x8]
  1e7a:3c76  MOV DX,word ptr [BP + 0x6]
  1e7a:3c79  INC DX
  1e7a:3c7a  MOV word ptr [BP + -0x2],AX
  1e7a:3c7d  MOV word ptr [BP + -0x4],DX
  1e7a:3c80  INC word ptr [BP + 0x6]
  1e7a:3c83  LES BX,[BP + 0x6]
  1e7a:3c86  CMP byte ptr ES:[BX],0x0
  1e7a:3c8a  JNZ 0x2000:240a ; -> LAB_1e7a_3c6a
  1e7a:3c8c  LES BX,[BP + -0x4]
  1e7a:3c8f  CMP byte ptr ES:[BX],0x0
  1e7a:3c93  JZ 0x2000:244b ; -> LAB_1e7a_3cab
  1e7a:3c95  PUSH 0x8
  1e7a:3c97  PUSH word ptr [BP + 0xc]
  1e7a:3c9a  PUSH word ptr [BP + 0xa]
  1e7a:3c9d  PUSH word ptr [BP + -0x2]
  1e7a:3ca0  PUSH word ptr [BP + -0x4]
  1e7a:3ca3  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3ca8  ADD SP,0xa
  1e7a:3cab  MOV AX,word ptr [BP + 0xc]
  1e7a:3cae  MOV DX,word ptr [BP + 0xa]
  1e7a:3cb1  MOV word ptr [BP + -0x2],AX
  1e7a:3cb4  MOV word ptr [BP + -0x4],DX
  1e7a:3cb7  JMP 0x2000:246c ; -> LAB_1e7a_3ccc
  1e7a:3cb9  LES BX,[BP + -0x4]
  1e7a:3cbc  CMP byte ptr ES:[BX],0x2e
  1e7a:3cc0  JNZ 0x2000:2469 ; -> LAB_1e7a_3cc9
  1e7a:3cc2  LES BX,[BP + -0x4]
  1e7a:3cc5  MOV byte ptr ES:[BX],0x0
  1e7a:3cc9  INC word ptr [BP + -0x4]
  1e7a:3ccc  LES BX,[BP + -0x4]
  1e7a:3ccf  CMP byte ptr ES:[BX],0x0
  1e7a:3cd3  JNZ 0x2000:2459 ; -> LAB_1e7a_3cb9
  1e7a:3cd5  LEAVE
  1e7a:3cd6  RETF
;; ==== 1e7a:3cd7 FileSelect  ; FileSelect(char*, char*, char*)
  1e7a:3cd7  ENTER 0x76,0x0
  1e7a:3cdb  PUSH 0x2000
  1e7a:3cde  CALLF 0x1000:18f4 ; -> _bnew_qui
  1e7a:3ce3  POP CX
  1e7a:3ce4  MOV word ptr [BP + -0x2],DX
  1e7a:3ce7  MOV word ptr [BP + -0x4],AX
  1e7a:3cea  OR AX,DX
  1e7a:3cec  JNZ 0x2000:24af ; -> LAB_1e7a_3d0f
  1e7a:3cee  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:3cf3  JZ 0x2000:249c ; -> LAB_1e7a_3cfc
  1e7a:3cf5  MOV DX,DS
  1e7a:3cf7  MOV AX,0x8426
  1e7a:3cfa  JMP 0x2000:24a1 ; -> LAB_1e7a_3d01
  1e7a:3cfc  MOV DX,DS
  1e7a:3cfe  MOV AX,0x843b
  1e7a:3d01  PUSH DX
  1e7a:3d02  PUSH AX
  1e7a:3d03  PUSH CS
  1e7a:3d04  CALL 0x2000:18b3 ; -> Message
  1e7a:3d07  ADD SP,0x4
  1e7a:3d0a  MOV AL,0x0
  1e7a:3d0c  JMP 0x2000:276a ; -> LAB_1e7a_3fca
  1e7a:3d0f  PUSH 0x100
  1e7a:3d12  CALLF 0x1000:18f4 ; -> _bnew_qui
  1e7a:3d17  POP CX
  1e7a:3d18  MOV word ptr [BP + -0x6],DX
  1e7a:3d1b  MOV word ptr [BP + -0x8],AX
  1e7a:3d1e  OR AX,DX
  1e7a:3d20  JNZ 0x2000:24e5 ; -> LAB_1e7a_3d45
  1e7a:3d22  PUSH word ptr [BP + -0x2]
  1e7a:3d25  PUSH word ptr [BP + -0x4]
  1e7a:3d28  CALLF 0x1000:131b ; -> _bdele_qnv
  1e7a:3d2d  ADD SP,0x4
  1e7a:3d30  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:3d35  JZ 0x2000:24de ; -> LAB_1e7a_3d3e
  1e7a:3d37  MOV DX,DS
  1e7a:3d39  MOV AX,0x844f
  1e7a:3d3c  JMP 0x2000:24e3 ; -> LAB_1e7a_3d43
  1e7a:3d3e  MOV DX,DS
  1e7a:3d40  MOV AX,0x8464
  1e7a:3d43  JMP 0x2000:24a1 ; -> LAB_1e7a_3d01
  1e7a:3d45  MOV word ptr [BP + -0x10],0x1
  1e7a:3d4a  MOV word ptr [BP + -0xa],0xffff
  1e7a:3d4f  JMP 0x2000:2504 ; -> LAB_1e7a_3d64
  1e7a:3d51  PUSH 0x30
  1e7a:3d53  PUSH word ptr [BP + 0xc]
  1e7a:3d56  PUSH word ptr [BP + 0xa]
  1e7a:3d59  PUSH DS
  1e7a:3d5a  PUSH -0x7b88
  1e7a:3d5d  PUSH CS
  1e7a:3d5e  CALL 0x2000:1a92 ; -> LineInput2
  1e7a:3d61  ADD SP,0xa
  1e7a:3d64  PUSH SS
  1e7a:3d65  LEA AX,[BP + -0xc]
  1e7a:3d68  PUSH AX
  1e7a:3d69  PUSH 0x100
  1e7a:3d6c  PUSH 0x20
  1e7a:3d6e  PUSH word ptr [BP + -0x6]
  1e7a:3d71  PUSH word ptr [BP + -0x8]
  1e7a:3d74  PUSH word ptr [BP + -0x2]
  1e7a:3d77  PUSH word ptr [BP + -0x4]
  1e7a:3d7a  PUSH 0x1f
  1e7a:3d7c  PUSH word ptr [BP + 0xc]
  1e7a:3d7f  PUSH word ptr [BP + 0xa]
  1e7a:3d82  PUSH CS
  1e7a:3d83  CALL 0x2000:1ef5 ; -> SearchPath
  1e7a:3d86  ADD SP,0x16
  1e7a:3d89  MOV AH,0x0
  1e7a:3d8b  OR AX,AX
  1e7a:3d8d  JZ 0x2000:24f1 ; -> LAB_1e7a_3d51
  1e7a:3d8f  PUSH CS
  1e7a:3d90  CALL 0x2000:055e ; -> ClearIcons
  1e7a:3d93  PUSH word ptr [BP + 0x8]
  1e7a:3d96  PUSH word ptr [BP + 0x6]
  1e7a:3d99  PUSH 0x93
  1e7a:3d9c  PUSH 0x104
  1e7a:3d9f  PUSH 0x32
  1e7a:3da1  PUSH 0x3c
  1e7a:3da3  PUSH CS
  1e7a:3da4  CALL 0x2000:ef82 ; -> FUN_2729_7cf2
  1e7a:3da7  ADD SP,0xc
  1e7a:3daa  PUSH 0x0
  1e7a:3dac  PUSH -0x1
  1e7a:3dae  MOV AL,[0x641d] ; -> WT1
  1e7a:3db1  PUSH AX
  1e7a:3db2  PUSH 0x7a
  1e7a:3db4  PUSH 0xcf
  1e7a:3db7  PUSH DS
  1e7a:3db8  PUSH -0x7b5d
  1e7a:3dbb  CALLF 0x1000:e49d ; -> SOut
  1e7a:3dc0  ADD SP,0xe
  1e7a:3dc3  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:3dc8  JZ 0x2000:2571 ; -> LAB_1e7a_3dd1
  1e7a:3dca  MOV DX,DS
  1e7a:3dcc  MOV AX,0x84af
  1e7a:3dcf  JMP 0x2000:2576 ; -> LAB_1e7a_3dd6
  1e7a:3dd1  MOV DX,DS
  1e7a:3dd3  MOV AX,0x84b6
  1e7a:3dd6  PUSH DX
  1e7a:3dd7  PUSH AX
  1e7a:3dd8  PUSH 0x32
  1e7a:3dda  PUSH 0x56
  1e7a:3ddc  PUSH 0xcf
  1e7a:3ddf  PUSH 0x0
  1e7a:3de1  PUSH CS
  1e7a:3de2  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:3de5  ADD SP,0xc
  1e7a:3de8  MOV AL,[0x63f6] ; -> Language
  1e7a:3deb  MOV AH,0x0
  1e7a:3ded  SHL AX,0x4
  1e7a:3df0  MOV BX,AX
  1e7a:3df2  PUSH word ptr [BX + 0x63f9]
  1e7a:3df6  PUSH word ptr [BX + 0x63f7]
  1e7a:3dfa  PUSH 0x32
  1e7a:3dfc  PUSH 0x81
  1e7a:3dff  PUSH 0xcf
  1e7a:3e02  PUSH 0x1
  1e7a:3e04  PUSH CS
  1e7a:3e05  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:3e08  ADD SP,0xc
  1e7a:3e0b  MOV AL,[0x63f6] ; -> Language
  1e7a:3e0e  MOV AH,0x0
  1e7a:3e10  SHL AX,0x4
  1e7a:3e13  MOV BX,AX
  1e7a:3e15  PUSH word ptr [BX + 0x6405]
  1e7a:3e19  PUSH word ptr [BX + 0x6403]
  1e7a:3e1d  PUSH 0x32
  1e7a:3e1f  PUSH 0x8a
  1e7a:3e22  PUSH 0xcf
  1e7a:3e25  PUSH 0x2
  1e7a:3e27  PUSH CS
  1e7a:3e28  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:3e2b  ADD SP,0xc
  1e7a:3e2e  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:3e33  JZ 0x2000:25dc ; -> LAB_1e7a_3e3c
  1e7a:3e35  MOV DX,DS
  1e7a:3e37  MOV AX,0x84c8
  1e7a:3e3a  JMP 0x2000:25e1 ; -> LAB_1e7a_3e41
  1e7a:3e3c  MOV DX,DS
  1e7a:3e3e  MOV AX,0x84d9
  1e7a:3e41  PUSH DX
  1e7a:3e42  PUSH AX
  1e7a:3e43  PUSH word ptr [BP + -0xc]
  1e7a:3e46  PUSH DS
  1e7a:3e47  PUSH -0x7b3e
  1e7a:3e4a  PUSH SS
  1e7a:3e4b  LEA AX,[BP + -0x76]
  1e7a:3e4e  PUSH AX
  1e7a:3e4f  CALLF 0x1000:4333 ; -> sprintf
  1e7a:3e54  ADD SP,0xe
  1e7a:3e57  PUSH 0xa
  1e7a:3e59  PUSH word ptr [BP + -0x6]
  1e7a:3e5c  PUSH word ptr [BP + -0x8]
  1e7a:3e5f  PUSH word ptr [BP + -0x2]
  1e7a:3e62  PUSH word ptr [BP + -0x4]
  1e7a:3e65  PUSH SS
  1e7a:3e66  LEA AX,[BP + -0x76]
  1e7a:3e69  PUSH AX
  1e7a:3e6a  PUSH SS
  1e7a:3e6b  LEA AX,[BP + -0xa]
  1e7a:3e6e  PUSH AX
  1e7a:3e6f  PUSH 0x0
  1e7a:3e71  PUSH word ptr [BP + -0xc]
  1e7a:3e74  PUSH 0xa
  1e7a:3e76  PUSH 0x20
  1e7a:3e78  PUSH 0x4a
  1e7a:3e7a  PUSH 0x3f
  1e7a:3e7c  PUSH 0x0
  1e7a:3e7e  PUSH CS
  1e7a:3e7f  CALL 0x2000:0123 ; -> CreateLstB
  1e7a:3e82  ADD SP,0x20
  1e7a:3e85  PUSH word ptr [BP + 0xc]
  1e7a:3e88  PUSH word ptr [BP + 0xa]
  1e7a:3e8b  PUSH -0x1
  1e7a:3e8d  PUSH 0x30
  1e7a:3e8f  PUSH 0x3e
  1e7a:3e91  PUSH 0x3f
  1e7a:3e93  PUSH 0x0
  1e7a:3e95  PUSH CS
  1e7a:3e96  CALL 0x2000:04f5 ; -> CreateTxtB
  1e7a:3e99  ADD SP,0xe
  1e7a:3e9c  PUSH word ptr [BP + 0x10]
  1e7a:3e9f  PUSH word ptr [BP + 0xe]
  1e7a:3ea2  PUSH word ptr [BP + 0x10]
  1e7a:3ea5  PUSH word ptr [BP + 0xe]
  1e7a:3ea8  CALLF 0x1000:d695 ; -> SLen
  1e7a:3ead  ADD SP,0x4
  1e7a:3eb0  PUSH AX
  1e7a:3eb1  PUSH 0xc
  1e7a:3eb3  PUSH 0x4a
  1e7a:3eb5  PUSH 0xcf
  1e7a:3eb8  PUSH 0x1
  1e7a:3eba  PUSH CS
  1e7a:3ebb  CALL 0x2000:04f5 ; -> CreateTxtB
  1e7a:3ebe  ADD SP,0xe
  1e7a:3ec1  PUSH 0x0
  1e7a:3ec3  PUSH 0x0
  1e7a:3ec5  PUSH SS
  1e7a:3ec6  LEA AX,[BP + -0x10]
  1e7a:3ec9  PUSH AX
  1e7a:3eca  PUSH CS
  1e7a:3ecb  CALL 0x2000:0b12 ; -> EIcIncom
  1e7a:3ece  ADD SP,0x8
  1e7a:3ed1  MOV word ptr [BP + -0xe],AX
  1e7a:3ed4  CMP word ptr [BP + -0xe],0x1
  1e7a:3ed8  JNZ 0x2000:2690 ; -> LAB_1e7a_3ef0
  1e7a:3eda  LES BX,[BP + 0xe]
  1e7a:3edd  MOV AL,byte ptr ES:[BX]
  1e7a:3ee0  CBW
  1e7a:3ee1  OR AX,AX
  1e7a:3ee3  JNZ 0x2000:2690 ; -> LAB_1e7a_3ef0
  1e7a:3ee5  CMP word ptr [BP + -0xa],-0x1
  1e7a:3ee9  JZ 0x2000:2690 ; -> LAB_1e7a_3ef0
  1e7a:3eeb  MOV word ptr [BP + -0xe],0xa
  1e7a:3ef0  CMP word ptr [BP + -0xe],0xa
  1e7a:3ef4  JNZ 0x2000:26e7 ; -> LAB_1e7a_3f47
  1e7a:3ef6  LES BX,[BP + -0x8]
  1e7a:3ef9  ADD BX,word ptr [BP + -0xa]
  1e7a:3efc  MOV AL,byte ptr ES:[BX]
  1e7a:3eff  CMP AL,byte ptr [0x6426] ; -> CBL
  1e7a:3f03  JNZ 0x2000:26c3 ; -> LAB_1e7a_3f23
  1e7a:3f05  MOV AX,word ptr [BP + -0xa]
  1e7a:3f08  SHL AX,0x5
  1e7a:3f0b  MOV DX,word ptr [BP + -0x4]
  1e7a:3f0e  ADD DX,AX
  1e7a:3f10  PUSH word ptr [BP + -0x2]
  1e7a:3f13  PUSH DX
  1e7a:3f14  PUSH word ptr [BP + 0xc]
  1e7a:3f17  PUSH word ptr [BP + 0xa]
  1e7a:3f1a  PUSH CS
  1e7a:3f1b  CALL 0x2000:2184 ; -> FSChangePath
  1e7a:3f1e  ADD SP,0x8
  1e7a:3f21  JMP 0x2000:26e7 ; -> LAB_1e7a_3f47
  1e7a:3f23  PUSH 0xc
  1e7a:3f25  PUSH word ptr [BP + 0x10]
  1e7a:3f28  PUSH word ptr [BP + 0xe]
  1e7a:3f2b  MOV AX,word ptr [BP + -0xa]
  1e7a:3f2e  SHL AX,0x5
  1e7a:3f31  MOV DX,word ptr [BP + -0x4]
  1e7a:3f34  ADD DX,AX
  1e7a:3f36  PUSH word ptr [BP + -0x2]
  1e7a:3f39  PUSH DX
  1e7a:3f3a  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:3f3f  ADD SP,0xa
  1e7a:3f42  MOV word ptr [BP + -0xe],0x1
  1e7a:3f47  CMP word ptr [BP + -0xe],-0x4
  1e7a:3f4b  JNZ 0x2000:26f2 ; -> LAB_1e7a_3f52
  1e7a:3f4d  MOV word ptr [BP + -0xe],0x0
  1e7a:3f52  CMP word ptr [BP + -0xe],0x0
  1e7a:3f56  JL 0x2000:2715 ; -> LAB_1e7a_3f75
  1e7a:3f58  PUSH 0x0
  1e7a:3f5a  PUSH 0x2
  1e7a:3f5c  PUSH 0x0
  1e7a:3f5e  PUSH 0x1
  1e7a:3f60  MOV AX,word ptr [BP + -0xe]
  1e7a:3f63  CWD
  1e7a:3f64  PUSH DX
  1e7a:3f65  PUSH AX
  1e7a:3f66  CALLF 0x1000:d326 ; -> Inside
  1e7a:3f6b  ADD SP,0xc
  1e7a:3f6e  OR AL,AL
  1e7a:3f70  JNZ 0x2000:2715 ; -> LAB_1e7a_3f75
  1e7a:3f72  JMP 0x2000:24ea ; -> LAB_1e7a_3d4a
  1e7a:3f75  CMP word ptr [BP + -0xe],0x1
  1e7a:3f79  JNZ 0x2000:273d ; -> LAB_1e7a_3f9d
  1e7a:3f7b  LES BX,[BP + 0xe]
  1e7a:3f7e  CMP byte ptr ES:[BX],0x0
  1e7a:3f82  JZ 0x2000:273d ; -> LAB_1e7a_3f9d
  1e7a:3f84  PUSH word ptr [BP + 0xc]
  1e7a:3f87  PUSH word ptr [BP + 0xa]
  1e7a:3f8a  PUSH word ptr [BP + 0x10]
  1e7a:3f8d  PUSH word ptr [BP + 0xe]
  1e7a:3f90  PUSH CS
  1e7a:3f91  CALL 0x2000:227a ; -> AddPath
  1e7a:3f94  ADD SP,0x8
  1e7a:3f97  MOV byte ptr [BP + -0x11],0x1
  1e7a:3f9b  JMP 0x2000:2748 ; -> LAB_1e7a_3fa8
  1e7a:3f9d  LES BX,[BP + 0xe]
  1e7a:3fa0  MOV byte ptr ES:[BX],0x0
  1e7a:3fa4  MOV byte ptr [BP + -0x11],0x0
  1e7a:3fa8  PUSH word ptr [BP + -0x2]
  1e7a:3fab  PUSH word ptr [BP + -0x4]
  1e7a:3fae  CALLF 0x1000:131b ; -> _bdele_qnv
  1e7a:3fb3  ADD SP,0x4
  1e7a:3fb6  PUSH word ptr [BP + -0x6]
  1e7a:3fb9  PUSH word ptr [BP + -0x8]
  1e7a:3fbc  CALLF 0x1000:131b ; -> _bdele_qnv
  1e7a:3fc1  ADD SP,0x4
  1e7a:3fc4  MOV AL,byte ptr [BP + -0x11]
  1e7a:3fc7  JMP 0x2000:24ac ; -> LAB_1e7a_3d0c
  1e7a:3fca  LEAVE
  1e7a:3fcb  RETF
;; ==== 1e7a:3fcc FileSelect2  ; FileSelect2(char*, char*, char*, char*, int, int*)
  1e7a:3fcc  ENTER 0x78,0x0
  1e7a:3fd0  PUSH 0x2000
  1e7a:3fd3  CALLF 0x1000:18f4 ; -> _bnew_qui
  1e7a:3fd8  POP CX
  1e7a:3fd9  MOV word ptr [BP + -0x2],DX
  1e7a:3fdc  MOV word ptr [BP + -0x4],AX
  1e7a:3fdf  OR AX,DX
  1e7a:3fe1  JNZ 0x2000:27a4 ; -> LAB_1e7a_4004
  1e7a:3fe3  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:3fe8  JZ 0x2000:2791 ; -> LAB_1e7a_3ff1
  1e7a:3fea  MOV DX,DS
  1e7a:3fec  MOV AX,0x84e5
  1e7a:3fef  JMP 0x2000:2796 ; -> LAB_1e7a_3ff6
  1e7a:3ff1  MOV DX,DS
  1e7a:3ff3  MOV AX,0x84fa
  1e7a:3ff6  PUSH DX
  1e7a:3ff7  PUSH AX
  1e7a:3ff8  PUSH CS
  1e7a:3ff9  CALL 0x2000:18b3 ; -> Message
  1e7a:3ffc  ADD SP,0x4
  1e7a:3fff  MOV AL,0x0
  1e7a:4001  JMP 0x2000:2ae4 ; -> LAB_1e7a_4344
  1e7a:4004  PUSH 0x100
  1e7a:4007  CALLF 0x1000:18f4 ; -> _bnew_qui
  1e7a:400c  POP CX
  1e7a:400d  MOV word ptr [BP + -0x6],DX
  1e7a:4010  MOV word ptr [BP + -0x8],AX
  1e7a:4013  OR AX,DX
  1e7a:4015  JNZ 0x2000:27da ; -> LAB_1e7a_403a
  1e7a:4017  PUSH word ptr [BP + -0x2]
  1e7a:401a  PUSH word ptr [BP + -0x4]
  1e7a:401d  CALLF 0x1000:131b ; -> _bdele_qnv
  1e7a:4022  ADD SP,0x4
  1e7a:4025  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:402a  JZ 0x2000:27d3 ; -> LAB_1e7a_4033
  1e7a:402c  MOV DX,DS
  1e7a:402e  MOV AX,0x850e
  1e7a:4031  JMP 0x2000:27d8 ; -> LAB_1e7a_4038
  1e7a:4033  MOV DX,DS
  1e7a:4035  MOV AX,0x8523
  1e7a:4038  JMP 0x2000:2796 ; -> LAB_1e7a_3ff6
  1e7a:403a  LES BX,[BP + 0x18]
  1e7a:403d  MOV AX,word ptr ES:[BX]
  1e7a:4040  MOV word ptr [BP + -0xe],AX
  1e7a:4043  MOV word ptr [BP + -0x12],0x1
  1e7a:4048  MOV word ptr [BP + -0xa],0xffff
  1e7a:404d  JMP 0x2000:2802 ; -> LAB_1e7a_4062
  1e7a:404f  PUSH 0x30
  1e7a:4051  PUSH word ptr [BP + 0xc]
  1e7a:4054  PUSH word ptr [BP + 0xa]
  1e7a:4057  PUSH DS
  1e7a:4058  PUSH -0x7ac9
  1e7a:405b  PUSH CS
  1e7a:405c  CALL 0x2000:1a92 ; -> LineInput2
  1e7a:405f  ADD SP,0xa
  1e7a:4062  PUSH SS
  1e7a:4063  LEA AX,[BP + -0xc]
  1e7a:4066  PUSH AX
  1e7a:4067  PUSH 0x100
  1e7a:406a  PUSH 0x20
  1e7a:406c  PUSH word ptr [BP + -0x6]
  1e7a:406f  PUSH word ptr [BP + -0x8]
  1e7a:4072  PUSH word ptr [BP + -0x2]
  1e7a:4075  PUSH word ptr [BP + -0x4]
  1e7a:4078  PUSH 0x1f
  1e7a:407a  PUSH word ptr [BP + 0xc]
  1e7a:407d  PUSH word ptr [BP + 0xa]
  1e7a:4080  PUSH CS
  1e7a:4081  CALL 0x2000:1ef5 ; -> SearchPath
  1e7a:4084  ADD SP,0x16
  1e7a:4087  MOV AH,0x0
  1e7a:4089  OR AX,AX
  1e7a:408b  JZ 0x2000:27ef ; -> LAB_1e7a_404f
  1e7a:408d  PUSH CS
  1e7a:408e  CALL 0x2000:055e ; -> ClearIcons
  1e7a:4091  PUSH word ptr [BP + 0x8]
  1e7a:4094  PUSH word ptr [BP + 0x6]
  1e7a:4097  PUSH 0x9e
  1e7a:409a  PUSH 0x104
  1e7a:409d  PUSH 0x1e
  1e7a:409f  PUSH 0x3c
  1e7a:40a1  PUSH CS
  1e7a:40a2  CALL 0x2000:ef82 ; -> FUN_2729_7cf2
  1e7a:40a5  ADD SP,0xc
  1e7a:40a8  PUSH 0x0
  1e7a:40aa  PUSH -0x1
  1e7a:40ac  MOV AL,[0x641d] ; -> WT1
  1e7a:40af  PUSH AX
  1e7a:40b0  PUSH 0x66
  1e7a:40b2  PUSH 0xcf
  1e7a:40b5  PUSH DS
  1e7a:40b6  PUSH -0x7a9e
  1e7a:40b9  CALLF 0x1000:e49d ; -> SOut
  1e7a:40be  ADD SP,0xe
  1e7a:40c1  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:40c6  JZ 0x2000:286f ; -> LAB_1e7a_40cf
  1e7a:40c8  MOV DX,DS
  1e7a:40ca  MOV AX,0x856e
  1e7a:40cd  JMP 0x2000:2874 ; -> LAB_1e7a_40d4
  1e7a:40cf  MOV DX,DS
  1e7a:40d1  MOV AX,0x8575
  1e7a:40d4  PUSH DX
  1e7a:40d5  PUSH AX
  1e7a:40d6  PUSH 0x32
  1e7a:40d8  PUSH 0x42
  1e7a:40da  PUSH 0xcf
  1e7a:40dd  PUSH 0x0
  1e7a:40df  PUSH CS
  1e7a:40e0  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:40e3  ADD SP,0xc
  1e7a:40e6  MOV AL,[0x63f6] ; -> Language
  1e7a:40e9  MOV AH,0x0
  1e7a:40eb  SHL AX,0x4
  1e7a:40ee  MOV BX,AX
  1e7a:40f0  PUSH word ptr [BX + 0x63f9]
  1e7a:40f4  PUSH word ptr [BX + 0x63f7]
  1e7a:40f8  PUSH 0x32
  1e7a:40fa  PUSH 0x6d
  1e7a:40fc  PUSH 0xcf
  1e7a:40ff  PUSH 0x1
  1e7a:4101  PUSH CS
  1e7a:4102  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:4105  ADD SP,0xc
  1e7a:4108  MOV AL,[0x63f6] ; -> Language
  1e7a:410b  MOV AH,0x0
  1e7a:410d  SHL AX,0x4
  1e7a:4110  MOV BX,AX
  1e7a:4112  PUSH word ptr [BX + 0x6405]
  1e7a:4116  PUSH word ptr [BX + 0x6403]
  1e7a:411a  PUSH 0x32
  1e7a:411c  PUSH 0x76
  1e7a:411e  PUSH 0xcf
  1e7a:4121  PUSH 0x2
  1e7a:4123  PUSH CS
  1e7a:4124  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:4127  ADD SP,0xc
  1e7a:412a  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:412f  JZ 0x2000:28d8 ; -> LAB_1e7a_4138
  1e7a:4131  MOV DX,DS
  1e7a:4133  MOV AX,0x8587
  1e7a:4136  JMP 0x2000:28dd ; -> LAB_1e7a_413d
  1e7a:4138  MOV DX,DS
  1e7a:413a  MOV AX,0x8598
  1e7a:413d  PUSH DX
  1e7a:413e  PUSH AX
  1e7a:413f  PUSH word ptr [BP + -0xc]
  1e7a:4142  PUSH DS
  1e7a:4143  PUSH -0x7a7f
  1e7a:4146  PUSH SS
  1e7a:4147  LEA AX,[BP + -0x78]
  1e7a:414a  PUSH AX
  1e7a:414b  CALLF 0x1000:4333 ; -> sprintf
  1e7a:4150  ADD SP,0xe
  1e7a:4153  PUSH 0x14
  1e7a:4155  PUSH word ptr [BP + -0x6]
  1e7a:4158  PUSH word ptr [BP + -0x8]
  1e7a:415b  PUSH word ptr [BP + -0x2]
  1e7a:415e  PUSH word ptr [BP + -0x4]
  1e7a:4161  PUSH SS
  1e7a:4162  LEA AX,[BP + -0x78]
  1e7a:4165  PUSH AX
  1e7a:4166  PUSH SS
  1e7a:4167  LEA AX,[BP + -0xa]
  1e7a:416a  PUSH AX
  1e7a:416b  PUSH 0x0
  1e7a:416d  PUSH word ptr [BP + -0xc]
  1e7a:4170  PUSH 0xa
  1e7a:4172  PUSH 0x20
  1e7a:4174  PUSH 0x36
  1e7a:4176  PUSH 0x3f
  1e7a:4178  PUSH 0x0
  1e7a:417a  PUSH CS
  1e7a:417b  CALL 0x2000:0123 ; -> CreateLstB
  1e7a:417e  ADD SP,0x20
  1e7a:4181  PUSH 0x15
  1e7a:4183  PUSH 0x0
  1e7a:4185  PUSH 0x0
  1e7a:4187  PUSH word ptr [BP + 0x14]
  1e7a:418a  PUSH word ptr [BP + 0x12]
  1e7a:418d  CMP byte ptr [0x63f6],0x0 ; -> Language
  1e7a:4192  JZ 0x2000:293b ; -> LAB_1e7a_419b
  1e7a:4194  MOV DX,DS
  1e7a:4196  MOV AX,0x85a4
  1e7a:4199  JMP 0x2000:2940 ; -> LAB_1e7a_41a0
  1e7a:419b  MOV DX,DS
  1e7a:419d  MOV AX,0x85b0
  1e7a:41a0  PUSH DX
  1e7a:41a1  PUSH AX
  1e7a:41a2  PUSH SS
  1e7a:41a3  LEA AX,[BP + -0xe]
  1e7a:41a6  PUSH AX
  1e7a:41a7  PUSH 0x0
  1e7a:41a9  PUSH word ptr [BP + 0x16]
  1e7a:41ac  PUSH 0x3
  1e7a:41ae  PUSH 0x2d
  1e7a:41b0  PUSH 0x7f
  1e7a:41b2  PUSH 0x3f
  1e7a:41b4  PUSH 0x1
  1e7a:41b6  PUSH CS
  1e7a:41b7  CALL 0x2000:0123 ; -> CreateLstB
  1e7a:41ba  ADD SP,0x20
  1e7a:41bd  PUSH word ptr [BP + 0xc]
  1e7a:41c0  PUSH word ptr [BP + 0xa]
  1e7a:41c3  PUSH -0x1
  1e7a:41c5  PUSH 0x30
  1e7a:41c7  PUSH 0x2a
  1e7a:41c9  PUSH 0x3f
  1e7a:41cb  PUSH 0x0
  1e7a:41cd  PUSH CS
  1e7a:41ce  CALL 0x2000:04f5 ; -> CreateTxtB
  1e7a:41d1  ADD SP,0xe
  1e7a:41d4  PUSH word ptr [BP + 0x10]
  1e7a:41d7  PUSH word ptr [BP + 0xe]
  1e7a:41da  PUSH word ptr [BP + 0x10]
  1e7a:41dd  PUSH word ptr [BP + 0xe]
  1e7a:41e0  CALLF 0x1000:d695 ; -> SLen
  1e7a:41e5  ADD SP,0x4
  1e7a:41e8  PUSH AX
  1e7a:41e9  PUSH 0xc
  1e7a:41eb  PUSH 0x36
  1e7a:41ed  PUSH 0xcf
  1e7a:41f0  PUSH 0x1
  1e7a:41f2  PUSH CS
  1e7a:41f3  CALL 0x2000:04f5 ; -> CreateTxtB
  1e7a:41f6  ADD SP,0xe
  1e7a:41f9  PUSH 0x0
  1e7a:41fb  PUSH 0x0
  1e7a:41fd  PUSH SS
  1e7a:41fe  LEA AX,[BP + -0x12]
  1e7a:4201  PUSH AX
  1e7a:4202  PUSH CS
  1e7a:4203  CALL 0x2000:0b12 ; -> EIcIncom
  1e7a:4206  ADD SP,0x8
  1e7a:4209  MOV word ptr [BP + -0x10],AX
  1e7a:420c  CMP word ptr [BP + -0x10],-0x1
  1e7a:4210  JNZ 0x2000:29b7 ; -> LAB_1e7a_4217
  1e7a:4212  MOV word ptr [BP + -0x10],0x2
  1e7a:4217  CMP word ptr [BP + -0x10],0x1
  1e7a:421b  JNZ 0x2000:29d3 ; -> LAB_1e7a_4233
  1e7a:421d  LES BX,[BP + 0xe]
  1e7a:4220  MOV AL,byte ptr ES:[BX]
  1e7a:4223  CBW
  1e7a:4224  OR AX,AX
  1e7a:4226  JNZ 0x2000:29d3 ; -> LAB_1e7a_4233
  1e7a:4228  CMP word ptr [BP + -0xa],-0x1
  1e7a:422c  JZ 0x2000:29d3 ; -> LAB_1e7a_4233
  1e7a:422e  MOV word ptr [BP + -0x10],0x14
  1e7a:4233  CMP word ptr [BP + -0x10],0x14
  1e7a:4237  JNZ 0x2000:2a2a ; -> LAB_1e7a_428a
  1e7a:4239  LES BX,[BP + -0x8]
  1e7a:423c  ADD BX,word ptr [BP + -0xa]
  1e7a:423f  MOV AL,byte ptr ES:[BX]
  1e7a:4242  CMP AL,byte ptr [0x6426] ; -> CBL
  1e7a:4246  JNZ 0x2000:2a06 ; -> LAB_1e7a_4266
  1e7a:4248  MOV AX,word ptr [BP + -0xa]
  1e7a:424b  SHL AX,0x5
  1e7a:424e  MOV DX,word ptr [BP + -0x4]
  1e7a:4251  ADD DX,AX
  1e7a:4253  PUSH word ptr [BP + -0x2]
  1e7a:4256  PUSH DX
  1e7a:4257  PUSH word ptr [BP + 0xc]
  1e7a:425a  PUSH word ptr [BP + 0xa]
  1e7a:425d  PUSH CS
  1e7a:425e  CALL 0x2000:2184 ; -> FSChangePath
  1e7a:4261  ADD SP,0x8
  1e7a:4264  JMP 0x2000:2a2a ; -> LAB_1e7a_428a
  1e7a:4266  PUSH 0xc
  1e7a:4268  PUSH word ptr [BP + 0x10]
  1e7a:426b  PUSH word ptr [BP + 0xe]
  1e7a:426e  MOV AX,word ptr [BP + -0xa]
  1e7a:4271  SHL AX,0x5
  1e7a:4274  MOV DX,word ptr [BP + -0x4]
  1e7a:4277  ADD DX,AX
  1e7a:4279  PUSH word ptr [BP + -0x2]
  1e7a:427c  PUSH DX
  1e7a:427d  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:4282  ADD SP,0xa
  1e7a:4285  MOV word ptr [BP + -0x10],0x1
  1e7a:428a  CMP word ptr [BP + -0x10],0x15
  1e7a:428e  JNZ 0x2000:2a70 ; -> LAB_1e7a_42d0
  1e7a:4290  LES BX,[BP + 0x18]
  1e7a:4293  MOV AX,word ptr [BP + -0xe]
  1e7a:4296  MOV word ptr ES:[BX],AX
  1e7a:4299  MOV byte ptr [BP + -0x78],0x2e
  1e7a:429d  PUSH 0x3
  1e7a:429f  PUSH SS
  1e7a:42a0  LEA AX,[BP + -0x77]
  1e7a:42a3  PUSH AX
  1e7a:42a4  LES BX,[BP + 0x18]
  1e7a:42a7  MOV AX,word ptr ES:[BX]
  1e7a:42aa  IMUL AX,AX,0x2d
  1e7a:42ad  MOV DX,word ptr [BP + 0x12]
  1e7a:42b0  ADD DX,AX
  1e7a:42b2  PUSH word ptr [BP + 0x14]
  1e7a:42b5  PUSH DX
  1e7a:42b6  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:42bb  ADD SP,0xa
  1e7a:42be  PUSH SS
  1e7a:42bf  LEA AX,[BP + -0x78]
  1e7a:42c2  PUSH AX
  1e7a:42c3  PUSH word ptr [BP + 0xc]
  1e7a:42c6  PUSH word ptr [BP + 0xa]
  1e7a:42c9  PUSH CS
  1e7a:42ca  CALL 0x2000:2317 ; -> EnforceExtension
  1e7a:42cd  ADD SP,0x8
  1e7a:42d0  PUSH 0x0
  1e7a:42d2  PUSH 0x2
  1e7a:42d4  PUSH 0x0
  1e7a:42d6  PUSH 0x1
  1e7a:42d8  MOV AX,word ptr [BP + -0x10]
  1e7a:42db  CWD
  1e7a:42dc  PUSH DX
  1e7a:42dd  PUSH AX
  1e7a:42de  CALLF 0x1000:d326 ; -> Inside
  1e7a:42e3  ADD SP,0xc
  1e7a:42e6  MOV AH,0x0
  1e7a:42e8  OR AX,AX
  1e7a:42ea  JNZ 0x2000:2a8f ; -> LAB_1e7a_42ef
  1e7a:42ec  JMP 0x2000:27e8 ; -> LAB_1e7a_4048
  1e7a:42ef  CMP word ptr [BP + -0x10],0x1
  1e7a:42f3  JNZ 0x2000:2ab7 ; -> LAB_1e7a_4317
  1e7a:42f5  LES BX,[BP + 0xe]
  1e7a:42f8  CMP byte ptr ES:[BX],0x0
  1e7a:42fc  JZ 0x2000:2ab7 ; -> LAB_1e7a_4317
  1e7a:42fe  PUSH word ptr [BP + 0xc]
  1e7a:4301  PUSH word ptr [BP + 0xa]
  1e7a:4304  PUSH word ptr [BP + 0x10]
  1e7a:4307  PUSH word ptr [BP + 0xe]
  1e7a:430a  PUSH CS
  1e7a:430b  CALL 0x2000:227a ; -> AddPath
  1e7a:430e  ADD SP,0x8
  1e7a:4311  MOV byte ptr [BP + -0x13],0x1
  1e7a:4315  JMP 0x2000:2ac2 ; -> LAB_1e7a_4322
  1e7a:4317  LES BX,[BP + 0xe]
  1e7a:431a  MOV byte ptr ES:[BX],0x0
  1e7a:431e  MOV byte ptr [BP + -0x13],0x0
  1e7a:4322  PUSH word ptr [BP + -0x2]
  1e7a:4325  PUSH word ptr [BP + -0x4]
  1e7a:4328  CALLF 0x1000:131b ; -> _bdele_qnv
  1e7a:432d  ADD SP,0x4
  1e7a:4330  PUSH word ptr [BP + -0x6]
  1e7a:4333  PUSH word ptr [BP + -0x8]
  1e7a:4336  CALLF 0x1000:131b ; -> _bdele_qnv
  1e7a:433b  ADD SP,0x4
  1e7a:433e  MOV AL,byte ptr [BP + -0x13]
  1e7a:4341  JMP 0x2000:27a1 ; -> LAB_1e7a_4001
  1e7a:4344  LEAVE
  1e7a:4345  RETF
;; ==== 1e7a:4346 GetPath  ; GetPath(char*)
  1e7a:4346  ENTER 0x11a,0x0
  1e7a:434a  MOV byte ptr [BP + -0x19],0x19
  1e7a:434e  PUSH SS
  1e7a:434f  LEA AX,[BP + -0x1a]
  1e7a:4352  PUSH AX
  1e7a:4353  PUSH SS
  1e7a:4354  LEA AX,[BP + -0x1a]
  1e7a:4357  PUSH AX
  1e7a:4358  CALLF 0x1000:2c5a ; -> intdos
  1e7a:435d  ADD SP,0x8
  1e7a:4360  MOV AL,byte ptr [BP + -0x1a]
  1e7a:4363  MOV byte ptr [BP + -0x9],AL
  1e7a:4366  MOV byte ptr [BP + -0x19],0x47
  1e7a:436a  MOV AL,byte ptr [BP + -0x9]
  1e7a:436d  INC AL
  1e7a:436f  MOV byte ptr [BP + -0x14],AL
  1e7a:4372  MOV word ptr [BP + -0x2],SS
  1e7a:4375  LEA AX,[BP + 0xfee6]
  1e7a:4379  MOV word ptr [BP + -0x12],AX
  1e7a:437c  PUSH SS
  1e7a:437d  LEA AX,[BP + -0x8]
  1e7a:4380  PUSH AX
  1e7a:4381  PUSH SS
  1e7a:4382  LEA AX,[BP + -0x1a]
  1e7a:4385  PUSH AX
  1e7a:4386  PUSH SS
  1e7a:4387  LEA AX,[BP + -0x1a]
  1e7a:438a  PUSH AX
  1e7a:438b  CALLF 0x1000:2c88 ; -> intdosx
  1e7a:4390  ADD SP,0xc
  1e7a:4393  CMP word ptr [BP + -0xe],0x0
  1e7a:4397  JZ 0x2000:2b42 ; -> LAB_1e7a_43a2
  1e7a:4399  LES BX,[BP + 0x6]
  1e7a:439c  MOV byte ptr ES:[BX],0x0
  1e7a:43a0  JMP 0x2000:2b87 ; -> LAB_1e7a_43e7
  1e7a:43a2  CMP byte ptr [BP + 0xfee6],0x0
  1e7a:43a7  JZ 0x2000:2b6c ; -> LAB_1e7a_43cc
  1e7a:43a9  PUSH SS
  1e7a:43aa  LEA AX,[BP + 0xfee6]
  1e7a:43ae  PUSH AX
  1e7a:43af  MOV AL,byte ptr [BP + -0x9]
  1e7a:43b2  MOV AH,0x0
  1e7a:43b4  ADD AX,0x41
  1e7a:43b7  PUSH AX
  1e7a:43b8  PUSH DS
  1e7a:43b9  PUSH -0x7a44
  1e7a:43bc  PUSH word ptr [BP + 0x8]
  1e7a:43bf  PUSH word ptr [BP + 0x6]
  1e7a:43c2  CALLF 0x1000:4333 ; -> sprintf
  1e7a:43c7  ADD SP,0xe
  1e7a:43ca  JMP 0x2000:2b87 ; -> LAB_1e7a_43e7
  1e7a:43cc  MOV AL,byte ptr [BP + -0x9]
  1e7a:43cf  MOV AH,0x0
  1e7a:43d1  ADD AX,0x41
  1e7a:43d4  PUSH AX
  1e7a:43d5  PUSH DS
  1e7a:43d6  PUSH -0x7a3d
  1e7a:43d9  PUSH word ptr [BP + 0x8]
  1e7a:43dc  PUSH word ptr [BP + 0x6]
  1e7a:43df  CALLF 0x1000:4333 ; -> sprintf
  1e7a:43e4  ADD SP,0xa
  1e7a:43e7  LEAVE
  1e7a:43e8  RETF
;; ==== 1e7a:43e9 Decode  ; Decode(int&)
  1e7a:43e9  PUSH BP
  1e7a:43ea  MOV BP,SP
  1e7a:43ec  LES BX,[BP + 0x6]
  1e7a:43ef  CMP word ptr ES:[BX],-0x1
  1e7a:43f3  JZ 0x2000:2bad ; -> LAB_1e7a_440d
  1e7a:43f5  LES BX,[BP + 0x6]
  1e7a:43f8  SUB word ptr ES:[BX],0x6f
  1e7a:43fc  LES BX,[BP + 0x6]
  1e7a:43ff  CMP word ptr ES:[BX],0x0
  1e7a:4403  JGE 0x2000:2bad ; -> LAB_1e7a_440d
  1e7a:4405  LES BX,[BP + 0x6]
  1e7a:4408  ADD word ptr ES:[BX],0xff
  1e7a:440d  POP BP
  1e7a:440e  RETF
;; ==== 1e7a:440f SearchFile  ; SearchFile(FILE*, char*)
  1e7a:440f  ENTER 0xc,0x0
  1e7a:4413  MOV word ptr [BP + -0xa],0x0
  1e7a:4418  MOV byte ptr [BP + -0xb],0x0
  1e7a:441c  PUSH word ptr [BP + 0xc]
  1e7a:441f  PUSH word ptr [BP + 0xa]
  1e7a:4422  CALLF 0x1000:d695 ; -> SLen
  1e7a:4427  ADD SP,0x4
  1e7a:442a  MOV word ptr [BP + -0x6],AX
  1e7a:442d  XOR AX,AX
  1e7a:442f  MOV word ptr [BP + -0x8],AX
  1e7a:4432  MOV word ptr [BP + -0x4],AX
  1e7a:4435  PUSH word ptr [BP + 0x8]
  1e7a:4438  PUSH word ptr [BP + 0x6]
  1e7a:443b  CALLF 0x1000:3965 ; -> fgetc
  1e7a:4440  ADD SP,0x4
  1e7a:4443  MOV word ptr [BP + -0x2],AX
  1e7a:4446  PUSH SS
  1e7a:4447  LEA AX,[BP + -0x2]
  1e7a:444a  PUSH AX
  1e7a:444b  PUSH CS
  1e7a:444c  CALL 0x2000:2b89 ; -> Decode
  1e7a:444f  ADD SP,0x4
  1e7a:4452  CMP word ptr [BP + -0x2],-0x1
  1e7a:4456  JNZ 0x2000:2c30 ; -> LAB_1e7a_4490
  1e7a:4458  PUSH word ptr [BP + 0x8]
  1e7a:445b  PUSH word ptr [BP + 0x6]
  1e7a:445e  CALLF 0x1000:41b4 ; -> rewind
  1e7a:4463  ADD SP,0x4
  1e7a:4466  PUSH word ptr [BP + 0x8]
  1e7a:4469  PUSH word ptr [BP + 0x6]
  1e7a:446c  CALLF 0x1000:3965 ; -> fgetc
  1e7a:4471  ADD SP,0x4
  1e7a:4474  MOV word ptr [BP + -0x2],AX
  1e7a:4477  PUSH SS
  1e7a:4478  LEA AX,[BP + -0x2]
  1e7a:447b  PUSH AX
  1e7a:447c  PUSH CS
  1e7a:447d  CALL 0x2000:2b89 ; -> Decode
  1e7a:4480  ADD SP,0x4
  1e7a:4483  INC word ptr [BP + -0xa]
  1e7a:4486  CMP word ptr [BP + -0xa],0x2
  1e7a:448a  JL 0x2000:2c30 ; -> LAB_1e7a_4490
  1e7a:448c  MOV byte ptr [BP + -0xb],0x2
  1e7a:4490  LES BX,[BP + 0xa]
  1e7a:4493  ADD BX,word ptr [BP + -0x8]
  1e7a:4496  MOV AL,byte ptr ES:[BX]
  1e7a:4499  CBW
  1e7a:449a  CMP AX,word ptr [BP + -0x2]
  1e7a:449d  JNZ 0x2000:2c53 ; -> LAB_1e7a_44b3
  1e7a:449f  INC word ptr [BP + -0x4]
  1e7a:44a2  INC word ptr [BP + -0x8]
  1e7a:44a5  MOV AX,word ptr [BP + -0x4]
  1e7a:44a8  CMP AX,word ptr [BP + -0x6]
  1e7a:44ab  JNZ 0x2000:2c51 ; -> LAB_1e7a_44b1
  1e7a:44ad  MOV byte ptr [BP + -0xb],0x1
  1e7a:44b1  JMP 0x2000:2c5b ; -> LAB_1e7a_44bb
  1e7a:44b3  XOR AX,AX
  1e7a:44b5  MOV word ptr [BP + -0x8],AX
  1e7a:44b8  MOV word ptr [BP + -0x4],AX
  1e7a:44bb  MOV AL,byte ptr [BP + -0xb]
  1e7a:44be  MOV AH,0x0
  1e7a:44c0  OR AX,AX
  1e7a:44c2  JNZ 0x2000:2c67 ; -> LAB_1e7a_44c7
  1e7a:44c4  JMP 0x2000:2bd5 ; -> LAB_1e7a_4435
  1e7a:44c7  CMP byte ptr [BP + -0xb],0x1
  1e7a:44cb  JNZ 0x2000:2cbb ; -> LAB_1e7a_451b
  1e7a:44cd  PUSH word ptr [BP + 0x8]
  1e7a:44d0  PUSH word ptr [BP + 0x6]
  1e7a:44d3  CALLF 0x1000:3965 ; -> fgetc
  1e7a:44d8  ADD SP,0x4
  1e7a:44db  MOV word ptr [BP + -0x2],AX
  1e7a:44de  CMP word ptr [BP + -0x2],-0x1
  1e7a:44e2  JNZ 0x2000:2c92 ; -> LAB_1e7a_44f2
  1e7a:44e4  PUSH word ptr [BP + 0x8]
  1e7a:44e7  PUSH word ptr [BP + 0x6]
  1e7a:44ea  CALLF 0x1000:41b4 ; -> rewind
  1e7a:44ef  ADD SP,0x4
  1e7a:44f2  PUSH word ptr [BP + 0x8]
  1e7a:44f5  PUSH word ptr [BP + 0x6]
  1e7a:44f8  CALLF 0x1000:3965 ; -> fgetc
  1e7a:44fd  ADD SP,0x4
  1e7a:4500  MOV word ptr [BP + -0x2],AX
  1e7a:4503  CMP word ptr [BP + -0x2],-0x1
  1e7a:4507  JNZ 0x2000:2cb7 ; -> LAB_1e7a_4517
  1e7a:4509  PUSH word ptr [BP + 0x8]
  1e7a:450c  PUSH word ptr [BP + 0x6]
  1e7a:450f  CALLF 0x1000:41b4 ; -> rewind
  1e7a:4514  ADD SP,0x4
  1e7a:4517  MOV AL,0x1
  1e7a:4519  JMP 0x2000:2cbf ; -> LAB_1e7a_451f
  1e7a:451b  MOV AL,0x0
  1e7a:451d  JMP 0x2000:2cb9 ; -> LAB_1e7a_4519
  1e7a:451f  LEAVE
  1e7a:4520  RETF
;; ==== 1e7a:4521 NewHLink  ; NewHLink(HLINK*)
  1e7a:4521  ENTER 0x4,0x0
  1e7a:4525  PUSH 0x0
  1e7a:4527  PUSH 0x27
  1e7a:4529  PUSH SS
  1e7a:452a  LEA AX,[BP + -0x4]
  1e7a:452d  PUSH AX
  1e7a:452e  CALLF 0x1000:d832 ; -> DOSAllocmem
  1e7a:4533  ADD SP,0x8
  1e7a:4536  MOV AH,0x0
  1e7a:4538  OR AX,AX
  1e7a:453a  JNZ 0x2000:2ce2 ; -> LAB_1e7a_4542
  1e7a:453c  XOR DX,DX
  1e7a:453e  XOR AX,AX
  1e7a:4540  JMP 0x2000:2cfb ; -> LAB_1e7a_455b
  1e7a:4542  LES BX,[BP + -0x4]
  1e7a:4545  MOV AX,word ptr [BP + 0x8]
  1e7a:4548  MOV DX,word ptr [BP + 0x6]
  1e7a:454b  MOV word ptr ES:[BX + 0x25],AX
  1e7a:454f  MOV word ptr ES:[BX + 0x23],DX
  1e7a:4553  MOV DX,word ptr [BP + -0x2]
  1e7a:4556  MOV AX,word ptr [BP + -0x4]
  1e7a:4559  JMP 0x2000:2ce0 ; -> LAB_1e7a_4540
  1e7a:455b  LEAVE
  1e7a:455c  RETF
;; ==== 1e7a:455d ClearHLinks  ; ClearHLinks(HLINK*)
  1e7a:455d  ENTER 0x4,0x0
  1e7a:4561  JMP 0x2000:2d2d ; -> LAB_1e7a_458d
  1e7a:4563  LES BX,[BP + 0x6]
  1e7a:4566  MOV AX,word ptr ES:[BX + 0x25]
  1e7a:456a  MOV DX,word ptr ES:[BX + 0x23]
  1e7a:456e  MOV word ptr [BP + -0x2],AX
  1e7a:4571  MOV word ptr [BP + -0x4],DX
  1e7a:4574  PUSH SS
  1e7a:4575  LEA AX,[BP + 0x6]
  1e7a:4578  PUSH AX
  1e7a:4579  CALLF 0x1000:d87d ; -> DOSFreemem
  1e7a:457e  ADD SP,0x4
  1e7a:4581  MOV AX,word ptr [BP + -0x2]
  1e7a:4584  MOV DX,word ptr [BP + -0x4]
  1e7a:4587  MOV word ptr [BP + 0x8],AX
  1e7a:458a  MOV word ptr [BP + 0x6],DX
  1e7a:458d  MOV AX,word ptr [BP + 0x6]
  1e7a:4590  OR AX,word ptr [BP + 0x8]
  1e7a:4593  JNZ 0x2000:2d03 ; -> LAB_1e7a_4563
  1e7a:4595  LEAVE
  1e7a:4596  RETF
;; ==== 1e7a:4597 Help  ; Help()
  1e7a:4597  ENTER 0x6e,0x0
  1e7a:459b  MOV word ptr [BP + -0x2],0x0
  1e7a:45a0  MOV byte ptr [0x7b75],0x1 ; -> HelpRunning
  1e7a:45a5  MOV AL,[0x812a] ; -> HelpOK
  1e7a:45a8  MOV AH,0x0
  1e7a:45aa  OR AX,AX
  1e7a:45ac  JNZ 0x2000:2d5c ; -> LAB_1e7a_45bc
  1e7a:45ae  PUSH DS
  1e7a:45af  PUSH -0x7a2f
  1e7a:45b2  PUSH CS
  1e7a:45b3  CALL 0x2000:18b3 ; -> Message
  1e7a:45b6  ADD SP,0x4
  1e7a:45b9  JMP 0x2000:31e0 ; -> LAB_1e7a_4a40
  1e7a:45bc  PUSH 0x1e
  1e7a:45be  PUSH SS
  1e7a:45bf  LEA AX,[BP + -0x32]
  1e7a:45c2  PUSH AX
  1e7a:45c3  PUSH word ptr [0x8124] ; -> HelpIndex+2
  1e7a:45c7  PUSH word ptr [0x8122] ; -> HelpIndex
  1e7a:45cb  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:45d0  ADD SP,0xa
  1e7a:45d3  PUSH 0x1e
  1e7a:45d5  PUSH SS
  1e7a:45d6  LEA AX,[BP + -0x50]
  1e7a:45d9  PUSH AX
  1e7a:45da  PUSH DS
  1e7a:45db  PUSH -0x7a0e
  1e7a:45de  CALLF 0x1000:d6c9 ; -> SCopy
  1e7a:45e3  ADD SP,0xa
  1e7a:45e6  PUSH 0xae
  1e7a:45e9  PUSH 0x131
  1e7a:45ec  PUSH 0x1a
  1e7a:45ee  PUSH 0xf
  1e7a:45f0  PUSH CS
  1e7a:45f1  CALL 0x2000:eed1 ; -> FUN_2729_7c41
  1e7a:45f4  ADD SP,0x8
  1e7a:45f7  PUSH 0x0
  1e7a:45f9  PUSH -0x1
  1e7a:45fb  MOV AL,[0x641d] ; -> WT1
  1e7a:45fe  PUSH AX
  1e7a:45ff  PUSH 0x1e
  1e7a:4601  PUSH 0x14
  1e7a:4603  PUSH DS
  1e7a:4604  PUSH -0x7a04
  1e7a:4607  CALLF 0x1000:e49d ; -> SOut
  1e7a:460c  ADD SP,0xe
  1e7a:460f  PUSH 0x2
  1e7a:4611  PUSH -0x1
  1e7a:4613  MOV AL,[0x641d] ; -> WT1
  1e7a:4616  PUSH AX
  1e7a:4617  PUSH 0x1e
  1e7a:4619  PUSH 0x12c
  1e7a:461c  PUSH word ptr [0x8128] ; -> LAB_2729_8128
  1e7a:4620  PUSH word ptr [0x8126] ; -> HPrgName
  1e7a:4624  CALLF 0x1000:e49d ; -> SOut
  1e7a:4629  ADD SP,0xe
  1e7a:462c  MOV AL,[0x641a] ; -> WB2
  1e7a:462f  PUSH AX
  1e7a:4630  PUSH 0xa0
  1e7a:4633  PUSH 0x12c
  1e7a:4636  PUSH 0x25
  1e7a:4638  PUSH 0x14
  1e7a:463a  CALLF 0x1000:df91 ; -> DFrame
  1e7a:463f  ADD SP,0xa
  1e7a:4642  XOR AX,AX
  1e7a:4644  XOR DX,DX
  1e7a:4646  MOV word ptr [BP + -0x12],AX
  1e7a:4649  MOV word ptr [BP + -0x14],DX
  1e7a:464c  MOV word ptr [BP + -0xe],AX
  1e7a:464f  MOV word ptr [BP + -0x10],DX
  1e7a:4652  PUSH SS
  1e7a:4653  LEA AX,[BP + -0x32]
  1e7a:4656  PUSH AX
  1e7a:4657  CALLF 0x1000:d786 ; -> Capitalize
  1e7a:465c  ADD SP,0x4
  1e7a:465f  MOV AL,[0x6419] ; -> WB1
  1e7a:4662  PUSH AX
  1e7a:4663  PUSH 0x9f
  1e7a:4666  PUSH 0x12b
  1e7a:4669  PUSH 0x26
  1e7a:466b  PUSH 0x15
  1e7a:466d  CALLF 0x1000:e022 ; -> DBox
  1e7a:4672  ADD SP,0xa
  1e7a:4675  PUSH 0x0
  1e7a:4677  PUSH -0x1
  1e7a:4679  MOV AL,[0x641d] ; -> WT1
  1e7a:467c  PUSH AX
  1e7a:467d  PUSH 0x27
  1e7a:467f  PUSH 0x16
  1e7a:4681  PUSH SS
  1e7a:4682  LEA AX,[BP + -0x31]
  1e7a:4685  PUSH AX
  1e7a:4686  CALLF 0x1000:e49d ; -> SOut
  1e7a:468b  ADD SP,0xe
  1e7a:468e  MOV AL,[0x641a] ; -> WB2
  1e7a:4691  PUSH AX
  1e7a:4692  PUSH 0x2d
  1e7a:4694  PUSH 0x12b
  1e7a:4697  PUSH 0x2d
  1e7a:4699  PUSH 0x15
  1e7a:469b  CALLF 0x1000:df91 ; -> DFrame
  1e7a:46a0  ADD SP,0xa
  1e7a:46a3  PUSH SS
  1e7a:46a4  LEA AX,[BP + -0x32]
  1e7a:46a7  PUSH AX
  1e7a:46a8  PUSH word ptr [0x812d] ; -> LAB_2729_812c+1
  1e7a:46ac  PUSH word ptr [0x812b] ; -> HelpFile
  1e7a:46b0  PUSH CS
  1e7a:46b1  CALL 0x2000:2baf ; -> SearchFile
  1e7a:46b4  ADD SP,0x8
  1e7a:46b7  MOV AH,0x0
  1e7a:46b9  OR AX,AX
  1e7a:46bb  JNZ 0x2000:2e78 ; -> LAB_1e7a_46d8
  1e7a:46bd  PUSH 0x0
  1e7a:46bf  PUSH -0x1
  1e7a:46c1  MOV AL,[0x641d] ; -> WT1
  1e7a:46c4  PUSH AX
  1e7a:46c5  PUSH 0x2f
  1e7a:46c7  PUSH 0x16
  1e7a:46c9  PUSH DS
  1e7a:46ca  PUSH -0x79f7
  1e7a:46cd  CALLF 0x1000:e49d ; -> SOut
  1e7a:46d2  ADD SP,0xe
  1e7a:46d5  JMP 0x2000:3006 ; -> LAB_1e7a_4866
  1e7a:46d8  XOR AX,AX
  1e7a:46da  MOV word ptr [BP + -0x8],AX
  1e7a:46dd  MOV word ptr [BP + -0x6],AX
  1e7a:46e0  JMP 0x2000:2f81 ; -> LAB_1e7a_47e1
  1e7a:46e3  MOV AX,word ptr [BP + -0x4]
  1e7a:46e6  CMP AX,0xa
  1e7a:46e9  JZ 0x2000:2e93 ; -> LAB_1e7a_46f3
  1e7a:46eb  CMP AX,0xe2
  1e7a:46ee  JZ 0x2000:2e9e ; -> LAB_1e7a_46fe
  1e7a:46f0  JMP 0x2000:2f2b ; -> LAB_1e7a_478b
  1e7a:46f3  MOV word ptr [BP + -0x6],0x0
  1e7a:46f8  INC word ptr [BP + -0x8]
  1e7a:46fb  JMP 0x2000:2f81 ; -> LAB_1e7a_47e1
  1e7a:46fe  MOV AX,word ptr [BP + -0x14]
  1e7a:4701  OR AX,word ptr [BP + -0x12]
  1e7a:4704  JZ 0x2000:2ed0 ; -> LAB_1e7a_4730
  1e7a:4706  MOV AX,word ptr [BP + -0x8]
  1e7a:4709  IMUL AX,AX,0x45
  1e7a:470c  MOV DX,word ptr [BP + -0x6]
  1e7a:470f  ADD DX,AX
  1e7a:4711  DEC DX
  1e7a:4712  LES BX,[BP + -0x14]
  1e7a:4715  MOV word ptr ES:[BX + 0x2],DX
  1e7a:4719  LES BX,[BP + -0x14]
  1e7a:471c  ADD BX,word ptr [BP + -0xa]
  1e7a:471f  MOV byte ptr ES:[BX + 0x4],0x0
  1e7a:4724  MOV word ptr [BP + -0x12],0x0
  1e7a:4729  MOV word ptr [BP + -0x14],0x0
  1e7a:472e  JMP 0x2000:2f29 ; -> LAB_1e7a_4789
  1e7a:4730  PUSH word ptr [BP + -0xe]
  1e7a:4733  PUSH word ptr [BP + -0x10]
  1e7a:4736  PUSH CS
  1e7a:4737  CALL 0x2000:2cc1 ; -> NewHLink
  1e7a:473a  ADD SP,0x4
  1e7a:473d  MOV word ptr [BP + -0x12],DX
  1e7a:4740  MOV word ptr [BP + -0x14],AX
  1e7a:4743  OR AX,DX
  1e7a:4745  JNZ 0x2000:2eff ; -> LAB_1e7a_475f
  1e7a:4747  PUSH DS
  1e7a:4748  PUSH -0x79d9
  1e7a:474b  PUSH CS
  1e7a:474c  CALL 0x2000:18b3 ; -> Message
  1e7a:474f  ADD SP,0x4
  1e7a:4752  PUSH word ptr [BP + -0xe]
  1e7a:4755  PUSH word ptr [BP + -0x10]
  1e7a:4758  PUSH CS
  1e7a:4759  CALL 0x2000:2cfd ; -> ClearHLinks
  1e7a:475c  JMP 0x2000:2d56 ; -> LAB_1e7a_45b6
  1e7a:475f  MOV AX,word ptr [BP + -0x12]
  1e7a:4762  MOV DX,word ptr [BP + -0x14]
  1e7a:4765  MOV word ptr [BP + -0xe],AX
  1e7a:4768  MOV word ptr [BP + -0x10],DX
  1e7a:476b  MOV AX,word ptr [BP + -0x8]
  1e7a:476e  IMUL AX,AX,0x45
  1e7a:4771  MOV DX,word ptr [BP + -0x6]
  1e7a:4774  ADD DX,AX
  1e7a:4776  LES BX,[BP + -0x14]
  1e7a:4779  MOV word ptr ES:[BX],DX
  1e7a:477c  LES BX,[BP + -0x14]
  1e7a:477f  MOV byte ptr ES:[BX + 0x4],0x23
  1e7a:4784  MOV word ptr [BP + -0xa],0x1
  1e7a:4789  JMP 0x2000:2f81 ; -> LAB_1e7a_47e1
  1e7a:478b  PUSH -0x1
  1e7a:478d  MOV AX,word ptr [BP + -0x14]
  1e7a:4790  OR AX,word ptr [BP + -0x12]
  1e7a:4793  JZ 0x2000:2f3a ; -> LAB_1e7a_479a
  1e7a:4795  MOV AL,[0x6424] ; -> CRD
  1e7a:4798  JMP 0x2000:2f3d ; -> LAB_1e7a_479d
  1e7a:479a  MOV AL,[0x641d] ; -> WT1
  1e7a:479d  PUSH AX
  1e7a:479e  MOV AX,word ptr [BP + -0x8]
  1e7a:47a1  IMUL AX,AX,0x6
  1e7a:47a4  ADD AX,0x2f
  1e7a:47a7  PUSH AX
  1e7a:47a8  MOV AX,word ptr [BP + -0x6]
  1e7a:47ab  SHL AX,0x2
  1e7a:47ae  ADD AX,0x16
  1e7a:47b1  PUSH AX
  1e7a:47b2  MOV AL,byte ptr [BP + -0x4]
  1e7a:47b5  PUSH AX
  1e7a:47b6  CALLF 0x1000:e29c ; -> COut
  1e7a:47bb  ADD SP,0xa
  1e7a:47be  MOV AX,word ptr [BP + -0x14]
  1e7a:47c1  OR AX,word ptr [BP + -0x12]
  1e7a:47c4  JZ 0x2000:2f7c ; -> LAB_1e7a_47dc
  1e7a:47c6  CMP word ptr [BP + -0xa],0x1e
  1e7a:47ca  JGE 0x2000:2f7c ; -> LAB_1e7a_47dc
  1e7a:47cc  LES BX,[BP + -0x14]
  1e7a:47cf  ADD BX,word ptr [BP + -0xa]
  1e7a:47d2  MOV AL,byte ptr [BP + -0x4]
  1e7a:47d5  MOV byte ptr ES:[BX + 0x4],AL
  1e7a:47d9  INC word ptr [BP + -0xa]
  1e7a:47dc  INC word ptr [BP + -0x6]
  1e7a:47df  JMP 0x2000:2f81 ; -> LAB_1e7a_47e1
  1e7a:47e1  PUSH word ptr [0x812d] ; -> LAB_2729_812c+1
  1e7a:47e5  PUSH word ptr [0x812b] ; -> HelpFile
  1e7a:47e9  CALLF 0x1000:3965 ; -> fgetc
  1e7a:47ee  ADD SP,0x4
  1e7a:47f1  MOV word ptr [BP + -0x4],AX
  1e7a:47f4  PUSH SS
  1e7a:47f5  LEA AX,[BP + -0x4]
  1e7a:47f8  PUSH AX
  1e7a:47f9  PUSH CS
  1e7a:47fa  CALL 0x2000:2b89 ; -> Decode
  1e7a:47fd  ADD SP,0x4
  1e7a:4800  CMP word ptr [BP + -0x4],-0x1
  1e7a:4804  JZ 0x2000:2fc0 ; -> LAB_1e7a_4820
  1e7a:4806  CMP word ptr [BP + -0x4],0x23
  1e7a:480a  JZ 0x2000:2fc0 ; -> LAB_1e7a_4820
  1e7a:480c  MOV AX,word ptr [BP + -0x8]
  1e7a:480f  IMUL AX,AX,0x45
  1e7a:4812  MOV DX,word ptr [BP + -0x6]
  1e7a:4815  ADD DX,AX
  1e7a:4817  CMP DX,0x4da
  1e7a:481b  JGE 0x2000:2fc0 ; -> LAB_1e7a_4820
  1e7a:481d  JMP 0x2000:2e83 ; -> LAB_1e7a_46e3
  1e7a:4820  CMP word ptr [BP + -0x4],-0x1
  1e7a:4824  JNZ 0x2000:2fd6 ; -> LAB_1e7a_4836
  1e7a:4826  PUSH word ptr [0x812d] ; -> LAB_2729_812c+1
  1e7a:482a  PUSH word ptr [0x812b] ; -> HelpFile
  1e7a:482e  CALLF 0x1000:41b4 ; -> rewind
  1e7a:4833  ADD SP,0x4
  1e7a:4836  MOV AX,word ptr [BP + -0x14]
  1e7a:4839  OR AX,word ptr [BP + -0x12]
  1e7a:483c  JZ 0x2000:3006 ; -> LAB_1e7a_4866
  1e7a:483e  MOV AX,word ptr [BP + -0x8]
  1e7a:4841  IMUL AX,AX,0x45
  1e7a:4844  MOV DX,word ptr [BP + -0x6]
  1e7a:4847  ADD DX,AX
  1e7a:4849  DEC DX
  1e7a:484a  LES BX,[BP + -0x14]
  1e7a:484d  MOV word ptr ES:[BX + 0x2],DX
  1e7a:4851  LES BX,[BP + -0x14]
  1e7a:4854  ADD BX,word ptr [BP + -0xa]
  1e7a:4857  MOV byte ptr ES:[BX + 0x4],0x0
  1e7a:485c  MOV word ptr [BP + -0x12],0x0
  1e7a:4861  MOV word ptr [BP + -0x14],0x0
  1e7a:4866  PUSH CS
  1e7a:4867  CALL 0x2000:055e ; -> ClearIcons
  1e7a:486a  PUSH DS
  1e7a:486b  PUSH -0x79ad
  1e7a:486e  PUSH 0x3b
  1e7a:4870  PUSH 0xa4
  1e7a:4873  PUSH 0xf0
  1e7a:4876  PUSH 0x0
  1e7a:4878  PUSH CS
  1e7a:4879  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:487c  ADD SP,0xc
  1e7a:487f  PUSH 0x0
  1e7a:4881  PUSH 0x6a
  1e7a:4883  PUSH 0x112
  1e7a:4886  PUSH 0x2f
  1e7a:4888  PUSH 0x16
  1e7a:488a  PUSH 0x1
  1e7a:488c  PUSH CS
  1e7a:488d  CALL 0x2000:f3f4 ; -> LAB_2729_8163+1
  1e7a:4890  ADD SP,0xc
  1e7a:4893  PUSH DS
  1e7a:4894  PUSH -0x79a8
  1e7a:4897  PUSH 0x3c
  1e7a:4899  PUSH 0xa4
  1e7a:489c  PUSH 0x14
  1e7a:489e  PUSH 0x2
  1e7a:48a0  PUSH CS
  1e7a:48a1  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:48a4  ADD SP,0xc
  1e7a:48a7  PUSH DS
  1e7a:48a8  PUSH -0x799f
  1e7a:48ab  PUSH 0x3c
  1e7a:48ad  PUSH 0xa4
  1e7a:48b0  PUSH 0x53
  1e7a:48b2  PUSH 0x3
  1e7a:48b4  PUSH CS
  1e7a:48b5  CALL 0x2000:f38e ; -> FUN_2729_80fe
  1e7a:48b8  ADD SP,0xc
  1e7a:48bb  MOV byte ptr [BP + -0xb],0x2
  1e7a:48bf  PUSH 0x0
  1e7a:48c1  PUSH 0x0
  1e7a:48c3  PUSH SS
  1e7a:48c4  LEA AX,[BP + -0x2]
  1e7a:48c7  PUSH AX
  1e7a:48c8  PUSH CS
  1e7a:48c9  CALL 0x2000:0b12 ; -> EIcIncom
  1e7a:48cc  ADD SP,0x8
  1e7a:48cf  INC AX
  1e7a:48d0  MOV BX,AX
  1e7a:48d2  CMP BX,0x4
  1e7a:48d5  JBE 0x2000:307a ; -> LAB_1e7a_48da
  1e7a:48d7  JMP 0x2000:31b9 ; -> LAB_1e7a_4a19
  1e7a:48da  SHL BX,0x1
  1e7a:48dc  JMP word ptr CS:[BX + 0x4a42]
  1e7a:4a19  CMP byte ptr [BP + -0xb],0x2
  1e7a:4a1d  JNZ 0x2000:31c2 ; -> LAB_1e7a_4a22
  1e7a:4a1f  JMP 0x2000:305b ; -> LAB_1e7a_48bb
  1e7a:4a22  PUSH word ptr [BP + -0xe]
  1e7a:4a25  PUSH word ptr [BP + -0x10]
  1e7a:4a28  PUSH CS
  1e7a:4a29  CALL 0x2000:2cfd ; -> ClearHLinks
  1e7a:4a2c  ADD SP,0x4
  1e7a:4a2f  MOV AL,byte ptr [BP + -0xb]
  1e7a:4a32  MOV AH,0x0
  1e7a:4a34  OR AX,AX
  1e7a:4a36  JNZ 0x2000:31db ; -> LAB_1e7a_4a3b
  1e7a:4a38  JMP 0x2000:2de2 ; -> LAB_1e7a_4642
  1e7a:4a3b  MOV byte ptr [0x7b75],0x0 ; -> HelpRunning
  1e7a:4a40  LEAVE
  1e7a:4a41  RETF
;; ==== 1e7a:4a4c InitHelp  ; InitHelp(char*, char*)
  1e7a:4a4c  PUSH BP
  1e7a:4a4d  MOV BP,SP
  1e7a:4a4f  PUSH DS
  1e7a:4a50  PUSH -0x798c
  1e7a:4a53  PUSH word ptr [BP + 0xc]
  1e7a:4a56  PUSH word ptr [BP + 0xa]
  1e7a:4a59  CALLF 0x1000:36ec ; -> fopen
  1e7a:4a5e  ADD SP,0x8
  1e7a:4a61  MOV word ptr [0x812d],DX ; -> LAB_2729_812c+1
  1e7a:4a65  MOV [0x812b],AX ; -> HelpFile
  1e7a:4a68  OR AX,DX
  1e7a:4a6a  JNZ 0x2000:3210 ; -> LAB_1e7a_4a70
  1e7a:4a6c  MOV AL,0x0
  1e7a:4a6e  JMP 0x2000:3226 ; -> LAB_1e7a_4a86
  1e7a:4a70  MOV byte ptr [0x812a],0x1 ; -> HelpOK
  1e7a:4a75  MOV AX,word ptr [BP + 0x8]
  1e7a:4a78  MOV DX,word ptr [BP + 0x6]
  1e7a:4a7b  MOV [0x8128],AX ; -> LAB_2729_8128
  1e7a:4a7e  MOV word ptr [0x8126],DX ; -> HPrgName
  1e7a:4a82  MOV AL,0x1
  1e7a:4a84  JMP 0x2000:320e ; -> LAB_1e7a_4a6e
  1e7a:4a86  POP BP
  1e7a:4a87  RETF
;; ==== 1e7a:4a88 DeInitHelp  ; DeInitHelp()
  1e7a:4a88  PUSH BP
  1e7a:4a89  MOV BP,SP
  1e7a:4a8b  CMP byte ptr [0x812a],0x0 ; -> HelpOK
  1e7a:4a90  JZ 0x2000:3242 ; -> LAB_1e7a_4aa2
  1e7a:4a92  PUSH word ptr [0x812d] ; -> LAB_2729_812c+1
  1e7a:4a96  PUSH word ptr [0x812b] ; -> HelpFile
  1e7a:4a9a  CALLF 0x1000:331c ; -> fclose
  1e7a:4a9f  ADD SP,0x4
  1e7a:4aa2  POP BP
  1e7a:4aa3  RETF
;; ==== 1e7a:4aa4 IMsgOut  ; IMsgOut(char*)
  1e7a:4aa4  PUSH BP
  1e7a:4aa5  MOV BP,SP
  1e7a:4aa7  PUSH 0x0
  1e7a:4aa9  CALLF 0x1000:0308 ; -> LPage
  1e7a:4aae  POP CX
  1e7a:4aaf  PUSH 0x0
  1e7a:4ab1  PUSH -0x1
  1e7a:4ab3  PUSH 0x2
  1e7a:4ab5  MOV AL,[0x812f] ; -> imsgl
  1e7a:4ab8  MOV AH,0x0
  1e7a:4aba  IMUL AX,AX,0x6
  1e7a:4abd  PUSH AX
  1e7a:4abe  PUSH 0x0
  1e7a:4ac0  PUSH word ptr [BP + 0x8]
  1e7a:4ac3  PUSH word ptr [BP + 0x6]
  1e7a:4ac6  CALLF 0x1000:e49d ; -> SOut
  1e7a:4acb  ADD SP,0xe
  1e7a:4ace  INC byte ptr [0x812f] ; -> imsgl
  1e7a:4ad2  POP BP
  1e7a:4ad3  RETF
;; ==== 1e7a:4ad4 InitSVI  ; InitSVI(char*, char*, unsigned char)
  1e7a:4ad4  PUSH BP
  1e7a:4ad5  MOV BP,SP
  1e7a:4ad7  CALLF 0x1000:4c28 ; -> IsVGA
  1e7a:4adc  OR AX,AX
  1e7a:4ade  JNZ 0x2000:3285 ; -> LAB_1e7a_4ae5
  1e7a:4ae0  MOV AL,0x0
  1e7a:4ae2  JMP 0x2000:3307 ; -> LAB_1e7a_4b67
  1e7a:4ae5  CALLF 0x1000:0264 ; -> InitVGA
  1e7a:4aea  PUSH 0x0
  1e7a:4aec  CALLF 0x1000:0308 ; -> LPage
  1e7a:4af1  POP CX
  1e7a:4af2  PUSH 0x0
  1e7a:4af4  CALLF 0x1000:0317 ; -> PPage
  1e7a:4af9  POP CX
  1e7a:4afa  CALLF 0x1000:e20b ; -> ClPage
  1e7a:4aff  PUSH CS
  1e7a:4b00  CALL 0x2000:1c8e ; -> DefColors
  1e7a:4b03  PUSH 0x1
  1e7a:4b05  PUSH CS
  1e7a:4b06  CALL 0x2000:e874 ; -> FUN_2729_75e4
  1e7a:4b09  POP CX
  1e7a:4b0a  MOV AL,byte ptr [BP + 0xe]
  1e7a:4b0d  PUSH AX
  1e7a:4b0e  PUSH CS
  1e7a:4b0f  CALL 0x2000:1cd3 ; -> SetLanguage
  1e7a:4b12  POP CX
  1e7a:4b13  PUSH DS
  1e7a:4b14  PUSH -0x7988
  1e7a:4b17  PUSH CS
  1e7a:4b18  CALL 0x2000:3244 ; -> IMsgOut
  1e7a:4b1b  ADD SP,0x4
  1e7a:4b1e  PUSH word ptr [BP + 0x8]
  1e7a:4b21  PUSH word ptr [BP + 0x6]
  1e7a:4b24  PUSH CS
  1e7a:4b25  CALL 0x2000:3244 ; -> IMsgOut
  1e7a:4b28  ADD SP,0x4
  1e7a:4b2b  PUSH word ptr [BP + 0xc]
  1e7a:4b2e  PUSH word ptr [BP + 0xa]
  1e7a:4b31  PUSH word ptr [BP + 0x8]
  1e7a:4b34  PUSH word ptr [BP + 0x6]
  1e7a:4b37  PUSH CS
  1e7a:4b38  CALL 0x2000:31ec ; -> InitHelp
  1e7a:4b3b  ADD SP,0x8
  1e7a:4b3e  MOV AH,0x0
  1e7a:4b40  OR AX,AX
  1e7a:4b42  JNZ 0x2000:32ef ; -> LAB_1e7a_4b4f
  1e7a:4b44  PUSH DS
  1e7a:4b45  PUSH -0x7980
  1e7a:4b48  PUSH CS
  1e7a:4b49  CALL 0x2000:3244 ; -> IMsgOut
  1e7a:4b4c  ADD SP,0x4
  1e7a:4b4f  PUSH CS
  1e7a:4b50  CALL 0x2000:e7ad ; -> FUN_2729_751d
  1e7a:4b53  OR AX,AX
  1e7a:4b55  JNZ 0x2000:3302 ; -> LAB_1e7a_4b62
  1e7a:4b57  PUSH DS
  1e7a:4b58  PUSH -0x7968
  1e7a:4b5b  PUSH CS
  1e7a:4b5c  CALL 0x2000:3244 ; -> IMsgOut
  1e7a:4b5f  ADD SP,0x4
  1e7a:4b62  MOV AL,0x1
  1e7a:4b64  JMP 0x2000:3282 ; -> LAB_1e7a_4ae2
  1e7a:4b67  POP BP
  1e7a:4b68  RETF
;; ==== 1e7a:4b69 CloseSVI  ; CloseSVI()
  1e7a:4b69  PUSH BP
  1e7a:4b6a  MOV BP,SP
  1e7a:4b6c  PUSH CS
  1e7a:4b6d  CALL 0x2000:3228 ; -> DeInitHelp
  1e7a:4b70  CALLF 0x1000:4c5c ; -> CloseVGA
  1e7a:4b75  POP BP
  1e7a:4b76  RETF
