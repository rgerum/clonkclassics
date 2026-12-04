import re
BASIC={'v':'void','c':'char','i':'int','l':'long','s':'short','f':'float','d':'double','g':'long double','b':'bool'}
def parse_type(s,i,args):
    pre=''
    while s[i] in 'uzxw':
        pre+={'u':'unsigned ','z':'','x':'const ','w':'volatile '}[s[i]]; i+=1
    c=s[i]
    if c in 'npm':
        t,i=parse_type(s,i+1,args); return t+('*' if c in 'np' else '&'),i
    if c=='t':
        j=i+1
        while j<len(s) and s[j].isdigit(): j+=1
        return args[int(s[i+1:j])-1],j
    if c=='a':
        j=s.index('$',i); n=s[i+1:j]; t,k=parse_type(s,j+1,args); return '%s[%s]'%(t,n),k
    if c=='q':
        ps,k=parse_params(s,i+1,stop='$'); r,k=parse_type(s,k+1,args); return '%s(*)(%s)'%(r,', '.join(ps)),k
    if c.isdigit():
        j=i
        while s[j].isdigit(): j+=1
        n=int(s[i:j]); return pre+s[j:j+n],j+n
    if c=='e': return '...',i+1
    return pre+BASIC.get(c,'?'+c),i+1
def parse_params(s,i,stop=None):
    args=[]
    while i<len(s) and (stop is None or s[i]!=stop):
        t,i=parse_type(s,i,args); args.append(t)
    return args,i
def demangle(m):
    if not m.startswith('@'): return (m[1:] if m.startswith('_') else m),None
    mm=re.match(r'@(\w+)\$q(.*)',m)
    if not mm: return m.strip('@').replace('$','_'),None
    name,rest=mm.groups()
    try:
        ps,_=parse_params(rest,0)
        if ps==['void']: ps=[]
        return name,'%s(%s)'%(name,', '.join(ps))
    except Exception: return name,m
if __name__=='__main__':
    import sys
    seen={}
    rows=[]
    for line in open(sys.argv[1]):
        a,m=line.split()
        n,sig=demangle(m)
        if n.startswith('stub_'):
            n2,sig=demangle(n[5:]); n='stub_'+n2
        rows.append([a,n,sig or ''])
        seen[n]=seen.get(n,0)+1
    for r in rows:
        if seen[r[1]]>1: r[1]+='_'+r[0][:4]
        print('%s %s %s'%(r[0],r[1],r[2]))
