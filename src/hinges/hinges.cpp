#include "matrix.hpp"
#include "vehicle_parts.hpp"
namespace clean_vehicle {
extern "C" Model** models;
extern "C" int modelCount;
#define ANGLE_90 1.57079637f
#define ANGLE_72 1.2566371f
#define ANGLE_54 0.94247788f

// 08aad414. Requires an existing entity and a valid loaded model index.
// The handling flags are sampled after each pair of side hinges and again
// after the bonnet. The last sample also controls the boot.
extern "C" void setupHinges(Vehicle* v) {
    const volatile Entity* obj=v->object;
    int id=obj->id;
    Model* m=0;
    if(id<modelCount) {
        int offset=int(sizeof(Model*))*id;
        m=*reinterpret_cast<Model**>(reinterpret_cast<Byte*>(models)+offset);
    }
    Handling* info=m->handling;
    unsigned rear,bonnet,boot,flags;
    if(Byte((info->flags&2)!=0)) {
        v->hinge[2].set(-ANGLE_90,0,0,2);
        v->hinge[3].set(0,ANGLE_90,1,2);
        rear=Byte((info->flags&1)>0);
    } else {
        v->hinge[2].set(-ANGLE_72,0,0,2);
        v->hinge[3].set(0,ANGLE_72,1,2);
        rear=Byte((info->flags&1)>0);
    }
    if(rear) {
        v->hinge[4].set(-ANGLE_90,0,1,2);
        v->hinge[5].set(0,ANGLE_90,0,2);
        bonnet=Byte((info->flags&16)>0);
    } else {
        v->hinge[4].set(-ANGLE_72,0,0,2);
        v->hinge[5].set(0,ANGLE_72,1,2);
        bonnet=Byte((info->flags&16)>0);
    }
    if(bonnet) {
        v->hinge[0].set(-ANGLE_54,0,1,0);
        flags=info->flags;
        boot=Byte((flags&32)>0);
    } else {
        v->hinge[0].set(0,ANGLE_54,1,0);
        flags=info->flags;
        boot=Byte((flags&32)>0);
    }
    if(boot)v->hinge[1].set(-ANGLE_72,0,0,0);
    else if(Byte((flags&64)>0))v->hinge[1].set(0,ANGLE_90,1,0);
    else v->hinge[1].set(-ANGLE_54,0,1,0);
}
#undef ANGLE_90
#undef ANGLE_72
#undef ANGLE_54

struct FrameColumn { Byte prefix[0xb0]; Frame* entry; };

// 08aad6c8. A column is the vehicle view shifted by one pointer per frame.
// The null guard and the attachment each read the slot. The original matrix
// translation is restored after changing one angular component.
extern "C" void rotateHinge(Vehicle* v,State* state,int frame,int door) {
    const volatile FrameColumn* column=reinterpret_cast<const volatile FrameColumn*>(
        reinterpret_cast<Byte*>(v)+int(sizeof(Frame*))*frame);
    if(!column->entry)return;
    Frame* ptr=v->frames[frame];
    Matrix m;
    m.attach(ptr+1);
    Vector origin;
    Quad location=static_cast<const volatile Vector*>(&m.rows[3])->q;
    Vector* destination=&origin;
    destination->q=location;
    float angle[3];
    angle[0]=0.0f;angle[1]=0.0f;angle[2]=0.0f;
    float rotation=state->part[door].angle;
    angle[v->hinge[door].axis]=rotation;
    setRotation(&m,angle[0],angle[1],angle[2]);
    setTranslation(&m,origin.v.x,origin.v.y,origin.v.z);
    applyMatrix(&m);
}
}
