"""Read-only VCS ULUS10160 v1.03 input identity and ELF inventory."""
from __future__ import annotations
from dataclasses import dataclass
from pathlib import Path
from collections import Counter
import hashlib, json, sqlite3, struct

if not __debug__:
    raise RuntimeError('Assertions are required for all clean builds')
ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT.parents[3]
RESEARCH = WORK/'outputs/VCS-Research'
OUT = RESEARCH/'clean-match-r1'
PRX = WORK/'outputs/VCS-PSP2000-boot-diagnostics/vcs_stock.prx'
ISO = Path('H:/psp/ISO/Grand Theft Auto - Vice City Stories.iso')
CAT = RESEARCH/'whole-engine-r1/engine.sqlite'
BASE = 0x08804000
PIN = {
    'disc':'f23bd934a9014493524a3d25d1b3a20aa6ee84ef419fdbd8f73d14dc46b38234',
    'sfo':'2bb27a13cc037f4c640516b82ff9ce1d2fe5fbe12204339a5d230ca9545ae835',
    'umd':'d273344331f4317a26edd6a82d633dbcc4b74bc5c6f7ee0aef8e4db24053c382',
    'eboot':'6f5a369c334a35811792c82976e44c9648b7bff00fd958e492d518b5b3464dd6',
    'boot':'435a6c1e123c2e58a5c6c81bb2431c8dd24641a496f01b3ae051377d32da831d',
    'prx':'85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f',
    'elf':'fee2e86c7fe457ab6da463d9fdc16f156a0900adcdaa2fd260206c11907c5d65',
    'tail':'358f2fa363de9da3bfec310a7bc3b17bdf516c76344baa64018068116cbab22d',
    'text':'6562307001059c79be162ad6b17c5710dea01a76e585091714298dcf873341b5',
    'reltext':'2495467a5321255e80cdcf7d6014aa6310f8704273f192b0d9eabf24b2d883ec',
    'catalogue':'a8b1e597bd230eefb0358db221bef1467406947920f1dbf1804f07e8679d16c1',
}
def sha(data):
    return hashlib.sha256(data).hexdigest()

def filehash(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()

def dump(path, values):
    path.parent.mkdir(parents=True,exist_ok=True)
    data = json.dumps(values,indent=2,sort_keys=True,ensure_ascii=False)+'\n'
    if path.exists():
        assert path.read_text(encoding='utf-8')==data, ('old evidence differs',path)
    else:
        with path.open('x',encoding='utf-8',newline='\n') as f:
            f.write(data)

def word(b, off):
    return struct.unpack_from('<I',b,off)[0]

def ztext(data,off):
    assert 0<=off<len(data)
    return data[off:data.index(0,off)].decode('ascii')

@dataclass(frozen=True)
class Section:
    index: int
    name: str
    kind: int
    flags: int
    addr: int
    offset: int
    size: int
    link: int
    info: int
    align: int
    entry: int

    @property
    def executable(self): return self.flags&6==6 and self.kind==1
    @property
    def present(self): return self.kind!=8 and self.size>0

def parse(data):
    assert data[:7]==b'\x7fELF\x01\x01\x01' and struct.unpack_from('<H',data,18)==(8,)
    shoff=word(data,32)
    width,count,names_index=struct.unpack_from('<3H',data,46)
    assert width==40 and names_index<count and shoff+width*count<=len(data)
    raw=[struct.unpack_from('<10I',data,shoff+i*40) for i in range(count)]
    off,n=raw[names_index][4:6]
    strings=data[off:off+n]
    sections=[Section(i,ztext(strings,r[0]),*r[1:]) for i,r in enumerate(raw)]
    for s in sections:
        if s.present:
            assert s.offset+s.size<=len(data) and (s.align<2 or not s.offset%s.align),(s,'range or alignment')
    return sections

class Reference:
    def __init__(self):
        raw=PRX.read_bytes()
        assert len(raw)==4612336 and sha(raw)==PIN['prx']
        assert word(raw,36)==0x10a23001 and word(raw,24)==0x3509d8
        self.raw=raw
        self.sections=parse(raw)
        self.byname={s.name:s for s in self.sections}
        self.core=word(raw,32)+40*len(self.sections)
        assert len(self.byname)==len(self.sections)==62
        assert self.core==4611996 and sha(raw[:self.core])==PIN['elf'] and sha(raw[self.core:])==PIN['tail']
        assert struct.unpack_from('<HHH',raw,40)==(52,32,2)
        self.segments=[struct.unpack_from('<8I',raw,word(raw,28)+32*i) for i in range(2)]
        assert [x[2] for x in self.segments]==[0,0x3a5d70]
        assert [x[6] for x in self.segments]==[5,6]
        self.text=self.data('.text')
        self.exec=[s for s in self.sections if s.executable]
        assert len(self.exec)==27 and sum(s.size for s in self.exec)==3602092
        assert len(self.text)==3600156 and sha(self.text)==PIN['text']
        assert sha(self.data('.rel.text'))==PIN['reltext']
        self.rel={}
        for s in self.sections:
            if s.kind!=0x700000a0: continue
            assert s.entry==8
            target=self.sections[s.info]
            assert s.name=='.rel'+target.name
            items=[]
            for pos,tag in struct.iter_unpack('<II',self.data(s.name)):
                seg=(tag>>8)&255
                dst=tag>>16
                assert seg<2 and dst<2 and (tag&255) in (2,4,5,6)
                site=self.segments[seg][2]+pos
                assert target.addr<=site and site+4<=target.addr+target.size,(s.name,hex(site))
                items.append((site,tag))
            assert len(dict(items))==len(items)
            self.rel[target.name]=items
        self.fixes=dict(self.rel['.text'])
        self.ordinal={i:n for n,(i,_) in enumerate(self.rel['.text'])}
        self.gp=self.segments[1][2]+word(self.data('.rodata.sceModuleInfo'),32)
        assert self.gp+BASE==0x08bb1d60
    def data(self,name):
        s=self.byname[name]
        assert s.present
        return self.raw[s.offset:s.offset+s.size]
    def inventory(self):
        sections=[]
        extents=[(0,52,'ELF header'),(word(self.raw,28),word(self.raw,28)+64,'program headers'),
                 (word(self.raw,32),self.core,'section headers'),(self.core,len(self.raw),'trailer')]
        for s in self.sections:
            row=dict(vars(s),executable=s.executable,file_bytes=s.size if s.present else 0)
            if s.present:
                row['sha256']=sha(self.data(s.name))
                extents.append((s.offset,s.offset+s.size,s.name))
            if s.name in self.rel:
                row['relocations']=dict(Counter(f'{t:06x}' for _,t in self.rel[s.name]))
            sections.append(row)
        gaps=[]
        cursor=0
        for start,end,section in sorted(extents):
            assert end>start>=cursor,(cursor,section)
            if cursor<start:
                part=self.raw[cursor:start]
                gaps.append(dict(offset=cursor,bytes=len(part),zero=not any(part),sha256=sha(part)))
            cursor=end
        assert cursor==len(self.raw)
        assert sum(end-start for start,end,_ in extents)+sum(g['bytes'] for g in gaps)==cursor
        assert sum(g['bytes'] for g in gaps)==68 and all(g['zero'] for g in gaps)
        return dict(filesize=len(self.raw),elf_size=self.core,extra=len(self.raw)-self.core,
                    executable=sum(s.size for s in self.exec),uninitialized=sum(s.size for s in self.sections if s.kind==8),
                    segments=self.segments,gp_offset=self.gp,entry_offset=word(self.raw,24),
                    sections=sections,gaps=gaps,pins=PIN,identity='ULUS10160 1.03 GTA3')

def catalogue():
    assert filehash(CAT)==PIN['catalogue']
    db=sqlite3.connect(CAT.resolve().as_uri()+'?mode=ro&immutable=1',uri=True)
    try:
        for pc,assembly in db.execute('select pc,assembly from routines order by pc'):
            yield int(pc,16),assembly
    finally:
        db.close()

def disc(path=ISO):
    """Read only fixed identity records after the full ISO hash matches."""
    assert path.stat().st_size==1696006144 and filehash(path)==PIN['disc']
    data={}
    rows={'umd':(49,48),'sfo':(22816,472),'boot':(22832,4611996),'eboot':(64,4612336)}
    with path.open('rb') as f:
        for name,(sector,size) in rows.items():
            f.seek(2048*sector)
            data[name]=f.read(size)
            assert sha(data[name])==PIN[name]
    sfo=data['sfo']
    assert sfo[:4]==b'\0PSF'
    names,values,n=struct.unpack_from('<3I',sfo,8)
    fields={}
    for i in range(n):
        k,kind,size,cap,offset=struct.unpack_from('<HHIII',sfo,20+16*i)
        assert size<=cap
        if kind==0x204: fields[ztext(sfo,names+k)]=ztext(sfo,values+offset)
    assert fields['DISC_ID']=='ULUS10160' and fields['DISC_VERSION']=='1.03'
    assert data['umd'].startswith(b'ULUS-10160|') and not any(data['boot'])
    wrapped=data['eboot']
    target=Reference()
    assert wrapped[:4]==b'~PSP' and ztext(wrapped,10)=='GTA3'
    assert word(wrapped,40)==target.core and word(wrapped,44)==len(target.raw)
    assert word(wrapped,48)==word(target.raw,24)
    assert word(wrapped,52)==target.byname['.rodata.sceModuleInfo'].offset
    assert target.raw[-336:]==wrapped[-336:] and target.raw[-340:]!=wrapped[-340:]
    return dict(pins=PIN,bytes=path.stat().st_size,iso=str(path),sectors_and_lengths=rows,fields=fields,
                container='~PSP',module='GTA3',boot_all_zero=True,matching_trailer_suffix=336,
                comparison=str(PRX.relative_to(WORK).as_posix()),elf_length=target.core,
                provenance='Previously available local unmodified module. ISO metadata and historical project pins agree. No new extraction or decryption.')

if __name__=='__main__':
    import sys
    assert len(sys.argv)==2 and sys.argv[1] in ('check','disc')
    ref=Reference()
    dest=OUT/'reference'
    dump(dest/'layout.json',ref.inventory())
    if sys.argv[1]=='disc': dump(dest/'disc.json',disc())
    print('ULUS10160 v1.03 | PRX',sha(ref.raw),'| executable bytes',ref.inventory()['executable'])
