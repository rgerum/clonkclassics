#!/bin/sh
# Builds the engine in a build directory and lists what keeps the clonk4-engine
# executable from linking, grouped by work package (docs/ARCHITECTURE.md):
#   - source files that do not compile,
#   - symbols that are referenced but defined nowhere.
#
#   tools/missing_symbols.sh [build-dir]        (default: build-missing)
#   MISSING_SYMBOLS_NOBUILD=1 tools/missing_symbols.sh build   (only link)
#
# Every object file that compiled is linked (not only the ones the static
# libraries would pull in), so the list is the complete set of missing
# definitions. Objects older than their source (the last compile failed)
# are left out and reported as not compiling.
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD=${1:-build-missing}
case "$BUILD" in /*) ;; *) BUILD="$ROOT/$BUILD" ;; esac
OUT="$BUILD/missing_symbols"
mkdir -p "$OUT"

# 1. Configure and build, continuing past errors
if [ -z "$MISSING_SYMBOLS_NOBUILD" ]; then
	if [ ! -f "$BUILD/CMakeCache.txt" ]; then
		cmake -S "$ROOT" -B "$BUILD" >"$OUT/configure.log" 2>&1 \
			|| { cat "$OUT/configure.log"; exit 2; }
	fi
	if [ -f "$BUILD/build.ninja" ]; then KEEP="-k 0"; else KEEP="-k"; fi
	TARGETS="c4engine"
	if cmake --build "$BUILD" --target help 2>/dev/null | grep -q clonk4-engine; then
		TARGETS="$TARGETS clonk4-engine"
	fi
	for t in $TARGETS; do
		cmake --build "$BUILD" --target $t -- $KEEP >>"$OUT/build.log" 2>&1
	done
fi

# 2. Link every compiled object
OBJS="$OUT/objects.txt"
STALE="$OUT/stale.txt"
: >"$OBJS"; : >"$STALE"
for dir in c4engine.dir clonk4-engine.dir; do
	[ -d "$BUILD/CMakeFiles/$dir" ] || continue
	find "$BUILD/CMakeFiles/$dir" -name '*.o' | while read -r o; do
		src="$ROOT/${o#"$BUILD/CMakeFiles/$dir/"}"; src="${src%.o}"
		if [ -f "$src" ] && [ "$src" -nt "$o" ]; then echo "$src" >>"$STALE"
		elif [ -f "$src" ]; then echo "$o" >>"$OBJS"; fi
	done
done
# Sources without any object (never compiled)
for src in "$ROOT"/src/standard/*.cpp "$ROOT"/src/engine/*.cpp "$ROOT"/src/platform/*.cpp; do
	[ -f "$src" ] || continue
	rel=${src#"$ROOT/"}
	if ! grep -q "/$rel.o\$" "$OBJS" && ! grep -qx "$src" "$STALE"; then echo "$src" >>"$STALE"; fi
done

LIBS="$(sdl2-config --libs 2>/dev/null || echo -L/opt/homebrew/lib -lSDL2) -lz"
# shellcheck disable=SC2046
c++ -o "$OUT/clonk4-engine-linktest" $(cat "$OBJS") $LIBS >"$OUT/link.log" 2>&1
LINKED=$?

# 3. Group by package
python3 -I - "$ROOT" "$OUT/link.log" "$STALE" "$LINKED" <<'PYEOF'
import os, re, subprocess, sys
root, linklog, stale, linked = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
eng = os.path.join(root, 'src', 'engine'); std = os.path.join(root, 'src', 'standard')

# Package table of docs/ARCHITECTURE.md: header -> package, .cpp -> package
hdr_pkg, cpp_pkg, pkg_name = {}, {}, {}
for line in open(os.path.join(root, 'docs', 'ARCHITECTURE.md'), encoding='utf-8'):
    m = re.match(r'\|\s*(\d)\.\s*([^|]*)\|([^|]*)\|([^|]*)\|', line)
    if not m: continue
    n = int(m.group(1)); pkg_name[n] = m.group(2).strip()
    for f in re.findall(r'`([^`]+)`', m.group(3)): cpp_pkg[f] = n
    for f in re.findall(r'`([^`]+)`', m.group(4)): hdr_pkg[f] = n
DONE = 0; pkg_name[DONE] = 'done before the packages (Standard, groups, cores)'
UNKNOWN = -1; pkg_name[UNKNOWN] = 'unknown owner / system or C++ runtime'

# The exceptions of ARCHITECTURE.md ("A function goes into the .cpp named
# after its header, with these exceptions")
movement = ['Contact','DoMotion','TargetBounds','ContactCheck','DoMovement','Stabilize',
            'CopyMotion','ForcePosition','ExecMovement']
exceptions = {}
for f in ['ClearCommands','ClearCommand','AddCommand','SetCommand']: exceptions['C4Object::'+f] = 6
for f in ['CallControl','ContainedControl','DirectCom']: exceptions['C4Object::'+f] = 6
for f in movement: exceptions['C4Object::'+f] = 4
exceptions['C4Object::Call'] = 7
exceptions['C4Game::ScriptCall'] = 7
for f in ['C4Group::SubReadDDB','C4Group::ReadDDBSection','GroupReadSurface','DeleteBitmap','Distance']:
    exceptions[f] = 1

# Declarations in the headers: (class::)name -> header
decl = {}
ident = re.compile(r'([A-Za-z_~][A-Za-z_0-9]*)\s*\(')
var = re.compile(r'^\s*(?:extern|static)\s+[^;()]*?([A-Za-z_][A-Za-z_0-9]*)\s*(?:\[[^;]*\])?\s*[;=,]')
for d in (eng, std, os.path.join(root, 'src', 'platform')):
    for h in sorted(os.listdir(d)):
        if not h.endswith('.h'): continue
        cls = None; depth = 0; clsdepth = None
        for line in open(os.path.join(d, h), encoding='latin-1'):
            code = line.split('//')[0]
            m = re.match(r'\s*(?:class|struct)\s+([A-Za-z_][A-Za-z_0-9]*)\b[^;]*$', code)
            if m and cls is None: cls = m.group(1); clsdepth = depth
            for name in ident.findall(code):
                if name in ('if','for','while','return','sizeof','CHECK_OFFSET','CHECK_SIZE','switch'): continue
                key = (cls + '::' + name) if cls else name
                decl.setdefault(key, h)
                break
            m = var.match(code)
            if m:
                key = (cls + '::' + m.group(1)) if cls else m.group(1)
                decl.setdefault(key, h)
            depth += code.count('{') - code.count('}')
            if cls is not None and depth <= clsdepth and '}' in code: cls = None

def package_of_header(h):
    if h in hdr_pkg: return hdr_pkg[h]
    return DONE

def package_of(name):
    base = name.split('(')[0].strip()
    base = re.sub(r'<.*>', '', base)
    if base.startswith('vtable for ') or base.startswith('typeinfo'): base = base.split(' ')[-1]
    parts = base.split('::')
    if len(parts) >= 2:
        q = parts[-2] + '::' + parts[-1]
        if parts[-1] == parts[-2] or parts[-1] == '~' + parts[-2]: q = parts[-2] + '::' + parts[-1]
    else:
        q = parts[-1]
    if q in exceptions: return exceptions[q], decl.get(q, '?')
    if q in decl: return package_of_header(decl[q]), decl[q]
    # Static member variable or a class we know: the class's header
    if len(parts) >= 2:
        for k, h in decl.items():
            if k.startswith(parts[-2] + '::'): return package_of_header(h), h
    return UNKNOWN, '?'

# Undefined symbols from the linker (ld64 and GNU ld formats)
syms = {}
text = open(linklog, encoding='latin-1').read()
for m in re.finditer(r'^\s*"([^"]+)", referenced from:\n((?:\s+.*\n)*?)(?=\s*"|\s*ld:|\Z)', text, re.M):
    refs = [r.strip() for r in m.group(2).splitlines() if r.strip() and r.strip() != '...']
    syms.setdefault(m.group(1), set()).update(refs)
for m in re.finditer(r"^(\S+?\.o)?.*undefined reference to [`']([^']+)'", text, re.M):
    syms.setdefault(m.group(2), set()).add(m.group(1) or '?')

def demangle(names):
    if not names: return {}
    raw = [n[1:] if sys.platform == 'darwin' and n.startswith('_') else n for n in names]
    try:
        out = subprocess.run(['c++filt'], input='\n'.join(raw), capture_output=True, text=True).stdout.splitlines()
    except OSError:
        out = raw
    return dict(zip(names, out if len(out) == len(raw) else raw))
dem = demangle(list(syms))

def short_ref(r):
    r = re.sub(r'\s*in\s+', ' ', r)
    m = re.search(r'([A-Za-z0-9_]+\.(?:cpp|c))\.o', r)
    return m.group(1) if m else os.path.basename(r.split()[-1]) if r.split() else r

groups = {}
for s, refs in syms.items():
    p, h = package_of(dem[s])
    groups.setdefault(p, []).append((dem[s], h, sorted({short_ref(r) for r in refs})))

# Sources that did not compile
failed = {}
for src in open(stale).read().split():
    b = os.path.basename(src)
    p = cpp_pkg.get(b, DONE if 'standard' in src or b.startswith('C4') else UNKNOWN)
    if 'platform' in src: p = cpp_pkg.get(b, UNKNOWN)
    failed.setdefault(p, []).append(os.path.relpath(src, root))

# Package sources that do not exist yet
for f, p in cpp_pkg.items():
    if not f.endswith('.cpp'): continue
    if not any(os.path.exists(os.path.join(root, 'src', d, f)) for d in ('engine', 'standard', 'platform')):
        failed.setdefault(p, []).append(f + ' (missing)')

total = sum(len(v) for v in groups.values())
print('clonk4-engine link test: %s' % ('OK, links' if linked == 0 and total == 0 else
      '%d undefined symbols, %d sources missing or not compiled' % (total, sum(len(v) for v in failed.values()))))
for p in sorted(set(groups) | set(failed)):
    print('\n== %s: %s' % ('package %d' % p if p > 0 else 'no package', pkg_name.get(p, '?')))
    for f in sorted(failed.get(p, [])):
        print('  %s: %s' % ('no source' if f.endswith('(missing)') else 'not compiled (error, or changed since the build)', f.replace(' (missing)', '')))
    for name, h, refs in sorted(groups.get(p, [])):
        more = ' +%d' % (len(refs) - 3) if len(refs) > 3 else ''
        print('  %-60s [%s] <- %s%s' % (name, h, ', '.join(refs[:3]), more))
if linked != 0 and total == 0:
    print('\nThe link failed for another reason; see', linklog)
PYEOF
echo
echo "Logs: $OUT (build.log, link.log)"
