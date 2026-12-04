;; ==== 14cd:000a InitCTVoice  ; InitCTVoice()
  14cd:000a  PUSH BP
  14cd:000b  MOV BP,SP
  14cd:000d  SUB SP,0x2
  14cd:0010  MOV BX,0x3
  14cd:0013  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:0017  MOV word ptr [BP + -0x2],AX
  14cd:001a  MOV AX,word ptr [BP + -0x2]
  14cd:001d  LEAVE
  14cd:001e  RETF
;; ==== 14cd:001f DeInitCTVoice  ; DeInitCTVoice()
  14cd:001f  PUSH BP
  14cd:0020  MOV BP,SP
  14cd:0022  MOV BX,0x9
  14cd:0025  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:0029  PUSH word ptr [0x98] ; -> LAB_2729_0098
  14cd:002d  CALLF 0x1000:13d8 ; -> _dos_freemem
  14cd:0032  ADD SP,0x2
  14cd:0035  POP BP
  14cd:0036  RETF
;; ==== 14cd:0037 CTVoiceSetBase  ; CTVoiceSetBase(unsigned int)
  14cd:0037  PUSH BP
  14cd:0038  MOV BP,SP
  14cd:003a  MOV BX,0x1
  14cd:003d  MOV AX,word ptr [BP + 0x6]
  14cd:0040  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:0044  POP BP
  14cd:0045  RETF
;; ==== 14cd:0046 CTVoiceSpeaker  ; CTVoiceSpeaker(unsigned int)
  14cd:0046  PUSH BP
  14cd:0047  MOV BP,SP
  14cd:0049  MOV BX,0x4
  14cd:004c  MOV AX,word ptr [BP + 0x6]
  14cd:004f  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:0053  POP BP
  14cd:0054  RETF
;; ==== 14cd:0055 CTVoicePlay  ; CTVoicePlay(unsigned char*)
  14cd:0055  PUSH BP
  14cd:0056  MOV BP,SP
  14cd:0058  SUB SP,0x4
  14cd:005b  PUSH DI
  14cd:005c  MOV AX,word ptr [BP + 0x8]
  14cd:005f  MOV word ptr [BP + -0x2],AX
  14cd:0062  LES BX,[BP + 0x6]
  14cd:0065  MOV AX,word ptr [BP + 0x6]
  14cd:0068  ADD AX,word ptr ES:[BX + 0x14]
  14cd:006c  MOV word ptr [BP + -0x4],AX
  14cd:006f  MOV BX,0x6
  14cd:0072  MOV AX,word ptr [BP + -0x2]
  14cd:0075  MOV ES,AX
  14cd:0077  MOV DI,word ptr [BP + -0x4]
  14cd:007a  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:007e  POP DI
  14cd:007f  LEAVE
  14cd:0080  RETF
;; ==== 14cd:0081 CTVoiceStop  ; CTVoiceStop()
  14cd:0081  PUSH BP
  14cd:0082  MOV BP,SP
  14cd:0084  MOV BX,0x8
  14cd:0087  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:008b  POP BP
  14cd:008c  RETF
;; ==== 14cd:008d CTVoiceSetInt  ; CTVoiceSetInt(unsigned int)
  14cd:008d  PUSH BP
  14cd:008e  MOV BP,SP
  14cd:0090  MOV BX,0x2
  14cd:0093  MOV AX,word ptr [BP + 0x6]
  14cd:0096  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:009a  POP BP
  14cd:009b  RETF
;; ==== 14cd:009c CTVoiceSetStatusAdr  ; CTVoiceSetStatusAdr(char*)
  14cd:009c  PUSH BP
  14cd:009d  MOV BP,SP
  14cd:009f  SUB SP,0x4
  14cd:00a2  PUSH DI
  14cd:00a3  MOV AX,word ptr [BP + 0x8]
  14cd:00a6  MOV word ptr [BP + -0x2],AX
  14cd:00a9  MOV AX,word ptr [BP + 0x6]
  14cd:00ac  MOV word ptr [BP + -0x4],AX
  14cd:00af  MOV BX,0x5
  14cd:00b2  MOV ES,word ptr [BP + -0x2]
  14cd:00b5  MOV DI,word ptr [BP + -0x4]
  14cd:00b8  CALLF [0x96] ; -> LAB_2729_0098 ; -> CTVoicePtr
  14cd:00bc  POP DI
  14cd:00bd  LEAVE
  14cd:00be  RETF
;; ==== 14cd:00bf LoadCTVoice  ; LoadCTVoice(char*)
  14cd:00bf  PUSH BP
  14cd:00c0  MOV BP,SP
  14cd:00c2  SUB SP,0xc
  14cd:00c5  PUSH SS
  14cd:00c6  LEA AX,[BP + -0x2]
  14cd:00c9  PUSH AX
  14cd:00ca  PUSH 0x1
  14cd:00cc  PUSH word ptr [BP + 0x8]
  14cd:00cf  PUSH word ptr [BP + 0x6]
  14cd:00d2  CALLF 0x1000:13ee ; -> _dos_open
  14cd:00d7  ADD SP,0xa
  14cd:00da  OR AX,AX
  14cd:00dc  JZ 0x1000:4db3 ; -> LAB_14cd_00e3
  14cd:00de  MOV AL,0x1
  14cd:00e0  JMP 0x1000:4e87 ; -> LAB_14cd_01b7
  14cd:00e3  PUSH 0x0
  14cd:00e5  PUSH 0x10
  14cd:00e7  PUSH word ptr [BP + -0x2]
  14cd:00ea  CALLF 0x1000:3494 ; -> filelength
  14cd:00ef  ADD SP,0x2
  14cd:00f2  PUSH DX
  14cd:00f3  PUSH AX
  14cd:00f4  CALLF 0x1000:157b ; -> LDIV@
  14cd:00f9  INC AX
  14cd:00fa  MOV word ptr [BP + -0x6],AX
  14cd:00fd  PUSH SS
  14cd:00fe  LEA AX,[BP + -0x4]
  14cd:0101  PUSH AX
  14cd:0102  PUSH word ptr [BP + -0x6]
  14cd:0105  CALLF 0x1000:2504 ; -> _dos_allocmem
  14cd:010a  ADD SP,0x6
  14cd:010d  OR AX,AX
  14cd:010f  JZ 0x1000:4df1 ; -> LAB_14cd_0121
  14cd:0111  PUSH word ptr [BP + -0x2]
  14cd:0114  CALLF 0x1000:132d ; -> _dos_close
  14cd:0119  ADD SP,0x2
  14cd:011c  MOV AL,0x2
  14cd:011e  JMP 0x1000:4e87 ; -> LAB_14cd_01b7
  14cd:0121  MOV AX,word ptr [BP + -0x4]
  14cd:0124  MOV [0x98],AX ; -> LAB_2729_0098
  14cd:0127  MOV word ptr [0x96],0x0 ; -> CTVoicePtr
  14cd:012d  MOV AX,[0x98] ; -> LAB_2729_0098
  14cd:0130  MOV DX,word ptr [0x96] ; -> CTVoicePtr
  14cd:0134  MOV word ptr [BP + -0xa],AX
  14cd:0137  MOV word ptr [BP + -0xc],DX
  14cd:013a  PUSH SS
  14cd:013b  LEA AX,[BP + -0x8]
  14cd:013e  PUSH AX
  14cd:013f  PUSH 0x4000
  14cd:0142  PUSH word ptr [BP + -0xa]
  14cd:0145  PUSH word ptr [BP + -0xc]
  14cd:0148  PUSH word ptr [BP + -0x2]
  14cd:014b  CALLF 0x1000:1424 ; -> _dos_read
  14cd:0150  ADD SP,0xc
  14cd:0153  OR AX,AX
  14cd:0155  JZ 0x1000:4e41 ; -> LAB_14cd_0171
  14cd:0157  PUSH word ptr [BP + -0x2]
  14cd:015a  CALLF 0x1000:132d ; -> _dos_close
  14cd:015f  ADD SP,0x2
  14cd:0162  PUSH word ptr [BP + -0x4]
  14cd:0165  CALLF 0x1000:13d8 ; -> _dos_freemem
  14cd:016a  ADD SP,0x2
  14cd:016d  MOV AL,0x3
  14cd:016f  JMP 0x1000:4e87 ; -> LAB_14cd_01b7
  14cd:0171  MOV AX,word ptr [BP + -0x8]
  14cd:0174  ADD word ptr [BP + -0xc],AX
  14cd:0177  CMP word ptr [BP + -0x8],0x4000
  14cd:017c  JZ 0x1000:4e0a ; -> LAB_14cd_013a
  14cd:017e  PUSH word ptr [BP + -0x2]
  14cd:0181  CALLF 0x1000:132d ; -> _dos_close
  14cd:0186  ADD SP,0x2
  14cd:0189  PUSH DS
  14cd:018a  PUSH 0xc0
  14cd:018d  MOV AX,[0x96] ; -> CTVoicePtr
  14cd:0190  ADD AX,0x3
  14cd:0193  PUSH word ptr [0x98] ; -> LAB_2729_0098
  14cd:0197  PUSH AX
  14cd:0198  CALLF 0x1000:d73b ; -> SEqual
  14cd:019d  ADD SP,0x8
  14cd:01a0  MOV AH,0x0
  14cd:01a2  OR AX,AX
  14cd:01a4  JNZ 0x1000:4e85 ; -> LAB_14cd_01b5
  14cd:01a6  PUSH word ptr [BP + -0x4]
  14cd:01a9  CALLF 0x1000:13d8 ; -> _dos_freemem
  14cd:01ae  ADD SP,0x2
  14cd:01b1  MOV AL,0x4
  14cd:01b3  JMP 0x1000:4e87 ; -> LAB_14cd_01b7
  14cd:01b5  MOV AL,0x0
  14cd:01b7  LEAVE
  14cd:01b8  RETF
;; ==== 14cd:01b9 LoadVOC  ; LoadVOC(char*, unsigned char**)
  14cd:01b9  PUSH BP
  14cd:01ba  MOV BP,SP
  14cd:01bc  SUB SP,0xc
  14cd:01bf  LES BX,[BP + 0xa]
  14cd:01c2  MOV word ptr ES:[BX + 0x2],0x0
  14cd:01c8  MOV word ptr ES:[BX],0x0
  14cd:01cd  PUSH SS
  14cd:01ce  LEA AX,[BP + -0x2]
  14cd:01d1  PUSH AX
  14cd:01d2  PUSH 0x1
  14cd:01d4  PUSH word ptr [BP + 0x8]
  14cd:01d7  PUSH word ptr [BP + 0x6]
  14cd:01da  CALLF 0x1000:13ee ; -> _dos_open
  14cd:01df  ADD SP,0xa
  14cd:01e2  OR AX,AX
  14cd:01e4  JZ 0x1000:4ebb ; -> LAB_14cd_01eb
  14cd:01e6  MOV AL,0x1
  14cd:01e8  JMP 0x1000:4fb0 ; -> LAB_14cd_02e0
  14cd:01eb  PUSH 0x0
  14cd:01ed  PUSH 0x10
  14cd:01ef  PUSH word ptr [BP + -0x2]
  14cd:01f2  CALLF 0x1000:3494 ; -> filelength
  14cd:01f7  ADD SP,0x2
  14cd:01fa  PUSH DX
  14cd:01fb  PUSH AX
  14cd:01fc  CALLF 0x1000:157b ; -> LDIV@
  14cd:0201  INC AX
  14cd:0202  MOV word ptr [BP + -0x4],AX
  14cd:0205  PUSH SS
  14cd:0206  LEA AX,[BP + -0x6]
  14cd:0209  PUSH AX
  14cd:020a  PUSH word ptr [BP + -0x4]
  14cd:020d  CALLF 0x1000:2504 ; -> _dos_allocmem
  14cd:0212  ADD SP,0x6
  14cd:0215  OR AX,AX
  14cd:0217  JZ 0x1000:4ef9 ; -> LAB_14cd_0229
  14cd:0219  PUSH word ptr [BP + -0x2]
  14cd:021c  CALLF 0x1000:132d ; -> _dos_close
  14cd:0221  ADD SP,0x2
  14cd:0224  MOV AL,0x2
  14cd:0226  JMP 0x1000:4fb0 ; -> LAB_14cd_02e0
  14cd:0229  MOV AX,word ptr [BP + -0x6]
  14cd:022c  LES BX,[BP + 0xa]
  14cd:022f  MOV word ptr ES:[BX + 0x2],AX
  14cd:0233  MOV word ptr ES:[BX],0x0
  14cd:0238  LES BX,[BP + 0xa]
  14cd:023b  MOV AX,word ptr ES:[BX + 0x2]
  14cd:023f  MOV DX,word ptr ES:[BX]
  14cd:0242  MOV word ptr [BP + -0xa],AX
  14cd:0245  MOV word ptr [BP + -0xc],DX
  14cd:0248  PUSH SS
  14cd:0249  LEA AX,[BP + -0x8]
  14cd:024c  PUSH AX
  14cd:024d  PUSH 0x4000
  14cd:0250  PUSH word ptr [BP + -0xa]
  14cd:0253  PUSH word ptr [BP + -0xc]
  14cd:0256  PUSH word ptr [BP + -0x2]
  14cd:0259  CALLF 0x1000:1424 ; -> _dos_read
  14cd:025e  ADD SP,0xc
  14cd:0261  OR AX,AX
  14cd:0263  JZ 0x1000:4f5d ; -> LAB_14cd_028d
  14cd:0265  PUSH word ptr [BP + -0x6]
  14cd:0268  CALLF 0x1000:13d8 ; -> _dos_freemem
  14cd:026d  ADD SP,0x2
  14cd:0270  PUSH word ptr [BP + -0x2]
  14cd:0273  CALLF 0x1000:132d ; -> _dos_close
  14cd:0278  ADD SP,0x2
  14cd:027b  LES BX,[BP + 0xa]
  14cd:027e  MOV word ptr ES:[BX + 0x2],0x0
  14cd:0284  MOV word ptr ES:[BX],0x0
  14cd:0289  MOV AL,0x3
  14cd:028b  JMP 0x1000:4fb0 ; -> LAB_14cd_02e0
  14cd:028d  MOV AX,word ptr [BP + -0x8]
  14cd:0290  ADD word ptr [BP + -0xc],AX
  14cd:0293  CMP word ptr [BP + -0x8],0x4000
  14cd:0298  JZ 0x1000:4f18 ; -> LAB_14cd_0248
  14cd:029a  PUSH word ptr [BP + -0x2]
  14cd:029d  CALLF 0x1000:132d ; -> _dos_close
  14cd:02a2  ADD SP,0x2
  14cd:02a5  PUSH DS
  14cd:02a6  PUSH 0xc9
  14cd:02a9  LES BX,[BP + 0xa]
  14cd:02ac  PUSH word ptr ES:[BX + 0x2]
  14cd:02b0  PUSH word ptr ES:[BX]
  14cd:02b3  CALLF 0x1000:d73b ; -> SEqual
  14cd:02b8  ADD SP,0x8
  14cd:02bb  MOV AH,0x0
  14cd:02bd  OR AX,AX
  14cd:02bf  JNZ 0x1000:4fae ; -> LAB_14cd_02de
  14cd:02c1  PUSH word ptr [BP + -0x6]
  14cd:02c4  CALLF 0x1000:13d8 ; -> _dos_freemem
  14cd:02c9  ADD SP,0x2
  14cd:02cc  LES BX,[BP + 0xa]
  14cd:02cf  MOV word ptr ES:[BX + 0x2],0x0
  14cd:02d5  MOV word ptr ES:[BX],0x0
  14cd:02da  MOV AL,0x4
  14cd:02dc  JMP 0x1000:4fb0 ; -> LAB_14cd_02e0
  14cd:02de  MOV AL,0x0
  14cd:02e0  LEAVE
  14cd:02e1  RETF
;; ==== 14cd:02e2 DestroyVOC  ; DestroyVOC(unsigned char**)
  14cd:02e2  PUSH BP
  14cd:02e3  MOV BP,SP
  14cd:02e5  LES BX,[BP + 0x6]
  14cd:02e8  PUSH word ptr ES:[BX + 0x2]
  14cd:02ec  CALLF 0x1000:13d8 ; -> _dos_freemem
  14cd:02f1  ADD SP,0x2
  14cd:02f4  LES BX,[BP + 0x6]
  14cd:02f7  MOV word ptr ES:[BX + 0x2],0x0
  14cd:02fd  MOV word ptr ES:[BX],0x0
  14cd:0302  POP BP
  14cd:0303  RETF
;; ==== 14cd:0304 InitCTVSound  ; InitCTVSound(char*, unsigned int, unsigned int)
  14cd:0304  PUSH BP
  14cd:0305  MOV BP,SP
  14cd:0307  SUB SP,0x102
  14cd:030b  PUSH word ptr [BP + 0x8]
  14cd:030e  PUSH word ptr [BP + 0x6]
  14cd:0311  PUSH DS
  14cd:0312  PUSH 0x170
  14cd:0315  PUSH SS
  14cd:0316  LEA AX,[BP + 0xfefe]
  14cd:031a  PUSH AX
  14cd:031b  CALLF 0x1000:4333 ; -> sprintf
  14cd:0320  ADD SP,0xc
  14cd:0323  PUSH SS
  14cd:0324  LEA AX,[BP + 0xfefe]
  14cd:0328  PUSH AX
  14cd:0329  PUSH CS
  14cd:032a  CALL 0x1000:4d8f ; -> LoadCTVoice
  14cd:032d  ADD SP,0x4
  14cd:0330  MOV byte ptr [BP + -0x1],AL
  14cd:0333  CMP byte ptr [BP + -0x1],0x0
  14cd:0337  JZ 0x1000:500e ; -> LAB_14cd_033e
  14cd:0339  MOV AL,byte ptr [BP + -0x1]
  14cd:033c  JMP 0x1000:504c ; -> LAB_14cd_037c
  14cd:033e  PUSH CS
  14cd:033f  CALL 0x1000:4cda ; -> InitCTVoice
  14cd:0342  MOV byte ptr [BP + -0x1],AL
  14cd:0345  CMP byte ptr [BP + -0x1],0x0
  14cd:0349  JZ 0x1000:5022 ; -> LAB_14cd_0352
  14cd:034b  MOV AL,byte ptr [BP + -0x1]
  14cd:034e  ADD AL,0x4
  14cd:0350  JMP 0x1000:504c ; -> LAB_14cd_037c
  14cd:0352  PUSH word ptr [BP + 0xa]
  14cd:0355  PUSH CS
  14cd:0356  CALL 0x1000:4d07 ; -> CTVoiceSetBase
  14cd:0359  ADD SP,0x2
  14cd:035c  PUSH word ptr [BP + 0xc]
  14cd:035f  PUSH CS
  14cd:0360  CALL 0x1000:4d5d ; -> CTVoiceSetInt
  14cd:0363  ADD SP,0x2
  14cd:0366  PUSH DS
  14cd:0367  PUSH 0x9e
  14cd:036a  PUSH CS
  14cd:036b  CALL 0x1000:4d6c ; -> CTVoiceSetStatusAdr
  14cd:036e  ADD SP,0x4
  14cd:0371  PUSH 0x1
  14cd:0373  PUSH CS
  14cd:0374  CALL 0x1000:4d16 ; -> CTVoiceSpeaker
  14cd:0377  ADD SP,0x2
  14cd:037a  MOV AL,0x0
  14cd:037c  LEAVE
  14cd:037d  RETF
;; ==== 14cd:037e DeInitCTVSound  ; DeInitCTVSound()
  14cd:037e  PUSH BP
  14cd:037f  MOV BP,SP
  14cd:0381  PUSH CS
  14cd:0382  CALL 0x1000:4d51 ; -> CTVoiceStop
  14cd:0385  PUSH 0x0
  14cd:0387  PUSH CS
  14cd:0388  CALL 0x1000:4d16 ; -> CTVoiceSpeaker
  14cd:038b  ADD SP,0x2
  14cd:038e  PUSH CS
  14cd:038f  CALL 0x1000:4cef ; -> DeInitCTVoice
  14cd:0392  POP BP
  14cd:0393  RETF
;; ==== 14cd:0394 CTVPlaySound  ; CTVPlaySound(unsigned char*)
  14cd:0394  PUSH BP
  14cd:0395  MOV BP,SP
  14cd:0397  MOV AX,word ptr [BP + 0x6]
  14cd:039a  OR AX,word ptr [BP + 0x8]
  14cd:039d  JZ 0x1000:507c ; -> LAB_14cd_03ac
  14cd:039f  PUSH word ptr [BP + 0x8]
  14cd:03a2  PUSH word ptr [BP + 0x6]
  14cd:03a5  PUSH CS
  14cd:03a6  CALL 0x1000:4d25 ; -> CTVoicePlay
  14cd:03a9  ADD SP,0x4
  14cd:03ac  POP BP
  14cd:03ad  RETF
;; ==== 14cd:03ae CTVSoundCheck  ; CTVSoundCheck()
  14cd:03ae  PUSH BP
  14cd:03af  MOV BP,SP
  14cd:03b1  MOV AL,[0x9e] ; -> CTVoiceStatus
  14cd:03b4  POP BP
  14cd:03b5  RETF
;; ==== 14cd:03b6 AutodetectBlaster  ; AutodetectBlaster(unsigned int*, unsigned int*, char*, int)
  14cd:03b6  PUSH BP
  14cd:03b7  MOV BP,SP
  14cd:03b9  SUB SP,0xa
  14cd:03bc  MOV byte ptr [BP + -0x9],0x1
  14cd:03c0  LES BX,[BP + 0x6]
  14cd:03c3  MOV word ptr ES:[BX],0x220
  14cd:03c8  LES BX,[BP + 0xa]
  14cd:03cb  MOV word ptr ES:[BX],0x5
  14cd:03d0  PUSH word ptr [BP + 0x12]
  14cd:03d3  PUSH word ptr [BP + 0x10]
  14cd:03d6  PUSH word ptr [BP + 0xe]
  14cd:03d9  PUSH DS
  14cd:03da  PUSH 0x184
  14cd:03dd  CALLF 0x1000:d6c9 ; -> SCopy
  14cd:03e2  ADD SP,0xa
  14cd:03e5  PUSH DS
  14cd:03e6  PUSH 0x189
  14cd:03e9  CALLF 0x1000:3a5f ; -> getenv
  14cd:03ee  ADD SP,0x4
  14cd:03f1  MOV word ptr [BP + -0x2],DX
  14cd:03f4  MOV word ptr [BP + -0x4],AX
  14cd:03f7  MOV AX,word ptr [BP + -0x4]
  14cd:03fa  OR AX,word ptr [BP + -0x2]
  14cd:03fd  JNZ 0x1000:50d2 ; -> LAB_14cd_0402
  14cd:03ff  JMP 0x1000:518e ; -> LAB_14cd_04be
  14cd:0402  MOV AX,word ptr [BP + -0x2]
  14cd:0405  MOV DX,word ptr [BP + -0x4]
  14cd:0408  MOV word ptr [BP + -0x6],AX
  14cd:040b  MOV word ptr [BP + -0x8],DX
  14cd:040e  JMP 0x1000:50e3 ; -> LAB_14cd_0413
  14cd:0410  INC word ptr [BP + -0x8]
  14cd:0413  LES BX,[BP + -0x8]
  14cd:0416  CMP byte ptr ES:[BX],0x0
  14cd:041a  JZ 0x1000:50f5 ; -> LAB_14cd_0425
  14cd:041c  LES BX,[BP + -0x8]
  14cd:041f  CMP byte ptr ES:[BX],0x41
  14cd:0423  JNZ 0x1000:50e0 ; -> LAB_14cd_0410
  14cd:0425  LES BX,[BP + -0x8]
  14cd:0428  CMP byte ptr ES:[BX],0x41
  14cd:042c  JNZ 0x1000:5143 ; -> LAB_14cd_0473
  14cd:042e  LES BX,[BP + -0x8]
  14cd:0431  MOV AL,byte ptr ES:[BX + 0x1]
  14cd:0435  CBW
  14cd:0436  MOV DX,0x64
  14cd:0439  IMUL DX
  14cd:043b  LES BX,[BP + -0x8]
  14cd:043e  PUSH AX
  14cd:043f  MOV AL,byte ptr ES:[BX + 0x2]
  14cd:0443  CBW
  14cd:0444  MOV DX,0xa
  14cd:0447  IMUL DX
  14cd:0449  MOV DX,AX
  14cd:044b  POP AX
  14cd:044c  ADD AX,DX
  14cd:044e  LES BX,[BP + -0x8]
  14cd:0451  PUSH AX
  14cd:0452  MOV AL,byte ptr ES:[BX + 0x3]
  14cd:0456  CBW
  14cd:0457  MOV DX,AX
  14cd:0459  POP AX
  14cd:045a  ADD AX,DX
  14cd:045c  SHL AX,0x4
  14cd:045f  ADD AX,0xa5e0
  14cd:0462  MOV BX,0xa
  14cd:0465  CWD
  14cd:0466  IDIV BX
  14cd:0468  ADD AX,0x210
  14cd:046b  LES BX,[BP + 0x6]
  14cd:046e  MOV word ptr ES:[BX],AX
  14cd:0471  JMP 0x1000:5147 ; -> LAB_14cd_0477
  14cd:0473  MOV byte ptr [BP + -0x9],0x0
  14cd:0477  MOV AX,word ptr [BP + -0x2]
  14cd:047a  MOV DX,word ptr [BP + -0x4]
  14cd:047d  MOV word ptr [BP + -0x6],AX
  14cd:0480  MOV word ptr [BP + -0x8],DX
  14cd:0483  JMP 0x1000:5158 ; -> LAB_14cd_0488
  14cd:0485  INC word ptr [BP + -0x8]
  14cd:0488  LES BX,[BP + -0x8]
  14cd:048b  CMP byte ptr ES:[BX],0x0
  14cd:048f  JZ 0x1000:516a ; -> LAB_14cd_049a
  14cd:0491  LES BX,[BP + -0x8]
  14cd:0494  CMP byte ptr ES:[BX],0x49
  14cd:0498  JNZ 0x1000:5155 ; -> LAB_14cd_0485
  14cd:049a  LES BX,[BP + -0x8]
  14cd:049d  CMP byte ptr ES:[BX],0x49
  14cd:04a1  JNZ 0x1000:5186 ; -> LAB_14cd_04b6
  14cd:04a3  LES BX,[BP + -0x8]
  14cd:04a6  MOV AL,byte ptr ES:[BX + 0x1]
  14cd:04aa  CBW
  14cd:04ab  ADD AX,0xffd0
  14cd:04ae  LES BX,[BP + 0xa]
  14cd:04b1  MOV word ptr ES:[BX],AX
  14cd:04b4  JMP 0x1000:5192 ; -> LAB_14cd_04c2
  14cd:04b6  MOV byte ptr [BP + -0x9],0x0
  14cd:04ba  JMP 0x1000:5192 ; -> LAB_14cd_04c2
  14cd:04be  MOV byte ptr [BP + -0x9],0x0
  14cd:04c2  PUSH DS
  14cd:04c3  PUSH 0x191
  14cd:04c6  CALLF 0x1000:3a5f ; -> getenv
  14cd:04cb  ADD SP,0x4
  14cd:04ce  MOV word ptr [BP + -0x2],DX
  14cd:04d1  MOV word ptr [BP + -0x4],AX
  14cd:04d4  MOV AX,word ptr [BP + -0x4]
  14cd:04d7  OR AX,word ptr [BP + -0x2]
  14cd:04da  JZ 0x1000:51c5 ; -> LAB_14cd_04f5
  14cd:04dc  PUSH word ptr [BP + 0x12]
  14cd:04df  PUSH word ptr [BP + 0x10]
  14cd:04e2  PUSH word ptr [BP + 0xe]
  14cd:04e5  PUSH word ptr [BP + -0x2]
  14cd:04e8  PUSH word ptr [BP + -0x4]
  14cd:04eb  CALLF 0x1000:d6c9 ; -> SCopy
  14cd:04f0  ADD SP,0xa
  14cd:04f3  JMP 0x1000:51c9 ; -> LAB_14cd_04f9
  14cd:04f5  MOV byte ptr [BP + -0x9],0x0
  14cd:04f9  MOV AL,byte ptr [BP + -0x9]
  14cd:04fc  LEAVE
  14cd:04fd  RETF
