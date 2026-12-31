// updateBike (0x08a5b780): per-frame physics update of a motorbike.
// Working names carry the original address. Helpers that the original calls out of line
// are declared here and bound by address in manifest.json.
namespace clean_bike {
typedef unsigned char Byte;
typedef signed char schar;
typedef unsigned short Half;
struct V3 { float x,y,z; };
struct Vec {
    float x,y,z,w;
    Vec(){}
    Vec(float ax,float ay,float az){ x=ax; y=ay; z=az; }   // 08a580c8
    Vec(const Vec&);                 // 08a580fc
    Vec(const V3& v){ x=v.x; y=v.y; z=v.z; }               // 08a580dc
    Vec& operator=(const Vec&);      // 08a58168
    Vec& operator*=(float);          // 08a58178
    Vec& operator-=(const Vec&);     // 08a931d0
    Vec& operator+=(const Vec&);     // 08a931b8
    void store(){                    // result of an inlined vector helper
        __asm__ volatile(
            "sv.q C000, 0(%0)\n"   // VFPU: original has sv.q at +0x4bc, +0x4d0, +0x5b0, +0x5c4, +0x6f8, +0x70c
            :  : "r"(this));
    }
    float magnitude() const {        // 08a58134
        float result;
        __asm__ volatile(
            "lv.q C000, %0\n"   // VFPU: original has lv.q at +0x3d8, +0x444, +0x544
            "vdot.t S700, C000, C000\n"   // VFPU: original has vdot.t at +0x3dc, +0x448, +0x548
            :  : "m"(*this));
        __asm__ volatile(
            "vsqrt.s S700, S700\n"   // VFPU: original has vsqrt.s at +0x3e0, +0x44c, +0x54c
            "mfv %0, S700\n"   // VFPU: original has mfv at +0x3e4, +0x450, +0x550
            : "=r"(result) : );
        return result;
    }


















    float magnitudeSqr() const {     // 08a58150
        float result;
        __asm__ volatile(
            "lv.q C000, %0\n"   // VFPU: original has lv.q at +0x730
            :  : "m"(*this));
        __asm__ volatile(
            "vdot.t S700, C000, C000\n"   // VFPU: original has vdot.t at +0x734
            "mfv %0, S700\n"   // VFPU: original has mfv at +0x738
            : "=r"(result) : );
        return result;
    }
    void normalise();                // 08a5810c
} __attribute__((aligned(16)));
struct Matrix { Vec right,forward,up,position; };
struct OwnedMatrix { Matrix matrix; void* attached; int owned; };   // 0x50 bytes: the matrix class with its attachment fields (see 08a58194, 08a5822c)
Vec crossProduct(const Vec&,const Vec&);        // 08a57e84
Vec multiply3x3(const Matrix&,const Vec&);      // 08a57e9c
Vec multiply3x3(const Vec&,const Matrix&);      // 08a57ebc
Vec operator*(const Matrix&,const Vec&);        // 08a57edc
inline float dotProduct(const Vec& a,const Vec& b){   // 08a57f04
    float result;
    __asm__ volatile(
        "lv.q C000, %0\n"   // VFPU: original has lv.q at +0x6cc, +0x768
        "lv.q C010, %1\n"   // VFPU: original has lv.q at +0x6d4, +0x76c
        :  : "m"(a), "m"(b));
    __asm__ volatile(
        "vdot.t S700, C000, C010\n"   // VFPU: original has vdot.t at +0x6d8, +0x770
        "mfv %0, S700\n"   // VFPU: original has mfv at +0x6dc, +0x774
        : "=r"(result) : );
    return result;
}


















Vec operator-(const Vec&);                      // 08a57f20
inline Vec operator+(const Vec& a,const Vec& b){      // 08a57f34
    Vec result;
    __asm__ volatile(
        "lv.q C000, %0\n"   // VFPU: original has lv.q at +0x4c0, +0x5b4
        "lv.q C010, %1\n"   // VFPU: original has lv.q at +0x4c4, +0x5b8
        "vadd.t C000, C000, C010\n"   // VFPU: original has vadd.t at +0x4c8, +0x5bc
        :  : "m"(a), "m"(b));
    result.store();   // VFPU: original has sv.q at +0x4d0, +0x5c4
    return result;
}


















inline Vec operator-(const Vec& a,const Vec& b){      // 08a57f4c
    Vec result;
    __asm__ volatile(
        "lv.q C000, %0\n"   // VFPU: original has lv.q at +0x6fc
        "lv.q C010, %1\n"   // VFPU: original has lv.q at +0x700
        "vsub.t C000, C000, C010\n"   // VFPU: original has vsub.t at +0x704
        :  : "m"(a), "m"(b));
    result.store();   // VFPU: original has sv.q at +0x70c
    return result;
}


















inline Vec operator*(float scale,const Vec& a){       // 08a57f64
    Vec result;
    __asm__ volatile(
        "mtv %0, S700\n"   // VFPU: original has mtv at +0x6e8
        :  : "r"(scale));
    __asm__ volatile(
        "lv.q C000, %0\n"   // VFPU: original has lv.q at +0x6ec
        "vscl.t C000, C000, S700\n"   // VFPU: original has vscl.t at +0x6f0
        :  : "m"(a));
    result.store();   // VFPU: original has sv.q at +0x6f8
    return result;
}


















inline Vec operator*(const Vec& a,float scale){       // 08a57f80
    Vec result;
    __asm__ volatile(
        "mtv %0, S700\n"   // VFPU: original has mtv at +0x4ac, +0x5a0
        "lv.q C000, %1\n"   // VFPU: original has lv.q at +0x4b0, +0x5a4
        "vscl.t C000, C000, S700\n"   // VFPU: original has vscl.t at +0x4b4, +0x5a8
        :  : "r"(scale), "m"(a));
    result.store();   // VFPU: original has sv.q at +0x4bc, +0x5b0
    return result;
}


















Vec operator/(const Vec&,float);                // 08a57f9c
inline float absoluteOf(const float& v){ return v<0.0f ? -v : v; }   // 08a57e5c
inline float smaller(const float& a,const float& b){ float r=b; if(a<r)r=a; return r; }   // 08a57fbc
inline float larger(const float& a,const float& b){ return a<=b ? b : a; }   // 08a57fe4
float sine(float);                              // 08a5800c
float cosine(float);                            // 08a58030
float arcSine(float);                           // 08a58054
float squareRoot(float);                        // 08a58084
float power(float,float);                       // 08a58090
float absolute(float);                          // 08a580bc
float randomRange(float,float);                 // 08a5852c
int randomRange(int,int);                       // 08a58568

struct Bits { char b0:1,b1:1,b2:1,b3:1,b4:1,b5:1,b6:1,b7:1; };
struct Bits560 { Byte kind:3; char seen:1; };
struct ColPoint { V3 point; float pad; V3 normal; Byte surfaceA,b1d,surfaceB,b1f; } __attribute__((aligned(16)));
struct ColLine { Vec start,end; };
struct ColModel { Byte pad[0x3c]; ColLine* lines; };
struct ModelInfo { Byte pad0[0x14]; ColModel* colModel; Byte pad1[0x58-0x18]; float wheelScale; Byte pad2[0xb0-0x5c]; Vec vb0; };
struct Animation { Byte pad0[0x10]; float f10; Byte pad1[0x14]; float f28; };
struct Pad { Byte pad0[0x96]; Half h96; };
struct Camera;
struct Service { int id; };
struct Entity;
struct Rider {
    Byte pad0[0x50];
    void* instance;
    Byte pad1[0x860];
    int state;
};
typedef char validRider[sizeof(Rider)==0x8b8 ? 1 : -1];
struct Handling {
    Byte pad0[0x60];
    float f60;
    float f64;
    float f68;
    Byte pad1[0x4];
    float f70;
    float f74;
    float f78;
    Byte pad2[0x8];
    float f84;
    float f88;
    Byte pad3[0x14];
    Vec centreOfMass;
    Byte pad4[0x14];
    float fc4;
    Byte pad5[0x4];
    unsigned flags;
};
typedef char validHandling[sizeof(Handling)==0xd0 ? 1 : -1];
struct BikeHandling {
    float leanForwardCom,leanForwardForce,leanBackCom,leanBackForce;
    float maxLean,f14,desiredLean,speedSteer,slipSteer,noPlayerComZ;
    float wheelieAngle,stoppieAngle,wheelieSteer,wheelieStabMult,stoppieStabMult;
};
struct PadRecords { Byte pad[0x9e]; Byte horn[8]; Byte current; };
struct Bike;
// The part of the object up to its vtable pointer (at 0x5c).  The virtual slots this function calls are 23, 24, 29,
// 40, 42, 45 and 51 (slot n is at vtable offset 8*(n+1)); the others are only placeholders that keep the numbering.
struct BikeBase {
    Matrix matrix;
    Byte pad40[8];
    unsigned flags;
    unsigned flags2;
    Byte pad50[6];
    short modelIndex;
    Byte pad58[4];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(int);
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40(void*,int);
    virtual void v41();
    virtual void v42(int,int);
    virtual void v43();
    virtual void v44();
    virtual void v45(int*,int);
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51(float,int,int,int,int,int);
};
typedef char validBikeBase[sizeof(BikeBase)==0x60 ? 1 : -1];
struct Bike : BikeBase {
    int audio;
    Byte pad0[0xc];
    Vec turnSpeed;
    Vec moveFriction;
    Vec turnFriction;
    Vec moveSpeedAverage;
    Vec turnSpeedAverage;
    Vec centreOfMass;
    float mass;
    float turnMass;
    float forceMultiplier;
    float airResistance;
    Byte pad1[0xc];
    unsigned physicalFlags;
    Byte pad2[0x18];
    float f108;
    float f10c;
    Byte pad3[0x20];
    Bits b130;
    Byte pad4[0x1];
    short h132;
    Byte pad5[0x1];
    Byte staticFrames;
    Byte b136;
    Byte pad6[0x9];
    Vec moveSpeed;
    int w150;
    Byte pad7[0xc];
    Handling* handling;
    Byte pad8[0xb6];
    Bits b21a;
    Byte pad9[0x1a];
    Byte b235;
    Byte pad10[0x22];
    float steerAngle;
    float gasPedal;
    float brakePedal;
    Byte pad11[0x1];
    Bits b265;
    Bits b266;
    Bits b267;
    Bits b268;
    Bits b269;
    Bits b26a;
    Byte pad12[0x1];
    schar b26c;
    Byte pad13[0xf];
    float health;
    float f280;
    int gear;
    float gearTime;
    Byte pad14[0xe];
    short h29a;
    Entity* target;
    Byte pad15[0x1a];
    schar b2ba;
    schar b2bb;
    unsigned hornCounter;
    Byte pad16[0x94];
    int w354;
    Byte pad17[0x2c];
    Rider* rider;
    Byte pad18[0x28];
    Byte b3b0;
    Byte pad19[0x5f];
    Vec groundNormal;
    Vec groundRight;
    BikeHandling* bikeHandling;
    Byte wheelStatus[4];
    Byte pad20[0x8];
    ColPoint contacts[4];
    float springRatio[4];
    float springRatioPrevious[4];
    float wheelTimer[4];
    Byte pad21[0x4];
    int frontSkid;
    int rearSkid;
    Byte pad22[0x2];
    bool frontSand;
    bool rearSand;
    Bits bikeFlags;
    Byte pad23[0x3];
    float frontRotation;
    float rearRotation;
    float frontSpin;
    float rearSpin;
    float frontPosition;
    float rearPosition;
    Byte pad24[0x8];
    float springLength[4];
    float lineLength[4];
    Byte pad25[0x4];
    float traction;
    Byte pad26[0x16];
    Bits560 b562;
    Byte pad27[0x1];
    Entity* p564;
    Half burnout;
    Byte pad28[0x2];
    float f56c;
    float wobble;
    Byte pad29[0x4];
    float fireTimer;
    Bike* ground[4];
    Byte pad30[0x4];
    Vec groundOffset[4];
    Entity* arsonist;
    Byte pad31[0x1];
    Byte wheelsOnGround;
    Byte driveWheelsOnGround;
    Byte driveWheelsOnGroundPrevious;
    Byte pad32[0x4];
    int wheelState[2];
    Byte pad33[0x4];
    float leanAngle;
    float f5ec;
    float f5f0;
    float leanInput;
    float f5f8;
    float f5fc;
    Vec getSpeed(const Vec&);
    Byte pad34[0x60];
};
typedef char validBike[sizeof(Bike)==0x660 ? 1 : -1];
extern "C" {
extern Byte escapeStreamLock;
extern Byte D_08bb2dcb;
extern ModelInfo** models;
extern int modelCount;
extern float D_08bb3b5c;
extern Byte D_08bb3c34;
extern Byte D_08bb3c35;
extern float D_08bb0660;
extern float D_08bb0668;
extern float D_08bb066c;
extern float D_08bb0670;
extern float D_08bb0674;
extern float D_08bb3950;
extern int D_08bb3954[2];
extern Vec D_08bb4470;
extern Byte feature_08bb2452;
extern int frameCounter;
extern Service service_08bb3bb8;
extern Camera sceneCamera;
extern PadRecords records_08bde610;

int keepPed(Rider*);
Rider* playerState();
Pad* func_08946b3c(Rider*);
void clearSceneInput(Pad*,int);
int func_08b020d0(Bike*);
void swapReference_08b00520(Bike*,int);
void func_08b015f0(Bike*);
void registerReference(Entity*,Entity**);
void actionSound(Service*,int,int,float,float);
void func_08a919a4(Bike*);
void func_08affa50(Bike*);
void func_08a66e08(Bike*,float,float,float,float,float,float);
void pruneReferences(Bike*);
void func_08a42760(Bike*);
int func_08a91e70(int);
inline float readFloat_08a583c0(){ return D_08bb3b5c; }
void withXYZ_08a66cd8(Bike*,float,float,float);
inline void applyXYZ_08a58604(Bike* b,const Vec& v){ withXYZ_08a66cd8(b,v.x,v.y,v.z); }
void func_08b0ebdc(Bike*);
void delegate_08a666dc(Bike*);
void func_08b41f6c(Bike*,int);
inline float readFloat_08a58750(void* h){ return ((Handling*)h)->f88; }
void func_088dbbac(Handling*,float,int*);
inline Vec* member_08a5829c(Bike* b){ return &b->matrix.forward; }
inline Vec* member_08a585e0(Bike* b){ return &b->moveSpeed; }
float func_08b00c34(int,Vec*,Vec*,float);
void func_08a58a8c(Bike*);
void func_08a58a70(Bike*);
void func_08b461ac(Bike*);
inline void writeFloat_08a587c4(Bike* b,float v){ b->steerAngle=v; }
inline void writeFloat_08a587cc(Bike* b,float v){ b->gasPedal=v; }
inline void writeFloat_08a587dc(Bike* b,float v){ b->brakePedal=v; }
void func_08b00044(Bike*,int);
inline int& riderState(Rider* r){ return r->state; }
inline Rider* readWord_08a587e4(Bike* b){ return b->rider; }
int func_08afef7c(Bike*,int);
void func_08a42004(Entity*);
inline Matrix* identity_08a58294(Bike* b){ return &b->matrix; }
inline int field_08a583ec(Bike* b){ return (b->flags&0x1f0)>>4; }
inline Vec* member_08a582a4(Bike* b){ return &b->matrix.up; }
inline void func_08a58628(Bike* b,const Vec& f,const Vec& p){ func_08a66e08(b,f.x,f.y,f.z,p.x,p.y,p.z); }
inline Vec* member_08a58748(Handling* h){ return &h->centreOfMass; }
inline int hasFlag_08a58468(Bike* b){ return (b->flags&0x4000)!=0; }
inline float square_08a5807c(float v){ return v*v; }
inline float readFloat_08a586d8(Bike* b){ return b->f108; }
inline Vec* member_08a582fc(Bike* b){ return &b->matrix.position; }
int constant_08b42144(float,float);
void func_08a6669c(Bike*,float,float,float);
inline int hasFlag_08a584a0(Bike* b){ return (b->flags&0x8000)!=0; }
inline void func_08a584b0(Bike* b,bool v){ b->flags=(b->flags&~0x20000)|(((Byte)v&1)<<17); }
inline int func_08a583d8(Bike* b){ return (b->flags2&0x100000)!=0; }
inline void func_08a58420(Bike* b,bool v){ b->flags=(b->flags&~0x1000)|(((Byte)v&1)<<12); }
inline void func_08a58478(Bike* b,bool v){ b->flags=(b->flags&~0x8000)|(((Byte)v&1)<<15); }
inline void func_08a584d8(Bike* b,bool v){ b->flags2=(b->flags2&~2)|(((Byte)v&1)<<1); }
inline void clearByte_08a585e8(Bike* b){ b->b136=0; }
inline void func_08a585f0(Bike* b){ b->h132=0; b->f10c=0.0f; b->w150=0; }
void func_0885f828(OwnedMatrix*,Bike*);
inline void func_08a58444(Bike* b,bool v){ b->flags=(b->flags&~0x4000)|(((Byte)v&1)<<14); }
int func_08a67b3c(Bike*);
void func_08860358(Bike*,OwnedMatrix*);
void releaseOwnedMatrix_08a5822c(OwnedMatrix*,int);
Animation* findRiderAnimation(void*,int);
inline float readFloat_08a583c8(Animation* a){ return a->f10; }
inline float readFloat_08a583d0(Animation* a){ return a->f28; }
inline float readFloat_08a587d4(Bike* b){ return b->gasPedal; }
void func_08a5b278(Bike*);
inline V3* identity_08a58504(ColPoint* c){ return &c->point; }
inline ColLine* func_08a58334(ColModel* m,int i){ return &m->lines[i]; }
inline float readFloat_08a58740(Handling* h){ return h->f84; }
inline V3* member_08a5850c(ColPoint* c){ return &c->normal; }
inline float readFloat_08a58730(Handling* h){ return h->f74; }
void func_08a68118(Bike*,float,Vec*,Vec*,float,float,V3*,float*);
void func_08a68000(Bike*,float,Vec*,Vec*,float,float,float*);
inline int readByte_08a58524(ColPoint* c){ return c->surfaceB; }
inline float readFloat_08a58738(Handling* h){ return h->f78; }
void func_08a6828c(Bike*,float,float,Vec*,Vec*,Vec*);
float func_088dbc28(Handling*,float*,int*,float*,float*,int,int,int,bool);
inline float readFloat_08a58710(Handling* h){ return h->f60; }
inline int testFlags_08a586f0(Handling* h,int m){ return (h->flags&m)!=0; }
inline float readFloat_08a58718(Handling* h){ return h->f64; }
inline float readFloat_08a58728(Handling* h){ return h->f70; }
inline float readFloat_08a586e0(Handling* h){ return h->fc4; }
inline void writeByte_08a58514(ColPoint* c,Byte v){ c->surfaceA=v; }
inline void writeByte_08a5851c(ColPoint* c,Byte v){ c->surfaceB=v; }
float func_08a91e18(ColPoint*);
inline float readFloat_08a58720(Handling* h){ return h->f68; }
inline unsigned readWord_08a586e8(Handling* h){ return h->flags; }
inline int func_08a583fc(Bike* b){ return (b->flags&0x1f0)==0; }
float func_08a91ed4(int);
void func_08b0b04c(Bike*,Vec*,Vec*,Vec*,Vec*,int,float,float,float,float,int,float*,int*,int,int);
void func_08b02384(Bike*,Vec*);
inline Byte func_08a587b4(Bike* b){ return b->b265.b5!=0; }
Pad* controllerForPlayer(int);
inline int readHalf_08a58344(Pad* p){ return p->h96; }
inline int readShort_08a584fc(Bike* b){ return b->modelIndex; }
int func_08a59578(Bike*);
inline ModelInfo* func_08a58304(int i){ ModelInfo* r=0; if(i<modelCount)r=models[i]; return r; }
int leaf_08b00e18(Bike*);
int func_08a587f4(Bike*);
int func_0898ce74(PadRecords*);
int func_0898cf00(PadRecords*);
inline int readWord_08a587ec(Bike* b){ return b->w354; }
Bike* currentVehicle();
int isNeutralLook(Camera*);
inline Vec* func_08a5878c(ModelInfo* m){ return &m->vb0; }
void func_088ff060(int,const Vec&,const Vec&,int,int,int,int,int,float);
inline unsigned func_08a58354(){ return (unsigned)(D_08bb3b5c/50.0f*1000.0f); }
void func_08affefc(Bike*);
void func_08b1096c(Bike*);
void empty_0898bb3c(Pad*,short,Byte);
void func_08b4652c(Bike*);
void updateBike(Bike*);
}
// Compiled-out debug statement (identity inferred; see manifest notes).
#define DEBUG_CHECK(x) do {} while (0)
void updateBike(Bike* self){
    if(escapeStreamLock && self->rider && keepPed(self->rider) && D_08bb2dcb){
        Pad* pad=func_08946b3c(playerState());
        if(pad)clearSceneInput(pad,0);
    }
    int context=func_08b020d0(self);
    if(self->rider && !self->rider->instance && escapeStreamLock){
        swapReference_08b00520(self,0);
        self->b267.b4=self->b268.b1=0;
    }
    float acceleration=0.0f;
    bool canStand=false;
    float brake=0.0f;
    bool stuckInSand=false;
    ColModel* colModel=models[self->modelIndex]->colModel;
    float wheelScale=func_08a58304(self->modelIndex)->wheelScale;
    self->b266.b5=0;
    self->b3b0=0;
    self->burnout=0;
    self->bikeFlags.b2=0;
    self->b269.b5=0;
    if(self->b2ba>=0){
        if(--self->b2bb==0)self->b2ba=-1;
    }
    func_08b015f0(self);
    if(self->rider){
        if(!self->b562.seen && self->b562.kind==5){
            self->h29a=1000;
            self->target=self->p564;
            if(self->target){
                if(self->target)registerReference(self->target,&self->target);
            }
            actionSound(&service_08bb3bb8,self->audio,0x5d,1.0f,1.0f);
        }
        self->b562.seen=1;
    }else self->b562.seen=0;
    func_08a919a4(self);
    func_08affa50(self);
    self->b21a.b0=0;
    self->b21a.b1=0;
    {
        int result=0;
        self->v45(&result,context);
    }
    switch((self->flags&0x1f0)>>4){
    case 0:
        self->bikeFlags.b0=0;
        canStand=true;
        if(riderState(playerState())!=0x3f && riderState(playerState())!=0x3c){
            self->v29(0);
            if(self->leanInput<0.0f){
                self->centreOfMass.y=member_08a58748(self->handling)->y+self->leanInput*self->bikeHandling->leanBackCom;
                if((self->brakePedal==0.0f && !func_08a587b4(self)) || !self->wheelsOnGround){
                    float force;
                    if(readShort_08a584fc(self)==0xcd){
                        force=(self->gasPedal*0.7f+0.3f)*self->leanInput*self->turnMass*self->bikeHandling->leanBackForce*smaller(0.1f,member_08a585e0(self)->magnitude());
                    }else{
                        force=(readFloat_08a587d4(self)*0.5f+0.5f)*self->leanInput*self->turnMass*self->bikeHandling->leanBackForce*smaller(0.1f,member_08a585e0(self)->magnitude());
                    }
                    func_08a58628(self,*member_08a582a4(self)*-(readFloat_08a583c0()*force),self->centreOfMass+*member_08a5829c(self));
                }
            }else{
                self->centreOfMass.y=member_08a58748(self->handling)->y+self->leanInput*self->bikeHandling->leanForwardCom;
                if(self->brakePedal<0.0f || !self->wheelsOnGround){
                    float force=self->leanInput*self->turnMass*self->bikeHandling->leanForwardForce*smaller(0.1f,member_08a585e0(self)->magnitude());
                    func_08a58628(self,*member_08a582a4(self)*-(readFloat_08a583c0()*force),self->centreOfMass+*member_08a5829c(self));
                }
            }
            pruneReferences(self);
            if(!(self->flags&0x1f0) && D_08bb3c34!=1)func_08a42760(self);
            if((self->springRatio[0]<D_08bb0660 && func_08a91e70(self->contacts[0].surfaceB)==4) ||
               (self->springRatio[1]<D_08bb0660 && func_08a91e70(self->contacts[1].surfaceB)==4) ||
               (self->springRatio[2]<D_08bb0660 && func_08a91e70(self->contacts[2].surfaceB)==4) ||
               (self->springRatio[3]<D_08bb0660 && func_08a91e70(self->contacts[3].surfaceB)==4)){
                Vec planar=*member_08a585e0(self)-dotProduct(*member_08a585e0(self),*member_08a582a4(self))**member_08a582a4(self);
                if(readFloat_08a587d4(self)>0.3f){
                    if(planar.magnitudeSqr()<0.09f)stuckInSand=true;
                    planar-=dotProduct(planar,*member_08a5829c(self))**member_08a5829c(self);
                }
                applyXYZ_08a58604(self,(self->mass*-0.02f*readFloat_08a583c0())*planar);
            }
        }
        break;
    case 1:
        canStand=true;
        break;
    case 2:
        func_08b0ebdc(self);
        delegate_08a666dc(self);
        func_08b41f6c(self,context);
        self->wheelsOnGround=2;
        self->driveWheelsOnGroundPrevious=self->driveWheelsOnGround;
        self->driveWheelsOnGround=2;
        func_088dbbac(self->handling,readFloat_08a58750((Byte*)self+0x180)/50.0f,&self->gear);
        {
            float turn=func_08b00c34(0,member_08a5829c(self),member_08a585e0(self),wheelScale*0.5f);
            self->frontRotation+=turn;
            self->rearRotation+=turn;
        }
        func_08a58a8c(self);
        func_08a58a70(self);
        self->b268.b4=0;
        self->b269.b1=0;
        self->bikeFlags.b4=0;
        return;
    case 3:
        func_08b0ebdc(self);
        func_08b461ac(self);
        func_08a58a8c(self);
        canStand=true;
        self->bikeFlags.b4=0;
        if(self->b267.b4){
            writeFloat_08a587cc(self,0.0f);
            writeFloat_08a587dc(self,1.0f);
            func_08b00044(self,1);
        }else self->bikeFlags.b0=0;
        break;
    case 4:
        writeFloat_08a587dc(self,0.0f);
        if(member_08a585e0(self)->magnitudeSqr()<0.01f || (self->bikeFlags.b1))func_08b00044(self,1);
        else func_08b00044(self,0);
        writeFloat_08a587cc(self,0.0f);
        self->hornCounter=0;
        if((readWord_08a587e4(self) || (self->b235>0 && func_08afef7c(self,0)) || (self->b267.b4) || self->b26c>=0) && !(self->bikeFlags.b1)){
            DEBUG_CHECK(self);
            canStand=true;
        }else canStand=false;
        self->f5f8=0.0f;
        self->f5fc=0.0f;
        self->bikeFlags.b4=0;
        if(self->b267.b4){
            writeFloat_08a587cc(self,0.0f);
            writeFloat_08a587dc(self,1.0f);
            func_08b00044(self,1);
        }
        break;
    case 13:
        if(member_08a585e0(self)->magnitudeSqr()<0.01f){
            writeFloat_08a587dc(self,1.0f);
            func_08b00044(self,1);
        }else{
            writeFloat_08a587dc(self,0.0f);
            func_08b00044(self,0);
        }
        writeFloat_08a587c4(self,0.0f);
        writeFloat_08a587cc(self,0.0f);
        self->hornCounter=0;
        canStand=true;
        self->bikeFlags.b4=0;
        break;
    case 5:
        writeFloat_08a587dc(self,0.05f);
        func_08b00044(self,1);
        writeFloat_08a587c4(self,0.0f);
        writeFloat_08a587cc(self,0.0f);
        self->hornCounter=0;
        self->bikeFlags.b4=0;
        canStand=false;
        self->f5f8=0.0f;
        self->f5fc=0.0f;
        func_08a42004(self->p564);
        self->p564=0;
        break;
    default:
        break;
    }
    if(self->bikeFlags.b1){
        if(absolute(identity_08a58294(self)->right.z)>0.35f || absolute(member_08a5829c(self)->z)>0.5f)self->bikeFlags.b1=0;
    }
    if(canStand || (self->bikeFlags.b0) || (self->bikeFlags.b1)){
        float extraX=D_08bb0668;
        Vec resistance(D_08bb4470);
        Vec localTurn=multiply3x3(self->turnSpeed,self->matrix);
        if(field_08a583ec(self)==0){
            if(self->wheelTimer[0]==0.0f && self->wheelTimer[1]==0.0f){
                extraX=D_08bb066c;
                if((self->wheelTimer[2]!=0.0f || self->wheelTimer[3]!=0.0f) && member_08a5829c(self)->z>0.0f){
                    resistance.x-=smaller(0.07f,absolute(self->bikeHandling->wheelieAngle-member_08a5829c(self)->z)*0.25f);
                }else resistance.x=D_08bb0670;
            }else if(self->wheelTimer[2]==0.0f && self->wheelTimer[3]==0.0f){
                extraX=D_08bb066c;
                if(member_08a5829c(self)->z<0.0f){
                    resistance.x*=smaller(0.1f,absolute(self->bikeHandling->stoppieAngle-member_08a5829c(self)->z)*0.3f)+0.9f;
                }
            }
        }
        resistance.x*=1.0f/(extraX*localTurn.x*localTurn.x+1.0f);
        resistance.y*=1.0f/(D_08bb0674*localTurn.y*localTurn.y+1.0f);
        resistance.x=power(resistance.x,readFloat_08a583c0());
        resistance.y=power(resistance.y,readFloat_08a583c0());
        float turnX=localTurn.x*resistance.x-localTurn.x;
        float turnY=localTurn.y*resistance.y-localTurn.y;
        resistance=-1.0f**member_08a582a4(self)*turnY*self->turnMass;
        Vec point=identity_08a58294(self)->right+multiply3x3(self->matrix,self->centreOfMass);
        func_08a58628(self,resistance,point);
        resistance=*member_08a582a4(self)*turnX*self->turnMass;
        point=*member_08a5829c(self)+multiply3x3(self->matrix,self->centreOfMass);
        func_08a58628(self,resistance,point);
        if(field_08a583ec(self))self->centreOfMass=*member_08a58748(self->handling);
    }else{
        self->centreOfMass.x=member_08a58748(self->handling)->x;
        self->centreOfMass.y=member_08a58748(self->handling)->y;
        self->centreOfMass.z=self->bikeHandling->noPlayerComZ;
    }
    bool skipPhysics=false;
    if(!hasFlag_08a58468(self) && (field_08a583ec(self)==4 || field_08a583ec(self)==5) && !(self->bikeFlags.b0)){
        bool makeStatic=false;
        float moveLimit,turnLimit,distanceLimit;
        if(!(self->b268.b4) && member_08a585e0(self)->x==0.0f && member_08a585e0(self)->y==0.0f && member_08a585e0(self)->z==0.0f && self->springRatioPrevious[3]!=1.0f)makeStatic=true;
        if(field_08a583ec(self)==5){
            moveLimit=0.006f;
            turnLimit=0.0015f;
            distanceLimit=0.015f;
        }else{
            moveLimit=0.003f;
            turnLimit=0.00090000004f;
            distanceLimit=0.005f;
        }
        self->moveSpeedAverage=(self->moveSpeedAverage+*member_08a585e0(self))/2.0f;
        self->turnSpeedAverage=(self->turnSpeedAverage+self->turnSpeed)/2.0f;
        if((self->moveSpeedAverage.magnitudeSqr()<=square_08a5807c(moveLimit*readFloat_08a583c0()) &&
            self->turnSpeedAverage.magnitudeSqr()<=square_08a5807c(turnLimit*readFloat_08a583c0()) &&
            readFloat_08a586d8(self)<distanceLimit) || makeStatic){
            self->staticFrames++;
            if(self->staticFrames>10 || makeStatic){
                if(!constant_08b42144(member_08a582fc(self)->x,member_08a582fc(self)->y)){
                    if(!makeStatic || self->staticFrames>10)self->staticFrames=10;
                    skipPhysics=true;
                    func_08a6669c(self,0.0f,0.0f,0.0f);
                    self->turnSpeed=Vec(0.0f,0.0f,0.0f);
                }
            }
        }else self->staticFrames=0;
    }
    for(int i=0;i<4;i++){
        if(self->ground[i]){
            self->b269.b5=1;
            if(D_08bb3c35 && hasFlag_08a584a0(self->ground[i])){
                func_08a584b0(self,1);
                return;
            }
        }
    }
    if(self->b269.b5){
        skipPhysics=false;
        self->staticFrames=0;
    }
    self->v51(0.0f,0,0,0,0,0x2a);
    if(func_08a583d8(self))self->b130.b1=1;
    else{
        if(self->b130.b1)skipPhysics=false;
        self->b130.b1=0;
    }
    if(skipPhysics){
        func_08a58420(self,0);
        func_08a58478(self,0);
        func_08a584b0(self,0);
        func_08a584d8(self,0);
        clearByte_08a585e8(self);
        self->flags&=~0x100000;
        self->b268.b4=0;
        self->b269.b1=0;
        func_08a585f0(self);
        self->turnFriction=Vec(0.0f,0.0f,0.0f);
        self->moveFriction=Vec(0.0f,0.0f,0.0f);
        if((self->bikeFlags.b1) && self->leanAngle<0.34906587f){
            self->leanAngle+=readFloat_08a583c0()*0.017453292f;
        }
        if(self->bikeFlags.b1){
            float keep=power(0.97f,readFloat_08a583c0());
            float side=larger(-1.0f,smaller(1.0f,identity_08a58294(self)->right.z));
            self->f5f0=keep*self->f5f0-(1.0f-keep)*(arcSine(side)+0.2617994f);
            self->f5ec=self->f5f0;
        }
    }else{
        float wheelRadius=wheelScale*0.5f;
        if(!(self->b268.b4)){
            OwnedMatrix saved;
            func_0885f828(&saved,self);
            func_08a58444(self,0);
            func_08a58420(self,0);
            func_08a58478(self,0);
            func_08a584b0(self,0);
            func_08a584d8(self,0);
            self->f108=0.0f;
            self->physicalFlags&=~0x4000;
            self->physicalFlags&=~0x1000;
            self->v23();
            self->v24();
            Half tries=0;
            while(func_08a67b3c(self) && tries++<5){
                func_08860358(self,&saved);
                self->v23();
                self->v24();
            }
            func_08a58478(self,1);
            func_08a58444(self,0);
            releaseOwnedMatrix_08a5822c(&saved,2);
        }
        if(!canStand && !(self->bikeFlags.b0) && !(self->bikeFlags.b1)){
            if(identity_08a58294(self)->right.z<0.0f){
                if(self->steerAngle>-0.43633232f)self->steerAngle-=readFloat_08a583c0()*0.008726646f;
            }else if(self->steerAngle<0.43633232f)self->steerAngle+=readFloat_08a583c0()*0.008726646f;
        }
        float savedResistance=self->airResistance;
        if(field_08a583ec(self)==0 && readWord_08a587e4(self)){
            Animation* kick=findRiderAnimation(readWord_08a587e4(self)->instance,0xc0);
            if(kick && readFloat_08a583c8(kick)>0.5f && readFloat_08a583d0(kick)>0.06f && readFloat_08a583d0(kick)<0.14f){
                self->airResistance*=0.6f;
                if(readFloat_08a587d4(self)>0.5f && dotProduct(*member_08a585e0(self),*member_08a5829c(self))>0.25f){
                    applyXYZ_08a58604(self,(self->mass*0.2f*0.008f*readFloat_08a583c0())**member_08a5829c(self));
                    self->bikeFlags.b2=1;
                }
            }
        }
        delegate_08a666dc(self);
        self->airResistance=savedResistance;
        func_08a5b278(self);
        for(int i=0;i<4;i++){
            float rest=1.0f-self->springLength[i]/self->lineLength[i];
            self->springRatio[i]=(self->springRatio[i]-rest)/(1.0f-rest);
        }
        Vec wheelForward[4];
        Vec wheelSpeed[4];
        Vec contactPoint[4];
        float springForce[4]={0.0f,0.0f,0.0f,0.0f};
        Vec normal;
        float forwardSpeed;
        Vec axlePoint[2];
        Vec contactSpeed;
        bool burst=false;
        Half burstSpeed=Half(absolute(dotProduct(*member_08a585e0(self),*member_08a5829c(self)))*40.0f);
        for(Half i=0;i<4;i++){
            if(self->wheelStatus[Half(i/2)]==2){
                self->springRatio[i]=D_08bb0660;
            }else if(self->wheelStatus[Half(i/2)]==1){
                if(i==0 || i==2){
                    if(randomRange(0,burstSpeed+98)<100){
                        DEBUG_CHECK(self);
                        burst=true;
                    }else burst=false;
                }
                if(burst){
                    self->springRatio[i]+=(self->lineLength[i]-self->springLength[i])*0.3f/self->springLength[i];
                    if(self->springRatio[i]>D_08bb0660)self->springRatio[i]=D_08bb0660;
                }
            }
            if(self->springRatio[i]<D_08bb0660){
                contactPoint[i]=*identity_08a58504(&self->contacts[i])-*member_08a582fc(self);
                wheelForward[i]=multiply3x3(self->matrix,func_08a58334(colModel,i)->end-func_08a58334(colModel,i)->start);
                wheelForward[i].normalise();
            }
        }
        self->rearSkid=0;
        self->frontSkid=0;
        self->rearSand=false;
        self->frontSand=false;
        for(int i=0;i<4;i++){
            if(self->springRatio[i]<D_08bb0660){
                float bias=readFloat_08a58740(self->handling);
                if(i==2 || i==3)bias=1.0f-bias;
                if(member_08a5850c(&self->contacts[i])->z>0.35f){
                    func_08a68118(self,readFloat_08a58730(self->handling),&wheelForward[i],&contactPoint[i],self->springRatio[i],bias,member_08a5850c(&self->contacts[i]),&springForce[i]);
                }else{
                    func_08a68000(self,readFloat_08a58730(self->handling),&wheelForward[i],&contactPoint[i],self->springRatio[i],bias,&springForce[i]);
                }
                switch(readByte_08a58524(&self->contacts[i])){
                case 18:
                case 33:
                    if(i<2){
                        self->frontSkid=2;
                        self->frontSand=true;
                    }else{
                        self->rearSkid=2;
                        self->rearSand=true;
                    }
                    break;
                case 2:
                case 4:
                    if(i<2)self->frontSkid=1;
                    else self->rearSkid=1;
                    break;
                }
            }else{
                contactPoint[i]=multiply3x3(self->matrix,func_08a58334(colModel,i)->end);
            }
        }
        for(Half i=0;i<4;i++){
            wheelSpeed[i]=self->getSpeed(contactPoint[i]);
            if(self->ground[i]){
                wheelSpeed[i]-=self->ground[i]->getSpeed(self->groundOffset[i]);
                self->ground[i]=0;
            }
        }
        if(self->springRatio[0]<D_08bb0660 || self->springRatio[1]<D_08bb0660){
            if(self->springRatio[0]<D_08bb0660)normal=Vec(*member_08a5850c(&self->contacts[0]));
            else normal=Vec(*member_08a5850c(&self->contacts[1]));
            if(normal.z>0.35f)wheelForward[0]=-normal;
            if(self->springRatio[1]<D_08bb0660)normal=Vec(*member_08a5850c(&self->contacts[1]));
            else normal=Vec(*member_08a5850c(&self->contacts[0]));
            if(normal.z>0.35f)wheelForward[1]=-normal;
        }
        if(self->springRatio[2]<D_08bb0660 || self->springRatio[3]<D_08bb0660){
            if(self->springRatio[2]<D_08bb0660)normal=Vec(*member_08a5850c(&self->contacts[2]));
            else normal=Vec(*member_08a5850c(&self->contacts[3]));
            if(normal.z>0.35f)wheelForward[2]=-normal;
            if(self->springRatio[3]<D_08bb0660)normal=Vec(*member_08a5850c(&self->contacts[3]));
            else normal=Vec(*member_08a5850c(&self->contacts[2]));
            if(normal.z>0.35f)wheelForward[3]=-normal;
        }
        larger(0.01f,member_08a585e0(self)->magnitude());
        for(Half i=0;i<4;i++){
            if(self->springRatio[i]<D_08bb0660){
                func_08a6828c(self,readFloat_08a58738(self->handling),springForce[i],&wheelForward[i],&contactPoint[i],&wheelSpeed[i]);
            }
        }
        for(int i=0;i<4;i++){
            wheelSpeed[i]=self->getSpeed(contactPoint[i]);
            if(self->ground[i]){
                wheelSpeed[i]-=self->ground[i]->getSpeed(self->groundOffset[i]);
                self->ground[i]=0;
            }
        }
        forwardSpeed=dotProduct(*member_08a585e0(self),*member_08a5829c(self));
        acceleration=func_088dbc28(self->handling,&self->gasPedal,&self->gear,&self->gearTime,&forwardSpeed,0,0,self->driveWheelsOnGround,feature_08bb2452!=0)/self->forceMultiplier;
        brake=self->brakePedal*readFloat_08a58710(self->handling)*readFloat_08a583c0();
        bool neutral=field_08a583ec(self)!=0 && field_08a583ec(self)!=12 && testFlags_08a586f0(self->handling,8);
        float biasBrakeFront=neutral ? 1.0f : readFloat_08a58718(self->handling)*2.0f;
        float biasBrakeRear=neutral ? 1.0f : (1.0f-readFloat_08a58718(self->handling))*2.0f;
        float biasTractionFront=neutral ? 1.0f : readFloat_08a58728(self->handling)*2.0f;
        float biasTractionRear=neutral ? 1.0f : 2.0f-biasTractionFront;
        self->wheelsOnGround=0;
        self->driveWheelsOnGroundPrevious=self->driveWheelsOnGround;
        self->driveWheelsOnGround=0;
        if(absolute(acceleration)>0.0f){
            DEBUG_CHECK(self);
            self->f280+=absolute(acceleration);
        }else self->f280=0.0f;
        for(int i=0;i<4;i++){
            if(self->springRatio[i]<D_08bb0660)self->wheelTimer[i]=4.0f;
            else self->wheelTimer[i]=larger(self->wheelTimer[i]-readFloat_08a583c0(),0.0f);
            if(self->wheelTimer[i]>0.0f){
                self->wheelsOnGround++;
                if(i==2 || i==3)self->driveWheelsOnGround=1;
                if(self->wheelsOnGround==1)self->groundNormal=Vec(*member_08a5850c(&self->contacts[i]));
                else self->groundNormal+=Vec(*member_08a5850c(&self->contacts[i]));
            }
        }
        if(self->wheelsOnGround>0){
            self->groundNormal=self->groundNormal/float(self->wheelsOnGround);
            if(dotProduct(self->groundNormal,*member_08a582a4(self))<-0.5f)self->groundNormal*=-1.0f;
        }else self->groundNormal=Vec(0.0f,0.0f,1.0f);
        int front;
        (self->springRatio[0]<self->springRatio[1]) ? (front=0) : (front=1);
        axlePoint[0].x=0.0f;
        axlePoint[0].y=func_08a58334(colModel,0)->start.y;
        axlePoint[0].z=func_08a58334(colModel,0)->start.z-self->springRatio[front]*self->springLength[0]-wheelRadius;
        axlePoint[0]=multiply3x3(self->matrix,axlePoint[0]);
        int rear;
        (self->springRatio[2]<self->springRatio[3]) ? (rear=2) : (rear=3);
        axlePoint[1].x=0.0f;
        axlePoint[1].y=func_08a58334(colModel,3)->start.y;
        axlePoint[1].z=func_08a58334(colModel,2)->start.z-self->springRatio[rear]*self->springLength[2]-wheelRadius;
        axlePoint[1]=multiply3x3(self->matrix,axlePoint[1]);
        float traction=self->traction*0.0039999997f*readFloat_08a586e0(self->handling)*0.25f;
        if(field_08a583ec(self)!=0 && (self->bikeFlags.b1) && !(self->bikeFlags.b0)){
            if(self->leanAngle<0.34906587f)self->leanAngle+=readFloat_08a583c0()*0.02617994f;
        }else if(absolute(member_08a585e0(self)->x)<0.01f && absolute(member_08a585e0(self)->y)<0.01f && self->steerAngle==0.0f){
            self->leanAngle*=power(0.96f,readFloat_08a583c0());
        }else{
            float lean;
            if(forwardSpeed>0.01f && (self->wheelTimer[0]>0.0f || self->wheelTimer[1]>0.0f) && field_08a583ec(self)==0){
                ColPoint probe;
                writeByte_08a58514(&probe,0x1d);
                writeByte_08a5851c(&probe,1);
                float limit=self->bikeHandling->speedSteer*4.0f*traction*func_08a91e18(&probe);
                if(func_08a91e70(readByte_08a58524(&self->contacts[rear]))==3 || func_08a91e70(readByte_08a58524(&self->contacts[rear]))==4)limit*=self->bikeHandling->slipSteer;
                lean=smaller(1.0f,limit/(forwardSpeed*forwardSpeed));
                lean=arcSine(lean)/(readFloat_08a58720(self->handling)*3.1415927f/180.0f);
                if((self->steerAngle<0.0f && self->f5ec<0.0f) || (self->steerAngle>0.0f && self->f5ec>0.0f))lean*=2.0f;
                lean=smaller(1.0f,lean);
            }else lean=1.0f;
            if(field_08a583ec(self)!=0)lean=1.0f;
            self->leanAngle=self->steerAngle*lean;
        }
        Vec initialSpeed(*member_08a585e0(self));
        int rearFirst=(readWord_08a586e8(self->handling)&0x20000000)!=0;
        if(!rearFirst){
            if(self->wheelTimer[0]>0.0f || self->wheelTimer[1]>0.0f){
                int skid=0;
                if(self->wheelTimer[2]<=0.0f && self->wheelTimer[3]<=0.0f)skid=2;
                float s=sine(self->leanAngle);
                float c=cosine(self->leanAngle);
                Vec forward;
                forward=multiply3x3(self->matrix,Vec(-s,c,0.0f));
                float along=dotProduct(forward,*member_08a5850c(&self->contacts[front]));
                forward-=along**member_08a5850c(&self->contacts[front]);
                forward.normalise();
                Vec right;
                right=crossProduct(forward,*member_08a5850c(&self->contacts[front]));
                right.normalise();
                D_08bb3950=0.0f;
                writeByte_08a58514(&self->contacts[front],0x1d);
                float wheelAdhesion=traction*func_08a91e18(&self->contacts[front]);
                float grip=1.0f;
                if(self->wobble>0.0f){
                    switch(func_08a91e70(readByte_08a58524(&self->contacts[front]))){
                    case 2:grip=0.7f;break;
                    case 1:
                    case 3:grip=0.9f;break;
                    }
                }
                if(func_08a583fc(self))wheelAdhesion*=func_08a91ed4(readByte_08a58524(&self->contacts[front]));
                if(self->wheelStatus[0]==1)wheelAdhesion*=0.6;
                D_08bb3954[0]=self->wheelState[0];
                contactSpeed=self->getSpeed(axlePoint[0]);
                func_08b0b04c(self,&forward,&right,&contactSpeed,&axlePoint[0],2,D_08bb3950,biasBrakeFront*brake,biasTractionFront*wheelAdhesion,grip,0,&self->frontSpin,&D_08bb3954[0],skid,self->wheelStatus[0]);
                func_08b02384(self,&axlePoint[0]);
                if(stuckInSand){
                    if(D_08bb3954[0]==1 || D_08bb3954[0]==2)D_08bb3954[0]=0;
                }
            }else{
                self->frontSpin*=0.95f;
                self->frontRotation+=self->frontSpin;
            }
        }
        if(self->wheelTimer[2]>0.0f || self->wheelTimer[3]>0.0f){
            float rearTraction=traction;
            Vec forward(*member_08a5829c(self));
            Vec right(identity_08a58294(self)->right);
            ColPoint* contact=&self->contacts[rear];
            float along=dotProduct(forward,*member_08a5850c(contact));
            forward-=along**member_08a5850c(contact);
            forward.normalise();
            right=crossProduct(forward,*member_08a5850c(contact));
            right.normalise();
            float rearBrake=brake;
            if((func_08a587b4(self) && (readHalf_08a58344(controllerForPlayer(0))==2 || readHalf_08a58344(controllerForPlayer(0))==3)) ||
               (func_08a587b4(self) && absoluteOf(forwardSpeed)>0.01f)){
                rearBrake=20000.0f;
                self->f56c=1.0f;
            }else if(self->burnout){
                rearTraction=0.0f;
                rearBrake=0.0f;
                if(readShort_08a584fc(self)!=0xb3 && readShort_08a584fc(self)!=0xb2){
                    func_08a58628(self,contactPoint[2],(self->steerAngle*self->turnMass*-0.003f)*identity_08a58294(self)->right);
                }
            }else if(self->f56c<1.0f && self->gasPedal>0.75f){
                rearTraction=traction*self->f56c;
                func_08a58628(self,contactPoint[2],((1.0f-self->f56c)*self->steerAngle*self->turnMass*-0.003f)*identity_08a58294(self)->right);
            }
            if(D_08bb3950>0.0f && brake>0.0f)brake=0.0f;
            D_08bb3950=acceleration;
            writeByte_08a58514(contact,0x1d);
            float wheelAdhesion=rearTraction*func_08a91e18(contact);
            rearTraction=1.0f;
            if(self->wobble>0.0f){
                switch(func_08a91e70(readByte_08a58524(contact))){
                case 2:rearTraction=0.7f;break;
                case 1:
                case 3:rearTraction=0.9f;break;
                }
            }
            if(func_08a583fc(self))wheelAdhesion*=func_08a91ed4(readByte_08a58524(contact));
            if(self->wheelStatus[1]==1)wheelAdhesion*=0.6;
            D_08bb3954[1]=self->wheelState[1];
            contactSpeed=self->getSpeed(axlePoint[1]);
            func_08b0b04c(self,&forward,&right,&contactSpeed,&axlePoint[1],2,D_08bb3950,biasBrakeRear*rearBrake,biasTractionRear*wheelAdhesion,rearTraction,1,&self->rearSpin,&D_08bb3954[1],1,self->wheelStatus[1]);
            func_08b02384(self,&axlePoint[1]);
            if(stuckInSand){
                if(D_08bb3954[1]==1 || D_08bb3954[1]==2)D_08bb3954[1]=0;
            }
        }else{
            if(func_08a587b4(self))self->rearSpin=0.0f;
            else if(acceleration!=0.0f){
                if(acceleration>0.0f){
                    if(self->rearSpin<2.0f)self->rearSpin-=0.2f;
                }else{
                    if(self->rearSpin>-2.0f)self->rearSpin+=0.1f;
                }
            }
            self->rearRotation+=self->rearSpin;
        }
        if(self->burnout && self->wheelState[1]==1){
            self->f56c-=readFloat_08a583c0()*0.002f;
            if(self->f56c<0.0f)self->f56c=0.0f;
        }else if(self->f56c<1.0f){
            self->f56c+=readFloat_08a583c0()*0.005f;
        }
        if(rearFirst){
            if(self->wheelTimer[0]>0.0f || self->wheelTimer[1]>0.0f){
                int skid=0;
                if(self->wheelTimer[2]<=0.0f && self->wheelTimer[3]<=0.0f)skid=2;
                float s=sine(self->leanAngle);
                float c=cosine(self->leanAngle);
                Vec forward;
                forward=multiply3x3(self->matrix,Vec(-s,c,0.0f));
                float along=dotProduct(forward,*member_08a5850c(&self->contacts[front]));
                forward-=along**member_08a5850c(&self->contacts[front]);
                forward.normalise();
                Vec right;
                right=crossProduct(forward,*member_08a5850c(&self->contacts[front]));
                right.normalise();
                D_08bb3950=0.0f;
                writeByte_08a58514(&self->contacts[front],0x1d);
                float wheelAdhesion=traction*func_08a91e18(&self->contacts[front]);
                float grip=1.0f;
                if(self->wobble>0.0f){
                    switch(func_08a91e70(readByte_08a58524(&self->contacts[front]))){
                    case 2:grip=0.7f;break;
                    case 1:
                    case 3:grip=0.9f;break;
                    }
                }
                if(func_08a583fc(self))wheelAdhesion*=func_08a91ed4(readByte_08a58524(&self->contacts[front]));
                if(self->wheelStatus[0]==1)wheelAdhesion*=0.6;
                D_08bb3954[0]=self->wheelState[0];
                contactSpeed=self->getSpeed(axlePoint[0]);
                func_08b0b04c(self,&forward,&right,&contactSpeed,&axlePoint[0],2,D_08bb3950,biasBrakeFront*brake,biasTractionFront*wheelAdhesion,grip,0,&self->frontSpin,&D_08bb3954[0],skid,self->wheelStatus[0]);
                func_08b02384(self,&axlePoint[0]);
                if(stuckInSand){
                    if(D_08bb3954[0]==1 || D_08bb3954[0]==2)D_08bb3954[0]=0;
                }
            }else{
                self->frontSpin*=0.95f;
                self->frontRotation+=self->frontSpin;
            }
        }
        Animation* lean=0;
        float leanOffset=0.0f;
        if(readWord_08a587e4(self))lean=findRiderAnimation(readWord_08a587e4(self)->instance,func_08a59578(self));
        if(lean)leanOffset=readFloat_08a583c8(lean)*0.17453294f;
        if(canStand || (self->bikeFlags.b0)){
            self->groundRight=crossProduct(*member_08a5829c(self),self->groundNormal);
            self->groundRight.normalise();
            float side;
            if(!self->wheelsOnGround){
                side=self->steerAngle/(readFloat_08a58720(self->handling)*3.1415927f/180.0f)*-0.5f*0.008f*readFloat_08a583c0();
            }else{
                initialSpeed=*member_08a585e0(self)-initialSpeed;
                side=dotProduct(initialSpeed,self->groundRight);
            }
            side/=larger(0.5f,readFloat_08a583c0())*0.008f;
            if(self->wheelStatus[0]==1){
                if(side>self->bikeHandling->maxLean*0.6)side=self->bikeHandling->maxLean*0.6;
                else if(side<-self->bikeHandling->maxLean*0.6)side=-self->bikeHandling->maxLean*0.6;
            }else{
                if(side>self->bikeHandling->maxLean)side=self->bikeHandling->maxLean;
                else if(side<-self->bikeHandling->maxLean)side=-self->bikeHandling->maxLean;
            }
            float keep=power(self->bikeHandling->desiredLean,readFloat_08a583c0());
            self->f5f0=keep*self->f5f0+(1.0f-keep)*(arcSine(side)-leanOffset);
        }else if(self->bikeFlags.b1){
            float keep=power(0.97f,readFloat_08a583c0());
            self->f5f0=keep*self->f5f0-(1.0f-keep)*(arcSine(identity_08a58294(self)->right.z)+0.2617994f+leanOffset);
        }else{
            self->f5f0=power(0.95f,readFloat_08a583c0())*self->f5f0;
        }
        self->f5ec=self->f5f0;
        if((self->springRatio[0]<D_08bb0660 || self->springRatio[1]<D_08bb0660) && self->brakePedal-self->gasPedal>0.9f && forwardSpeed>0.02f && !func_08a587b4(self)){
            self->wobble+=randomRange(0.5f,1.0f)*0.2f*readFloat_08a583c0();
            if(self->springRatio[2]<D_08bb0660 || self->springRatio[3]<D_08bb0660){
                func_08a58628(self,contactPoint[2],(smaller(0.2f,larger(0.5f,forwardSpeed))*sine(self->wobble)*self->turnMass*0.03f)*identity_08a58294(self)->right);
            }else{
                func_08a58628(self,contactPoint[2],(smaller(0.2f,larger(0.5f,forwardSpeed))*sine(self->wobble)*self->turnMass*0.007f)*identity_08a58294(self)->right);
            }
        }else self->wobble=0.0f;
        func_08a58304(self->modelIndex);
        {
            float z=colModel->lines[front].start.z;
            if(self->springRatio[front]>0.0f)z-=self->springRatio[front]*self->springLength[front];
            self->frontPosition+=(z-self->frontPosition)*0.75f;
            z=colModel->lines[rear].start.z;
            if(self->springRatio[rear]>0.0f)z-=self->springRatio[rear]*self->springLength[rear];
            self->rearPosition+=(z-self->rearPosition)*0.75f;
        }
        for(int i=0;i<2;i++)self->wheelState[i]=D_08bb3954[i];
        if(self->gasPedal<0.0f && self->wheelState[1]==1)self->wheelState[1]=0;
        if(field_08a583ec(self)==0){
            if(leaf_08b00e18(self)){
                if(!records_08bde610.horn[records_08bde610.current]){
                    if(records_08bde610.horn[(records_08bde610.current+7)%8] && !records_08bde610.horn[(records_08bde610.current+1)%8]){
                        self->hornCounter=0;
                        if(self->b26a.b5){
                            DEBUG_CHECK(self);
                            self->b26a.b5=0;
                        }else self->b26a.b5=1;
                    }else self->hornCounter=0;
                }else{
                    if(records_08bde610.horn[(records_08bde610.current+7)%8] && records_08bde610.horn[(records_08bde610.current+1)%8]){
                        DEBUG_CHECK(self);
                        self->hornCounter=1;
                    }else self->hornCounter=0;
                }
            }else if(!func_08a587f4(self)){
                int horn=func_0898ce74(&records_08bde610);
                if(readWord_08a587ec(self)==8)horn=func_0898cf00(&records_08bde610);
                if(horn){
                    DEBUG_CHECK(self);
                    self->hornCounter=1;
                }else self->hornCounter=0;
            }
        }else{
            if(!func_08a587f4(self))func_08a58a70(self);
        }
    }
    if(self->health<250.0f && field_08a583ec(self)!=5){
        if(readWord_08a587ec(self)==8){
            self->v42(0xd,1);
            self->v42(0xf,1);
        }else{
            float size=0.9f;
            Vec position;
            Vec direction;
            if(self==currentVehicle() && isNeutralLook(&sceneCamera)){
                position=Vec(0.0f,1.2f,-0.4f);
                direction.x=0.0f;
                direction.y=0.0f;
                direction.z=randomRange(size*0.0125f,size*0.1f);
            }else{
                position=*func_08a5878c(func_08a58304(readShort_08a584fc(self)));
                position.z-=0.3f;
                direction=(randomRange(size*0.0225f,size*0.1f))*identity_08a58294(self)->right;
                direction-=(randomRange(size*0.0225f,size*0.2f))**member_08a5829c(self);
                direction.z=randomRange(size*0.0025f,size*0.02f);
            }
            position=self->matrix*position;
            func_088ff060(0x1b,position,direction,0,0,0,0,0,size);
            func_088ff060(0x38,position,Vec(0.0f,0.0f,0.0f),0,0,0,0,0,0.5f);
            position.x+=randomRange(size*-0.625f,size*0.625f);
            position.y+=randomRange(size*-0.625f,size*0.625f);
            position.z+=randomRange(size*0.625f,size*2.5f);
            func_088ff060(0x39,position,Vec(0.0f,0.0f,0.0f),0,0,0,0,0,0.0f);
            self->fireTimer+=float(func_08a58354());
            if(self->fireTimer>5000.0f)self->v40(self->arsonist,0);
        }
    }else self->fireTimer=0.0f;
    func_08affefc(self);
    if((self->b26a.b5) && (frameCounter&7)==5 && leaf_08b00e18(self))func_08b1096c(self);
    float bumpShake=0.0f;
    float surfaceShake=bumpShake;
    float speedSquared=member_08a585e0(self)->magnitudeSqr();
    for(int wheel=0;wheel<4;wheel++){
        float change=self->springRatioPrevious[wheel]-self->springRatio[wheel];
        if(change>0.3f && (wheel==0 || wheel==2) && speedSquared>0.040000003f){
            if(field_08a583ec(self)==0 || field_08a583ec(self)==3){
                if(self->wheelStatus[wheel]==1)actionSound(&service_08bb3bb8,self->audio,0xe,change*0.5f,1.0f);
                else actionSound(&service_08bb3bb8,self->audio,0xd,change*0.5f,1.0f);
                if(bumpShake<change)bumpShake=change;
            }
        }
        if(self==currentVehicle()){
            if(readByte_08a58524(&self->contacts[wheel])==3 || readByte_08a58524(&self->contacts[wheel])==0x13 || readByte_08a58524(&self->contacts[wheel])==0x19){
                if(surfaceShake<0.2f)surfaceShake=0.3f;
            }else if(readByte_08a58524(&self->contacts[wheel])==4 || readByte_08a58524(&self->contacts[wheel])==0x12 || readByte_08a58524(&self->contacts[wheel])==0x21){
                if(surfaceShake<0.1f)surfaceShake=0.2f;
            }else if(readByte_08a58524(&self->contacts[wheel])==2){
                if(surfaceShake<0.05f)surfaceShake=0.1f;
            }
        }
        self->springRatioPrevious[wheel]=self->springRatio[wheel];
        self->springRatio[wheel]=D_08bb0660;
    }
    float speed;
    if((bumpShake>0.0f || surfaceShake>0.0f) && field_08a583ec(self)==0){
        speed=member_08a585e0(self)->magnitudeSqr();
        if(speed>0.010000001f){
            speed=squareRoot(speed);
            if(bumpShake>0.0f){
                Byte frequency=Byte(smaller(250.0f,bumpShake*200.0f*speed*2000.0f/self->mass+100.0f));
                Half duration=Half(readFloat_08a583c0()*20000.0f/frequency);
                empty_0898bb3c(controllerForPlayer(0),duration,frequency);
            }else{
                Byte frequency=Byte(smaller(150.0f,surfaceShake*200.0f*speed*2000.0f/self->mass+40.0f));
                Half duration=Half(readFloat_08a583c0()*5000.0f/frequency);
                empty_0898bb3c(controllerForPlayer(0),duration,frequency);
            }
        }
    }
    self->b268.b4=0;
    self->b269.b1=0;
    if(!(self->b266.b5))func_08b4652c(self);
    if(self->physicalFlags&4){
        func_08a6669c(self,0.0f,0.0f,0.0f);
        self->turnSpeed=Vec(0.0f,0.0f,0.0f);
        self->moveFriction=Vec(0.0f,0.0f,0.0f);
        self->turnFriction=Vec(0.0f,0.0f,0.0f);
    }else if(!skipPhysics){
        if(((acceleration==0.0f && brake==0.0f) || field_08a583ec(self)==5) &&
           absolute(member_08a585e0(self)->x)<0.005f && absolute(member_08a585e0(self)->y)<0.005f && absolute(member_08a585e0(self)->z)<0.005f){
            func_08a6669c(self,0.0f,0.0f,0.0f);
            self->turnSpeed.z=0.0f;
        }
    }
    if(canStand || (self->bikeFlags.b0) || (self->bikeFlags.b1)){
        float tilt=dotProduct(identity_08a58294(self)->right,self->groundNormal);
        if(tilt>1.0f)tilt=1.0f;
        else if(tilt<-1.0f)tilt=-1.0f;
        Vec centre=multiply3x3(self->matrix,self->centreOfMass);
        if(canStand){
            func_08a58628(self,(tilt*-0.1f*self->turnMass)**member_08a582a4(self),centre+identity_08a58294(self)->right);
            self->bikeFlags.b1=0;
        }else{
            func_08a58628(self,(tilt*-0.15f*self->turnMass)**member_08a582a4(self),centre+identity_08a58294(self)->right);
        }
        if(field_08a583ec(self)==0){
            if(self->wheelTimer[0]==0.0f && self->wheelTimer[1]==0.0f && member_08a5829c(self)->z>0.0f && (self->wheelTimer[2]!=0.0f || self->wheelTimer[3]!=0.0f)){
                float angle=self->bikeHandling->wheelieAngle-member_08a5829c(self)->z;
                if(angle>0.15f)angle=larger(0.0f,0.3f-angle);
                else if(angle<-0.08f)angle=smaller(0.0f,-0.14f-angle);
                float force=self->bikeHandling->wheelieStabMult*smaller(0.1f,member_08a585e0(self)->magnitude())*angle;
                func_08a58628(self,(readFloat_08a583c0()*0.5f*force*self->turnMass)**member_08a582a4(self),centre+*member_08a5829c(self));
                func_08a58628(self,(readFloat_08a583c0()*0.5f*self->leanAngle*self->bikeHandling->wheelieSteer*self->turnMass)*identity_08a58294(self)->right,centre+*member_08a5829c(self));
            }else if(self->wheelTimer[2]==0.0f && self->wheelTimer[3]==0.0f && member_08a5829c(self)->z<0.0f && (self->wheelTimer[0]!=0.0f || self->wheelTimer[1]!=0.0f)){
                float angle=self->bikeHandling->stoppieAngle-member_08a5829c(self)->z;
                if(angle>0.15f)angle=larger(0.0f,0.3f-angle);
                else if(angle<-0.15f)angle=smaller(0.0f,-0.3f-angle);
                float speed=member_08a585e0(self)->magnitude();
                float force=self->bikeHandling->stoppieStabMult*smaller(0.1f,speed)*angle;
                func_08a58628(self,(readFloat_08a583c0()*0.5f*force*self->turnMass)**member_08a582a4(self),centre+*member_08a5829c(self));
                func_08a58628(self,(smaller(1.0f,speed*5.0f)*0.5f*readFloat_08a583c0()*self->leanAngle*self->bikeHandling->wheelieSteer*self->turnMass)*identity_08a58294(self)->right,centre+*member_08a5829c(self));
            }
        }
    }
}
}
