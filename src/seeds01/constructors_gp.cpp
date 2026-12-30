// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
namespace clean_dummy {struct Occupant;}
extern "C" {
void* allocateFrom_08abe57c(Arena*,U);
extern Arena arena_08bc8e40;
void attachService_08a06918(void*,void*);
void* getRegistry_08a06930();
void initializeBase_0881ae6c(void*);
void initializeBase_088271e0(void*);
void initializeBase_089ecc34(void*);
clean_dummy::Occupant* initializeBase_08aaffd4(clean_dummy::Occupant*);
void* reserveObject_08abe278(U);
extern void* service_08bb3434;
extern const U vtable_08ba4838[];

void* construct_08804bec(void* self){
    initializeBase_08aaffd4(static_cast<clean_dummy::Occupant*>(self));
    static_cast<const U**>(self)[23]=vtable_08ba4838;
    return self;
}

void* initialize_08827194(void* self){
    initializeBase_088271e0(self);
    return self;
}

void createService_08b6572c(){
    void* result=0;
    void* object=reserveObject_08abe278(328);
    if(object){
        initializeBase_089ecc34(object);
        result=object;
    }
    service_08bb3434=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3434);
}

void* createInArena_0881b0b4(){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,784);
    if(object){
        initializeBase_0881ae6c(object);
        result=object;
    }
    return result;
}
}
