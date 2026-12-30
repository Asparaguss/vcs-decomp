// Whole PSP SNC functions. Names describe inferred behavior in the US build.
namespace clean_window { struct ObjectPool; extern "C" ObjectPool* objectPool; }
namespace original { struct Camera; extern "C" Camera sceneCamera; }
namespace clean_scene {
typedef unsigned char Byte;

// SNC places the virtual table after the 36-byte base data. The original
// image index and reset calls dispatch via its +0x48 and +0x58 entries.
struct DrawableBase {
    Byte prefix[12];
    void* image;
    Byte remainder[20];
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual int imageIndex();
    virtual void reserved9();
    virtual void reset();
};
struct Drawable: DrawableBase {
    void** levels;
    float distances[3];
    Byte count,pad;
    unsigned short flags;
};
typedef char check_size[sizeof(Drawable)==60?1:-1];

extern "C" {
    void forgetField(void*,int);
    void* releaseGeometry(void*,int);
    void resetModelTexture(Drawable*);
    void initModelManager();
    extern void* modelManager;
    void releaseModelIndex(void*,int);
}

inline void* modelManagerInstance() {
    if(!modelManager)initModelManager();
    return modelManager;
}
// 08aadf38. The image guards the release of its non-owning level table.
extern "C" void forgetModelLevels(Drawable* m) {
    if(!m->levels)return;
    if(!m->image)return;
    forgetField(&m->levels,2);
    for(unsigned i=0;i<m->count;++i)
        releaseGeometry(m->levels[i],0);
    m->reset();
    resetModelTexture(m);
    if(m->imageIndex()!=-1) {
        releaseModelIndex(modelManagerInstance(),m->imageIndex());
    }
    m->levels=0;
}


using original::sceneCamera;
typedef int Quad __attribute__((mode(V4SF)));
struct Spatial { float x,y,z,w; };
union Position { Quad q; Spatial point; };
struct CameraView { Byte data[0x7e0]; Byte repeat; };
struct Zone {short x0,x1,y0,y1,z0,z1,flags,priority;};
typedef char validPositions[sizeof(Position)==16 && sizeof(Zone)==16 ? 1:-1];
extern "C" {
    extern int zoneCount;
    extern Zone* zones;
    extern unsigned frameCounter;
    extern Byte lastCameraZone;
    extern int cameraZoneFlags,playerZoneFlags;
    extern unsigned D_08bb4574;
    Byte* member_08a1c648(Byte*);
    void activePlayerPosition(Position*);
    int zoneFlagsAt(const Position*,int*);
    void setLinkedVisibility(Byte);
    void updateCameraQuad();
}

// 08aae3cc. Sample the camera, the fixed area, and the player on different
// frames. The camera flag can request a second player sample on any frame.
// The volatile reads keep the original ordered quad copies between locals.
extern "C" void updateZones() {
    Position p,tmp;
    int tick=frameCounter&7;
    switch(tick) {
    case 2:{
        p.q=*reinterpret_cast<Quad*>(member_08a1c648(reinterpret_cast<Byte*>(&sceneCamera)));
        Quad q=static_cast<volatile Position*>(&p)->q;
        Position* out=&tmp;
        out->q=q;
        cameraZoneFlags=zoneFlagsAt(out,0);
        Byte outside;
        if(!(cameraZoneFlags&128))goto outdoors;
        outside=0;
        goto changed;
outdoors:
        outside=1;
changed:
        if(outside!=lastCameraZone) {
            if(p.point.z<5.0f)setLinkedVisibility(1);
            else setLinkedVisibility(!outside);
            lastCameraZone=outside;
        }
        break;
    }
    case 4:updateCameraQuad();break;
    case 6:{
        Position* t=&tmp;
        activePlayerPosition(t);
        p.q=t->q;
        t->q=static_cast<volatile Position*>(&p)->q;
        playerZoneFlags=zoneFlagsAt(t,reinterpret_cast<int*>(&D_08bb4574));
        break;
    }
    }
    if(reinterpret_cast<const CameraView*>(&sceneCamera)->repeat) {
        Position extra;
        Position* t=&extra;
        activePlayerPosition(t);
        p.q=t->q;
        t->q=static_cast<volatile Position*>(&p)->q;
        playerZoneFlags=zoneFlagsAt(t,reinterpret_cast<int*>(&D_08bb4574));
    }
}

inline int higher(const int& a,const short& b) {if(a>b)return a;return b;}

// 08aae51c. Open faces, signed flags and an optional maximum starting at zero.
extern "C" int zoneFlagsAt(const Position* p,int* priority) {
    int flags=0;
    if(priority)*priority=0;
    for(int i=0;i<zoneCount;++i) {
        if(p->point.x>zones[i].x0 && p->point.x<zones[i].x1 && p->point.y>zones[i].y0 && p->point.y<zones[i].y1 && p->point.z>zones[i].z0 && p->point.z<zones[i].z1) {
            flags|=zones[i].flags;
            if(priority)*priority=higher(*priority,zones[i].priority);
        }
    }
    return flags;
}

// 08aae644. The active position comes from the current vehicle or player.
extern "C" Zone* currentInteriorZone() {
    Position p;
    activePlayerPosition(&p);
    int i;
    for(i=0;i<zoneCount;++i) {
        if((zones[i].flags&2) && p.point.x>zones[i].x0 && p.point.x<zones[i].x1 && p.point.y>zones[i].y0 && p.point.y<zones[i].y1 && p.point.z>zones[i].z0 && p.point.z<zones[i].z1)
            goto found;
    }
    return 0;
found:
    return zones+i;
}

template<class T> struct Pool {
    T* objects;
    Byte* status;
    int count;
    int size() const { return count; }
    T* get(int i) const {
        if(i<0 || i>=count)return 0;
        if(status[i]&128)return 0;
        return objects+i;
    }
};

struct Linked {
    Byte reserved[72];
    unsigned pad:19,visible:1,rest:12;
    unsigned flags;
    Byte tail[16];
};
typedef char check_linked[sizeof(Linked)==96?1:-1];
extern "C" {
    extern Pool<Linked>* dummyPool;
    extern Pool<Linked>* auxiliaryPool;
}

// 08aae764. The first two pools receive the bit update on flag 8. The third
// count-down is present even though its body does no object access.
extern "C" void setLinkedVisibility(Byte show) {
    Pool<Linked>* a=reinterpret_cast<Pool<Linked>*>(clean_window::objectPool);
    Pool<Linked>* b=dummyPool;
    Pool<Linked>* c=auxiliaryPool;
    int i;
    for(i=a->size();i--;) {
        Linked* e=a->get(i);
        if(e && (e->flags&8))e->visible=show;
    }
    for(i=b->size();i--;) {
        Linked* e=b->get(i);
        if(e && (e->flags&8))e->visible=show;
    }
    for(i=c->size();i--;) {}
}

struct Fade {Byte alpha,mode,ticks;};
extern "C" float D_08bb3b5c;

// 08aafa6c. The blinking state tests the previous counter before decrement.
extern "C" void updateFade(Fade* state,float rate) {
    Byte amount=Byte(int(D_08bb3b5c*rate*255.0f));
    switch(state->mode) {
    case 0:state->alpha=255;break;
    case 1:state->alpha=0;break;
    case 4:
        if(frameCounter&8)state->alpha=255;
        else {
            state->alpha=0;
            if(!state->ticks--)state->mode=0;
        }
        break;
    case 2:
        if(state->alpha+amount>255) {
            state->alpha=255;
            state->mode=0;
        } else state->alpha+=amount;
        break;
    case 3:
        if(state->alpha<amount) {
            state->alpha=0;
            state->mode=1;
        } else state->alpha-=amount;
        break;
    }
}
}
