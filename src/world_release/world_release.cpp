#include "world_release.hpp"
namespace clean_release {
inline void release(HookMatrix* m){
    if(m && (m->flags&1) && m->attachment)releaseMatrix(m->attachment);
}
extern "C" void destroyHook(void* address,U flags){
    Hook* hook=static_cast<Hook*>(address);
    if(address){
        release(&hook->second);
        release(&hook->first);
        if(flags&1)freeObject(reinterpret_cast<Byte*>(hook));
    }
}
extern "C" void destroyWorld(World* world,U flags){
    if(world){
        static_cast<volatile World*>(world)->methods=vtable_08ba956c;
        clearHooks(world->hooks,32,sizeof(Hook),destroyHook,0,0);
        if(world){
            world->methods=vtable_08ba955c;
            sceneManager=0;
            if(world)world->methods=vtable_08ba8f9c;
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(world));
    }
}
}
