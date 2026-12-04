#!/usr/bin/env python3
"""List or extract Clonk 4 group files (.c4g/.c4f/.c4s/.c4d/.c4p ...).

A group is a gzip stream of: 204-byte scrambled header, N x 316-byte
entry records, then the entry data in order. Child groups nest the same way
(uncompressed). Usage: c4group.py FILE [OUTDIR]
"""
import gzip, os, struct, sys, time

def unscramble(b):
    b = bytearray(x ^ 237 for x in b)
    for i in range(0, len(b) - 2, 3):
        b[i], b[i + 2] = b[i + 2], b[i]
    return bytes(b)

def parse(data, off=0):
    head = unscramble(data[off:off + 204])
    assert head[:24] == b'RedWolf Design GrpFolder', head[:24]
    ver1, ver2, n = struct.unpack_from('<3i', head, 28)
    maker = head[40:71].split(b'\0')[0].decode('latin-1')
    p, entries = off + 204, []
    for _ in range(n):
        e = data[p:p + 316]; p += 316
        name = e[:257].split(b'\0')[0].decode('latin-1')
        packed, child, size, esize, eoff, t = struct.unpack_from('<6i', e, 260)
        entries.append((name, child, size, eoff, t))
    base = p
    return (ver1, ver2, maker), [(n, c, s, base + o, t) for n, c, s, o, t in entries]

def walk(data, off, prefix, out, depth=0):
    info, entries = parse(data, off)
    if depth == 0:
        print(f'# version {info[0]}.{info[1]}, maker "{info[2]}", {len(entries)} entries')
    for name, child, size, at, t in entries:
        path = prefix + name
        print(f'{"  " * depth}{name}{"/" if child else ""}  {size}  {time.strftime("%Y-%m-%d", time.gmtime(t))}')
        if child:
            walk(data, at, path + '/', out, depth + 1)
        elif out:
            dest = os.path.join(out, path)
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            open(dest, 'wb').write(data[at:at + size])

data = open(sys.argv[1], 'rb').read()
if data[:2] == b'\x1f\x8b':
    data = gzip.decompress(data)
walk(data, 0, '', sys.argv[2] if len(sys.argv) > 2 else None)
