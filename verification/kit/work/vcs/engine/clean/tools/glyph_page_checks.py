"""Readable test data for the font page, delimiter, color and lookup functions."""
from offline_checks import *
from frame_index_checks import Case
import jump_tables
from collections import Counter

ENTRY=('useTokenColor','tokenCharacter','foldCode','firstGlyph','secondGlyph','ensureGlyphs')
ALL=ENTRY+('setTokenColor','member_0897412c','readHalf_08afd768','readHalf_08afd770')
def fold(code):return code-32 if 97<=code<=122 or 224<=code<=254 and code!=247 else code
def fixtures(shift=0):
    # GP points into the same segment as the alternate palette byte.
    region=0x08bada40+shift
    ptr=region+48
    palette={119:(255,255,255),116:(30,255,255),104:(30,255,255),114:(174,0,0),
             103:(75,151,75),98:(77,155,210),89:(237,130,180),121:(237,130,180),
             112:(151,82,197),108:(0,0,0)}
    for alt,alpha,k in product([0,1,255],[0,97,255],[*range(256),0x172,0xffff,0x10059,0xffffffff]):
        before=bytearray(range(96));before[32]=alt
        before[76:80]=bytes([31,56,89,alpha])
        after=before.copy()
        if k in palette:after[76:79]=bytes(palette[89] if k==114 and alt else palette[k])
        yield Case('useTokenColor',region,(ptr,k),bytes(before),bytes(after),(),
            'palette' if k in palette else 'palette_ignored')
    base=0x08bf0400
    for a,b,k in product([0,126],[0,126],[*range(256),0x172,0xffff,0xd801]):
        x=struct.pack('<HHHH',a,k,b,0xbee0)
        yield Case('tokenCharacter',base,(base,base),x,x,(),'delimiter',k if a==b==126 else 0)
    for k in [*range(257),0x172,0xff80,0xffff]:
        x=struct.pack('<HH',k,0xbeef)
        yield Case('foldCode',base,(base+2,base),x,struct.pack('<HH',fold(k),0xbeef),(),'fold')
    main=[32,33,64,35,90,65,123,192,215,222,230,254,0xff80,63,64,97,0xe9]
    alt=[0xf00,0x451,0x65,0x41,0x64,0x64]
    keys=[*range(32,132),*range(221,258),0x451,0xf00,0x7fff,0xff80,0xffff]
    for style in [0,1,2,-1]:
        page=base+16;first=base+0x200;second=base+0x300
        data=bytearray([0xc3]*0x400)
        struct.pack_into('<4HIIb',data,16,len(main),len(alt),48,72,first,second,style)
        for loc,rows in ((first,main),(second,alt)):
            for i,k in enumerate(rows):
                struct.pack_into('<hhh4H',data,loc-base+14*i,-2,7,3,14,k,i*2,9)
        def resolve(key):
            k=fold(key) if style==2 else key
            if 0<=k-32<len(main) and main[k-32]==k:return first+14*(k-32)
            return first+14*main.index(k) if k in main else 0
        baseline=bytes(data)
        for k in keys:
            yield Case('firstGlyph',base,(page,k),baseline,baseline,(),'primary',resolve(k))
            yield Case('secondGlyph',base,(page,k),baseline,baseline,(),'alternate',
                       second+14*alt.index(k) if k in alt else 0)
        for i in range(0,len(keys),14):
            vals=keys[i:i+14]+[0,0x7fff,0]
            prev=data.copy();future=data.copy()
            for j,k in enumerate(vals):
                want=k if not k or j>=len(vals)-3 or resolve(k) else 63 if style==0 else 0xff80
                struct.pack_into('<H',prev,64+2*j,k)
                struct.pack_into('<H',future,64+2*j,want)
            yield Case('ensureGlyphs',base,(page,base+64),bytes(prev),bytes(future),(),'fallback')
        yield Case('ensureGlyphs',base,(page,0),baseline,baseline,(),'null')
    # Deliberately padded descriptor to test the missing lower bound without
    # crossing an allocation. A control byte must be parsed before lookup.
    x=bytearray(0x300)
    p=base+0x200
    struct.pack_into('<4HIIb',x,0,1,0,12,16,p,0,0)
    for k in (1,9,30,31):
        pos=p+(k-32)*14
        struct.pack_into('<H',x,pos+8-base,k)
        yield Case('firstGlyph',base,(base,k),bytes(x),bytes(x),(),'below_space',pos)
def replay(n):
    _,engine,s,targets=start(n)
    m=Guest(engine,0x08b70000,0x100000)
    m.r[28]=BASE+Reference().gp
    tables=read(OUT/f'build-{n:04d}/tables.json')
    t=tables['useTokenColor']
    image=jump_tables.image({'useTokenColor':t},BASE)
    assert t['address']==0x08b7e100 and len(image)==132
    assert s['alternateRed']==0x08bada60
    m.put(t['address'],image)
    sp=m.r[29]
    counts=Counter();calls=Counter();cases=[]
    for f in fixtures():
        m.put(f.address,f.before)
        got=m.run(s[f.name],*f.args)
        if f.result is not None:assert got==f.result,(f.name,f.group,f.args,hx(got),hx(f.result))
        assert m.r[29]==sp and m.get(f.address,len(f.before))==f.after,(f.name,f.group,f.args)
        counts[f.group]+=1;calls[f.name]+=1
        cases.append((f.name,f.args,sha(f.before),sha(f.after),f.result))
    assert m.get(t['address'],len(image))==image
    cov=coverage(m,s,targets,ALL)
    assert len(cov['matched'])==len(ALL)
    return dict(**cov,cases=digest(cases),calls=dict(calls),tests=dict(counts),case_table=sha(image),
                body_hash=filehash(Path(__file__)),scope='Synthetic padded allocations and checked switch table in the US lift. No graphics submission or pixels.')
if __name__=='__main__':run('glyph-page',replay)
