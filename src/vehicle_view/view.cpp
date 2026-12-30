namespace clean_vehicle {struct Vehicle;}
namespace clean_vehicle_view {
using clean_vehicle::Vehicle;
typedef unsigned char Byte;
typedef unsigned U;
// Partial view through the vtable. The base initialization also writes the
// larger instance at +0x170, +0x174 and +0x178. Allocation is external.
struct Owner {Byte base[0x5c];const U* methods;};
extern "C" {
    int checkMotion(Vehicle*);
    void updateMotion(Vehicle*,U);
    void* initializeVehicleView(void*);
    void finishBase_08a8223c(void*,U);
    void deleteObject_08abe2c0(void*);
    extern const U vtable_08ba7df8[];
}

extern "C" int hasMotion(Vehicle* v) {return checkMotion(v);}

extern "C" void changeMotion(Vehicle* v,U argument) {updateMotion(v,argument);}

extern "C" void* initializeView(Owner* self) {
    initializeVehicleView(self);
    self->methods=vtable_08ba7df8;
    return self;
}

extern "C" void finishBase_08aad844(void* data,U flags) {
    Owner* self=static_cast<Owner*>(data);
    if(data) {
        self->methods=vtable_08ba7df8;
        finishBase_08a8223c(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
