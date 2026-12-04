;; ==== 154b:0004 SetTimerFreq  ; SetTimerFreq(unsigned int)
  154b:0004  PUSH BP
  154b:0005  MOV BP,SP
  154b:0007  SUB SP,0x2
  154b:000a  CMP word ptr [BP + 0x6],0x13
  154b:000e  JNC 0x1000:54c5 ; -> LAB_154b_0015
  154b:0010  MOV word ptr [BP + 0x6],0x13
  154b:0015  CMP word ptr [BP + 0x6],0xc350
  154b:001a  JBE 0x1000:54d1 ; -> LAB_154b_0021
  154b:001c  MOV word ptr [BP + 0x6],0xc350
  154b:0021  MOV DX,0x43
  154b:0024  MOV AL,0x36
  154b:0026  OUT DX,AL
  154b:0027  PUSH 0x0
  154b:0029  PUSH word ptr [BP + 0x6]
  154b:002c  PUSH 0x12
  154b:002e  PUSH 0x34dc
  154b:0031  CALLF 0x1000:157b ; -> LDIV@
  154b:0036  MOV word ptr [BP + -0x2],AX
  154b:0039  MOV AL,byte ptr [BP + -0x2]
  154b:003c  AND AL,0xff
  154b:003e  MOV DX,0x40
  154b:0041  OUT DX,AL
  154b:0042  MOV AX,word ptr [BP + -0x2]
  154b:0045  SHR AX,0x8
  154b:0048  AND AL,0xff
  154b:004a  MOV DX,0x40
  154b:004d  OUT DX,AL
  154b:004e  PUSH 0x0
  154b:0050  PUSH word ptr [BP + -0x2]
  154b:0053  PUSH 0x1
  154b:0055  PUSH 0x0
  154b:0057  CALLF 0x1000:157b ; -> LDIV@
  154b:005c  MOV [0x1a9],AX ; -> LAB_2729_01a9
  154b:005f  LEAVE
  154b:0060  RETF
;; ==== 154b:0061 SetOrigFreq  ; SetOrigFreq()
  154b:0061  PUSH BP
  154b:0062  MOV BP,SP
  154b:0064  SUB SP,0x2
  154b:0067  MOV DX,0x43
  154b:006a  MOV AL,0x36
  154b:006c  OUT DX,AL
  154b:006d  MOV word ptr [BP + -0x2],0xffff
  154b:0072  MOV AL,byte ptr [BP + -0x2]
  154b:0075  AND AL,0xff
  154b:0077  MOV DX,0x40
  154b:007a  OUT DX,AL
  154b:007b  MOV AX,word ptr [BP + -0x2]
  154b:007e  SHR AX,0x8
  154b:0081  AND AL,0xff
  154b:0083  MOV DX,0x40
  154b:0086  OUT DX,AL
  154b:0087  LEAVE
  154b:0088  RETF
;; ==== 154b:0089 ReadDSP  ; ReadDSP()
  154b:0089  PUSH BP
  154b:008a  MOV BP,SP
  154b:008c  SUB SP,0x4
  154b:008f  MOV word ptr [BP + -0x2],0x0
  154b:0094  MOV word ptr [BP + -0x4],0x0
  154b:0099  JMP 0x1000:5576 ; -> LAB_154b_00c6
  154b:009b  INC word ptr [BP + -0x2]
  154b:009e  MOV DX,word ptr [0x19c] ; -> SBBaseA
  154b:00a2  ADD DX,0xe
  154b:00a5  IN AL,DX
  154b:00a6  MOV AH,0x0
  154b:00a8  AND AX,0x80
  154b:00ab  CMP AX,0x80
  154b:00ae  JNZ 0x1000:5565 ; -> LAB_154b_00b5
  154b:00b0  MOV AX,0x1
  154b:00b3  JMP 0x1000:5567 ; -> LAB_154b_00b7
  154b:00b5  XOR AX,AX
  154b:00b7  MOV word ptr [BP + -0x4],AX
  154b:00ba  CMP word ptr [BP + -0x2],0x2710
  154b:00bf  JNZ 0x1000:5576 ; -> LAB_154b_00c6
  154b:00c1  MOV AX,0xffff
  154b:00c4  JMP 0x1000:5586 ; -> LAB_154b_00d6
  154b:00c6  CMP word ptr [BP + -0x4],0x0
  154b:00ca  JZ 0x1000:554b ; -> LAB_154b_009b
  154b:00cc  MOV DX,word ptr [0x19c] ; -> SBBaseA
  154b:00d0  ADD DX,0xa
  154b:00d3  IN AL,DX
  154b:00d4  MOV AH,0x0
  154b:00d6  LEAVE
  154b:00d7  RETF
;; ==== 154b:00d8 WriteDSP  ; WriteDSP(unsigned char)
  154b:00d8  PUSH BP
  154b:00d9  MOV BP,SP
  154b:00db  SUB SP,0x4
  154b:00de  MOV word ptr [BP + -0x2],0x0
  154b:00e3  MOV word ptr [BP + -0x4],0x0
  154b:00e8  JMP 0x1000:55be ; -> LAB_154b_010e
  154b:00ea  INC word ptr [BP + -0x2]
  154b:00ed  MOV DX,word ptr [0x19c] ; -> SBBaseA
  154b:00f1  ADD DX,0xc
  154b:00f4  IN AL,DX
  154b:00f5  TEST AL,0x80
  154b:00f7  JNZ 0x1000:55ae ; -> LAB_154b_00fe
  154b:00f9  MOV AX,0x1
  154b:00fc  JMP 0x1000:55b0 ; -> LAB_154b_0100
  154b:00fe  XOR AX,AX
  154b:0100  MOV word ptr [BP + -0x4],AX
  154b:0103  CMP word ptr [BP + -0x2],0x2710
  154b:0108  JNZ 0x1000:55be ; -> LAB_154b_010e
  154b:010a  MOV AL,0x0
  154b:010c  JMP 0x1000:55d1 ; -> LAB_154b_0121
  154b:010e  CMP word ptr [BP + -0x4],0x0
  154b:0112  JZ 0x1000:559a ; -> LAB_154b_00ea
  154b:0114  MOV DX,word ptr [0x19c] ; -> SBBaseA
  154b:0118  ADD DX,0xc
  154b:011b  MOV AL,byte ptr [BP + 0x6]
  154b:011e  OUT DX,AL
  154b:011f  MOV AL,0x1
  154b:0121  LEAVE
  154b:0122  RETF
;; ==== 154b:0123 SpeakerOn  ; SpeakerOn()
  154b:0123  PUSH BP
  154b:0124  MOV BP,SP
  154b:0126  PUSH 0xd1
  154b:0129  PUSH CS
  154b:012a  CALL 0x1000:5588 ; -> WriteDSP
  154b:012d  ADD SP,0x2
  154b:0130  POP BP
  154b:0131  RETF
;; ==== 154b:0132 SpeakerOff  ; SpeakerOff()
  154b:0132  PUSH BP
  154b:0133  MOV BP,SP
  154b:0135  PUSH 0xd3
  154b:0138  PUSH CS
  154b:0139  CALL 0x1000:5588 ; -> WriteDSP
  154b:013c  ADD SP,0x2
  154b:013f  POP BP
  154b:0140  RETF
;; ==== 154b:0141 InitDSP  ; InitDSP()
  154b:0141  PUSH BP
  154b:0142  MOV BP,SP
  154b:0144  SUB SP,0x4
  154b:0147  MOV word ptr [BP + -0x2],0x0
  154b:014c  MOV word ptr [BP + -0x4],0x0
  154b:0151  MOV DX,word ptr [0x19c] ; -> SBBaseA
  154b:0155  ADD DX,0x6
  154b:0158  MOV AL,0x1
  154b:015a  OUT DX,AL
  154b:015b  PUSH 0x1
  154b:015d  CALLF 0x1000:24a3 ; -> delay
  154b:0162  ADD SP,0x2
  154b:0165  MOV DX,word ptr [0x19c] ; -> SBBaseA
  154b:0169  ADD DX,0x6
  154b:016c  MOV AL,0x0
  154b:016e  OUT DX,AL
  154b:016f  JMP 0x1000:5640 ; -> LAB_154b_0190
  154b:0171  INC word ptr [BP + -0x2]
  154b:0174  PUSH CS
  154b:0175  CALL 0x1000:5539 ; -> ReadDSP
  154b:0178  MOV word ptr [BP + -0x4],AX
  154b:017b  CMP word ptr [BP + -0x4],-0x1
  154b:017f  JNZ 0x1000:5635 ; -> LAB_154b_0185
  154b:0181  MOV AL,0x0
  154b:0183  JMP 0x1000:5649 ; -> LAB_154b_0199
  154b:0185  CMP word ptr [BP + -0x2],0x3e8
  154b:018a  JNZ 0x1000:5640 ; -> LAB_154b_0190
  154b:018c  MOV AL,0x0
  154b:018e  JMP 0x1000:5649 ; -> LAB_154b_0199
  154b:0190  CMP word ptr [BP + -0x4],0xaa
  154b:0195  JNZ 0x1000:5621 ; -> LAB_154b_0171
  154b:0197  MOV AL,0x1
  154b:0199  LEAVE
  154b:019a  RETF
;; ==== 154b:019b DTSTimerInt  ; DTSTimerInt(void, ...)
  154b:019b  PUSH AX
  154b:019c  PUSH BX
  154b:019d  PUSH CX
  154b:019e  PUSH DX
  154b:019f  PUSH ES
  154b:01a0  PUSH DS
  154b:01a1  PUSH SI
  154b:01a2  PUSH DI
  154b:01a3  PUSH BP
  154b:01a4  MOV BP,0x2729
  154b:01a7  MOV DS,BP
  154b:01a9  MOV BP,SP
  154b:01ab  LES BX,[0x19e] ; -> LAB_2729_019d+1
  154b:01af  MOV AL,byte ptr ES:[BX]
  154b:01b2  PUSH AX
  154b:01b3  NOP
  154b:01b4  PUSH CS
  154b:01b5  CALL 0x1000:582e ; -> WriteDirect
  154b:01b8  ADD SP,0x2
  154b:01bb  MOV AX,[0x1a2] ; -> LAB_2729_01a1+1
  154b:01be  CMP AX,word ptr [0x1a5] ; -> LAB_2729_01a5
  154b:01c2  JNZ 0x1000:567b ; -> LAB_154b_01cb
  154b:01c4  MOV byte ptr [0x1a4],0x0 ; -> LAB_2729_01a3+1
  154b:01c9  JMP 0x1000:5683 ; -> LAB_154b_01d3
  154b:01cb  INC word ptr [0x1a2] ; -> LAB_2729_01a1+1
  154b:01cf  INC word ptr [0x19e] ; -> LAB_2729_019d+1
  154b:01d3  INC word ptr [0x1a7] ; -> LAB_2729_01a7
  154b:01d7  MOV AX,[0x1a7] ; -> LAB_2729_01a7
  154b:01da  CMP AX,word ptr [0x1a9] ; -> LAB_2729_01a9
  154b:01de  JNZ 0x1000:569b ; -> LAB_154b_01eb
  154b:01e0  MOV word ptr [0x1a7],0x0 ; -> LAB_2729_01a7
  154b:01e6  PUSHF
  154b:01e7  CALLF [0x1ab] ; -> LAB_2729_01ad ; -> LAB_2729_01ab
  154b:01eb  MOV DX,0x20
  154b:01ee  MOV AL,0x20
  154b:01f0  OUT DX,AL
  154b:01f1  POP BP
  154b:01f2  POP DI
  154b:01f3  POP SI
  154b:01f4  POP DS
  154b:01f5  POP ES
  154b:01f6  POP DX
  154b:01f7  POP CX
  154b:01f8  POP BX
  154b:01f9  POP AX
  154b:01fa  IRET
;; ==== 154b:01fb DSPPlaySound  ; DSPPlaySound(unsigned char*)
  154b:01fb  PUSH BP
  154b:01fc  MOV BP,SP
  154b:01fe  SUB SP,0x4
  154b:0201  MOV AX,word ptr [BP + 0x6]
  154b:0204  OR AX,word ptr [BP + 0x8]
  154b:0207  JNZ 0x1000:56be ; -> LAB_154b_020e
  154b:0209  MOV AL,0x0
  154b:020b  JMP 0x1000:578f ; -> LAB_154b_02df
  154b:020e  LES BX,[BP + 0x6]
  154b:0211  MOV AX,word ptr ES:[BX + 0x14]
  154b:0215  ADD word ptr [BP + 0x6],AX
  154b:0218  LES BX,[BP + 0x6]
  154b:021b  CMP byte ptr ES:[BX],0x1
  154b:021f  JZ 0x1000:56d6 ; -> LAB_154b_0226
  154b:0221  MOV AL,0x0
  154b:0223  JMP 0x1000:578f ; -> LAB_154b_02df
  154b:0226  LES BX,[BP + 0x6]
  154b:0229  MOV AL,byte ptr ES:[BX + 0x1]
  154b:022d  MOV AH,0x0
  154b:022f  LES BX,[BP + 0x6]
  154b:0232  MOV DL,byte ptr ES:[BX + 0x2]
  154b:0236  MOV DH,0x0
  154b:0238  SHL DX,0x8
  154b:023b  ADD AX,DX
  154b:023d  LES BX,[BP + 0x6]
  154b:0240  MOV DL,byte ptr ES:[BX + 0x3]
  154b:0244  MOV DH,0x0
  154b:0246  SHL DX,0x10
  154b:0249  ADD AX,DX
  154b:024b  ADD AX,0xfffa
  154b:024e  MOV word ptr [BP + -0x2],AX
  154b:0251  LES BX,[BP + 0x6]
  154b:0254  MOV AL,byte ptr ES:[BX + 0x4]
  154b:0258  MOV AH,0x0
  154b:025a  PUSH AX
  154b:025b  MOV AX,0x100
  154b:025e  POP DX
  154b:025f  SUB AX,DX
  154b:0261  CWD
  154b:0262  PUSH DX
  154b:0263  PUSH AX
  154b:0264  PUSH 0xf
  154b:0266  PUSH 0x4240
  154b:0269  CALLF 0x1000:157b ; -> LDIV@
  154b:026e  MOV word ptr [BP + -0x4],AX
  154b:0271  LES BX,[BP + 0x6]
  154b:0274  CMP byte ptr ES:[BX + 0x5],0x0
  154b:0279  JZ 0x1000:572f ; -> LAB_154b_027f
  154b:027b  MOV AL,0x0
  154b:027d  JMP 0x1000:578f ; -> LAB_154b_02df
  154b:027f  CMP byte ptr [0x1af],0x0 ; -> LAB_2729_01af
  154b:0284  JZ 0x1000:5762 ; -> LAB_154b_02b2
  154b:0286  PUSH 0x8
  154b:0288  CALLF 0x1000:1558 ; -> getvect
  154b:028d  ADD SP,0x2
  154b:0290  MOV word ptr [0x1ad],DX ; -> LAB_2729_01ad
  154b:0294  MOV [0x1ab],AX ; -> LAB_2729_01ab
  154b:0297  MOV byte ptr [0x1af],0x0 ; -> LAB_2729_01af
  154b:029c  PUSH 0x154b
  154b:029f  PUSH 0x19b
  154b:02a2  PUSH 0x8
  154b:02a4  CALLF 0x1000:1567 ; -> setvect
  154b:02a9  ADD SP,0x6
  154b:02ac  MOV word ptr [0x1a7],0x0 ; -> LAB_2729_01a7
  154b:02b2  PUSH word ptr [BP + -0x4]
  154b:02b5  PUSH CS
  154b:02b6  CALL 0x1000:54b4 ; -> SetTimerFreq
  154b:02b9  ADD SP,0x2
  154b:02bc  MOV AX,word ptr [BP + 0x8]
  154b:02bf  MOV DX,word ptr [BP + 0x6]
  154b:02c2  ADD DX,0x6
  154b:02c5  MOV [0x1a0],AX ; -> LAB_2729_019f+1
  154b:02c8  MOV word ptr [0x19e],DX ; -> LAB_2729_019d+1
  154b:02cc  MOV word ptr [0x1a2],0x0 ; -> LAB_2729_01a1+1
  154b:02d2  MOV byte ptr [0x1a4],0x1 ; -> LAB_2729_01a3+1
  154b:02d7  MOV AX,word ptr [BP + -0x2]
  154b:02da  MOV [0x1a5],AX ; -> LAB_2729_01a5
  154b:02dd  MOV AL,0x1
  154b:02df  LEAVE
  154b:02e0  RETF
;; ==== 154b:02e1 DSPSoundCheck  ; DSPSoundCheck()
  154b:02e1  PUSH BP
  154b:02e2  MOV BP,SP
  154b:02e4  MOV AL,[0x1a4] ; -> LAB_2729_01a3+1
  154b:02e7  MOV AH,0x0
  154b:02e9  OR AX,AX
  154b:02eb  JNZ 0x1000:57c5 ; -> LAB_154b_0315
  154b:02ed  MOV AL,[0x1af] ; -> LAB_2729_01af
  154b:02f0  MOV AH,0x0
  154b:02f2  OR AX,AX
  154b:02f4  JNZ 0x1000:57c1 ; -> LAB_154b_0311
  154b:02f6  PUSH word ptr [0x1ad] ; -> LAB_2729_01ad
  154b:02fa  PUSH word ptr [0x1ab] ; -> LAB_2729_01ab
  154b:02fe  PUSH 0x8
  154b:0300  CALLF 0x1000:1567 ; -> setvect
  154b:0305  ADD SP,0x6
  154b:0308  MOV byte ptr [0x1af],0x1 ; -> LAB_2729_01af
  154b:030d  PUSH CS
  154b:030e  CALL 0x1000:5511 ; -> SetOrigFreq
  154b:0311  MOV AL,0x0
  154b:0313  JMP 0x1000:57c7 ; -> LAB_154b_0317
  154b:0315  MOV AL,0x1
  154b:0317  POP BP
  154b:0318  RETF
;; ==== 154b:0319 InitDSPSound  ; InitDSPSound(unsigned int*)
  154b:0319  PUSH BP
  154b:031a  MOV BP,SP
  154b:031c  LES BX,[BP + 0x6]
  154b:031f  MOV AX,word ptr ES:[BX]
  154b:0322  MOV [0x19c],AX ; -> SBBaseA
  154b:0325  PUSH CS
  154b:0326  CALL 0x1000:55f1 ; -> InitDSP
  154b:0329  MOV AH,0x0
  154b:032b  OR AX,AX
  154b:032d  JNZ 0x1000:580a ; -> LAB_154b_035a
  154b:032f  MOV word ptr [0x19c],0x210 ; -> SBBaseA
  154b:0335  JMP 0x1000:57ec ; -> LAB_154b_033c
  154b:0337  ADD word ptr [0x19c],0x10 ; -> SBBaseA
  154b:033c  PUSH CS
  154b:033d  CALL 0x1000:55f1 ; -> InitDSP
  154b:0340  MOV AH,0x0
  154b:0342  OR AX,AX
  154b:0344  JNZ 0x1000:57fe ; -> LAB_154b_034e
  154b:0346  CMP word ptr [0x19c],0x260 ; -> SBBaseA
  154b:034c  JL 0x1000:57e7 ; -> LAB_154b_0337
  154b:034e  CMP word ptr [0x19c],0x270 ; -> SBBaseA
  154b:0354  JNZ 0x1000:580a ; -> LAB_154b_035a
  154b:0356  MOV AL,0x0
  154b:0358  JMP 0x1000:5823 ; -> LAB_154b_0373
  154b:035a  PUSH CS
  154b:035b  CALL 0x1000:55d3 ; -> SpeakerOn
  154b:035e  MOV AH,0x0
  154b:0360  OR AX,AX
  154b:0362  JNZ 0x1000:5818 ; -> LAB_154b_0368
  154b:0364  MOV AL,0x0
  154b:0366  JMP 0x1000:5823 ; -> LAB_154b_0373
  154b:0368  LES BX,[BP + 0x6]
  154b:036b  MOV AX,[0x19c] ; -> SBBaseA
  154b:036e  MOV word ptr ES:[BX],AX
  154b:0371  MOV AL,0x1
  154b:0373  POP BP
  154b:0374  RETF
;; ==== 154b:0375 DeInitDSPSound  ; DeInitDSPSound()
  154b:0375  PUSH BP
  154b:0376  MOV BP,SP
  154b:0378  PUSH CS
  154b:0379  CALL 0x1000:55e2 ; -> SpeakerOff
  154b:037c  POP BP
  154b:037d  RETF
;; ==== 154b:037e WriteDirect  ; WriteDirect(unsigned char)
  154b:037e  PUSH BP
  154b:037f  MOV BP,SP
  154b:0381  PUSH 0x10
  154b:0383  NOP
  154b:0384  PUSH CS
  154b:0385  CALL 0x1000:5588 ; -> WriteDSP
  154b:0388  ADD SP,0x2
  154b:038b  MOV AL,byte ptr [BP + 0x6]
  154b:038e  PUSH AX
  154b:038f  NOP
  154b:0390  PUSH CS
  154b:0391  CALL 0x1000:5588 ; -> WriteDSP
  154b:0394  ADD SP,0x2
  154b:0397  POP BP
  154b:0398  RETF
