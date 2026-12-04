# Split decomp.c / disasm.asm into one file per original module.
import re,sys,os
src,dst=sys.argv[1],sys.argv[2]
MOD={'1584':'clonk_bs','3300':'clonk','3200':'intro','14cd':'ct-voice','151c':'agcload','154b':'dsp-dtss',
     '1d32':'standard','1da8':'stdvga','1e7a':'svi','2331':'sprite','14c2':'vga4pge_c','1000':'rtl_and_vga4pge_asm'}
for fn,pat in (('decomp.c',r'// ==== (\w{4}):'),('disasm.asm',r';; ==== (\w{4}):')):
    outs={};cur=None
    for line in open(os.path.join(src,fn),encoding='latin1'):
        m=re.match(pat,line)
        if m: cur=MOD.get(m.group(1),'other')
        if cur:
            if cur not in outs: outs[cur]=open(os.path.join(dst,'%s.%s'%(cur,fn.split('.')[1])),'w')
            outs[cur].write(line)
