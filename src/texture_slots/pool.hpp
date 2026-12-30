#ifndef VCS_CLEAN_TEXTURE_POOL_HPP
#define VCS_CLEAN_TEXTURE_POOL_HPP
namespace clean_texture {
typedef unsigned char Byte;
template<class T> struct Pool {
    T* objects;
    Byte* status;
    int count;
    int first;
    T* get(int i) const {
        if(i<0 || i>=count)return 0;
        if(status[i]&128)return 0;
        return objects+i;
    }
};

// A slot owns a reference count and a separate count of pinned users.
struct TextureSlot {void* dictionary;short refs,pins;char name[20];};
typedef Pool<TextureSlot> Slots;
typedef char validSlot[sizeof(TextureSlot)==28 && sizeof(Slots)==16?1:-1];
extern "C" {
    extern Slots* textureSlots;
}
}
#endif
