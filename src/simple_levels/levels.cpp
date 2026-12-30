#include "../atomic_level/level.hpp"
namespace clean_levels {
using clean_atomic::cloneLevel;
using clean_atomic::initialize_0895b9c8;
using clean_atomic::retainInstance;
typedef unsigned char Byte;
struct Frame;
struct Model {Byte prefix[40]; clean_atomic::Level** levels;};
struct Descriptor {Byte base[36];const unsigned* methods;};
extern "C" {
    Frame* allocateFrame();
    extern Descriptor simpleModelExample;
    extern unsigned simpleModelCleanup,simpleModelKind;
    extern const char simpleModelName[];
    extern const unsigned simpleModelMethods[];
    Descriptor* initModelBase(Descriptor*,Byte);
    void registerCleanup(unsigned*);
    void* registerExample(unsigned*,const char*,void*,int);
}

// 08aade14. The no-transform overload still allocates and attaches a frame.
extern "C" void* spawnFirstModel(Model* m) {
    if(!m->levels || !m->levels[0])return 0;
    void* instance=cloneLevel(m->levels[0],0);
    Frame* frame=allocateFrame();
    initialize_0895b9c8(instance,frame);
    retainInstance(instance,0);
    return instance;
}

// 08aae270. The descriptor passed to registration is 40 bytes. A live
// level array belongs to the extended model, beyond this base descriptor.
extern "C" void registerSimpleModel() {
    Descriptor* base=&simpleModelExample;
    initModelBase(base,1);
    base->methods=simpleModelMethods;
    registerCleanup(&simpleModelCleanup);
    registerExample(&simpleModelKind,simpleModelName,base,sizeof(Descriptor));
}
}
