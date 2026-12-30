#ifndef CLEAN_ACTIONS_HPP
#define CLEAN_ACTIONS_HPP
namespace original { struct Camera; extern "C" Camera sceneCamera; }
namespace clean_actions {
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned long long Mask;
struct State;
struct Actor;
struct MotionKey {
    Half flags;
    short count;
    U data;
    union { U name; short joint; };
    bool tagged()const{return (flags&8)!=0;}
};
struct AnimationInfo {
    MotionKey* keys;
    Byte prefix[0x1c-4];
    short count,extra;
    float length;
};
struct MotionTrack;
struct Animation {
    Animation* next;
    Animation* previous;
    U flags;
    U opaque;
    float weightRate;
    Byte pending,pad[3];
    int count;
    MotionTrack* tracks;
    AnimationInfo* info;
    float speed,elapsed;
    U field;
    short index,group;
    bool has(U mask)const{return (flags&mask)!=0;}
};
struct MotionTrack {
    float first,second;
    int current,next;
    float fraction;
    MotionKey* primary;
    Animation* owner;
    MotionKey* alternate;
};
typedef char validMotion[sizeof(Animation)==52 && sizeof(MotionTrack)==32 &&
    sizeof(AnimationInfo)==36 && sizeof(MotionKey)==12 ? 1 : -1];
struct Weapon {U field;int kind;U trailing[5];};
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
struct Actor:EntityCore {
    U soundHandle;
    Byte toFlags[0x1c8-0x64];
    U firstFlags,secondFlags;
    Byte toWeapons[0x574-0x1d0];
    Weapon slots[13];
    Byte toSelected[0x789-0x574-13*sizeof(Weapon)];
    signed char selected;
    Byte toPaired[0x848-0x78a];
    Actor* paired;
    Byte toStatus[0x8b4-0x84c];
    int status;
    bool terminal()const{return status==58||status==57;}
    int weapon()const{return slots[selected].kind;}
};
struct ActionClip {Byte tag[3],low,high,start,end,filter;};
struct Event {Half sound; Byte trigger; signed char flags;};
struct Set {
    ActionClip* clips;
    float rate;
    Mask weapons;
    Event* events;
    Byte opaque,success,failure,count,follow,tail[7];
};
struct Transition {
    Byte prefix[12];
    union {struct {Byte first,second,comparison; signed char flags;}; float horizontal;};
    float vertical;
    U reserved;
};
struct Rule {
    Byte name[32];
    Set* sets;
    Transition* transitions;
    Half value;
    short behavior,properties;
    Byte partner,transitionCount,setCount,next;
    Byte tail[14];
    bool has(int bit)const{return (properties&bit)!=0;}
    bool mode(int bit)const{return (behavior&bit)!=0;}
};
struct Actions {
    Byte** groups;
    U reserved;
    Rule* rules;
    U other[3];
    Actor* observed;
    Byte defaults[12];
};
struct State {
    float meter;
    Animation* clip;
    union {U flags;Byte id;};
    Actor* target;
    int index;
    U opaque;
    Actor **first,**last,**limit;
    bool has(U bit)const{return (flags&bit)!=0;}
    virtual int code();
    virtual void change(Byte,Actor*,int,bool,Actor*,bool);
    virtual void method3();
    virtual void method4();
    virtual void associate(Actor*,Actor*,bool);
    virtual void method6();
    virtual void method7();
    virtual void restart();
};
typedef char validLayout[sizeof(EntityCore)==0x60 && sizeof(Actor)==0x8b8 &&
    sizeof(Set)==32 && sizeof(Transition)==24 && sizeof(Rule)==64 &&
    sizeof(ActionClip)==8 && sizeof(State)==40 ? 1 : -1];
extern "C" {
    extern Actions* actionTable;
    extern U frameCounter;
    extern float D_08bb3b5c;
    extern Byte overrideRate;
    Animation* firstAnimation(void*);
    void updateAction(State*,Actor*);
    int finishAction(State*,float);
    void actionDirection(State*,Actor*,float,float);
    void pairActors(Actor*,Actor*);
    void prepareAction(State*,Actor*,bool);
    void setActionMode(State*,Actor*,int);
    void changeActorFlag(Actor*,int);
    void resetCamera(original::Camera*);
    void removeActorReference(Actor*,Actor**);
    void addActorReference(Actor*,Actor**);
    bool actionGroup(Actions*,int,int);
    Set* setForActor(Rule*,Actor*);
    Set* setForWeapon(Rule*,int);
    void recoverMeter(State*,Actor*);
    Byte transitionResult(State*,Actor*,Set*,bool);
    float animationFraction(State*,Actor*);
    void unlinkActors(State*,Actor*,bool);
    bool canPairActors(State*,Actor*,Actor*);
    void resetAction(State*,int,Actor*,bool);
    void clearObservedActor(State*,Actor*);
    void followAction(State*,Actor*,int,int,Byte);
}
inline Rule* rule(int index){return actionTable->rules+index;}
}
#endif
