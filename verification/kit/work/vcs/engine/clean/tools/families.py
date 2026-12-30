"""Conservative Allegrex source-family discovery for the fixed US reference.

A family is a search suggestion. Only a separate, whole-function source build
can qualify a member. The instruction stream is never used as C++ source.
"""
from __future__ import annotations
from objects import *
from dataclasses import dataclass
import argparse, csv
from collections import Counter, defaultdict

ROOT_FAMILY=OUT/'families'
# Primary owners of longer hand-written functions. Still counted in the census.
RESERVED=((0x08809000,0x0880a000),(0x088b0000,0x088b5310),
          (0x08954000,0x08958d00),(0x08aad000,0x08ab2000),
          (0x08abe000,0x08ac0000),(0x08ad3000,0x08ad9400))
MEMORY={32:1,33:2,35:4,36:1,37:2,40:1,41:2,43:4,49:4,57:4}
def read(p):return json.loads(p.read_bytes())
def digest(o):return sha(json.dumps(o,separators=(',',':'),sort_keys=True).encode())
def hx(pc):return '%08x'%pc
def verified(n):
    directory=OUT/f'build-{n:04d}'
    proof=read(directory/'reproduction.json')
    assert not proof['mismatches']
    for name in (directory.name,proof['other']):
        folder=OUT/name
        prefix='v2-' if int(name[6:])>=9 else ''
        audit=read(OUT/'audit'/(prefix+name+'.json'))
        assert audit['linked']==['08804000','0880c000']
        for k,h in audit['pins'].items():assert filehash(folder/(k+'.json'))==h
        assert filehash(folder/'functions.json')==filehash(directory/'functions.json')
    rows=read(directory/'functions.json')
    assert len({r['pc'] for r in rows})==len(rows)
    exact={int(r['pc'],16):r for r in rows if r['exact']}
    assert len(exact)==audit['exact'] and sum(r['stock'] for r in exact.values())==audit['bytes']
    return exact

def registry():
    path=OUT/'reference/functions.csv'
    assert filehash(path)=='50f539894fd496b3ff8868021303f0a8cc256301ce32786b686a861370e246f0'
    with path.open(encoding='utf-8',newline='') as f:
        return {int(r['pc'],16):r for r in csv.DictReader(f)}

def cohort(row):
    return (row['section']=='.text' and row['category']=='unknown' and
            row['pc']==row['canonical'] and row['contiguous_from_entry']=='True' and int(row['bytes'])<=128)

@dataclass(frozen=True)
class Operand:
    index:int
    role:str
    value:int
    kind:int=0
    segment:int=-1
    mate:int=-1
    def domain(self):
        if self.role in ('address','gp'):return 'object'
        return self.role
    def label(self):
        return f'{self.index*4:+d} {self.role}'
    def printable(self):
        return hx(self.value) if self.domain() in ('call','object') else self.value

@dataclass(frozen=True)
class Body:
    pc:int
    shape:tuple
    variables:tuple
    issues:tuple
    @property
    def key(self):return digest(self.shape)
    @property
    def size(self):return len(self.shape)*4
    def at(self,index):
        op=[x for x in self.variables if x.index==index]
        if len(op)!=1:raise Reject('missing operand')
        return op[0]
    def detail(self):
        return dict(pc=hx(self.pc),bytes=self.size,issues=list(self.issues),
                    operands=[[x.index*4,x.role,x.printable(),x.kind,x.segment,x.mate*4 if x.mate>=0 else None]
                              for x in self.variables])

def unify(a,b):
    """Match the typed values in both directions. Repeated occurrences,
    including an unchanged occurrence, must give one consistent substitution.
    A pair of different symbols must never collapse to a single candidate."""
    require(not a.issues and not b.issues,'unsupported member')
    require(a.shape==b.shape and len(a.variables)==len(b.variables),'shape or fixed operands')
    direct={};inverse={}
    for x,y in zip(a.variables,b.variables):
        require((x.index,x.role,x.kind,x.segment,x.mate)==(y.index,y.role,y.kind,y.segment,y.mate),
                'typed operand or relocation')
        left=(x.domain(),x.value)
        right=(y.domain(),y.value)
        require(direct.setdefault(left,right)==right,'one input has two replacements')
        require(inverse.setdefault(right,left)==left,'different inputs would alias')
    return {x.label():[x.printable(),y.printable()] for x,y in zip(a.variables,b.variables) if x.value!=y.value}

def paired(ref):
    # The original MIPS relocation order matters. Associate adjacent HI/LO
    # entries in the relocation table, even when instructions are interleaved.
    # Multiple-HI runs stay unclassified. Reused low halves require a separate
    # register lifetime proof. The primary linker still rechecks every site.
    rows=ref.rel['.text']
    pairs={}
    for k,((i,t),(j,u)) in enumerate(zip(rows,rows[1:])):
        if t&255!=5 or u!=t+1 or i>=j or (k and rows[k-1][1]&255==5):continue
        hi,lo=word(ref.text,i),word(ref.text,j)
        if hi>>26!=15 or (hi>>16&31)!=(lo>>21&31):continue
        seg=t>>16
        offset=((hi&65535)<<16)+signed16(lo)
        if seg>=len(ref.segments) or not 0<=offset<ref.segments[seg][5]:continue
        target=BASE+ref.segments[seg][2]+offset
        pairs[i]=(j,target);pairs[j]=(i,target)
    return pairs

class Inventory:
    def __init__(self,n,ceiling=4096):
        self.ref=ref=Reference()
        self.rows=registry()
        self.checked=verified(n)
        self.revision=n
        self.pairs=paired(ref)
        if n>=34:
            # Revision 34 includes a dedicated script relocation proof. Keep
            # previous grouping evidence and its original replays unchanged.
            self.script_pairs()
        self.groups=defaultdict(list)
        self.bodies={}
        self.ceiling=ceiling
        for pc,r in self.rows.items():
            size=int(r['bytes'])
            if r['section']!='.text' or r['contiguous_from_entry']!='True' or size>ceiling:continue
            item=self.classify(pc,size)
            self.bodies[pc]=item
            self.groups[item.key].append(pc)
    def script_pairs(self):
        ref=self.ref
        # A third relocation on a separately scheduled lw can be separated
        # from the matching address formation by one or more direct calls.
        for pc,r in self.rows.items():
            if r['section']!='.text' or r['contiguous_from_entry']!='True':continue
            start=pc-BASE;end=start+int(r['bytes'])
            relevant=[i for i in range(start,end,4) if (ref.fixes.get(i,0)&255) in (5,6)]
            if len(relevant)!=3:continue
            hi,a,b=relevant
            if self.pairs.get(hi)!=(a,ARGUMENTS) or b in self.pairs:continue
            if ref.fixes[b]!=0x10006 or signed16(word(ref.text,a))!=signed16(word(ref.text,b)):continue
            try:script_lifetime(ref.text[start:end],hi-start,a-start,b-start)
            except Reject:continue
            self.pairs[b]=(hi,ARGUMENTS)
    def classify(self,pc,size):
        ref=self.ref
        start=pc-BASE
        shape=[];variables=[];issues=set()
        for k in range(size//4):
            off=start+4*k
            w=word(ref.text,off)
            opcode=w>>26
            base=w>>21&31
            fix=ref.fixes.get(off,0);kind=fix&255
            seg=fix>>16 if fix else -1
            mate=-1;role='';v=None;static=w
            if kind==4 and opcode in (2,3) and seg==0:
                role='call' if opcode==3 else 'tail'
                v=BASE+4*(w&0x3ffffff);static=w&0xfc000000
                if v not in self.rows:issues.add('unknown direct destination')
                if opcode==2:issues.add('tail or internal jump')
            elif kind in (5,6):
                if off not in self.pairs:issues.add('unresolved address pair')
                else:
                    other,v=self.pairs[off]
                    if not start<=other<start+size:issues.add('cross-function address pair')
                    mate=(other-start)//4
                    role='address';static=w&0xffff0000
            elif fix:issues.add('other relocation')
            elif opcode in (2,3):issues.add('unrelocated jump')
            elif opcode in MEMORY or opcode in (8,9,10,11,12,13,14,15):
                if base==29:pass # fixed frame slots and stack size
                elif base==28 and opcode in (*MEMORY,8,9):
                    role='gp';v=BASE+ref.gp+signed16(w);static=w&0xffff0000
                    if not BASE<=v<BASE+ref.segments[1][2]+ref.segments[1][5]:issues.add('gp out of range')
                elif opcode in MEMORY:
                    role='field'+str(8*MEMORY[opcode]);v=signed16(w);static=w&0xffff0000
                    if v%MEMORY[opcode]:issues.add('unnatural field alignment')
                elif opcode==15:pass # whole unpaired high constant stays fixed
                else:
                    role='signed' if opcode<12 else 'unsigned'
                    v=signed16(w) if opcode<12 else w&65535;static=w&0xffff0000
            elif opcode in (1,4,5,6,7,20,21,22,23) or opcode==17 and base==8:
                # The actual relative displacement remains part of the shape.
                if not 0<=k+1+signed16(w)<size//4:issues.add('outside branch')
            elif opcode==0 and w&63==8 and base!=31:issues.add('indirect transfer')
            if role:variables.append(Operand(k,role,v,kind,seg,mate))
            shape.append((static,kind,seg,mate,role))
        return Body(pc,tuple(shape),tuple(variables),tuple(sorted(issues)))
    def pending(self,pc):
        return pc not in self.checked and not any(a<=pc<b for a,b in RESERVED)
    def report(self):
        rows=self.rows
        pool={p for p,r in rows.items() if p not in self.checked and cohort(r)}
        groups=[]; repeated=set();valid=set()
        for key,members in self.groups.items():
            if len(members)<2:continue
            unverified=[p for p in members if self.pending(p)]
            if not unverified:continue
            known=[p for p in members if p in self.checked]
            eligible=[p for p in unverified if not self.bodies[p].issues]
            exemplar=known[0] if known else eligible[0] if eligible else None
            good=[];errors={}
            for pc in eligible:
                try:
                    unify(self.bodies[exemplar],self.bodies[pc])
                    good.append(pc)
                except Reject as err:errors[hx(pc)]=str(err)
            repeated.update(pool.intersection(members))
            if len(good)+len(known)>1:valid.update(pool.intersection(good))
            size=self.bodies[members[0]].size
            groups.append(dict(id=key,size=size,verified=[hx(p) for p in known],
                provisional=hx(exemplar) if exemplar else None,ambiguous=errors,
                potential_bytes=size*len(good) if len(good)+len(known)>1 else 0,
                candidates=[hx(p) for p in good],
                members=[self.bodies[p].detail() for p in members]))
        groups.sort(key=lambda g:(-g['potential_bytes'],g['id']))
        def stat(pcs):return dict(functions=len(pcs),bytes=sum(int(rows[p]['bytes']) for p in pcs))
        return dict(revision=self.revision,reference=PIN['prx'],ceiling=self.ceiling,
                    classified=len(self.bodies),small_unclassified=stat(pool),
                    in_repeated_groups=stat(repeated),consistent_subset=stat(valid),
                    total_groups=len(groups),groups=groups,
                    assumptions='Candidate discovery only. No credit until independently rebuilt and linked.')
if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('--ceiling',type=int,default=4096)
    args.add_argument('--tag',default='scan')
    options=args.parse_args()
    inv=Inventory(options.revision,options.ceiling)
    result=inv.report()
    assert options.tag.replace('-','').isalnum()
    dump(ROOT_FAMILY/(options.tag+'-%04d.json'%options.revision),result)
    print({k:v for k,v in result.items() if k!='groups'})
    for g in result['groups'][:12]:print(g['provisional'],len(g['candidates']),g['size'],g['potential_bytes'])
