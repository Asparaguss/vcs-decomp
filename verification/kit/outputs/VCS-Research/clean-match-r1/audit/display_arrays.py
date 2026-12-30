"""Independent check of indexed PSP display-buffer relocations.
Read each displacement from retail, reconstruct which array it selects and
trace each index backward. No compiler-side maps or import of clean code.
"""
from disc import require
from snc_check import number
from layout import BASE
from dataclasses import replace
import struct
ROOTS={0x08a073d8:'holdDisplayMemory',0x08a07430:'holdDrawResource',
       0x08a074bc:'holdDisplaySlot',0x08a076c4:'flushGraphics'}
BANKS={0x08bafab0:('slotCount',4),0x08bafac0:('displayMemory',4),
       0x08bafac9:('listBusy',1),0x08bafb60:('drawResources',4)}
CHOICE=0x08bafad0
# GP references around the display callback. Resolve byte and word elements
# from the stock signed displacement, independently of the object addend.
EXTRA={0x08a06ca0:('resetListBuffers',28),0x08a07508:('syncImages',256),0x08a07608:('finishViewBuffer',188)}
ROOTS.update({p:k for p,(k,_) in EXTRA.items()})
DIRECT={0x08bafb28:'videoBase',0x08bafb04:'listBuffers',0x08bafac8:'queueStarted',
        0x08bafac9:'listBusy',0x08bafb24:'finishedIndex',0x08bafaf4:'drawReturned',
        0x08bb3448:'sceneManager',0x08bafb34:'pixelFormat',0x08bafb50:'displayPaused',
        0x08bafb0c:'drawOffset',0x08bafb40:'bufferStride',0x08bafaf0:'drawWake'}

def extra(src,pc,fn,labels,base,ordinary):
    owner,size=EXTRA[pc]
    require(number(labels.get(owner))==pc and len(fn.data)==size,'callback owner')
    data=bytearray(fn.data)
    raw=src.reference(pc)
    require(len(raw)==size,'callback extent')
    fields={0x08a06cb8:(0x08bafb04,4,43,28,4),0x08a07560:(0x08bafac9,1,36,28,4),
            0x08a0762c:(0x08bafac9,0,40,4,0),0x08a07694:(0x08bafb0c,0,35,4,4)}
    fixed={site-pc:v for site,v in fields.items() if pc<=site<pc+size}
    gp=[i for i,t,_ in fn.refs if t==7]
    require(gp==sorted(set(gp)) and len(gp)=={28:3,256:4,188:14}[size],'ordered callback assignments')
    require(len(set(i for i,_,_ in fn.refs))==len(fn.refs),'duplicate target')
    record={}
    for i,kind,name in fn.refs:
        if kind!=7:continue
        require(i%4==0 and 0<=i<=size-4 and pc+i-BASE not in src.info,'unexpected GP site')
        w=int.from_bytes(data[i:i+4],'little')
        stock=int.from_bytes(raw[i:i+4],'little')
        addr=src.gp+int.from_bytes(raw[i:i+2],'little',signed=True)
        field=number(labels.get(name))
        require(DIRECT.get(field)==name and stock>>16==w>>16 and field+(w&65535)==addr,'callback GP address')
        if i not in fixed:
            require(addr==field and w>>21&31==28,'unreviewed callback addend')
            continue
        require((field,w&65535,w>>26,w>>21&31,w>>16&31)==fixed[i],'callback lane or addressing register')
        data[i:i+2]=(addr-src.gp).to_bytes(2,'little',signed=True)
        record[str(i)]=[7,name,addr]
    require(record.keys()=={str(i) for i in fixed},'missing callback binding')
    if owner=='finishViewBuffer':
        seq=struct.unpack('<47I',fn.data)
        reg,jumps=analyze(seq)
        require(not any(reg.get(k)==4 for k in range(8)),'callback id changed')
        for site in (8,34):
            w=seq[site]
            require((w>>21,w>>16&31,w>>11&31,w&2047)==(28,4,4,33),'GP address formation')
        require(predecessor(seq,reg,jumps,35,4)==34 and predecessor(seq,reg,jumps,34,4)==33 and
                predecessor(seq,reg,jumps,33,4)==31,'word offset source')
        require((seq[33]>>16,seq[33]&2047)==(4,128) and seq[31]>>16==35*1024+28*32+4,'completed id times 4')
    rest=tuple(x for x in fn.refs if x[0] not in fixed)
    got,used=ordinary(pc,replace(fn,data=bytes(data),refs=rest),labels,base)
    check=raw if base is None else src.loaded(base)[pc-BASE:pc-BASE+size]
    require(got==check and not used.keys()&record.keys(),'full callback image')
    used.update(record)
    return got,used

def branch_target(j,w):
    return j+1+((w&65535)^32768)-32768

def analyze(code):
    writes={};jumps=[]
    for j,w in enumerate(code):
        op=w>>26
        if op==0 and w&63 in (0,33,37,42):writes[j]=w>>11&31
        elif op in (9,10,13,14,15,35,36):writes[j]=w>>16&31
        elif op in (4,5):jumps.append((j,branch_target(j,w)))
        else:require(op in (3,40,43) or w==0x03e00008,'unexpected display operation')
    return writes,jumps

def predecessor(code,defs,edges,start,register):
    require(register not in (0,28,29),'not a computed bank base')
    for j in range(start-1,-1,-1):
        require(code[j]>>26 not in (3,4,5),'branch inside display calculation')
        if defs.get(j)==register:
            require(not any(j<target<=start for _,target in edges),'jump bypasses definition')
            return j
    require(False,'uninitialized array index')

def verify_loop(words,writes,edges):
    tails=[(i,target) for i,target in edges if (words[i-1]>>26)==10]
    require(len(tails)==1,'unique bounded loop')
    back,head=tails[0]
    require((words[back]>>16,words[back-1]>>16,words[back-1]&65535)==
            ((5<<10)|(5<<5),(10<<10)|(30<<5)|5,2),'two banks')
    return back,head

def loop_strides(words,writes,edges):
    end,head=verify_loop(words,writes,edges)
    require(0<head<end and all(head<=j<t<=end or head<=t<j<=end for j,t in edges),'loop edge')
    def modified(reg):
        return [i for i in sorted(writes) if writes[i]==reg and i<end]
    require(len(modified(21))==len(modified(30))==2,'index clobbered')
    a,b=modified(21)
    f,g=modified(30)
    require(a<head and f<head and head<g<b<end,'stride order')
    require(words[a]>>16==28<<5 and words[a]&2047==37,'s5 begins at gp')
    require(words[f]>>21==13<<5 and not words[f]&65535,'fp begins at zero')
    require((words[b]>>21,words[b]&65535)==(9*32+21,4),'word stride')
    require((words[g]>>21,words[g]&65535)==(9*32+30,1),'byte stride')
    require(not any(j<g<t for j,t in edges),'stride bypass')
    return head,g

def certify(src,pc,fn,labels,base,ordinary):
    if pc in EXTRA:return extra(src,pc,fn,labels,base,ordinary)
    require(number(labels.get(ROOTS[pc]))==pc,'wrong display owner')
    target=src.reference(pc)
    require(len(target)==len(fn.data),'owner extent')
    code=struct.unpack('<%dI'%(len(target)//4),fn.data)
    defs,edges=analyze(code)
    require(28 not in defs.values(),'gp overwritten')
    loop=ROOTS[pc]=='flushGraphics'
    if loop:head,last=loop_strides(code,defs,edges)
    keys={}
    raw=bytearray(fn.data)
    record={}
    gp_sites=[i for i,t,_ in fn.refs if t==7]
    require(gp_sites==sorted(gp_sites),'indexed GP order')
    for i,kind,name in fn.refs:
        require(i%4==0 and 0<=i<=len(raw)-4 and i not in keys,'invalid site')
        keys[i]=(kind,name)
    for i,(kind,name) in keys.items():
        if kind!=7:continue
        pos=i//4
        w=code[pos]
        memory=w>>21&31
        original=int.from_bytes(target[i:i+4],'little')
        symbol=src.gp+((original&65535)^32768)-32768
        require(not w&65535 and w>>16==original>>16 and number(labels.get(name))==symbol,'bank symbol or operand')
        require(pc+i-BASE not in src.info,'unexpected PRX record')
        if memory==28:
            require(not loop and symbol==CHOICE and name=='showIndex' and w>>26==35,'current list')
            continue
        require(symbol in BANKS,'unknown indexed target')
        expected,size=BANKS[symbol]
        sec=src.named['.sdata']
        require(name==expected and BASE+sec.rva<=symbol<=BASE+sec.rva+sec.size-size*2,'array storage')
        if loop:
            require(head<=pos<last,'loop bounds')
            if size==1:
                require(w>>26==36 and pos==head+1 and code[head]>>16==28*32+30 and
                        code[head]&2047==33 and code[head]>>11&31==memory,'busy byte indexed by fp')
            else:require(memory==21 and w>>26 in (35,43),'word queue via s5')
        else:
            require(size==4 and w>>26 in (35,43),'selected word')
            ia=predecessor(code,defs,edges,pos,memory)
            add=code[ia]
            require(add>>21==28 and add&2047==33,'add gp')
            ix=predecessor(code,defs,edges,ia,add>>16&31)
            shift=code[ix]
            require(shift>>21==0 and shift&2047==128,'multiply index by four')
            il=predecessor(code,defs,edges,ix,shift>>16&31)
            require(keys.get(il*4)==(7,'showIndex') and code[il]>>21==35*32+28,'missing list selector')
        distance=symbol-src.gp
        require(-32768<=distance<32768,'signed displacement')
        raw[i:i+2]=distance.to_bytes(2,'little',signed=True)
        record[str(i)]=[7,name,symbol]
    require(len(record)==(8 if loop else 2),'indexed sites')
    rest=tuple(x for x in fn.refs if str(x[0]) not in record)
    got,remaining=ordinary(pc,replace(fn,data=bytes(raw),refs=rest),labels,base)
    check=target if base is None else src.loaded(base)[pc-BASE:pc-BASE+len(target)]
    require(got==check,'complete linked display instructions')
    require(not remaining.keys()&record.keys(),'extra index')
    remaining.update(record)
    return got,remaining
