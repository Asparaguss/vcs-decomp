#include "../collision/collision_exact.hpp"
namespace vcs { namespace clean_collision {
typedef unsigned U32;
typedef unsigned char Octet;
#define MIX_NAME(A,B,C) do { \
    A-=B; A-=C; A^=C>>13; \
    B-=C; B-=A; B^=A<<8;  \
    C-=A; C-=B; C^=B>>13; \
    A-=B; A-=C; A^=C>>12; \
    B-=C; B-=A; B^=A<<16; \
    C-=A; C-=B; C^=B>>5;  \
    A-=B; A-=C; A^=C>>3;  \
    B-=C; B-=A; B^=A<<10; \
    C-=A; C-=B; C^=B>>15; \
} while(0)
extern "C" U32 nameChecksum(const Octet* data,U32 length,U32 c){
    U32 a,b,left;
    left=length;
    a=b=0x9e3779b9u;
    while(left>=12){
        a+=data[0]+(U32(data[1])<<8)+(U32(data[2])<<16)+(U32(data[3])<<24);
        b+=data[4]+(U32(data[5])<<8)+(U32(data[6])<<16)+(U32(data[7])<<24);
        c+=data[8]+(U32(data[9])<<8)+(U32(data[10])<<16)+(U32(data[11])<<24);
        MIX_NAME(a,b,c);
        data+=12;
        left-=12;
    }
    c+=length;
    // The low byte of c carries the length. The remaining bytes fall through.
    switch(left){
    case 11:c+=U32(data[10])<<24;
    case 10:c+=U32(data[9])<<16;
    case 9:c+=U32(data[8])<<8;
    case 8:b+=U32(data[7])<<24;
    case 7:b+=U32(data[6])<<16;
    case 6:b+=U32(data[5])<<8;
    case 5:b+=data[4];
    case 4:a+=U32(data[3])<<24;
    case 3:a+=U32(data[2])<<16;
    case 2:a+=U32(data[1])<<8;
    case 1:a+=data[0];
    }
    MIX_NAME(a,b,c);
    return c;
}
#undef MIX_NAME
} }
