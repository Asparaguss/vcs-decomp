#include "../ge_projection/columns.hpp"
#include "../memory/allocator.hpp"
#include "../slots/slots.hpp"
#include "../vectors/placement.hpp"

// The command vocabulary and 24-bit float conversion follow ge_defaults.
// This setup programs a reversed depth interval and installs a listener.
namespace clean_render_default {
using clean_mesh::Cursor;
using clean_mesh::geDisplay;
using clean_mesh::Word;
using clean_mesh::Byte;
static inline Word float24(float value){return reinterpret_cast<Word&>(value)>>8;}
using clean_display_matrix::emit;
using clean_slots::sceneHeap;
using clean_slots::syncImages;

enum State {
    Lighting=23,LightEnable0,LightEnable1,LightEnable2,LightEnable3,
    Clip,Cull,Texture,Fog,Dither,Blend,AlphaTest,DepthTest,Stencil,Antialias,
    ScaleZ=68,CenterZ=71,Shade=80,
    MaterialUpdate=83,MaterialEmissive,MaterialAmbient,MaterialDiffuse,
    MaterialSpecular,MaterialAlpha,Shininess=91,Ambient,AmbientAlpha,
    LightMode,LightType0,LightType1,LightType2,LightType3,
    Position0,Position1=102,Position2=105,Position3=108,
    CullDirection=155,TextureMap=192,TextureShade,TextureFilter=198,
    TextureWrap,TextureLevel,TextureFunction,MinDepth=214,MaxDepth,
    AlphaFunction=219,DepthFunction=222,BlendMode,BlendFixA,BlendFixB
};
struct Direction {float x,y,z;};
struct Method {short adjustment,pad;void (*call)(void*,int);};
struct Listener {Word count;const Method* table;void (*callback)(int);};
struct Handle {
    Listener* p;
    Handle(){}
    Handle(const Handle& r):p(r.p){if(p)++p->count;}
};
struct Kind {};
struct PtrStore {Handle *first,*end,*limit;};
struct Scene:clean_heap::Heap {Byte pending,active,gap[2];PtrStore listeners;};
typedef char validLayout[sizeof(Direction)==12 && sizeof(Cursor)==24 && sizeof(Method)==8 &&
    sizeof(Listener)==12 && sizeof(Handle)==4 && sizeof(PtrStore)==12 && sizeof(Scene)==0x13c ? 1 : -1];
extern "C" {
extern Byte geStateFlag;
extern const Method baseListenerMethods[],displayListenerMethods[];
void useViewMode(int,int,int,int,int);
void beginViewBuffer();
void resetDisplayState(Cursor*);
void clearBuffers(Cursor*,bool,bool,bool,Word,Word);
void swapViewBuffer();
void* reserveObject(Word);
void freeObject(Byte*);
void onDisplayEvent(int);
void growDisplayListeners(PtrStore*,Handle*,const Handle&,const Kind&,Word,Byte);
}
static inline void set(State state,Word value)
{
    emit(&geDisplay,state,value);
}
static inline void light(unsigned type,unsigned position,const Direction& axis)
{
    emit(&geDisplay,type,0);
    *geDisplay.current=float24(axis.x)|(position<<24);
    ++geDisplay.current;
    *geDisplay.current=float24(axis.y)|((position+1)<<24);
    ++geDisplay.current;
    *geDisplay.current=float24(axis.z)|((position+2)<<24);
    ++geDisplay.current;
}
static inline void depth(int nearZ,int farZ)
{
    float scale=float(nearZ-farZ)*0.5f;
    float center=scale+float(farZ);
    set(ScaleZ,float24(scale));
    set(CenterZ,float24(center));
    geDisplay.centerZ=center;
    set(MinDepth,nearZ);
    set(MaxDepth,farZ);
}
static inline void subscribe(Scene& heap,const Handle& handle)
{
    if(heap.listeners.end!=heap.listeners.limit){
        new(heap.listeners.end) Handle(handle);
        ++heap.listeners.end;
    }else{
        PtrStore* entries=&heap.listeners;
        const Kind& kind=Kind();
        growDisplayListeners(entries,heap.listeners.end,handle,kind,1,1);
    }
    if(heap.active){
        Listener* listener=handle.p;
        const Method* method=listener->table+1;
        method->call(reinterpret_cast<Byte*>(listener)+method->adjustment,0);
    }
}
// The caller supplies live graphics storage and a valid scene heap. Active
// notification requires a successfully allocated listener with a live table.
extern "C" int initializeRenderDefaults(Byte wide)
{
    Handle owner;
    if(wide)useViewMode(0,3,512,320,512);
    else useViewMode(0,3,480,272,512);
    beginViewBuffer();
    resetDisplayState(&geDisplay);
    set(Clip,1);
    set(MaterialUpdate,7);
    set(MaterialEmissive,0);
    set(MaterialAmbient,0xffffff);
    set(MaterialAlpha,255);
    set(MaterialSpecular,0xffffff);
    set(MaterialDiffuse,0xffffff);
    set(BlendMode,0x32);
    set(BlendFixA,0);
    set(BlendFixB,0);
    set(Blend,1);
    set(AlphaFunction,0xff0806);
    set(AlphaTest,1);
    set(DepthFunction,7);
    set(DepthTest,1);
    set(Stencil,0);
    depth(10,65525);
    set(CullDirection,1);
    set(Cull,0);
    set(Shade,1);
    set(Antialias,0);
    set(Clip,1);
    set(Fog,0);
    geStateFlag=0;
    set(Ambient,0);
    set(AmbientAlpha,255);
    set(Shininess,float24(10.f));
    Direction axis;
    axis.x=0.f;
    axis.y=0.f;
    axis.z=1.f;
    light(LightType0,Position0,axis);
    light(LightType1,Position1,axis);
    light(LightType2,Position2,axis);
    light(LightType3,Position3,axis);
    set(LightEnable0,0);
    set(LightEnable1,0);
    set(LightEnable2,0);
    set(LightEnable3,0);
    set(Lighting,1);
    set(LightMode,1);
    set(Texture,1);
    set(TextureFunction,0x100);
    set(TextureMap,0);
    set(TextureShade,0x100);
    set(TextureWrap,0);
    set(TextureLevel,0xf00000);
    set(TextureFilter,0x107);
    set(Dither,0);
    clearBuffers(&geDisplay,true,true,true,0xff00,0);
    swapViewBuffer();
    syncImages();

    Listener* selected=0;
    void* memory=reserveObject(sizeof(Listener));
    if(memory){
        Listener* node=new(memory) Listener;
        node->table=baseListenerMethods;
        node->count=0;
        node->table=displayListenerMethods;
        node->callback=onDisplayEvent;
        selected=node;
    }
    owner.p=selected;
    if(owner.p)++owner.p->count;
    subscribe(static_cast<Scene&>(sceneHeap),owner);
    Listener* local=owner.p;
    if(local && !--local->count)freeObject(reinterpret_cast<Byte*>(local));
    return 1;
}
}
