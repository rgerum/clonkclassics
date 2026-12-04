# Extract Borland VROOMM overlays (relocated for load base 0x1000) and write a symbol map for Ghidra.
import struct,sys,re
exe,outdir=sys.argv[1],sys.argv[2]
d=open(exe,'rb').read()
H=struct.unpack('<H',d[8:10])[0]*16
img_end=(struct.unpack('<H',d[4:6])[0]-1)*512+struct.unpack('<H',d[2:4])[0]
assert d[img_end:img_end+4]==b'FBOV'
ovbase=img_end+16
# __SEGTABLE__: 8-byte entries (seg, maxoff, flags, minoff); overlay fixups hold index*8
sym={l.split()[2]:l.split()[0] for l in open(outdir+'/symbols.txt')}
def lin(a):
    sg,of=(int(x,16) for x in a.split(':')); return H+(sg-0x1000)*16+of
t0,t1=lin(sym['__SEGTABLE__']),lin(sym['__SEGTABEND__'])
segtab=[struct.unpack('<H',d[t:t+2])[0] for t in range(t0,t1,8)]
OVSEG={0x2716:0x3200,0x271b:0x3300}
stubmap={}
for stub,newseg in OVSEG.items():
    o=H+(stub-0x1000)*16
    fo,csz,rsz,nent=struct.unpack('<IHHH',d[o+4:o+14])
    code=bytearray(d[ovbase+fo:ovbase+fo+csz])
    fix=struct.unpack('<%dH'%(rsz//2),d[ovbase+fo+csz:ovbase+fo+csz+rsz])
    for f in fix:
        v=struct.unpack('<H',code[f:f+2])[0]
        assert v%8==0 and v//8<len(segtab), (hex(stub),f,v)
        v=segtab[v//8]+0x1000
        code[f:f+2]=struct.pack('<H',v)
    open('%s/ovl_%04x.bin'%(outdir,newseg),'wb').write(code)
    for i in range(nent):
        e=o+0x20+5*i; assert d[e:e+2]==b'\xcd\x3f'
        stubmap[(stub,0x20+5*i)]=struct.unpack('<H',d[e+2:e+4])[0]
    print('overlay %04x -> %04x code=%d fixups=%d entries=%d'%(stub,newseg,csz,len(fix),nent),file=sys.stderr)
syms=[]
for line in open(outdir+'/symbols.txt'):
    a,cls,name=line.split()
    seg,off=(int(x,16) for x in a.split(':'))
    if seg in OVSEG: seg=OVSEG[seg]
    syms.append((seg,off,name))
# stub entries: name them after their target
byaddr={(s,o):n for s,o,n in syms}
with open(outdir+'/ghidra_syms.txt','w') as w:
    for s,o,n in syms: w.write('%04x:%04x %s\n'%(s,o,n))
    for (stub,eo),tgt in stubmap.items():
        n=byaddr.get((OVSEG[stub],tgt),'ovl_%04x'%tgt)
        w.write('%04x:%04x stub_%s\n'%(stub,eo,n))
