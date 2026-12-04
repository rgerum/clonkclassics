#!/usr/bin/env python3
"""List or extract Win32 PE resources (dialogs, bitmaps, strings, menus...).

Usage: peres.py FILE.exe|.dll            list resources
       peres.py FILE OUTDIR              extract each to OUTDIR/<type>/<name>_<lang>.bin
                                         (bitmaps get a BMP file header, strings a .txt)
"""
import os, struct, sys

TYPES = {1:'CURSOR',2:'BITMAP',3:'ICON',4:'MENU',5:'DIALOG',6:'STRING',7:'FONTDIR',8:'FONT',
         9:'ACCELERATOR',10:'RCDATA',11:'MESSAGETABLE',12:'GROUP_CURSOR',14:'GROUP_ICON',
         16:'VERSION',23:'HTML',24:'MANIFEST',240:'DLGINIT',241:'TOOLBAR'}

def load(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    nsec = struct.unpack_from('<H', d, pe + 6)[0]
    optsz = struct.unpack_from('<H', d, pe + 20)[0]
    opt = pe + 24
    rva_res = struct.unpack_from('<I', d, opt + 96 + 2 * 8)[0]
    secs = []
    for i in range(nsec):
        s = pe + 24 + optsz + 40 * i
        va, rsz, rptr = struct.unpack_from('<I', d, s + 12)[0], struct.unpack_from('<I', d, s + 16)[0], struct.unpack_from('<I', d, s + 20)[0]
        vsz = struct.unpack_from('<I', d, s + 8)[0]
        secs.append((va, max(vsz, rsz), rptr))
    def off(rva):
        for va, sz, p in secs:
            if va <= rva < va + sz: return rva - va + p
        raise ValueError(hex(rva))
    base = off(rva_res)
    def name(v):
        if v & 0x80000000:
            p = base + (v & 0x7fffffff); n = struct.unpack_from('<H', d, p)[0]
            return d[p + 2:p + 2 + 2 * n].decode('utf-16le')
        return v
    def walk(p, depth, path):
        n1, n2 = struct.unpack_from('<HH', d, p + 12)
        for i in range(n1 + n2):
            nm, o = struct.unpack_from('<II', d, p + 16 + 8 * i)
            if o & 0x80000000:
                yield from walk(base + (o & 0x7fffffff), depth + 1, path + [name(nm)])
            else:
                rva, sz = struct.unpack_from('<II', d, base + o)
                yield path + [name(nm)], d[off(rva):off(rva) + sz]
    return list(walk(base, 0, []))

def strings(blockid, data):
    out, p = [], 0
    for i in range(16):
        n = struct.unpack_from('<H', data, p)[0]; p += 2
        if n: out.append(((blockid - 1) * 16 + i, data[p:p + 2 * n].decode('utf-16le')))
        p += 2 * n
    return out

if __name__ == '__main__':
    res = load(sys.argv[1]); out = sys.argv[2] if len(sys.argv) > 2 else None
    for (t, n, lang), data in res:
        tn = TYPES.get(t, t)
        if not out:
            print(tn, n, lang, len(data)); continue
        dd = os.path.join(out, str(tn)); os.makedirs(dd, exist_ok=True)
        if tn == 'STRING':
            with open(os.path.join(out, 'strings.txt'), 'a', encoding='utf-8') as f:
                for i, s in strings(n, data): f.write(f'{i}\t{s!r}\n')
        elif tn == 'BITMAP':
            hdr = struct.unpack_from('<I', data, 0)[0]; bpp = struct.unpack_from('<H', data, 14)[0]
            ncol = struct.unpack_from('<I', data, 32)[0] or (1 << bpp if bpp <= 8 else 0)
            offbits = 14 + hdr + 4 * ncol
            open(os.path.join(dd, f'{n}.bmp'), 'wb').write(b'BM' + struct.pack('<IHHI', 14 + len(data), 0, 0, offbits) + data)
        else:
            open(os.path.join(dd, f'{n}_{lang}.bin'), 'wb').write(data)
