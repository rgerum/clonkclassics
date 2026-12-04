#!/usr/bin/env python3
"""Map decompiled functions to Clonk Planet 4.65 functions by shared string literals.

Usage: match_planet.py decomp/<binary>/index.tsv reference/planet465 > map.tsv
Then propagates names to callees/callers where a match is unique.
"""
import os, re, sys, collections

def planet_functions(root):
    """Yield (qualified name, file, set of string literals) for each function body."""
    head = re.compile(r'^[A-Za-z_][\w\s\*&:<>,]*?\b([A-Za-z_]\w*(?:::~?[A-Za-z_]\w*)?)\s*\([^;]*$')
    lit = re.compile(r'"((?:[^"\\]|\\.)*)"')
    for dp, _, fs in os.walk(root):
        for fn in fs:
            if not fn.lower().endswith(('.cpp', '.c', '.h')):
                continue
            path = os.path.join(dp, fn)
            lines = open(path, encoding='latin-1').read().split('\n')
            name, depth, strs = None, 0, set()
            for ln in lines:
                code = re.sub(r'//.*', '', ln)
                if depth == 0:
                    m = head.match(code)
                    if m and not code.lstrip().startswith(('if', 'else', 'return', '#')):
                        name, strs = m.group(1), set()
                for s in lit.findall(code):
                    if len(s) >= 4:
                        strs.add(s.replace('\\\\', '\\'))
                depth += code.count('{') - code.count('}')
                if depth <= 0 and '}' in code and name:
                    if strs:
                        yield name, os.path.relpath(path, root), strs
                    name, depth = None, 0

def main():
    index, root = sys.argv[1], sys.argv[2]
    pf = list(planet_functions(root))
    by_str = collections.defaultdict(set)
    for i, (_, _, ss) in enumerate(pf):
        for s in ss:
            by_str[s].add(i)
    print('address\tdecomp_name\tplanet_function\tfile\tshared\tscore')
    for row in open(index, encoding='latin-1').read().split('\n')[1:]:
        cols = row.split('\t')
        if len(cols) < 5 or not cols[4]:
            continue
        ds = set(s.replace('\\n', '\n') for s in cols[4].split(' | ') if len(s) >= 4)
        votes = collections.Counter()
        for s in ds:
            cands = by_str.get(s, ())
            for c in cands:
                votes[c] += 1.0 / len(cands)   # rare strings weigh more
        if not votes:
            continue
        best, score = votes.most_common(1)[0]
        name, f, ss = pf[best]
        shared = len(ds & ss)
        print(f'{cols[0]}\t{cols[1]}\t{name}\t{f}\t{shared}/{len(ds)}\t{score:.2f}')

main()
