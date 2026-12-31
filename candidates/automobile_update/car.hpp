// Working layout for the vehicle update at 0x08837b78. Field names carry their offset
// until their meaning is established.
#ifndef CAR_08837B78_HPP
#define CAR_08837B78_HPP

struct Vec3 { float x, y, z; };
struct Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec&);
    Vec(const Vec3&);
    Vec& operator+=(const Vec&);
    Vec& operator-=(const Vec&);
    Vec(float, float, float);
    Vec& operator=(const Vec&);
    float Magnitude() const;
    float MagnitudeSqr() const;
} __attribute__((aligned(16)));
Vec operator+(const Vec&, const Vec&);
Vec operator-(const Vec&, const Vec&);
Vec operator*(const Vec&, float);
Vec operator*(float, const Vec&);
Vec operator/(const Vec&, float);
Vec operator-(const Vec&);
float Dot(const Vec&, const Vec&);
struct Matrix {
    Vec right, forward, up, pos;
    int owner[4];
    Matrix(const Matrix&);
    ~Matrix();
};
Vec operator*(const Matrix&, const Vec&);
Vec Multiply3x3(const Matrix&, const Vec&);
struct Line { Vec p0, p1; };
struct ColModel { char pad0[0x3c]; Line* lines; };
struct Damage { char pad[0x20]; };

struct Ped;
struct Car;
struct Pad;
struct Handling {
    char pad0[0xd0];
    unsigned flags;
    bool has(unsigned mask) const { return (flags & mask) != 0; }
};
struct Model16c { float f0, f4, f8; };
struct AutoPilot { char pad[0xa0]; };
// INFERENCE: 16-byte alignment. The local `probe` sits at sp+0x5a0 after a word at sp+0x594 (an unaligned
// struct would be at sp+0x598); 8 would give the same slot. Vec in this build is 16-aligned for the VFPU.
struct Contact { char pad[0x20]; } __attribute__((aligned(16)));

struct Entity {
    Vec right; // 0x0
    Vec forward; // 0x10
    Vec up; // 0x20
    Vec pos; // 0x30
    char pad040[0x8];
    unsigned w48; // 0x48
    unsigned w4c; // 0x4c
    char pad050[0x6];
    short h56; // 0x56
    char pad058[0x4];
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void vf24();
    virtual void vf25();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void vf30(int);
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void vf41(Ped*, int);
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual int vf46(Entity**, void*);
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual int vf51();
    virtual void vf52(float, int, int, int, int, int);
    virtual void slot52();
    virtual void vf54();
    Matrix& matrix() { return *(Matrix*)this; }
    Vec speedAt_08830c0c(const Vec&);
};

struct Car : Entity {
    void* p60; // 0x60
    char pad064[0xc];
    Vec v70; // 0x70
    Vec v80; // 0x80
    Vec v90; // 0x90
    Vec va0; // 0xa0
    Vec vb0; // 0xb0
    Vec vc0; // 0xc0
    float fd0; // 0xd0
    float fd4; // 0xd4
    float fd8; // 0xd8
    // INFERENCE: one of the two `/ mass` sites in 0x08837b78 reads 0xd8 through a const inline accessor.
    // Cause identified (-tr13): inside a const member `this` is `const Car*`, so the load is a different
    // expression (<TO_DEREF <TO_TAS const this>>) from the plain `fd8` read at +0x3418 and gets its own
    // value number, which is what puts the quotient in $f24 and the mass in $f12 at +0x35f8..+0x3624.
    // Which of the two sites has the accessor, and its real name, are not known.
    float mass() const { return fd8; }
    char pad0dc[0x10];
    unsigned wec; // 0xec
    char pad0f0[0x18];
    float f108; // 0x108
    char pad10c[0x24];
    signed char b130; // 0x130
    char pad131[0x4];
    unsigned char ub135; // 0x135
    char pad136[0x2a];
    Handling* p160; // 0x160
    char pad164[0x8];
    Model16c* p16c; // 0x16c
    void* p170; // 0x170
    void* p174; // 0x174
    char pad178[0x8];
    AutoPilot ap; // 0x180
    char pad220[0x15];
    unsigned char ub235; // 0x235
    char pad236[0x22];
    float f258; // 0x258
    float f25c; // 0x25c
    float f260; // 0x260
    unsigned char ub264; // 0x264
    signed char b265; // 0x265
    signed char b266; // 0x266
    signed char b267; // 0x267
    signed char b268; // 0x268
    // INFERENCE: the bit-fields of byte 0x269 sit inside a nested (here anonymous) struct, not directly in the
    // class. A nested bit-field access is exact for the alias analysis; a direct one aliases every member first
    // used after it. Evidence: the bit-7 read is hoisted above float stores at +0x8b8/+0x92c/+0x95c and the
    // store at +0x21e8 does not force a reload of p6dc[i]. Whether the neighbouring flag bytes share the struct
    // cannot be read from this function (they are plain bytes with masks here).
    struct { char f269_0 : 1; char f269_1 : 1; char f269_2 : 1; char f269_3 : 1; char f269_4 : 1; char f269_5 : 1; char f269_6 : 1; char f269_7 : 1; }; // 0x269
    unsigned char f26a_0 : 1; unsigned char f26a_1 : 1; unsigned char f26a_2 : 1; unsigned char f26a_3 : 1; unsigned char f26a_4 : 1; unsigned char f26a_5 : 1; unsigned char f26a_6 : 1; unsigned char f26a_7 : 1; // 0x26a
    signed char b26b; // 0x26b
    char pad26c[0x8];
    float f274; // 0x274
    char pad278[0x4];
    float f27c; // 0x27c
    float f280; // 0x280
    unsigned char b284; // 0x284
    char pad285[0x3];
    float f288; // 0x288
    char pad28c[0xe];
    short h29a; // 0x29a
    Entity* p29c; // 0x29c
    char pad2a0[0x1a];
    signed char b2ba; // 0x2ba
    signed char b2bb; // 0x2bb
    unsigned w2bc; // 0x2bc
    char pad2c0[0xa0];
    void* p360; // 0x360
    char pad364[0xc];
    Vec v370; // 0x370
    char pad380[0x4];
    Ped* p384; // 0x384
    char pad388[0x28];
    Damage damage; // 0x3b0
    char pad3d0[0x1a0];
    Contact c570[4]; // 0x570
    float f5f0[4]; // 0x5f0
    float f600[4]; // 0x600
    float f610[4]; // 0x610
    char pad620[0x4];
    float f624; // 0x624
    float f628; // 0x628
    int w62c[4]; // 0x62c
    char pad63c[0x4];
    unsigned char ub640[4]; // 0x640
    float f644[4]; // 0x644
    float f654[4]; // 0x654
    float f664[4]; // 0x664
    char pad674[0x1];
    signed char b675; // 0x675
    // INFERENCE: byte 0x676 is eight direct `char : 1` bit-fields. Evidence: its store at +0x298 is the only
    // thing found that stops the load of 0x160 from moving above +0x2b4 while the loads of 0x266, 0x676 and
    // 0x269 still move to +0x1e8.
    char f676_0 : 1; char f676_1 : 1; char f676_2 : 1; char f676_3 : 1; char f676_4 : 1; char f676_5 : 1; char f676_6 : 1; char f676_7 : 1; // 0x676
    char pad677[0x1];
    Entity* p678; // 0x678
    short h67c; // 0x67c
    char pad67e[0xa];
    float f688[4]; // 0x688
    float f698[4]; // 0x698
    float f6a8; // 0x6a8
    float f6ac; // 0x6ac
    float f6b0; // 0x6b0
    char pad6b4[0x24];
    float f6d8; // 0x6d8
    Entity* p6dc[4]; // 0x6dc
    char pad6ec[0x4];
    Vec v6f0[4]; // 0x6f0
    Ped* p730; // 0x730
    char pad734[0x1c];
    unsigned char ub750; // 0x750
    char pad751[0xb];
    unsigned char ub75c; // 0x75c
    unsigned char ub75d; // 0x75d
    unsigned char ub75e; // 0x75e
    char pad75f[0x5];
    int w764[4]; // 0x764
    void update_08837b78();
};

#endif
