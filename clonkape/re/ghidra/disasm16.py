# Disassemble a range of an overlay/resident segment with capstone, undoing
# Borland FPU emulator interrupts (INT 34h-3Bh = ESC D8-DF, INT 3Dh = FWAIT)
# and naming far call targets and DGROUP strings.
# usage: dis.py OUTDIR SEG START END    (SEG 3200/3300 overlays, else resident)
import sys,struct,re,capstone
out,seg,a,b=sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4],16)
exe=open(out+'/../../original/CLONK.EXE','rb').read() if False else None
syms={}
for l in open(out+'/syms2.txt'):
    p=l.split(' ',2); syms[p[0]]=p[1]
strs={}
for l in open(out+'/strings.txt',encoding='latin1'):
    x,v=l.rstrip('\n').split('\t',1); strs[int(x[5:],16)]=v
if seg in ('3200','3300'): code=bytearray(open('%s/ovl_%s.bin'%(out,seg),'rb').read())
else:
    exe=open(sys.argv[5],'rb').read(); base=0x1a00+(int(seg,16)-0x1000)*16; code=bytearray(exe[base:base+0x10000])
i=0
while i<len(code)-1:
    if code[i]==0xcd and 0x34<=code[i+1]<=0x3b: code[i]=0x9b; code[i+1]=0xd8+code[i+1]-0x34
    elif code[i]==0xcd and code[i+1]==0x3d: code[i]=0x90; code[i+1]=0x9b
    i+=1
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_16)
for ins in md.disasm(bytes(code[a:b]),a):
    s='%04x  %-6s %s'%(ins.address,ins.mnemonic,ins.op_str)
    if ins.mnemonic=='lcall':
        m=re.match(r'0x([0-9a-f]+):?,? ?0x([0-9a-f]+)',ins.op_str.replace(', ',':'))
        if m:
            sg=int(m.group(1),16)
            if seg not in ('3200','3300'): sg+=0x1000
            s+='   ; '+syms.get('%04x:%04x'%(sg,int(m.group(2),16)),'?')
    if ins.mnemonic=='call': 
        try: s+='   ; '+syms.get('%s:%04x'%(seg,int(ins.op_str,16)),'')
        except: pass
    for h in re.findall(r'0x([0-9a-f]{3,4})\b',ins.op_str):
        if int(h,16) in strs: s+='   ; "%s"'%strs[int(h,16)][1:40]
    print(s)
