"""Synthetic free tree. Every link, owner slot, size, canary and write is observed."""
from cpu_cases import *
from random import Random

CALLS=('insertSpan','detachSpan','rightmostBlock','searchSpan')
HEAD=AREA+16

def fixtures():
    random=Random(0x8abfcd4)
    small=[[3],[4,2],[4,6],[4,2,6],[4,2,6,3],[8,2,10,7,5,6],
           [9,1,13,2,5,7,6,10,16],[1]*6,[8,4,12,4,4,8,8,12]]
    trees=small+[random.sample(range(1,24),i) for i in range(3,14)]
    trees+=[list(range(20,0,-1)),list(range(1,21)),[2]*18+[4]]
    for seq in trees:
        # Only the headers are traversed. Use distinct slots with random
        # non-link data to detect writes outside the expected tree fields.
        count=len(seq)
        slots=[AREA+64+32*i for i in range(count)]
        random.shuffle(slots)
        payload=bytearray(random.randbytes(128+count*32))
        sizes=dict(zip(slots,(k*64 for k in seq)))
        def put(buf,site,value):
            assert AREA<=site<=AREA+len(buf)-4
            struct.pack_into('<I',buf,site-AREA,value)
        def get(site,buf=None):return struct.unpack_from('<I',buf if buf is not None else payload,site-AREA)[0]
        def validate(buf,active):
            seen=set()
            def visit(owner):
                p=get(owner,buf)
                if not p:return []
                assert p in active and p not in seen and get(p+16,buf)==owner
                seen.add(p)
                assert get(p,buf)==sizes[p]
                return visit(p+8)+[p]+visit(p+12)
            ordered=visit(HEAD)
            assert seen==set(active)
            assert [sizes[k] for k in ordered]==sorted(sizes[k] for k in active)
            return ordered
        def call(name,args,changes,kind,expect=None):
            after=bytearray(payload)
            for p,x in changes:put(after,p,x)
            return Case(name,AREA,args,bytes(payload),bytes(after),
                        tuple((p,x,4) for p,x in changes),kind,expect)
        put(payload,HEAD,0)
        for p,size in sizes.items():put(payload,p,size)
        for j,p in enumerate(slots):
            cursor=HEAD
            while get(cursor):
                parent=get(cursor)
                cursor=parent+(8 if sizes[p]<sizes[parent] else 12)
            stores=[(p+12,0),(p+8,0)]
            if cursor==HEAD:
                stores.extend([(p+16,cursor),(cursor,p)])
                label='first'
            else:
                stores.extend([(cursor,p),(p+16,cursor)])
                label='tie' if sizes[p]==sizes[parent] else 'less' if cursor==parent+8 else 'greater'
            c=call('insertSpan',(p,HEAD),stores,label)
            ordered=validate(c.after,slots[:j+1])
            yield c
            payload[:]=c.after
        for p in slots:
            a,b,owner=[get(p+k) for k in (8,12,16)]
            if not (a and b):
                t=a or b
                stores=[(owner,t)]
                if t:stores.append((t+16,owner))
                mode='one-left' if a else 'one-right' if b else 'leaf'
            else:
                replacement=ordered[ordered.index(p)-1]
                if replacement==a:
                    stores=[(a+12,b),(b+16,a+12),(a+16,owner),(owner,a)]
                    mode='direct-predecessor'
                else:
                    t=replacement
                    field=get(t+16)
                    left=get(t+8)
                    stores=[(field,left)]
                    if left:stores.append((left+16,field))
                    stores.extend([(t+8,a),(t+12,b),(t+16,owner),(b+16,t+12),(a+16,t+8),(owner,t)])
                    mode='move-child' if left else 'deep-predecessor'
            c=call('detachSpan',(p,),stores,mode)
            validate(c.after,set(slots)-{p})
            yield c
        root=get(HEAD)
        yield call('rightmostBlock',(root,),[],'maximum',ordered[-1])
        for requested in (0,1,12,55,56,57,120,121,184,185,512,1024,1800):
            cutoff=(max(requested,12)+8+63)&~63
            eligible=[p for p in ordered if sizes[p]>=cutoff]
            best=eligible[0] if eligible else 0
            if seq==list(range(20,0,-1)) and cutoff<=6*64:
                # The 15th inspected node (size 384) is the smallest one
                # inspected when a candidate was already available.
                best=slots[14]
            # For duplicate keys insertion goes to the right. The first
            # equal-sized eligible node is the best among identical fits.
            yield call('searchSpan',(root,requested),[],'rounded-search',best)

def replay(n):
    return check_cases(n,fixtures(),CALLS,[Path(__file__)],
        'Synthetic free headers and tree links. No allocation from a live heap or game memory.')
if __name__=='__main__':run('span-tree',replay)
