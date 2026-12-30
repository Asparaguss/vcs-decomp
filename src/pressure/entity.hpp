#ifndef VCS_ARCHIVE_ENTITY_HPP
#define VCS_ARCHIVE_ENTITY_HPP
namespace vcs {namespace archive {struct ModelObject;typedef unsigned U;typedef unsigned char Byte;}}
namespace clean_atomic {struct Level;}
namespace clean_images {struct Image;}
namespace clean_pressure {
using vcs::archive::U;
using vcs::archive::Byte;
struct Entity {
    U reserved[18];
    U flags,secondary;
    void* instance;
    short index,model;
    U tail;
    virtual void method1();
    virtual void method2();
    virtual ~Entity();
    virtual void method4();
    virtual void method5();
    virtual void setModel(int);
    virtual void method7();
    virtual void method8();
    virtual void release();
};
struct Model {
    Model* next[2];
    U key;
    void* image;
    Byte type,other[11];
    short references,texture;
    U tail;
    virtual void method1();
    virtual void method2();
    virtual void release();
    virtual clean_atomic::Level* method4();
    virtual void method5();
    virtual vcs::archive::ModelObject* object();
    virtual void method7();
    virtual void method8();
    virtual int animation();
    virtual void bind(void*,clean_images::Image*);
};
typedef char validStreamTypes[sizeof(Entity)==0x60 && sizeof(Model)==0x28 ? 1 : -1];
}
#endif
