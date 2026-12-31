// Layouts for the camera control candidate 0x08a28d34. Generated from a field list; offsets are the
// ones the original function reads or writes. Names follow use; unknown fields carry their offset.
#ifndef CAMERA_CONTROL_HPP
#define CAMERA_CONTROL_HPP
typedef unsigned char Byte;
typedef unsigned U;
typedef int Quad __attribute__((mode(V4SF)));
// One-byte flag. Assigning through operator=(int) is what keeps the original's two-armed
// `if(c)flag=1; else flag=0;` as branches (a plain byte member is folded to a compare).
struct Flag {
    Byte v;
    void operator=(int x){v=x;}
    operator Byte()const{return v;}
};
// Three floats in a 16-byte VFPU quad. Copies move the whole quad.
struct Vec {
    float x,y,z,w;
    Vec(){}
    Vec(float a,float b,float c){x=a;y=b;z=c;}
    // The original inlines PSP vector (VFPU) sequences from these helpers up to +0xe04 and calls out-of-line
    // copies afterwards. Stock SNC has no C++ form for VFPU arithmetic, so exactly the original's VFPU
    // instructions are written with asm, one statement per helper.
    // VFPU: original has sv.q after each inlined vsub.t, vadd.t and vscl.t
    void store(){__asm__("sv.q C000,0(%0)"::"r"(this));}
    // VFPU: original has lv.q, sv.q (copy; out of line at 0x08a1ac44)
    Vec(const Vec& o){__asm__("lv.q C000,%0"::"m"(o));store();}
    // VFPU: original has lv.q, sv.q (assignment; out of line at 0x08a1accc)
    Vec& operator=(const Vec& o){__asm__("lv.q C000,%0"::"m"(o));store();return *this;}
    // VFPU: original has lv.q, vdot.t, mfv at +0xdd4
    float magnitudeSqr()const{float r;__asm__("lv.q C000,%1; vdot.t S700,C000,C000; mfv %0,S700":"=r"(r):"m"(*this));return r;}
    // VFPU: original has lv.q, vdot.t, vsqrt.s, mfv at +0x60c, then mtc1 (kept at +0x61c although the result is unused, so the move is inside the helper)
    float magnitude()const{float r;int t;__asm__("lv.q C000,%2; vdot.t S700,C000,C000; vsqrt.s S700,S700; mfv %1,S700; mtc1 %1,%0":"=f"(r),"=r"(t):"m"(*this));return r;}
    // VFPU: original has lv.q, vdot.p, vsqrt.s, mfv at +0x718
    float magnitude2D()const{float r;__asm__("lv.q C000,%1; vdot.p S700,C000,C000; vsqrt.s S700,S700; mfv %0,S700":"=r"(r):"m"(*this));return r;}
    // VFPU: original has lv.q, vidt.q, vdot.t, vcmp.s, vrsq.s, vscl.t, vcmovt.t, sv.q at +0x770 +0xa48
    void normalise(){__asm__("lv.q C010,0(%0); vidt.q C000; vdot.t S700,C010,C010; vcmp.s LE,S700,S001; vrsq.s S700,S700; vscl.t C010,C010,S700; vcmovt.t C010,C000,0; sv.q C010,0(%0)"::"r"(this));}
    // Out-of-line copies of the same operations, called once the original stops inlining them.
    Vec add(const Vec&)const;          // 0x08a1a638
    Vec sub(const Vec&)const;          // 0x08a1a650
    Vec scaled(float)const;            // 0x08a1a668
    Vec scaled2(float)const;           // 0x08a1a684
    float length()const;               // 0x08a1ac7c
    float length2D()const;             // 0x08a1ac98
    float lengthSqr()const;            // 0x08a1acb4
    void normalize();                  // 0x08a1ac54
    Vec& assign(const Vec&);           // 0x08a1accc
    Vec* construct(float,float,float); // 0x08a1ac10, the out-of-line copy of Vec(float,float,float)
} __attribute__((aligned(16)));
// VFPU: original has lv.q, lv.q, vsub.t, sv.q at +0x5f4 +0x708 +0x750 +0x868 +0x990 +0x9c0 +0xdbc +0xdf0
inline Vec operator-(const Vec& a,const Vec& o){Vec r;__asm__("lv.q C000,%0; lv.q C010,%1; vsub.t C000,C000,C010"::"m"(a),"m"(o));r.store();return r;}
// VFPU: original has lv.q, lv.q, vadd.t, sv.q at +0x7ec +0xaf0 +0xb38 +0xb80 +0xc88 +0xcc8 +0xd10 +0xd58
inline Vec operator+(const Vec& a,const Vec& o){Vec r;__asm__("lv.q C000,%0; lv.q C010,%1; vadd.t C000,C000,C010"::"m"(a),"m"(o));r.store();return r;}
// VFPU: original has mtv, lv.q, vscl.t, sv.q at +0x7d0 +0x84c +0xad4 +0xb1c +0xb64
inline Vec operator*(const Vec& a,float s){Vec r;__asm__("mtv %0,S700; lv.q C000,%1; vscl.t C000,C000,S700"::"r"(s),"m"(a));r.store();return r;}
typedef char VecSize[sizeof(Vec)==16?1:-1];
struct Entity {
    float matrix[16];
    Byte pad40[0x8];
    U flags;
    Byte pad4c[0xa];
    short model;
    Byte pad58[0x2fc];
    int vehicleKind;
    Byte pad358[0x3a0];
    Entity* nearPeds[10];
    Byte pad720[0x5a];
    unsigned short nearCount;
    Byte pad77c[0xa0];
    Entity* f81c;
    Byte pad820[0x94];
    int state;
    int state2;
    Byte pad8bc[0x402];
    signed char fcbe;
    Byte padcbf[0x1];
    Vec& getPosition(){return *reinterpret_cast<Vec*>(&matrix[12]);}
    bool isVehicle()const{return (flags&14)==4;}
    bool isPed()const{return (flags&14)==6;}
    U& visibility(){return flags;}
    int& pedState(){return state;}
};
typedef char EntitySize[sizeof(Entity)==0xcc0?1:-1];
struct Garage {
    void* door1;
    void* door2;
    Byte pad8[0x8];
    float x1;
    float x2;
    float y1;
    float y2;
    float door1X;
    float door1Y;
    Byte pad28[0x15];
    Byte kind;
    Byte pad3e[0x2];
};
typedef char GarageSize[sizeof(Garage)==0x40?1:-1];
struct Zone {
    short x1;
    short x2;
    short y1;
    short y2;
};
// Inline copy of the helper at 0x08a1a8c8. Taking the operands by reference leaves two dead stack words
// (the original has them at sp+0xf0 and sp+0x190).
inline int larger(const int& a,const int& b){return b<a?a:b;}
// Stand-in for whatever inline the original applied to the two unused door distances: binding a float
// temporary to a reference leaves an unreferenced 16-byte stack slot (sp+0xd0, sp+0x3a0) and no code.
inline float keepF(const float& v){return v;}
typedef char ZoneSize[sizeof(Zone)==0x8?1:-1];
struct Pad {
    Byte pad0[0x9a];
    unsigned short disable;
    void enableCamera(){disable&=~1;}
};
typedef char PadSize[sizeof(Pad)==0x9c?1:-1];
struct Cam {
    short mode;
    Byte pad2[0xe];
    float frontX;
    float frontY;
    Byte pad18[0x8];
    Vec source;
    Byte pad30[0x40];
    Entity* target;
    Byte pad74[0x8];
    float beta;
    Byte pad80[0x20];
    Byte lookingAtVector;
    Byte pada1[0x2];
    Byte resetStatics;
    Byte pada4[0x40];
    float pedHeightOffset;
    float pedHeightSpeed;
    float carHeightOffset;
    float carHeightSpeed;
    Byte padf4[0x20];
    float transitionBeta;
    Byte pad118[0x10];
    float fov;
    Byte pad12c[0x74];
    Vec fixedVector;
    Vec fixedSource;
    Vec fixedUp;
    Vec lastAboveWater;
    Byte pad1e0[0x80];
};
typedef char CamSize[sizeof(Cam)==0x260?1:-1];
struct PlayerInfo {
    Entity* ped;
    Byte pad4[0x15c];
};
typedef char PlayerInfoSize[sizeof(PlayerInfo)==0x160?1:-1];
struct Camera {
    Byte pad0[0x30];
    float posX;
    float posY;
    float posZ;
    Byte pad3c[0x14];
    Byte activeCam;
    Byte pad51[0x8];
    Flag wideScreen;
    Flag f5a;
    Byte pad5b[0x15];
    Cam cams[3];
    Byte pad790[0x8];
    float carZoom;
    Byte pad79c[0x8];
    Flag f7a4;
    Flag f7a5;
    Byte pad7a6[0x6];
    Flag f7ac;
    Flag f7ad;
    Byte pad7ae[0x6];
    float pedZoom;
    short weaponMode;
    Byte pad7ba[0x6];
    Entity* target;
    Garage* garage;
    Garage* garage2;
    Byte pad7cc[0x14];
    Flag f7e0;
    Byte pad7e1[0x1f];
    int controller;
    Flag f804;
    Byte pad805[0x1];
    Flag f806;
    Byte pad807[0x4];
    Flag zoneChecksOn;
    Flag f80c;
    Flag idle;
    Byte pad80e[0x2];
    Flag inGarage;
    Byte pad811[0x1];
    Flag leftGarage;
    Byte pad813[0x1];
    Flag f814;
    Flag lookingAtPlayer;
    Flag lookingAtVector;
    Byte pad817[0x2];
    Flag startInterScript;
    Byte pad81a[0x1];
    Flag wasOnTrain;
    Flag leftTrain;
    Flag f81d;
    Flag f81e;
    Flag f81f;
    Flag f820;
    Flag f821;
    Byte pad822[0x1];
    Flag f823;
    Flag f824;
    Flag closeInZone;
    Byte pad826[0x6];
    Flag f82c;
    Byte pad82d[0x1f];
    int zoneFrame;
    float f850;
    float f854;
    Byte pad858[0x28];
    float f880;
    float f884;
    float f888;
    float f88c;
    float f890;
    Byte pad894[0x20];
    short f8b4;
    Byte pad8b6[0x1a];
    Vec f8d0;
    Vec fixedVector;
    Vec fixedSource;
    Vec fixedUp;
    Byte pad910[0x148];
    Flag garageCamSet;
    Flag fa59;
    Byte pada5a[0xc6];
    short fb20;
    Byte padb22[0x2];
    short fb24;
    Byte padb26[0xa];
    void setActiveMode(int m){cams[activeCam].mode=m;}
    void control_08a28d34();
};
typedef char CameraSize[sizeof(Camera)==0xb30?1:-1];
#endif
