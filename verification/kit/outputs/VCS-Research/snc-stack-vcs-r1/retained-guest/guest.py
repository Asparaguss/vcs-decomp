"""Static fixed-address CPU ELF builder, using the existing make_cases.py import/report convention."""
from identity import checked, ROOT, SYMBOLS, BASES, DEPEND, BASE, word, sha, hx, TARGETS
from observations import (
    ID, WIDTH, REGISTERS, LOAD, ENTRY, PARAM, TRACE, CURSOR, THUNK, MASK, SCRIPT,
    GLOBAL_IN, GLOBAL_OUT, COPY, LENGTH, RESULT, cases)
import struct

END=0x08f00000
RESTORE=0x08830000
SNAPSHOT=0x08831000
u=lambda x:struct.pack('<I',x&MASK)


class Code:
    def __init__(self,address):
        self.address=address
        self.words=[]
        self.labels={}
        self.refs=[]

    @property
    def pc(self):
        return self.address+4*len(self.words)

    def label(self,name):
        assert name not in self.labels
        self.labels[name]=self.pc

    def emit(self,*words):
        assert all(0<=w<=MASK for w in words)
        self.words.extend(words)

    def li(self,r,n):
        n &= MASK
        self.emit(0x3c000000 | (r<<16) | (n>>16),0x34000000 | (r<<21) | (r<<16) | (n&65535))

    def lw(self,d,src,off):
        assert -32768<=off<32768 and off%4==0
        self.emit(0x8c000000|(src<<21)|(d<<16)|(off&65535))

    def sw(self,d,src,off):
        assert -32768<=off<32768 and off%4==0
        self.emit(0xac000000|(src<<21)|(d<<16)|(off&65535))

    def jump(self,addr,link=False):
        assert addr%4==0 and LOAD<=addr<END and (self.pc>>28)==(addr>>28)
        self.emit((0x0c000000 if link else 0x08000000)|(addr>>2),0)

    def branch(self,lhs,rhs,target,equal=False):
        self.refs.append((len(self.words),target))
        self.emit((0x10000000 if equal else 0x14000000)|(lhs<<21)|(rhs<<16),0)

    def done(self):
        code=list(self.words)
        for i,k in self.refs:
            d=(self.labels[k]-self.address)//4-i-1
            assert -32768<=d<32768 and not code[i+1]
            code[i]|=d&65535
        return b''.join(map(u,code))


class Guest:
    def __init__(self,base,linked,challenge):
        self.base=base
        self.shift=base-BASE
        self.linked=linked
        self.challenge=challenge
        self.tag=sha(b''.join(linked.values())+u(base)+challenge.encode())[:14]
        self.image=bytearray(END-LOAD)
        self.ranges=[]
        self.rows=cases(base)
        self.checked=[]
        self.observed=[]
        self.globals={}
        self.markers={}

    def put(self,addr,b,label):
        assert LOAD<=addr<addr+len(b)<=END
        for start,end,owner in self.ranges:
            assert end<=addr or addr+len(b)<=start,('overlap',label,owner,hx(addr),hx(start))
        self.ranges.append((addr,addr+len(b),label))
        self.image[addr-LOAD:addr-LOAD+len(b)]=b

    def boot(self):
        # The unmodified Power, IoDevctl and ExitGame import layout from the supported probe.
        checked(ROOT/'work/vcs/headless/make_cases.py',
                'c01d0b9f518fdb4dfe63495d3187f3d7cdfb7fb0f1c590c8d829c065bc8aabdd')
        libs=[('scePower',[0x737486f2,0xfdb5bfe9]),('IoFileMgrForUser',[0x54f5fb11]),
              ('LoadExecForUser',[0x05572a5f])]
        for i,(name,nids) in enumerate(libs):
            addr=LOAD+0x100+i*0x50
            self.put(addr,name.encode()+b'\0',name)
            self.put(addr+0x18,b''.join(map(u,nids)),name+'_nids')
            self.put(addr+0x28,(u(0x03e00008)+u(0))*len(nids),name+'_stubs')
            self.put(LOAD+0x60+i*20,struct.pack('<IHHBBHII',addr,0x4001,0x4001,5,0,len(nids),
                                               addr+0x18,addr+0x28),name+'_header')
        self.put(LOAD,struct.pack('<HH28s5I',0,0x100,b'VCSStackStudy',0,0,0,LOAD+0x60,LOAD+0x9c),'module')
        self.put(LOAD+0x240,b'emulator:\0','report_name')
        self.put(LOAD+0x260,struct.pack('<8f',1,2,3,4,5,6,7,8),'vfpu')
        self.put(PARAM,bytes(32),'private_state')
        for where,restore in ((RESTORE,True),(SNAPSHOT,False)):
            c=Code(where)
            for i,addr in enumerate(self.rows[0].globals):
                if restore:
                    # Preserve the neighboring words around the global.
                    if addr not in self.globals:
                        self.put(addr,u(0),'global_'+hx(addr))
                        self.globals[addr]=i
                    c.lw(15,24,GLOBAL_IN+4*i)
                    c.li(25,addr)
                    c.sw(15,25,0)
                else:
                    c.li(25,addr)
                    c.lw(15,25,0)
                    c.emit(0)
                    c.sw(15,24,GLOBAL_OUT+4*i)
            c.emit(0x03e00008,0)
            assert c.pc<where+4096
            self.put(where,c.done(),'restore' if restore else 'snapshot')
        for name,pc in TARGETS.items():
            self.put(pc+self.shift,self.linked[name],name)
        # Exact source-built dependencies retain their bytes. The local copies
        # are reached through logging stubs, with relative branches unchanged.
        for name,addr in COPY.items():
            self.put(addr,self.linked[name],'copy_'+name)

    def main(self):
        c=Code(ENTRY)
        c.emit(0x27bdffc0)
        c.li(24,PARAM)
        c.sw(29,24,24)
        c.sw(28,24,28)
        c.li(4,333)
        c.li(5,333)
        c.li(6,166)
        c.jump(LOAD+0x128,True)
        c.jump(LOAD+0x130,True)
        c.li(8,333)
        c.branch(2,8,'clock')
        c.li(4,LOAD+0x260)
        c.emit(0xd8800000,0xd8810010,0x64818082,0x48620002,0)
        c.li(8,0x428c0000)
        c.branch(2,8,'vfpu')
        for r in self.rows:
            fail='bad_'+r.name
            assert list(self.globals)==r.globals
            c.li(24,r.slot)
            c.jump(RESTORE,True)
            c.li(24,PARAM)
            for i,v in enumerate((r.slot+TRACE,r.slot+TRACE+len(r.events)*64,r.slot+SCRIPT)):
                c.li(15,v)
                c.sw(15,24,4*i)
            for reg,value in sorted(r.reg.items()):
                c.li(reg,value)
            at=c.pc
            c.jump(r.pc,True)
            self.observed.append(r.finish(c.pc,self.challenge))
            assert c.pc==at+8
            c.li(24,r.slot)
            if r.result is not None:
                c.sw(2,24,RESULT)
            if r.f0 is not None:
                c.emit(0x440f0000,0)
                c.sw(15,24,RESULT+4)
            for i,reg in enumerate(REGISTERS):
                c.sw(reg,24,RESULT+8+4*i)
            c.li(25,PARAM)
            c.lw(15,25,0)
            c.emit(0)
            c.sw(15,24,CURSOR)
            c.lw(15,25,8)
            c.emit(0)
            c.sw(15,24,CURSOR+4)
            c.jump(SNAPSHOT,True)
            # Verify all 16 KiB, including arguments, script, stack remnants and every event.
            # In negative mode accept exactly one difference of the prescribed value at its
            # prescribed word in each row. Reject missing, extra or unrelated differences.
            c.li(25,r.slot+LENGTH)
            c.li(12,r.negative)
            c.li(13,r.xor)
            c.li(14,0)
            loop='loop'+str(r.index)
            good='good'+str(r.index)
            c.label(loop)
            c.lw(2,24,0)
            c.lw(3,25,0)
            c.emit(0)
            c.branch(2,3,good,True)
            c.branch(24,12,fail)
            c.emit(0x00431026)  # xor v0,v0,v1
            c.branch(2,13,fail)
            c.emit(0x25ce0001)  # addiu t6,t6,1
            c.label(good)
            c.emit(0x27180004,0x27390004)
            c.li(15,r.slot+LENGTH)
            c.branch(24,15,loop)
            c.li(15,int(bool(r.negative)))
            c.branch(14,15,fail)
            self.put(r.slot,r.original,'case_'+str(r.index))
            self.put(r.slot+LENGTH,r.expected,'expected_'+str(r.index))
        passed='ok' if self.challenge=='ok' else 'rejected_'+self.challenge
        for i,k in enumerate([passed,'clock','vfpu','trace']+
                             ['bad_'+n for n in TARGETS]):
            c.label(k)
            marker=f'VCS-{k}-{hx(self.base)}-{self.tag}-{len(self.rows)}'
            self.markers[k]=marker
            raw=(marker+'\n').encode()
            addr=LOAD+0x400+i*0x80
            assert len(raw)<0x80 and addr+len(raw)<ENTRY
            self.put(addr,raw,'mark_'+k)
            c.li(6,addr)
            c.li(7,len(raw))
            c.branch(0,0,'report',True)
        c.label('report')
        c.li(24,PARAM)
        c.lw(29,24,24)
        c.lw(28,24,28)
        c.li(4,LOAD+0x240)
        c.li(5,2)
        c.emit(0x00004021,0x00004821)
        c.jump(LOAD+0x178,True)
        c.jump(LOAD+0x1c8,True)
        c.emit(0x1000ffff,0)
        self.put(ENTRY,c.done(),'program')
        self.labels=c.labels
        self.expected=self.markers[passed]
        assert c.pc<THUNK

    def observers(self):
        for i,(name,width) in enumerate(WIDTH.items()):
            # Identity, caller return address, adjusted SP, GP and contracted word lanes.
            addr=THUNK+i*0x400
            entry=SYMBOLS[name]+self.shift
            bridge=Code(entry)
            bridge.jump(addr)
            self.put(entry,bridge.done(),'bridge_'+name)
            c=Code(addr)
            c.li(24,PARAM)
            c.lw(25,24,0)
            c.lw(3,24,4)
            c.emit(0,0x0323782b)                      # sltu t7,t9,v1
            c.branch(15,0,'overrun',True)
            c.li(3,ID[name])
            for j,reg in enumerate((3,31,29,28,*range(4,4+width))):
                c.sw(reg,25,j*4)
            c.lw(14,24,8)                            # t6 = observation script cursor
            c.emit(0)
            # Capture pre-call memory from up to four explicitly bounded locations.
            for j in range(4):
                c.lw(15,14,4+4*j)
                c.emit(0)
                c.branch(15,0,'read'+str(j),True)
                c.lw(3,15,0)
                c.emit(0)
                c.sw(3,25,48+4*j)
                c.label('read'+str(j))
            # Only the script supplies modeled post-call write addresses, never game code.
            for j in range(8):
                c.lw(15,14,20+8*j)
                c.lw(3,14,24+8*j)
                c.branch(15,0,'write'+str(j),True)
                c.sw(3,15,0)
                c.label('write'+str(j))
            c.lw(2,14,0)
            c.emit(0x27390040,0x25ce0080)            # log +64, script +128
            c.sw(25,24,0)
            c.sw(14,24,8)
            if name in ('fillBytes','copyImage'):
                # Non-overlapping byte-copy model. Require the exact three planned arguments
                # before making any store via an address supplied by the measured function.
                for j,reg in enumerate((4,5,6)):
                    c.lw(3,14,-128+84+4*j)
                    c.emit(0)
                    c.branch(reg,3,'overrun')
            if name in COPY:
                c.jump(COPY[name])
            elif name=='copyImage':
                c.emit(0x00801025)
                c.branch(6,0,'finish',True)
                c.label('copy')
                c.emit(0x90a30000,0x24a50001,0xa0830000,0x24840001,0x24c6ffff)
                c.branch(6,0,'copy')
                c.label('finish')
                c.emit(0x03e00008,0)
            else:
                c.emit(0x03e00008,0)
            c.label('overrun')
            c.jump(self.labels['trace'])
            assert c.pc<addr+0x400
            self.put(addr,c.done(),'observer_'+name)

    def elf(self):
        self.boot()
        self.main()
        self.observers()
        names=b'\0.rodata.sceModuleInfo\0.text\0.shstrtab\0'
        offset=0x1000
        strings=offset+len(self.image)
        sh=(strings+len(names)+3)&~3
        header=struct.pack('<16sHHIIIIIHHHHHH',b'\x7fELF\x01\x01\x01',2,8,1,ENTRY,52,sh,
                           0x10a23001,52,32,1,40,4,3)
        program=struct.pack('<8I',1,offset,LOAD,offset,len(self.image),len(self.image),7,4096)
        def section(name,kind,flags,addr,pos,size):
            return struct.pack('<10I',names.index(name),kind,flags,addr,pos,size,0,0,4 if addr else 1,0)
        elf=(header+program).ljust(offset,b'\0')+self.image+names
        elf=(elf.ljust(sh,b'\0')+bytes(40)+section(b'.rodata',1,2,LOAD,offset,52)+
             section(b'.text',1,7,LOAD+52,offset+52,len(self.image)-52)+
             section(b'.shstrtab',3,0,0,strings,len(names)))
        # Re-read all bodies from final guest bytes, including the independently linked dependencies.
        for n in self.linked:
            addr=TARGETS[n]+self.shift if n in TARGETS else COPY[n]
            j=offset+addr-LOAD
            assert elf[j:j+len(self.linked[n])]==self.linked[n]
        return elf
