namespace clean_cycle_update {
typedef unsigned char Byte;
struct Rider { Byte head[0x894]; int state; };
struct Method { short adjustment; short pad; void (*call)(void*,Rider*,int); };
struct Bike {
    Byte base[0x48];
    unsigned flags;
    Byte rest[0x5c-0x4c];
    Byte* methods;
    Byte more[0x384-0x60];
    Rider* rider;
};
typedef char validLayout[sizeof(Bike)==0x388 && sizeof(Method)==8 ? 1 : -1];
inline bool selected(const Bike* self){return (self->flags & 0x20000)!=0;}
inline void attach(Bike* self,Rider* rider){
    Method* action=reinterpret_cast<Method*>(self->methods+0x1b8);
    action->call(reinterpret_cast<Byte*>(self)+action->adjustment,rider,0);
}
extern "C" {
void updateBike(Bike*);

void updateCycle(Bike* self){
    updateBike(self);
    Rider* rider=self->rider;
    if(rider && rider->state!=16)attach(self,rider);
    // The original checks bit 17 and reaches the epilogue for either result.
    if(selected(self))return;
}
}
}
