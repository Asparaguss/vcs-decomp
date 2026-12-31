// Layouts for the camera control candidate 0x08a28d34. Generated from a field list; offsets are the
// ones the original function reads or writes. Names follow use; unknown fields carry their offset.
#ifndef CAMERA_CONTROL_HPP
#define CAMERA_CONTROL_HPP
typedef unsigned char Byte;
typedef unsigned U;
// One-byte flag. Assigning through operator=(int) is what keeps the original's two-armed
// `if(c)flag=1; else flag=0;` as branches (a plain byte member is folded to a compare).
struct Flag {
    Byte v;
    void operator=(int x){v=x;}
    operator Byte()const{return v;}
};
// Three floats in a 16-byte aligned block. The members below are the original's out-of-line functions.
// The original expands the same operations inline before +0xe04, as PSP vector instructions. This source
// calls the functions there too, because it contains no assembly: that is the known difference.
struct Vec {
    float x,y,z,w;
    Vec(){}
    Vec(float a,float b,float c){x=a;y=b;z=c;}
    Vec(const Vec&);                   // 0x08a1ac44
    Vec& operator=(const Vec&);        // 0x08a1accc
    float length()const;               // 0x08a1ac7c
    float length2D()const;             // 0x08a1ac98
    float lengthSqr()const;            // 0x08a1acb4
    void normalize();                  // 0x08a1ac54
    Vec* construct(float,float,float); // 0x08a1ac10, the out-of-line copy of Vec(float,float,float)
} __attribute__((aligned(16)));
typedef char VecSize[sizeof(Vec)==16?1:-1];
// The original loads each row with lv.q, which needs 16-byte alignment, so rows are Vec objects.
struct Matrix { Vec right,forward,up,position; };
struct Entity {
    Matrix matrix;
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
    Vec& getPosition(){return matrix.position;}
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
