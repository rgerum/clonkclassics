#!/bin/sh
# Checks the binary core loaders against the original 4.07 data.
#
#   tests/test_cores.sh [c4dump] [scratch dir]
#
# Extracts every group file in original/ with tools/c4group.py, runs c4dump
# on every core file (C4DefCore.c4b, ActMap.c4b, C4Scenario.c4b,
# C4Player.c4b, *.c4o, *.c4m) and checks that
#   - each file loads (right size and core version),
#   - the version fields are as expected,
#   - all ids are printable (4 characters A-Z, 0-9, or NONE),
#   - the number of cores of each type is that of the 4.07 release,
#   - the definitions fit their Graphics.bmp (shape, picture, action facets),
#   - each action's NextAction index matches its NextActionName.
# Then prints a summary for a human to check: object names, scenario
# titles, player and crew names, material names.

set -e
cd "$(dirname "$0")/.."
C4DUMP=${1:-build/c4dump}
DATA=${2:-build/data}

if [ ! -x "$C4DUMP" ]; then
	echo "c4dump not found at $C4DUMP (cmake --build build-cores --target c4dump)" >&2
	exit 2
fi

mkdir -p "$DATA"
for f in original/*.c4g original/*.c4f original/*.c4p; do
	out="$DATA/$(basename "$f")"
	rm -rf "$out"
	python3 -I tools/c4group.py "$f" "$out" >/dev/null
done

DUMP="$DATA/cores.txt"
status=0
find "$DATA" \( -name '*.c4b' -o -name '*.c4o' -o -name '*.c4m' \) -print0 | sort -z \
	| xargs -0 "$C4DUMP" > "$DUMP" || status=1
if [ $status -ne 0 ]; then echo "FAIL: some cores did not load (see c4dump errors above)"; fi

python3 -I - "$DUMP" <<'EOF' || status=1
import os, re, struct, sys

cores = []  # (path, type, {field: value})
for line in open(sys.argv[1], encoding='utf-8'):
    line = line.rstrip('\n')
    m = re.match(r'# (.*): (\w+), (\d+) bytes$', line)
    if m:
        cores.append((m.group(1), m.group(2), {}))
    elif ' = ' in line and cores:
        k, v = line.split(' = ', 1)
        cores[-1][2][k] = v

fails = []
def fail(msg):
    fails.append(msg)

expect_count = {'C4DefCore': 145, 'ActMap': 58, 'C4Scenario': 36,
                'C4PlayerInfoCore': 8, 'C4ObjectInfoCore': 55, 'C4MaterialCore': 21}
expect_ver = {'C4DefCore': ('Ver1', 'Ver2', 1, 6), 'C4Scenario': ('Head.Ver1', 'Head.Ver2', 1, 6),
              'C4PlayerInfoCore': ('Ver1', 'Ver2', 0, 9), 'C4ObjectInfoCore': ('Ver1', 'Ver2', 0, 7),
              'C4MaterialCore': ('Ver1', 'Ver2', 0, 5)}
id_fields = re.compile(r'(^|\.)(id|BurnTurnTo|BuildTurnTo|Dig2Object|Blast2Object)$')
list_fields = re.compile(r'(^|\.)(Component|ReadyBase|ReadyVehic|ReadyMaterial|BuildKnowledge|'
                         r'HomeBaseMaterial|HomeBaseProduction|Magic|CreateObjects|ClearObjects|'
                         r'Vegetation|InEarth|FreeLife|EarthNest)$')
good_id = re.compile(r'^([A-Z0-9_]{4}|NONE)$')

counts = {}
for path, typ, f in cores:
    counts[typ] = counts.get(typ, 0) + 1
    if typ in expect_ver:
        k1, k2, v1, v2 = expect_ver[typ]
        if f.get(k1) != str(v1) or f.get(k2) != str(v2):
            fail('%s: version %s.%s, expected %d.%d' % (path, f.get(k1), f.get(k2), v1, v2))
    for k, v in f.items():
        if id_fields.search(k) and not good_id.match(v):
            fail('%s: %s = %r is not a printable id' % (path, k, v))
        if list_fields.search(k) and not k.startswith('Physical.'):
            for entry in filter(None, v.split(';')):
                i = entry.split('=')[0]
                if not good_id.match(i):
                    fail('%s: %s has id %r' % (path, k, i))
for typ, n in expect_count.items():
    if counts.get(typ, 0) != n:
        fail('%d %s files, expected %d' % (counts.get(typ, 0), typ, n))

by_path = {p: f for p, t, f in cores}

def bmp_size(dirn):
    for name in os.listdir(dirn):
        if name.lower() == 'graphics.bmp':
            w, h = struct.unpack_from('<ii', open(os.path.join(dirn, name), 'rb').read(26), 18)
            return w, abs(h)
    return None

# Definitions against their graphics
for path, typ, f in cores:
    if typ != 'C4DefCore':
        continue
    dirn = os.path.dirname(path)
    size = bmp_size(dirn)
    if not size:
        fail('%s: no Graphics.bmp' % dirn); continue
    W, H = size
    w, h = int(f['Shape.Wdt']), int(f['Shape.Hgt'])
    if not (0 < w <= W and 0 < h <= H):
        fail('%s: shape %dx%d does not fit Graphics.bmp %dx%d' % (path, w, h, W, H))
    px, py, pw, ph = map(int, f['PictureRect'].split(','))
    if pw > 0 and not (px >= 0 and py >= 0 and px + pw <= W and py + ph <= H):
        fail('%s: PictureRect %s outside Graphics.bmp %dx%d' % (path, f['PictureRect'], W, H))
    actmap = by_path.get(os.path.join(dirn, 'ActMap.c4b'))
    if actmap is None:
        continue
    acts = {}
    for k, v in actmap.items():
        m = re.match(r'Action(\d+)\.(\w+)$', k)
        if m:
            acts.setdefault(int(m.group(1)), {})[m.group(2)] = v
    names = [acts[i]['Name'] for i in sorted(acts)]
    for i in sorted(acts):
        a = acts[i]
        x, y, fw, fh, tx, ty = map(int, a['Facet'].split(','))
        n, dirs = int(a['Length']), max(int(a['Directions']), 1)
        if fw and not (x + fw * n <= W and y + fh * dirs <= H):
            fail('%s: action %s facet %s x%d x%d outside %dx%d' % (path, a['Name'], a['Facet'], n, dirs, W, H))
        nn, na = a['NextActionName'], int(a['NextAction'])
        expect = -2 if nn == 'Hold' else (names.index(nn) if nn in names else -1)
        if na != expect:
            fail('%s: action %s NextAction %d, expected %d (%s)' % (path, a['Name'], na, expect, nn))
        if a['ProcedureName'] not in ('', 'NONE') and a['Procedure'] == '-1':
            fail('%s: action %s procedure %s not resolved' % (path, a['Name'], a['ProcedureName']))

# Summary
def section(title):
    print('\n== ' + title)

section('Objects (id, name, shape, picture, category, value, mass)')
seen = set()
for path, typ, f in sorted(cores, key=lambda c: c[2].get('id', '')):
    if typ == 'C4DefCore' and path not in seen:
        seen.add(path)
        print('%s  %-28s %3sx%-3s pict %-14s cat %-7s value %-4s mass %s' % (
            f['id'], f['Name'], f['Shape.Wdt'], f['Shape.Hgt'], f['PictureRect'],
            f['Category'], f['Value'], f['Mass']))

section('Scenarios (title, map size x zoom, mode, players, icon)')
for path, typ, f in cores:
    if typ == 'C4Scenario':
        mw, mh, mz = (f['Landscape.' + k].split(',')[0] for k in ('MapWdt', 'MapHgt', 'MapZoom'))
        print('%-32s %3sx%-3s x%-2s mode %s maxplr %s icon %-2s %s' % (
            f['Head.Title'], mw, mh, mz, f['Game.Mode'], f['Head.MaxPlayer'], f['Head.Icon'],
            os.path.relpath(path, os.path.dirname(sys.argv[1]))))

section('Players (name, rank, score, rounds) and crew')
for path, typ, f in cores:
    if typ == 'C4PlayerInfoCore':
        crew = [c[2]['Name'] + ' (' + c[2]['RankName'] + ')' for c in cores
                if c[1] == 'C4ObjectInfoCore' and os.path.dirname(c[0]) == os.path.dirname(path)]
        print('%-10s %-12s score %-4s rounds %-3s %s: %s' % (
            f['Name'], f['RankName'], f['Score'], f['Rounds'],
            os.path.relpath(os.path.dirname(path), os.path.dirname(sys.argv[1])), ', '.join(crew)))

section('Materials (name, density, friction, chunk type, dig object)')
seen = set()
for path, typ, f in cores:
    if typ == 'C4MaterialCore' and f['Name'] not in seen:
        seen.add(f['Name'])
        print('%-10s density %-3s friction %-3s chunk %s dig2object %s' % (
            f['Name'], f['Density'], f['Friction'], f['MapChunkType'], f['Dig2Object']))

print()
for msg in fails:
    print('FAIL: ' + msg)
print('%d cores checked: %s' % (len(cores), ', '.join('%s %d' % kv for kv in sorted(counts.items()))))
sys.exit(1 if fails else 0)
EOF

if [ $status -eq 0 ]; then echo "test_cores: OK"; else echo "test_cores: FAILED"; fi
exit $status
