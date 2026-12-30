#ifndef VCS_CLEAN_WINDOW_HPP
#define VCS_CLEAN_WINDOW_HPP
#include "../readers/readers.hpp"
namespace clean_slots {
using clean_read::readPrimary;
using clean_read::readSecondary;
using clean_read::Area;

struct Object { Byte bytes[96]; };
struct ObjectPool {
    Object* objects;
    Byte* flags;
    int count;
    Object* fromIndex(int i){
        if(i<0 || i>=count)return 0;
        if(flags[i]&128)return 0;
        return &objects[i];
    }
};
typedef char validWindowLayout[sizeof(Object)==96 && sizeof(ObjectPool)==12 ? 1 : -1];
extern "C" {
extern ObjectPool* objectPool;
void resolveObjects(World*);
void startRead(World*,const Job*);
}
}
#endif
