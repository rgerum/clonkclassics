#!/usr/bin/env python3
"""Dump the dialog and menu templates of a PE file as text.
Usage: dlgdump.py FILE.exe|.dll"""
import struct, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import peres

CLS = {0x80: 'BUTTON', 0x81: 'EDIT', 0x82: 'STATIC', 0x83: 'LISTBOX', 0x84: 'SCROLLBAR', 0x85: 'COMBOBOX'}

def sz_or_ord(d, p):
    w = struct.unpack_from('<H', d, p)[0]
    if w == 0: return '', p + 2
    if w == 0xffff: return struct.unpack_from('<H', d, p + 2)[0], p + 4
    e = p
    while struct.unpack_from('<H', d, e)[0]: e += 2
    return d[p:e].decode('utf-16le'), e + 2

def dialog(d):
    ex = struct.unpack_from('<HH', d, 0) == (1, 0xffff)
    if ex:
        _, _, helpid, exstyle, style, n, x, y, cx, cy = struct.unpack_from('<HHIIIHhhhh', d, 0); p = 26
    else:
        style, exstyle, n, x, y, cx, cy = struct.unpack_from('<IIHhhhh', d, 0); p = 18
    menu, p = sz_or_ord(d, p); cls, p = sz_or_ord(d, p); title, p = sz_or_ord(d, p)
    font = ''
    if style & 0x40:
        if ex:
            pt, wt, it, cs = struct.unpack_from('<HHBB', d, p); p += 6
        else:
            pt = struct.unpack_from('<H', d, p)[0]; p += 2
        fn, p = sz_or_ord(d, p); font = f'{fn} {pt}'
    out = [f'DIALOG {x},{y},{cx},{cy} style=0x{style:08x} ex=0x{exstyle:x} title={title!r} font={font!r}']
    for i in range(n):
        p = (p + 3) & ~3
        if ex:
            hid, exs, st, x, y, cx, cy, cid = struct.unpack_from('<IIIhhhhI', d, p); p += 24
        else:
            st, exs, x, y, cx, cy, cid = struct.unpack_from('<IIhhhhH', d, p); p += 18
        c, p = sz_or_ord(d, p); t, p = sz_or_ord(d, p)
        extra = struct.unpack_from('<H', d, p)[0]; p += 2 + extra
        out.append(f'  {CLS.get(c, c):<18} id={cid:<6} {x},{y},{cx},{cy} style=0x{st:08x} text={t!r}')
    return '\n'.join(out)

for (t, n, lang), data in peres.load(sys.argv[1]):
    if t == 5:
        print(f'--- dialog {n}'); print(dialog(data))
