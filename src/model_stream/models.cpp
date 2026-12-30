#include "../pressure/entity.hpp"
namespace clean_atomic {struct Header;}
namespace vcs {namespace clean_collision {struct Model;}}
namespace clean_model_stream {
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
using clean_pressure::Model;
using clean_atomic::Header;

// The same GP word as ferrisModels. This view indexes the 0x136-byte
// ID bank by unsigned halfword, including the twelve entries read here.
struct ModelTable {Half id[0x136/2];};

struct Entity;
extern "C" {
extern ModelTable* modelIds;
extern vcs::clean_collision::Model** models;
extern int modelCount;
void releaseDrawResource(Model*);
void releaseMatrix(void*);
int priorityModel(Entity*);
}

// Local entity view. The SNC vptr follows the payload at +0x5c.
// Entry +0x40 carries a signed this adjustment and a function pointer.
// 08ba4838 and 08ba8090 have the two setter entries at +0x30 and +0x38.
struct Entity {
    Byte transform[0x40];
    void* attachment;
    void* references;
    U owns:1,primary:31;
    U low:4,pinned:1,middle:9,priority:1,listed:1,high:16;
    Header* instance;
    short index,model;
    Half secondary;
    Byte status[2];
    virtual void method1();
    virtual void method2();
    virtual ~Entity();
    virtual void method4();
    virtual void method5();
    virtual void method6(int);
    virtual void method7(int);
    virtual void createInstance();

    static Model* lookup(int id)
    {
        // A live instance requires a populated, nonnegative, in-range model.
        // The executable has just the signed upper-bound test here.
        return id<modelCount ? reinterpret_cast<Model*>(models[id]) : 0;
    }

    static int listedModel(int id)
    {
        if(id==modelIds->id[11] || id==modelIds->id[12] ||
               id==modelIds->id[13] || id==modelIds->id[14] ||
               id==modelIds->id[105] || id==modelIds->id[106] ||
               id==modelIds->id[107] || id==modelIds->id[108] ||
               id==modelIds->id[109] || id==modelIds->id[110] ||
               id==modelIds->id[111] || id==modelIds->id[112])return 1;
        return 0;
    }

    void assign(int id)
    {
        // Listed and priority are replaced. The pin can only be set here.
        model=id;
        secondary=id;
        listed=listedModel(model);
        if(listed)pinned=1;
        priority=priorityModel(this);
    }
};
typedef char validLayout[sizeof(ModelTable)==0x136 && sizeof(Entity)==0x60 &&
    sizeof(Model)==0x28 && sizeof(Header*)==4 ? 1 : -1];

extern "C" {

void assignEntityModel(Entity* self,int id)
{
    self->assign(id);
    self->createInstance();
}

void setEntityModelId(Entity* self,int id)
{
    self->assign(id);
}

void detachEntityInstance(Entity* self)
{
    if(self->instance)releaseDrawResource(Entity::lookup(self->model));
    self->instance=0;
    if(self->attachment && self->owns)releaseMatrix(self->attachment);
    self->attachment=0;
}
}
}
