"""Only the reviewed script notification handlers can enter this proof.
Their service acquisition graph is complete before the array reference.
The original v1 and shared-argument binders independently check the two spans.
"""
from disc import require
from snc_check import Source, Body, number
import struct
import shared_script

# Consumer address -> handlers with a direct call to that queue.
USERS={
    0x08ab9448:[0x08aeeff0],
    0x08ab953c:[0x08aef7d8],
    0x08ab8f3c:[0x08aef0dc],
    0x08ab9068:[0x08aef1c4],
    0x08ab9160:[0x08aef2b4],
    0x08aba104:[0x08aef3bc],
    0x08aba21c:[0x08aef8c4],
    0x08ab9c74:[0x08aef4c4,0x08aefa3c,0x08aefd50,0x08aeff60,0x08af0064],
    0x08ab9de8:[0x08aef5c8,0x08aefb40,0x08aefe54],
    0x08ab9f28:[0x08aef6d4,0x08aefc4c],
}
POST={p:k for k,group in USERS.items() for p in group}

def assemble(src,pc,fn,symbols,base):
    size=len(fn.data)
    require(pc in POST and src.registry[pc][1]==size and len(fn.refs)==13,'notification owner')
    words=[v for v, in struct.iter_unpack('<I',fn.data)]
    # All four forks are before the LUI at index 36. Check the real
    # delay slots, including the annulled GP load on the null-key path.
    branch={9:0x14a0000b,15:0x12400004,28:0x54800003,30:0x10000002}
    require(all(words[j]==v for j,v in branch.items()),'notification fork')
    require([words[j] for j in (10,16,29,31)]==[0x00808025,0,0x8f850000,0x34040000],'fork delay')
    for j,w in enumerate(words):
        if j in branch:continue
        op=w>>26
        if j in (12,17,25,34,42,len(words)-11):
            require(w==0x0c000000,'notification call')
        elif j==len(words)-2:require(w==0x03e00008,'notification return')
        elif op==0:require(w==0 or w&63 in (33,37),'unexpected special')
        else:require(op in (9,12,13,15,35,43),'unexpected branch or instruction')
    # The pointer reaches a3 in the actual JAL delay slot. Its upper
    # address remains in s3 until lw consumes the first parameter.
    require(words[36:38]==[0x3c130000,0x26740000] and words[43]==0x02803825,'array pointer')
    last={0x08ab9448:45,0x08ab953c:45,0x08ab8f3c:44,0x08ab9068:44,0x08ab9160:44,
          0x08aba104:47,0x08aba21c:47}.get(POST[pc],46)
    n=2 if last<=45 else 3 if last==47 else 3+USERS[POST[pc]].index(pc)
    if pc==0x08af0064:n=8
    require(words[41]==0x34060000+n and words[last]==(0x8e650000 if n==2 else 0x8e670000),
            'collector arity or last read')
    values=[0x08baf748,0x08abe278,0x089f620c,0x08baf748,0x08baf748,0x0886589c,0x08baab84,
            0x089f6390,0x08bc7408,0x08bc7408,0x0886589c,0x08bc7408,POST[pc]]
    sites=[1,12,17,20,21,25,29,34,36,37,42,last,len(words)-11]
    kinds=[7,4,4,7,7,4,7,4,5,6,4,6,4]
    for (offset,op,sym),index,kind,addr in zip(fn.refs,sites,kinds,values,strict=True):
        require((offset,op)==(index*4,kind) and sym in symbols and number(symbols[sym])==addr,'notification symbol')
    cut=36*4
    first=Body(fn.start,fn.data[:cut],fn.refs[:8])
    second=Body(fn.start+cut,fn.data[cut:],tuple((i-cut,k,v) for i,k,v in fn.refs[8:]))
    left,targets=Source.assemble(src,pc,first,symbols,base)
    right,refs=shared_script.shared(src,pc+cut,second,symbols,base)
    targets.update({str(int(i)+cut):v for i,v in refs.items()})
    require(len(targets)==13,'lost site')
    return left+right,targets
