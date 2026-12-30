namespace clean_items { struct Item; }
namespace clean_state_calls {
struct S_8832f40 { unsigned char pad0[1032]; float f; };
extern "C" int readCondition_08b0d940(void*, int);
extern "C" void writeCondition_08b0d904(void*, int, int);
extern "C" void resetCondition_08832f40(S_8832f40* self) {
    void* p = (void*)((char*)self + 944);
    int v = readCondition_08b0d940(p, 1);
    if (v >= 0 && v < 2) {
        writeCondition_08b0d904(p, 1, 2);
    }
    self->f = -2.0f;
}

extern "C" {

struct Entry {
    int handle;
    unsigned char flag;
};
struct Container {
    Entry entries[50];
    unsigned char count;
};
extern Entry* findEntry_08861bfc(Container*, int);

void addEntry_08861c90(Container* c, int handle, unsigned char flag, int p) {
    Entry* e = findEntry_08861bfc(c, p);
    if (e) {
        e->handle = handle;
        e->flag = flag;
        c->count++;
    }
}

}

struct S_887d108 { char pad0[384]; unsigned f384; };
extern "C" void prepareFields_0887d228(void*, void*, void*);
extern "C" void prepareOnce_0887d108(S_887d108* self) {
    unsigned f = self->f384;
    if (!(f & 2)) {
        self->f384 = f | 2;
        prepareFields_0887d228((char*)self + 304, (char*)self + 16, (char*)self + 64);
    }
}

// US VCS teardown guard. Names are provisional.
extern "C" {
int  guardActive_08aabb88();
void releaseGuard_08aabaf4(unsigned);
}
typedef unsigned char B;

extern "C" void clearGuard_08887e54(B* p0)
{
    if (p0[0]) {
        if (guardActive_08aabb88())
            releaseGuard_08aabaf4(0);
        p0[0] = 0;
    }
}

typedef unsigned U;
struct Obj { U a, b; void* child[1]; };
extern "C" int checkChild_08a1a2ec(void*);
extern "C" int checkChildren_0889e57c(Obj* self)
{
    for (int i = 0; i < 1; i++) if (!checkChild_08a1a2ec(self->child[i])) return 0;
    return 1;
}

extern "C" int stateReady_08906de4(void*);
struct Layout_088e4548 { char pad0[2120]; unsigned field2120; char pad1[104]; unsigned field2228; };
extern "C" int checkState_088e4548(Layout_088e4548* self) {
    int result = self->field2120 == 0;
    if (!stateReady_08906de4(self) && self->field2228 != 0x37) result = 0;
    return result;
}

typedef unsigned short H; typedef unsigned char B;
extern "C" {
H* next_08b24720(void*);
H* prev_08b246f0(void*);
void unlinkPair_08904a3c(void* unused, void* p)
{
    H* a = next_08b24720(p);
    H* b = prev_08b246f0(p);
    if (a) *a = *(H*)p;
    if (b) *(H*)((B*)b + 2) = *(H*)((B*)p + 2);
    *(H*)p = 0xffff;
    *(H*)((B*)p + 2) = 0xffff;
}
}

// Marks an entry with a state flag and resets a timestamp to the sentinel.
extern "C" void setState_0890f28c(void* self, int value);
extern "C" void resetState_0890562c(void* self, void* entry)
{
    void* s = self;
    void* e = entry;
    setState_0890f28c(e, 1);
    unsigned int flags = *(unsigned int*)((char*)e + 472);
    flags = (flags & ~0x700u) | 0x500u;
    *(unsigned int*)((char*)e + 472) = flags;
    *(float*)((char*)s + 36) = -1000.0f;
}

extern "C" {
void selectItem_08907f9c(void*, int);
void releaseItem(clean_items::Item*);
void setPair_0890816c(void*, int);
void clearItems_0890849c(char* self)
{
    short i = 0;
    selectItem_08907f9c(self, -1);
    for (; i < 10; i++) {
        releaseItem(reinterpret_cast<clean_items::Item*>(self + i * 28 + 1396));
    }
    setPair_0890816c(self, 0);
}
}
}
