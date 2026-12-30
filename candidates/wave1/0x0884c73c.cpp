// Candidate reconstruction for 0x0884c73c (initializeBase_0884c73c).
// Leaf field initialiser: sets a type tag, three floats to zero, and two ints.
typedef unsigned char Byte;
struct Record_0884c73c {
    unsigned short kind;   // +0x00
    Byte gap[14];          // +0x02
    float f0;              // +0x10
    float f1;              // +0x14
    float f2;              // +0x18
    int   pad0;            // +0x1c
    int   i0;              // +0x20
    int   i1;              // +0x24
};
extern "C" void initializeBase_0884c73c(Record_0884c73c* self){
    self->kind=0x59;
    self->f0=0;
    self->f1=0;
    self->f2=0;
    self->i0=-5;
    self->i1=0;
}
