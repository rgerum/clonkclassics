import struct,sys
d=open(sys.argv[1],'rb').read()
base=154512
h=d[base:base+64]
(magic,ver,nsz,ncnt,tcnt,mcnt,scnt,gcnt,modcnt,lcnt,sccnt,lncnt,sfcnt,segcnt,corcnt)=struct.unpack('<HHIHHHHHHHHHHHH',h[:32])
print(hex(magic),hex(ver),nsz,ncnt,tcnt,mcnt,scnt,gcnt,modcnt,lcnt,sccnt,lncnt,sfcnt,segcnt,corcnt, file=sys.stderr)
names=d[len(d)-nsz:].split(b'\0')
def nm(i): return names[i-1].decode('latin1') if 0<i<=len(names) else '?%d'%i
ext=struct.unpack('<H',h[0x2e:0x30])[0]
for hs in (0x30+ext, 0x30, 0x40):
    p=base+hs
    recs=[struct.unpack('<HHHHB',d[p+9*i:p+9*i+9]) for i in range(scnt)]
    ok=sum(1 for r in recs if 0<r[0]<=ncnt)
    print('try',hex(hs),ok,file=sys.stderr)
    if ok>scnt*0.95: break
for (n,t,off,seg,cls) in recs:
    print('%04x:%04x %02x %s'%(seg+0x1000,off,cls,nm(n)))
mp=p+9*scnt
print('modules at',hex(mp-base),file=sys.stderr)
print(d[mp:mp+18*24].hex(),file=sys.stderr)
