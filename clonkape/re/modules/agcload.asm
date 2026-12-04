;; ==== 151c:000e LoadAGC2PageOld  ; LoadAGC2PageOld(char*, unsigned char, int, int, unsigned int*, unsigned int*, unsigned char*, unsigned char*)
  151c:000e  PUSH BP
  151c:000f  MOV BP,SP
  151c:0011  SUB SP,0x31a
  151c:0015  MOV AX,word ptr [BP + 0x1e]
  151c:0018  MOV DX,word ptr [BP + 0x1c]
  151c:001b  MOV word ptr [BP + -0x8],AX
  151c:001e  MOV word ptr [BP + -0xa],DX
  151c:0021  PUSH SS
  151c:0022  LEA AX,[BP + -0xc]
  151c:0025  PUSH AX
  151c:0026  PUSH word ptr [BP + 0x8]
  151c:0029  PUSH word ptr [BP + 0x6]
  151c:002c  CALLF 0x1000:d89d ; -> DOSOpen
  151c:0031  ADD SP,0x8
  151c:0034  MOV AH,0x0
  151c:0036  OR AX,AX
  151c:0038  JNZ 0x1000:51ff ; -> LAB_151c_003f
  151c:003a  MOV AL,0x2
  151c:003c  JMP 0x1000:54b2 ; -> LAB_151c_02f2
  151c:003f  PUSH 0x309
  151c:0042  PUSH SS
  151c:0043  LEA AX,[BP + 0xfce6]
  151c:0047  PUSH AX
  151c:0048  PUSH word ptr [BP + -0xc]
  151c:004b  CALLF 0x1000:d8f9 ; -> DOSRead
  151c:0050  ADD SP,0x8
  151c:0053  MOV AH,0x0
  151c:0055  OR AX,AX
  151c:0057  JNZ 0x1000:5229 ; -> LAB_151c_0069
  151c:0059  PUSH word ptr [BP + -0xc]
  151c:005c  CALLF 0x1000:d8eb ; -> DOSClose
  151c:0061  ADD SP,0x2
  151c:0064  MOV AL,0x3
  151c:0066  JMP 0x1000:54b2 ; -> LAB_151c_02f2
  151c:0069  PUSH DS
  151c:006a  PUSH 0x198
  151c:006d  PUSH SS
  151c:006e  LEA AX,[BP + 0xfce6]
  151c:0072  PUSH AX
  151c:0073  CALLF 0x1000:d73b ; -> SEqual
  151c:0078  ADD SP,0x8
  151c:007b  MOV AH,0x0
  151c:007d  OR AX,AX
  151c:007f  JNZ 0x1000:5251 ; -> LAB_151c_0091
  151c:0081  PUSH word ptr [BP + -0xc]
  151c:0084  CALLF 0x1000:d8eb ; -> DOSClose
  151c:0089  ADD SP,0x2
  151c:008c  MOV AL,0x4
  151c:008e  JMP 0x1000:54b2 ; -> LAB_151c_02f2
  151c:0091  MOV AL,byte ptr [BP + 0xfce9]
  151c:0095  MOV AH,0x0
  151c:0097  MOV DX,0xa
  151c:009a  IMUL DX
  151c:009c  MOV DL,byte ptr [BP + 0xfcea]
  151c:00a0  MOV DH,0x0
  151c:00a2  ADD AX,DX
  151c:00a4  CMP AX,0xa
  151c:00a7  JLE 0x1000:5279 ; -> LAB_151c_00b9
  151c:00a9  PUSH word ptr [BP + -0xc]
  151c:00ac  CALLF 0x1000:d8eb ; -> DOSClose
  151c:00b1  ADD SP,0x2
  151c:00b4  MOV AL,0x1
  151c:00b6  JMP 0x1000:54b2 ; -> LAB_151c_02f2
  151c:00b9  MOV AL,byte ptr [BP + 0xa]
  151c:00bc  PUSH AX
  151c:00bd  CALLF 0x1000:0308 ; -> LPage
  151c:00c2  ADD SP,0x2
  151c:00c5  PUSH word ptr [BP + 0xfceb]
  151c:00c9  CALLF 0x1000:18f4 ; -> _bnew_qui
  151c:00ce  ADD SP,0x2
  151c:00d1  MOV word ptr [BP + -0x2],DX
  151c:00d4  MOV word ptr [BP + -0x4],AX
  151c:00d7  OR AX,DX
  151c:00d9  JZ 0x1000:529e ; -> LAB_151c_00de
  151c:00db  JMP 0x1000:5361 ; -> LAB_151c_01a1
  151c:00de  MOV word ptr [BP + -0x10],0x0
  151c:00e3  JMP 0x1000:5352 ; -> LAB_151c_0192
  151c:00e6  MOV word ptr [BP + -0xe],0x0
  151c:00eb  JMP 0x1000:5343 ; -> LAB_151c_0183
  151c:00ee  PUSH 0x1
  151c:00f0  PUSH SS
  151c:00f1  LEA AX,[BP + -0x5]
  151c:00f4  PUSH AX
  151c:00f5  PUSH word ptr [BP + -0xc]
  151c:00f8  CALLF 0x1000:d8f9 ; -> DOSRead
  151c:00fd  ADD SP,0x8
  151c:0100  MOV AH,0x0
  151c:0102  OR AX,AX
  151c:0104  JNZ 0x1000:52d6 ; -> LAB_151c_0116
  151c:0106  PUSH word ptr [BP + -0xc]
  151c:0109  CALLF 0x1000:d8eb ; -> DOSClose
  151c:010e  ADD SP,0x2
  151c:0111  MOV AL,0x3
  151c:0113  JMP 0x1000:54b2 ; -> LAB_151c_02f2
  151c:0116  MOV AX,word ptr [BP + -0xa]
  151c:0119  OR AX,word ptr [BP + -0x8]
  151c:011c  JZ 0x1000:5326 ; -> LAB_151c_0166
  151c:011e  LES BX,[BP + -0xa]
  151c:0121  CMP byte ptr ES:[BX],0x0
  151c:0125  JZ 0x1000:5326 ; -> LAB_151c_0166
  151c:0127  LES BX,[BP + -0xa]
  151c:012a  MOV AL,byte ptr [BP + -0x5]
  151c:012d  XOR AL,byte ptr ES:[BX]
  151c:0130  PUSH AX
  151c:0131  MOV AX,word ptr [BP + 0xe]
  151c:0134  ADD AX,word ptr [BP + -0x10]
  151c:0137  PUSH AX
  151c:0138  MOV AX,word ptr [BP + 0xc]
  151c:013b  ADD AX,word ptr [BP + -0xe]
  151c:013e  PUSH AX
  151c:013f  CALLF 0x1000:e6fe ; -> SPixF
  151c:0144  ADD SP,0x6
  151c:0147  INC word ptr [BP + -0xa]
  151c:014a  LES BX,[BP + -0xa]
  151c:014d  MOV AL,byte ptr ES:[BX]
  151c:0150  MOV AH,0x0
  151c:0152  OR AX,AX
  151c:0154  JNZ 0x1000:5340 ; -> LAB_151c_0180
  151c:0156  MOV AX,word ptr [BP + 0x1e]
  151c:0159  MOV DX,word ptr [BP + 0x1c]
  151c:015c  MOV word ptr [BP + -0x8],AX
  151c:015f  MOV word ptr [BP + -0xa],DX
  151c:0162  JMP 0x1000:5340 ; -> LAB_151c_0180
  151c:0166  MOV AL,byte ptr [BP + -0x5]
  151c:0169  PUSH AX
  151c:016a  MOV AX,word ptr [BP + 0xe]
  151c:016d  ADD AX,word ptr [BP + -0x10]
  151c:0170  PUSH AX
  151c:0171  MOV AX,word ptr [BP + 0xc]
  151c:0174  ADD AX,word ptr [BP + -0xe]
  151c:0177  PUSH AX
  151c:0178  CALLF 0x1000:e6fe ; -> SPixF
  151c:017d  ADD SP,0x6
  151c:0180  INC word ptr [BP + -0xe]
  151c:0183  MOV AX,word ptr [BP + -0xe]
  151c:0186  CMP AX,word ptr [BP + 0xfceb]
  151c:018a  JNC 0x1000:534f ; -> LAB_151c_018f
  151c:018c  JMP 0x1000:52ae ; -> LAB_151c_00ee
  151c:018f  INC word ptr [BP + -0x10]
  151c:0192  MOV AX,word ptr [BP + -0x10]
  151c:0195  CMP AX,word ptr [BP + 0xfced]
  151c:0199  JNC 0x1000:535e ; -> LAB_151c_019e
  151c:019b  JMP 0x1000:52a6 ; -> LAB_151c_00e6
  151c:019e  JMP 0x1000:544b ; -> LAB_151c_028b
  151c:01a1  MOV word ptr [BP + -0x10],0x0
  151c:01a6  JMP 0x1000:5431 ; -> LAB_151c_0271
  151c:01a9  PUSH word ptr [BP + 0xfceb]
  151c:01ad  PUSH word ptr [BP + -0x2]
  151c:01b0  PUSH word ptr [BP + -0x4]
  151c:01b3  PUSH word ptr [BP + -0xc]
  151c:01b6  CALLF 0x1000:d8f9 ; -> DOSRead
  151c:01bb  ADD SP,0x8
  151c:01be  MOV AH,0x0
  151c:01c0  OR AX,AX
  151c:01c2  JNZ 0x1000:53a2 ; -> LAB_151c_01e2
  151c:01c4  PUSH word ptr [BP + -0xc]
  151c:01c7  CALLF 0x1000:d8eb ; -> DOSClose
  151c:01cc  ADD SP,0x2
  151c:01cf  PUSH word ptr [BP + -0x2]
  151c:01d2  PUSH word ptr [BP + -0x4]
  151c:01d5  CALLF 0x1000:131b ; -> _bdele_qnv
  151c:01da  ADD SP,0x4
  151c:01dd  MOV AL,0x3
  151c:01df  JMP 0x1000:54b2 ; -> LAB_151c_02f2
  151c:01e2  MOV word ptr [BP + -0xe],0x0
  151c:01e7  JMP 0x1000:5422 ; -> LAB_151c_0262
  151c:01e9  MOV AX,word ptr [BP + -0xa]
  151c:01ec  OR AX,word ptr [BP + -0x8]
  151c:01ef  JZ 0x1000:53ff ; -> LAB_151c_023f
  151c:01f1  LES BX,[BP + -0xa]
  151c:01f4  CMP byte ptr ES:[BX],0x0
  151c:01f8  JZ 0x1000:53ff ; -> LAB_151c_023f
  151c:01fa  LES BX,[BP + -0x4]
  151c:01fd  ADD BX,word ptr [BP + -0xe]
  151c:0200  MOV AL,byte ptr ES:[BX]
  151c:0203  LES BX,[BP + -0xa]
  151c:0206  XOR AL,byte ptr ES:[BX]
  151c:0209  PUSH AX
  151c:020a  MOV AX,word ptr [BP + 0xe]
  151c:020d  ADD AX,word ptr [BP + -0x10]
  151c:0210  PUSH AX
  151c:0211  MOV AX,word ptr [BP + 0xc]
  151c:0214  ADD AX,word ptr [BP + -0xe]
  151c:0217  PUSH AX
  151c:0218  CALLF 0x1000:e6fe ; -> SPixF
  151c:021d  ADD SP,0x6
  151c:0220  INC word ptr [BP + -0xa]
  151c:0223  LES BX,[BP + -0xa]
  151c:0226  MOV AL,byte ptr ES:[BX]
  151c:0229  MOV AH,0x0
  151c:022b  OR AX,AX
  151c:022d  JNZ 0x1000:541f ; -> LAB_151c_025f
  151c:022f  MOV AX,word ptr [BP + 0x1e]
  151c:0232  MOV DX,word ptr [BP + 0x1c]
  151c:0235  MOV word ptr [BP + -0x8],AX
  151c:0238  MOV word ptr [BP + -0xa],DX
  151c:023b  JMP 0x1000:541f ; -> LAB_151c_025f
  151c:023f  LES BX,[BP + -0x4]
  151c:0242  ADD BX,word ptr [BP + -0xe]
  151c:0245  MOV AL,byte ptr ES:[BX]
  151c:0248  PUSH AX
  151c:0249  MOV AX,word ptr [BP + 0xe]
  151c:024c  ADD AX,word ptr [BP + -0x10]
  151c:024f  PUSH AX
  151c:0250  MOV AX,word ptr [BP + 0xc]
  151c:0253  ADD AX,word ptr [BP + -0xe]
  151c:0256  PUSH AX
  151c:0257  CALLF 0x1000:e6fe ; -> SPixF
  151c:025c  ADD SP,0x6
  151c:025f  INC word ptr [BP + -0xe]
  151c:0262  MOV AX,word ptr [BP + -0xe]
  151c:0265  CMP AX,word ptr [BP + 0xfceb]
  151c:0269  JNC 0x1000:542e ; -> LAB_151c_026e
  151c:026b  JMP 0x1000:53a9 ; -> LAB_151c_01e9
  151c:026e  INC word ptr [BP + -0x10]
  151c:0271  MOV AX,word ptr [BP + -0x10]
  151c:0274  CMP AX,word ptr [BP + 0xfced]
  151c:0278  JNC 0x1000:543d ; -> LAB_151c_027d
  151c:027a  JMP 0x1000:5369 ; -> LAB_151c_01a9
  151c:027d  PUSH word ptr [BP + -0x2]
  151c:0280  PUSH word ptr [BP + -0x4]
  151c:0283  CALLF 0x1000:131b ; -> _bdele_qnv
  151c:0288  ADD SP,0x4
  151c:028b  PUSH word ptr [BP + -0xc]
  151c:028e  CALLF 0x1000:d8eb ; -> DOSClose
  151c:0293  ADD SP,0x2
  151c:0296  MOV AX,word ptr [BP + 0x18]
  151c:0299  OR AX,word ptr [BP + 0x1a]
  151c:029c  JZ 0x1000:5479 ; -> LAB_151c_02b9
  151c:029e  PUSH 0x0
  151c:02a0  PUSH 0x300
  151c:02a3  PUSH word ptr [BP + 0x1a]
  151c:02a6  PUSH word ptr [BP + 0x18]
  151c:02a9  PUSH SS
  151c:02aa  LEA AX,[BP + 0xfcef]
  151c:02ae  PUSH AX
  151c:02af  CALLF 0x1000:d640 ; -> MemCopy
  151c:02b4  ADD SP,0xc
  151c:02b7  JMP 0x1000:548c ; -> LAB_151c_02cc
  151c:02b9  PUSH SS
  151c:02ba  LEA AX,[BP + 0xfcef]
  151c:02be  PUSH AX
  151c:02bf  PUSH 0x100
  151c:02c2  PUSH 0x0
  151c:02c4  CALLF 0x1000:daca ; -> SetDAC
  151c:02c9  ADD SP,0x8
  151c:02cc  MOV AX,word ptr [BP + 0x10]
  151c:02cf  OR AX,word ptr [BP + 0x12]
  151c:02d2  JZ 0x1000:549e ; -> LAB_151c_02de
  151c:02d4  LES BX,[BP + 0x10]
  151c:02d7  MOV AX,word ptr [BP + 0xfceb]
  151c:02db  MOV word ptr ES:[BX],AX
  151c:02de  MOV AX,word ptr [BP + 0x14]
  151c:02e1  OR AX,word ptr [BP + 0x16]
  151c:02e4  JZ 0x1000:54b0 ; -> LAB_151c_02f0
  151c:02e6  LES BX,[BP + 0x14]
  151c:02e9  MOV AX,word ptr [BP + 0xfced]
  151c:02ed  MOV word ptr ES:[BX],AX
  151c:02f0  MOV AL,0x0
  151c:02f2  LEAVE
  151c:02f3  RETF
