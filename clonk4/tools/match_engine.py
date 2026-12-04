#!/usr/bin/env python3
"""Find functions in Clonk4.exe that are the same code as named functions in
Clonk.c4x (shared engine modules such as C4Group, the cores, the map creator).

Compares Ghidra decompiles after normalizing away addresses and names.
Usage: match_engine.py decomp/Clonk4.exe decomp/Clonk.c4x > map.tsv"""
import os, re, sys, difflib, collections

def norm(path):
    s = open(path, encoding='latin-1').read()
    s = '\n'.join(l for l in s.split('\n') if not l.startswith('//'))
    s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
    # the function's own header line differs (name/namespace): drop up to the first '{'
    s = s[s.find('{'):] if '{' in s else s
    s = re.sub(r'\b(FUN|DAT|LAB|PTR|s|u|switchD|caseD|thunk_FUN)_[0-9A-Za-z_]+', 'X', s)
    s = re.sub(r'\b[A-Za-z_][\w]*::[\w~]+', 'X', s)            # named methods
    s = re.sub(r'0x4[0-9a-f]{5}\b', 'A', s)                     # absolute addresses
    s = re.sub(r'\b(?!(?:if|while|for|return|do|else|switch|case|break|goto|int|char|void|uint|byte|bool|float|double|short|undefined\d*|code|this|param_\d+|[iupcbsfd]Var\d+|local_\w+|extraout_\w+|in_\w+|unaff_\w+)\b)[A-Za-z_]\w*\s*\(', 'X(', s)  # other named calls
    return re.sub(r'\s+', ' ', s).strip()

def load(d):
    rows = [l.split('\t') for l in open(os.path.join(d, 'index.tsv'), encoding='latin-1').read().split('\n')[1:] if l]
    return {r[0]: (r[1], int(r[2]), norm(os.path.join(d, 'functions', r[0] + '.c'))) for r in rows}

exe, c4x = load(sys.argv[1]), load(sys.argv[2])
c4x = {a: v for a, v in c4x.items() if a < '0042ee00'}           # engine game code only
by_hash = collections.defaultdict(list)
for a, (n, sz, t) in c4x.items(): by_hash[t].append(a)
print('exe_address\tengine_address\tengine_name\tsimilarity')
for a, (n, sz, t) in sorted(exe.items()):
    if len(t) < 60: continue                                     # trivial bodies match too much
    if t in by_hash and len(by_hash[t]) == 1:
        b = by_hash[t][0]; print(f'{a}\t{b}\t{c4x[b][0]}\t1.00'); continue
    best, br = None, 0
    for b, (n2, sz2, t2) in c4x.items():
        if abs(sz2 - sz) > max(16, sz // 5): continue
        sm = difflib.SequenceMatcher(None, t, t2, autojunk=False)
        if sm.real_quick_ratio() < 0.85 or sm.quick_ratio() < 0.85: continue
        r = sm.ratio()
        if r > br: best, br = b, r
    if best and br >= 0.85:
        print(f'{a}\t{best}\t{c4x[best][0]}\t{br:.2f}')
