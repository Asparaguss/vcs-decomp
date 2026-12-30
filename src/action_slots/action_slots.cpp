#include "../memory/allocator.hpp"
#include "../images/images.hpp"
namespace clean_vehicle_actions {
using namespace clean_heap;
using clean_images::ModelManager;
using clean_images::modelManager;
using clean_images::initModelManager;
struct Entry { int choice[8]; };
struct Method { short adjust; short pad; int (*call)(void*); };
struct Vehicle {
    Byte base[0x5c];
    Byte* methods;
    Byte mid[0xec-0x60];
    U flags;
    Byte more[0x266-0xf0];
    signed char options;
    Byte tail[0x354-0x267];
    int type;
};
struct Actor { Byte base[0x50]; void* object; };
struct Selection { Vehicle* vehicle; Actor* actor; int mode; int slot; };
typedef char validLayout[sizeof(Selection)==16 && sizeof(Vehicle)==0x358 && sizeof(Entry)==32 ? 1 : -1];
extern "C" {
extern int actionSlots[17][8];
extern Byte actionSlotsReady;
void initializeSlots();
void selectVariant(Selection*);
int mapVehicleAction(Selection*,int);
int selectGroup(Selection*,int);
void setChoice(int,int);
void setPair(int,int,int);
void setSecond(int,int,int);
void setThird(int,int,int);
void setFourth(int,int,int);
void* attachAnimation(ModelManager*,void*,int,int);
void* blendAnimation(ModelManager*,void*,int,int,float);
void updateAnimation(Actor*,void*);
}
static inline ModelManager* manager()
{
    if(!modelManager)initModelManager();
    return modelManager;
}
static inline void setSlot(Selection* self,int n){self->slot=n;}
extern "C" {
Selection* initializeSelection(Selection* self,Actor* actor,Vehicle* vehicle,int mode)
{
    self->vehicle=vehicle;
    self->actor=actor;
    self->mode=mode;
    if(!actionSlotsReady)initializeSlots();
    selectVariant(self);
    return self;
}
void attachAction(Selection* self,int key)
{
    int id=actionSlots[mapVehicleAction(self,key)][self->slot];
    Actor* actor=self->actor;
    ModelManager* models=manager();
    void* object=self->actor->object;
    updateAnimation(actor,attachAnimation(models,object,selectGroup(self,id),id));
}
void blendAction(Selection* self,int key,float weight)
{
    int id=actionSlots[mapVehicleAction(self,key)][self->slot];
    Actor* actor=self->actor;
    ModelManager* models=manager();
    void* object=self->actor->object;
    updateAnimation(actor,blendAnimation(models,object,selectGroup(self,id),id,weight));
}
void initializeSlots()
{
    setPair(0,0x45,0x59);
    setSecond(0,0x46,0x5a);
    setPair(1,0x47,0x5b);
    setSecond(1,0x48,0x5c);
    setPair(2,0x49,0x5d);
    setSecond(2,0x4a,0x5e);
    setThird(2,0xb0,0xb4);
    setPair(4,0x54,0x7c);
    setChoice(3,0x5f);
    setSecond(3,0x60,0x60);
    setPair(5,0x3d,0x3b);
    setSecond(5,0x3e,0x3c);
    setPair(6,0x41,0x55);
    setPair(7,0x80,0x81);
    setPair(8,0x52,0x7a);
    setSecond(8,0x53,0x7b);
    setThird(8,0xb1,0xb5);
    setPair(9,0xc6,0xc7);
    setFourth(9,0xd4,0xd5);
    setChoice(10,0x40);
    setPair(11,0x42,0x56);
    setChoice(12,0xba);
    setPair(13,0x82,0x83);
    setPair(14,0x50,0x51);
    setPair(16,0x19c,0x19c);
    setChoice(15,0xc8);
    actionSlotsReady=1;
}
void setChoice(int i,int id)
{
    int j=0;
    int* p=&actionSlots[i][j];
    for(;j<8;++j)*p++=id;
}
void setPair(int i,int a,int b)
{
    int j=0;
    int* p=&actionSlots[i][j];
    for(;j<4;++j)*p++=a;
    j=4;
    p=&actionSlots[i][j];
    for(;j<8;++j)*p++=b;
}
void setThird(int i,int a,int b)
{
    actionSlots[i][2]=a;
    actionSlots[i][6]=b;
}
void setSecond(int i,int a,int b)
{
    actionSlots[i][1]=a;
    actionSlots[i][5]=b;
}
void setFourth(int i,int a,int b)
{
    actionSlots[i][3]=a;
    actionSlots[i][7]=b;
}
void selectVariant(Selection* self)
{
    Vehicle* v=self->vehicle;
    if((v->options&1) && (self->mode==4 || self->mode==5))setSlot(self,2);
    else if(v->options&8)setSlot(self,1);
    else if(v->type==2 && (v->flags&0x100))setSlot(self,3);
    else setSlot(self,0);
    if(self->mode==3 || self->mode==5)self->slot+=4;
}
}
}
