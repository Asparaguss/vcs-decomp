typedef unsigned U;
typedef unsigned char Byte;
struct EntityCore;
struct State {
    float meter;
    void* clip;
    union { U flags; Byte id; };
    EntityCore* target;
    int index;
    U opaque;
    EntityCore** first;
    EntityCore** last;
    EntityCore** limit;
    bool has(U bit)const{return (flags&bit)!=0;}
    virtual int code();
    virtual void change(Byte,EntityCore*,int,bool,EntityCore*,bool);
    virtual void method3();
    virtual void method4();
    virtual void associate(EntityCore*,EntityCore*,bool);
    virtual void method6();
    virtual void method7();
    virtual void restart();
};
struct EntityCore {
    Byte base[0x48];
    U flags,secondary;
    void* instance;
    U extra[2];
    bool isActor()const{return (flags&14)==6;}
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
    virtual void method8();
    virtual void method9();
    virtual void method10();
    virtual void method11();
    virtual void method12();
    virtual void method13();
    virtual void method14();
    virtual void method15();
    virtual void method16();
    virtual void method17();
    virtual void method18();
    virtual void method19();
    virtual void method20();
    virtual void method21();
    virtual void method22();
    virtual void method23();
    virtual void method24();
    virtual void method25();
    virtual void method26();
    virtual State* state();
};
struct Rule {
    Byte name[32];
    void* sets;
    void* transitions;
    unsigned short value;
    short behavior;
    short properties;
    Byte partner,transitionCount,setCount,next;
    Byte tail[14];
    bool has(int bit)const{return (properties&bit)!=0;}
};
struct Actions {
    void** groups;
    U reserved;
    Rule* rules;
    U other[3];
    EntityCore* observed;
    Byte defaults[12];
};
extern "C" {
extern Actions* actionTable;
bool activeProperty(State*);
extern EntityCore* observedTarget;
void updateObservedTarget(EntityCore* self)
{
    if(self->isActor()){
        EntityCore* target=self->state()->target;
        if(target && target->isActor()){
            State* other=target->state();
            int selfCode=self->state()->code();
            Rule* selfRule=actionTable->rules+selfCode;
            int targetCode=other->code();
            Rule* targetRule=actionTable->rules+targetCode;
            if(other->has(0x400)||other->has(0x200)||activeProperty(other)||
               other->has(0x1000)||selfRule->has(0x400)||targetRule->has(0x400))
                observedTarget=target;
        }
    }
}
}
