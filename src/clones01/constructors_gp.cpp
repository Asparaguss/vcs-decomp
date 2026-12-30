namespace clean_channels {struct History;}
// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
void* allocateFrom_08abe57c(Arena*,U);
extern Arena arena_08bc8e40;
void initializeBase_08823698(void*);
void initializeBase_08825800(void*);
void initializeBase_0884c73c(void*);
void initializeBase_08861c5c(void*);
void initializeBase_0886bacc(void*);
void initializeBase_088bab60(void*);
void initializeBase_089534d4(void*);
void initializeBase_08953728(void*);
struct RenderFrame;
void initializeBase_0897317c(void*,RenderFrame*);
void initializeBase_089997e4(void*);
void initializeBase_089ce0e4(void*);
void initializeBase_089d202c(void*);
clean_channels::History* initHistory(clean_channels::History*);
void initializeBase_089f7090(void*);
void initializeBase_08a01648(void*);
void initializeBase_08a0b944(void*);
void initializeBase_08a3cb54(void*);
void initializeBase_08a3e910(void*);
void initializeBase_08a7f694(void*);
void initializeBase_08a7f85c(void*);
void initializeBase_08aa44cc(void*);
void initializeBase_08aac48c(void*);
void initializeBase_08afdab4(void*);
void initializeBase_08b1bb34(void*);
void initializeBase_08b1e438(void*);
extern const U vtable_08ba5c58[];
extern const U vtable_08ba7128[];
extern const U vtable_08ba7fe8[];
extern const U vtable_08ba93b4[];
extern const U vtable_08ba975c[];
extern const U vtable_08ba9b0c[];
extern const U vtable_08ba9c9c[];

void* construct_0886bacc(void* self){
    initializeBase_08a7f694(self);
    static_cast<const U**>(self)[1]=vtable_08ba93b4;
    return self;
}

void* construct_0886bb00(void* self){
    initializeBase_08a7f85c(self);
    static_cast<const U**>(self)[1]=vtable_08ba93b4;
    return self;
}

void* construct_0896561c(void* self){
    initHistory(static_cast<clean_channels::History*>(self));
    static_cast<const U**>(self)[27]=vtable_08ba5c58;
    return self;
}

void* construct_089ce0e4(void* self){
    initializeBase_08aac48c(self);
    static_cast<const U**>(self)[1]=vtable_08ba975c;
    return self;
}

void* construct_08a195ac(void* self){
    initializeBase_08a3cb54(self);
    static_cast<const U**>(self)[23]=vtable_08ba7128;
    return self;
}

void* construct_08aa44cc(void* self){
    initializeBase_08a7f694(self);
    static_cast<const U**>(self)[1]=vtable_08ba9b0c;
    return self;
}

void* construct_08ab33f0(void* self){
    initializeBase_088bab60(self);
    static_cast<const U**>(self)[15]=vtable_08ba7fe8;
    return self;
}

void* construct_08b1bb34(void* self){
    initializeBase_08aac48c(self);
    static_cast<const U**>(self)[1]=vtable_08ba9c9c;
    return self;
}

void* initialize_0884c68c(void* self){
    initializeBase_0884c73c(self);
    return self;
}

void* initialize_08861c34(void* self){
    initializeBase_08861c5c(self);
    return self;
}

void* initialize_089534ac(void* self){
    initializeBase_089534d4(self);
    return self;
}

void* initialize_08953700(void* self){
    initializeBase_08953728(self);
    return self;
}

// The frame arrives in a1 from 08aade7c and remains live into 0897317c.
void* initialize_0895b9c8(void* self,void* frame){
    initializeBase_0897317c(self,static_cast<RenderFrame*>(frame));
    return self;
}

void* initialize_08a015c8(void* self){
    initializeBase_08a01648(self);
    return self;
}

void* initialize_08a01620(void* self){
    initializeBase_08a01648(self);
    return self;
}

void* initialize_08a0b7c8(void* self){
    initializeBase_08a0b944(self);
    return self;
}

void* initialize_08a1ae6c(void* self){
    initializeBase_089997e4(self);
    return self;
}

void* initialize_08afda60(void* self){
    initializeBase_08afdab4(self);
    return self;
}

void* createInArena_08823800(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,112);
    if(object){
        initializeBase_08823698(object);
        result=object;
    }
    return result;
}

void* createInArena_08825cf8(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,560);
    if(object){
        initializeBase_08825800(object);
        result=object;
    }
    return result;
}

void* createInArena_0886bc74(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,544);
    if(object){
        initializeBase_0886bacc(object);
        result=object;
    }
    return result;
}

void* createInArena_089ce344(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,752);
    if(object){
        initializeBase_089ce0e4(object);
        result=object;
    }
    return result;
}

void* createInArena_089d2854(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,352);
    if(object){
        initializeBase_089d202c(object);
        result=object;
    }
    return result;
}

void* createInArena_089f73a4(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,784);
    if(object){
        initializeBase_089f7090(object);
        result=object;
    }
    return result;
}

void* createInArena_08a3ec18(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,64);
    if(object){
        initializeBase_08a3e910(object);
        result=object;
    }
    return result;
}

void* createInArena_08aa4ac0(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,560);
    if(object){
        initializeBase_08aa44cc(object);
        result=object;
    }
    return result;
}

void* createInArena_08b1bd94(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,752);
    if(object){
        initializeBase_08b1bb34(object);
        result=object;
    }
    return result;
}

void* createInArena_08b1e748(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,52);
    if(object){
        initializeBase_08b1e438(object);
        result=object;
    }
    return result;
}
}
