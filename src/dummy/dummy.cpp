// 08ab03f4 registers the 96-byte CDummy class. Its sector entries are
// doubly linked in the sector lists and back-referenced from the object.
namespace clean_dummy {
typedef unsigned char Byte;
struct Occupant;
struct Node {Occupant* object;Node* prev;Node* next;};
struct Reference {Node** head;Node* node;void* sector;Reference* prev;Reference* next;};
struct Occupant {
    Byte base[68];
    Reference* references;
    unsigned owned:1,category:3,flags:28;
    Byte rest[16];
    const unsigned* methods;
};
struct Pool { Occupant* entries; Byte* status;int count,first;};
typedef char sizes[sizeof(Occupant)==96 && sizeof(Reference)==20 && sizeof(Node)==12?1:-1];
extern "C" {
    extern Pool* occupantPool;
    int occupantIndex(Pool*,const Occupant*);
    Occupant* newOccupant(Pool*);
    void releasePoolEntry_08b70a34(Pool*,Occupant*);
    void returnToPool_08807cb8(Byte*);
    void returnToPool_0897ebf4(Byte*);
    void initEntity(Occupant*);
    void finishBase_08acf9bc(void*,unsigned);
    extern const unsigned occupantMethods[];
    extern Occupant exampleOccupant;
    // Each label addresses the first word of a larger registration record.
    extern unsigned occupantCleanup,occupantKind;
    extern const char occupantName[8];
    void registerCleanup(unsigned*);
    void* registerExample(unsigned*,const char*,void*,int);
    int validOccupant(const Occupant*);
    void deleteObject_08ab0094(void*);
}
template<class T> inline void unlink(T** head,T* item) {
    if(*head==item)*head=item->next;
    if(item->prev)item->prev->next=item->next;
    if(item->next)item->next->prev=item->prev;
}

// 08aafe60
extern "C" int inSector(const Occupant* o) {
    if(!validOccupant(o))return 0;
    Reference* const* list=&o->references;
    return *list!=0;
}

// 08aafea0. The upper bound is inclusive, even for the index equal to count.
extern "C" int validOccupant(const Occupant* o) {
    if(!o)return 0;
    int i=occupantIndex(occupantPool,o);
    return Byte(i>=0 && i<=occupantPool->count);
}

// 08aaff00
extern "C" void removeOccupant(Occupant* o) {
    Reference** refs=&o->references;
    Reference* r=*refs;
    while(r) {
        Node** head=r->head;
        Node* n=r->node;
        unlink(head,n);
        if(n)returnToPool_08807cb8(reinterpret_cast<Byte*>(n));
        Reference* item=r;
        r=r->next;
        unlink(refs,item);
        returnToPool_0897ebf4(reinterpret_cast<Byte*>(item));
    }
}

// 08aaffd4
extern "C" Occupant* initializeBase_08aaffd4(Occupant* o) {
    initEntity(o);
    o->methods=occupantMethods;
    o->category=6;
    return o;
}

// 08ab001c
extern "C" void finishBase_08ab001c(Occupant* o,unsigned mode) {
    if(o) {
        o->methods=occupantMethods;
        finishBase_08acf9bc(o,0);
        if(mode&1)deleteObject_08ab0094(o);
    }
}

// 08ab0078
extern "C" Occupant* createOccupant(unsigned) {return newOccupant(occupantPool);}

// 08ab0094
extern "C" void deleteObject_08ab0094(void* object) {
    releasePoolEntry_08b70a34(occupantPool,static_cast<Occupant*>(object));
}

// 08ab03f4
extern "C" void registerOccupant() {
    initializeBase_08aaffd4(&exampleOccupant);
    registerCleanup(&occupantCleanup);
    registerExample(&occupantKind,occupantName,&exampleOccupant,sizeof(Occupant));
}
}
