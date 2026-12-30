"""Membership, callback and frame-tree behavior with no external hooks."""
from cpu_cases import *
from random import Random

MARK=0x08ad30d8
BIND=0x0885f334
BODIES=('attachClumpLevel','detachClumpLevel','visitModelObjects','markModelObject',
        'bindEachTree','bindLevelTree','firstLevelTree','findLevelTree','readWord_0896950c',
        'clumpTree','findChildTree','readWord_089694f8','visitChildren')

def fixtures(shift=0):
    rng=Random(0x86fc)
    for count in range(9):
        for repeat in range(4):
            self=AREA+32+repeat*4
            head=self+8
            data=bytearray(rng.randbytes(1024))
            nodes=[AREA+96+64*k for k in range(count+1)]
            rng.shuffle(nodes)
            extra=nodes.pop()
            chain=[head]+[p+28 for p in nodes]+[head]
            tree=AREA+864
            ids=[(-1,k,-2,-1)[(k+repeat)%4] for k in range(count)]
            trees=[tree+16*k if (k+repeat)%3 else 0 for k in range(count)]
            for j,site in enumerate(chain[:-1]):
                struct.pack_into('<II',data,site-AREA,chain[j+1],chain[j-1 if j else -2])
            for i,p in enumerate(nodes):
                struct.pack_into('<I',data,p+24-AREA,self)
                struct.pack_into('<h',data,p+40-AREA,ids[i])
                struct.pack_into('<I',data,p+44-AREA,trees[i])
            struct.pack_into('<I',data,extra+24-AREA,0)
            def row(name,args,writes,label,result=self):
                after=bytearray(data)
                for q,v,width in writes:
                    assert 0<=q-AREA<=len(data)-width
                    after[q-AREA:q-AREA+width]=v.to_bytes(width,'little')
                return Case(name,AREA,tuple(args),bytes(data),bytes(after),tuple(writes),label,result)
            yield row('attachClumpLevel',(self,extra),[
                (extra+28,chain[1],4),(extra+32,head,4),(chain[1]+4,extra+28,4),
                (head,extra+28,4),(extra+24,self,4)],'prepend' if count else 'first')
            for j,p in enumerate(nodes):
                # Detached entries retain both links. Owner is the cleared word.
                yield row('detachClumpLevel',(self,p),[
                    (chain[j],chain[j+2],4),(chain[j+2]+4,chain[j],4),(p+24,0,4)],
                    'only' if count==1 else 'head' if not j else 'tail' if j==count-1 else 'middle')
            model=(0,0x7fff,0x8001,0x1234ffff)[repeat]
            yield row('visitModelObjects',(self,MARK+shift,model),
                      [(p+40,model&0xffff,2) for p,i in zip(nodes,ids) if i==-1],'fill-unassigned')
            yield row('visitModelObjects',(self,BIND+shift,tree),[(p+44,tree,4) for p in nodes[:1]],'bind-first')
            yield row('firstLevelTree',(self,),[],'read-first',trees[0] if count else 0)
    # Root R has children A,B. A has C,D and C has E. A direct hit blocks
    # later siblings at that depth only. The table describes the precedence
    # independently of the recursive implementation, including a null result.
    for mask in range(64):
        data=bytearray(rng.randbytes(1536))
        self=AREA+16
        frames=[AREA+80+176*i for i in range(6)]
        def ptr(i):return frames[i] if i is not None else 0
        def tree(i):return (AREA+1152+56*i) if mask&(1<<i) else 0
        struct.pack_into('<I',data,self+4-AREA,ptr(0))
        for i,(child,sibling) in enumerate(((1,None),(3,2),(None,None),(5,4),(None,None),(None,None))):
            struct.pack_into('<II',data,frames[i]+144-AREA,ptr(child),ptr(sibling))
            struct.pack_into('<I',data,frames[i]+164-AREA,tree(i))
        result=next((tree(i) for i in (0,1,2,3,4,5) if tree(i)),0)
        yield Case('clumpTree',AREA,(self,),bytes(data),bytes(data),(),'tree-mask',result)

def replay(n):
    sym=read(OUT/f'build-{n:04d}/symbols.json')
    assert (int(sym['markModelObject'],16),int(sym['bindEachTree'],16))==(MARK,BIND)
    return check_cases(n,fixtures(),BODIES,[Path(__file__)],
                       'Guarded authored lists, indirect calls and trees. No allocator, game or hardware claim.')
if __name__=='__main__':run('clump',replay)
