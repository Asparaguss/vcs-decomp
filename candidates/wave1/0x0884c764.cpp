// Candidate reconstruction for 0x0884c764 (constructor).
// Sets the vtable, initialises flag bytes, constructs the embedded member at
// +0x24, then clears the remaining scalar members.
typedef unsigned U;
typedef unsigned char Byte;
struct Member_0884c764 { Byte bytes[24]; };
struct Record_0884c764 {
    Byte head[4];                        // +0x00
    const U* methods;                    // +0x04
    Byte gap8[8];                        // +0x08
    Byte b16,b17,b18,b19,b20,b21,b22;    // +0x10..0x16
    Byte pad23;                          // +0x17
    U w24;                               // +0x18
    U w28;                               // +0x1c
    Byte gap32[4];                       // +0x20
    Member_0884c764 member;              // +0x24..0x3c
    U w60,w64,w68,w72,w76,w80;           // +0x3c..0x54
    Byte gap84[28];                      // +0x54..0x70
    U w112;                              // +0x70
    Byte gap116[4];                      // +0x74..0x78
    U w120;                              // +0x78
    Byte b124;                           // +0x7c
    Byte gap125[11];                     // +0x7d..0x88
    U w136;                              // +0x88
    Byte b140;                           // +0x8c
    Byte gap141[16];                     // +0x8d..0x9d
    Byte b157,b158;                      // +0x9d,+0x9e
    Byte gap159;                         // +0x9f
    U w160;                              // +0xa0
};
extern "C" void constructMember_000ddec0(Member_0884c764*);
extern const U vtable_08ba92d4[];
extern "C" void* construct_0884c764(Record_0884c764* self){
    self->methods=vtable_08ba92d4;
    self->b16=0;
    self->b17=0;
    self->b18=0;
    self->b19=0;
    self->b20=0;
    self->b21=1;
    self->b22=0;
    self->w24=0;
    self->w28=0;
    constructMember_000ddec0(&self->member);
    self->w60=0;
    self->w64=0;
    self->w68=0;
    self->w72=0;
    self->w76=0;
    self->w80=0;
    self->w112=0;
    self->w120=0;
    self->b124=0;
    self->w136=0;
    self->b140=0;
    self->b157=0;
    self->b158=0;
    self->w160=0;
    return self;
}
