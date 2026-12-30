#include "vehicle_model.hpp"
namespace clean_vehicle {
extern "C" void bindVehicleClump(VehicleModel* m,Object* clump,void* image){
    m->image=image;
    m->clump=clump;
    prepareClump(clump);
    retainField(&m->image,2,1);
    retainClumpGeometry(m->clump);
    retainField(&m->clump,2,1);
}
extern "C" RenderFrame* findPartFrame(RenderFrame* frame,void* context){
    RenderFrame* f=frame;
    Query* q=static_cast<Query*>(context);
    if(q->id==readWord_089452fc(reinterpret_cast<U*>(f))){
        q->result=f;
        return 0;
    }
    visitChildren(f,findPartFrame,q);
    if(q->result)return 0;
    return f;
}
extern "C" Level* dropVehiclePart(Level* p,int context){
    if(p->header.type==1){
        detachClumpLevel(reinterpret_cast<Object*>(context),p);
        forgetField(&p->state[1],2);
        forgetField(&p->state[2],2);
        forgetField(&p->header.frame,2);
        forgetField(&p->link.next,2);
        forgetField(&p->link.previous,2);
        forgetField(&p->state[0],2);
        releaseLevel(p);
    }
    return p;
}
extern "C" void detachVehicleParts(VehicleModel* m){
    Part** parts=&vehicleParts[m->kind];
    for(int i=0;(*parts)[i].name;++i){
        if((*parts)[i].flags&0x208)continue;
        Query q;
        q.result=0;
        q.id=(*parts)[i].frame;
        visitChildren(static_cast<RenderFrame*>(reinterpret_cast<Clump*>(m->clump)->header.frame),findPartFrame,&q);
        if(q.result && ((*parts)[i].flags&4) && m->wheel!=-1){
            visitLevels(q.result,dropVehiclePart,int(m->clump));
        }
    }
}
extern "C" Level* markVehicleDamage(Level* p,int){
    RenderFrame* f=static_cast<RenderFrame*>(p->header.frame);
    if(findPartName(getMotionFrameName(f),damagedName)){
        p->header.flags=0;
        addLevelFlags(p,2);
    }else if(findPartName(getMotionFrameName(f),intactName))addLevelFlags(p,1);
    return p;
}
extern "C" Byte* checkVehicleAlpha(Byte* material,void* context){
    if(member_08b3e084(material)[3]!=255){
        *static_cast<Byte*>(context)=1;
        return 0;
    }
    return material;
}
extern "C" void installVehicleModel(VehicleModel* m,VehicleImage* data,void* image){
    m->image=image;
    bindVehicleClump(m,data->clump,image);
    for(U i=0;i<30;++i){
        m->primary[i]=data->primary[i];
        if(m->primary[i])retainField(&m->primary[i],2,1);
    }
    for(U i=0;i<25;++i){
        m->secondary[i]=data->secondary[i];
        if(m->secondary[i])retainField(&m->secondary[i],2,1);
    }
    m->count=data->count;
    if(m->count>0){
        m->levels=data->levels;
        retainField(&m->levels,2,1);
        for(U i=0;i<U(m->count);++i){
            prepareModel(m->levels[i]);
            retainGeometry(m->levels[i],0);
        }
    }else m->levels=0;
    Part** parts=&vehicleParts[m->kind];
    m->paintA.a=0;
    m->paintB.a=0;
    for(int i=0;(*parts)[i].name;++i){
        if((*parts)[i].flags&0x208)continue;
        Query q;
        q.result=0;
        q.id=(*parts)[i].frame;
        visitChildren(static_cast<RenderFrame*>(reinterpret_cast<Clump*>(m->clump)->header.frame),findPartFrame,&q);
        if(q.result && ((*parts)[i].flags&4) && m->wheel!=-1){
            Level* p=model(m->wheel)->method4();
            destroyFrame(static_cast<RenderFrame*>(p->header.frame));
            initialize_0895b9c8(p,q.result);
            attachClumpLevel(m->clump,p);
            setPartRender(p,drawModelLevel);
            Axis scale={m->scale,m->scale,m->scale};
            scaleFrame(q.result,&scale,1);
            retainField(&p->state[1],2,1);
            retainField(&p->state[2],2,1);
            retainField(&p->header.frame,2,1);
            retainField(&p->link.next,2,1);
            retainField(&p->link.previous,2,1);
            retainField(&p->state[0],2,1);
        }
    }
}

}
