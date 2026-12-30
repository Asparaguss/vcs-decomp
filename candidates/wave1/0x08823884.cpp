// Gap 1 @ 0x8823884 (196 bytes) -- arena copy of a 112-byte tagged record.
typedef unsigned char Byte;
typedef unsigned short Half;
typedef int Quad __attribute__((mode(V4SF)));
union Vector { struct { float x,y,z,w; } v; Quad q; };
struct Arena;
extern "C" {
void* allocateFrom_08abe57c(Arena*,unsigned);
extern Arena arena_08bc8e40;
extern const unsigned vtable_08ba502c[];
extern const unsigned vtable_08ba513c[];
}

struct Record {
    Byte prefix;            // +0
    Byte pad0[3];
    const unsigned* vt;     // +4
    Byte gap1[8];           // +8
    Vector origin;          // +16
    Byte tag;               // +32
    Byte pad1[15];
    Vector a,b,c;           // +48,+64,+80
    float scale;            // +96
    Half index;             // +100
    Byte flags;             // +102
    Byte pad2[9];
};
typedef char validRecord[sizeof(Record)==112 ? 1 : -1];

extern "C" void* createInArenaCopy_08823884(void*,const Record* src){
    void* result=0;
    Record* object=static_cast<Record*>(allocateFrom_08abe57c(&arena_08bc8e40,112));
    if(object){
        object->vt=vtable_08ba502c;
        object->prefix=src->prefix;
        object->vt=vtable_08ba513c;
        static_cast<volatile Vector*>(&object->origin)->q=static_cast<const volatile Vector*>(&src->origin)->q;
        object->tag=src->tag;
        static_cast<volatile Vector*>(&object->a)->q=static_cast<const volatile Vector*>(&src->a)->q;
        static_cast<volatile Vector*>(&object->b)->q=static_cast<const volatile Vector*>(&src->b)->q;
        static_cast<volatile Vector*>(&object->c)->q=static_cast<const volatile Vector*>(&src->c)->q;
        object->scale=src->scale;
        object->index=src->index;
        object->flags=src->flags;
        result=object;
    }
    return result;
}
