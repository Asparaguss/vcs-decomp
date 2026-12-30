namespace clean_garage_record {
typedef unsigned char Byte;
typedef signed char SByte;
typedef unsigned U;

struct Tint {Byte r,g,b,a;};
struct Vector { float x,y,z; };
struct Vehicle {
    Byte base[0x10];
    Vector forward;
    Byte restBasis[0x30-0x1c];
    Vector position;
    Byte restTransform[0x48-0x3c];
    U flags;
    Byte toModel[0x56-0x4c];
    short model;
    Byte toState[0xec-0x58];
    U state;
    Byte toPaint[0x224-0xf0];
    Tint first,second;
    SByte option1,option2;
    Byte toProperties[0x267-0x22e];
    SByte prop7,prop8,prop9,prop10;
    Byte toColor[0x2b7-0x26b];
    Byte color;
    Byte toKind[0x354-0x2b8];
    int kind;
};
struct Car:Vehicle {
    Byte toExtra[0x675-0x358];
    SByte extra;
    Byte toValue[0x6ac-0x676];
    float value;
};
struct Cycle:Vehicle {
    Byte toValue[0x548-0x358];
    float value;
};
struct Record {
    int model;
    Vector position,forward;
    float value;
    U flags;
    Tint first,second;
    Byte color;
    SByte option1,option2;
};
typedef char validLayout[sizeof(Record)==48 && sizeof(Vehicle)==0x358 &&
                         sizeof(Car)==0x6b0 && sizeof(Cycle)==0x54c?1:-1];

// The caller supplies one free record in its four-slot array. Kind selects
// the valid derived storage. Leave padding and all vehicle fields alone.
extern "C" void storeGarageRecord(Record* out,const Vehicle* v)
{
    out->model=v->model;
    const Vector& position=v->position;
    out->position.x=position.x;
    out->position.y=position.y;
    out->position.z=position.z;
    const Vector& forward=v->forward;
    out->forward.x=forward.x;
    out->forward.y=forward.y;
    out->forward.z=forward.z;
    out->first.r=v->first.r;
    out->first.g=v->first.g;
    out->first.b=v->first.b;
    out->first.a=v->first.a;
    out->second.r=v->second.r;
    out->second.g=v->second.g;
    out->second.b=v->second.b;
    out->second.a=v->second.a;
    out->color=v->color;
    out->option1=v->option1;
    out->option2=v->option2;
    out->value=1.0f;
    out->flags=0;
    if(v->prop10&0x1)out->flags|=32768;
    if(v->flags&(1u<<26))out->flags|=1;
    if(v->flags&(1u<<27))out->flags|=2;
    if(v->flags&0x40000)out->flags|=4;
    if(v->flags&(1u<<28))out->flags|=8;
    if(v->flags&(1u<<29))out->flags|=16;
    if(v->prop9&0x8)out->flags|=32;
    if(v->prop7&0x1)out->flags|=64;
    if(v->state&0x1)out->flags|=128;
    if(v->kind==0){
        if(v->prop8&1)out->flags|=256;
        const Car* car=static_cast<const Car*>(v);
        if(car->extra&7)out->flags|=512;
        if(car->extra&64)out->flags|=1024;
        out->value=car->value;
    }
    else if(v->kind==6){
        if(v->prop8&1)out->flags|=256;
        out->value=static_cast<const Cycle*>(v)->value;
    }
    else if(v->kind==9){
        if(v->prop8&1)out->flags|=256;
        const Car* car=static_cast<const Car*>(v);
        if(car->extra&7)out->flags|=512;
        if(car->extra&64)out->flags|=1024;
        out->value=car->value;
    }
    else if(v->kind==8){
        if(v->prop8&1)out->flags|=256;
        out->value=static_cast<const Cycle*>(v)->value;
    }
}
}
