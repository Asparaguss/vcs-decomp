#include "../objects/objects.hpp"
namespace clean_slots {
extern "C" int objectToHandle(ObjectPool* p,Object* o){
    int delta=reinterpret_cast<Byte*>(o)-reinterpret_cast<Byte*>(p->objects);
    return delta/96;
}
}
