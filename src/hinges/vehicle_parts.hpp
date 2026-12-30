#ifndef VCS_CLEAN_VEHICLE_PARTS_HPP
#define VCS_CLEAN_VEHICLE_PARTS_HPP
namespace clean_vehicle {
typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned Word;
struct Reader {
    Word prefix;
    const volatile Byte* current;
};
struct Motion {float angle,oldAngle,speed;Byte tail[20];};
struct State {Byte prefix[0x220]; Half changed;Byte pad[14];Motion part[6];};
extern "C" void readVehicleBase(void*,Reader*,State*);
struct Handling {Byte prefix[0xd0];Word flags;};
struct Model {Byte prefix[0x38];Handling* handling;};
struct Entity {Byte prefix[0x56];short id;};
struct Hinge {
    volatile float maximum,minimum;
    Byte invert,axis;
    Half pad;
    void set(float lo,float hi,Byte dir,Byte ax) {
        minimum=lo;
        maximum=hi;
        invert=dir;
        axis=ax;
    }
};
struct Frame {Byte prefix[0x10];};
struct Vehicle {
    Byte prefix[0x70];
    Entity* object;
    Byte middle[0x3c];
    Frame* frames[29];
    Hinge hinge[6];
};
typedef char sizes[sizeof(Hinge)==12 && sizeof(Motion)==32 && sizeof(Vehicle)==0x16c?1:-1];

}
#endif
