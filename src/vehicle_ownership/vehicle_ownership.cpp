#include "vehicle_ownership.hpp"
namespace clean_vehicle {
extern "C" void releaseClumpModel(ClumpModel* m){
    if(m->clump){
        releaseClumpGeometry(m->clump);
        forgetField(&m->clump,2);
        m->destroyClump();
        m->clump=0;
        resetModelTexture(m);
        if(m->animation()!=-1)releaseModelIndex(animations(),m->animation());
    }
}
extern "C" void setClumpAnimation(ClumpModel* m,const char* name){
    if(!compareMotionText(name,noAnimation))return;
    m->animationValue=int(reserveArray(stringBytes(name)+1));
    copyTextureName(reinterpret_cast<char*>(m->animationValue),name);
}
extern "C" void bindClumpAnimation(ClumpModel* m){
    if(m->animationValue==-1)return;
    int id=findAnimation(animations(),reinterpret_cast<char*>(m->animationValue));
    freeArray(reinterpret_cast<Byte*>(m->animationValue));
    m->animationValue=id;
}
extern "C" RenderFrame* findClumpFrame(Object* object,U id){
    Query q;
    q.result=0;
    q.id=id;
    visitChildren(static_cast<RenderFrame*>(reinterpret_cast<Clump*>(object)->header.frame),findPartFrame,&q);
    return q.result;
}
extern "C" void releaseVehicleModel(VehicleModel* m){
    detachVehicleParts(m);
    for(U i=0;i<30;++i)forgetField(&m->primary[i],2);
    for(U i=0;i<25;++i)forgetField(&m->secondary[i],2);
    if(m->count>0){
        forgetField(&m->levels,2);
        for(U i=0;i<U(m->count);++i)releaseGeometry(m->levels[i],0);
        m->levels=0;
    }
    releaseClumpModel(m);
}
extern "C" Object* makeVehicleClump(VehicleModel* m){
    Object* object=attachAnimationTree(m);
    if(object && m->count && compareLabelKey(m->label,policeLabel)){
        RenderFrame* root=static_cast<RenderFrame*>(reinterpret_cast<Clump*>(object)->header.frame);
        int part=chooseFirstPart(m);
        if(part!=-1 && m->levels[part]){
            Level* level=static_cast<Level*>(cloneLevel(m->levels[part],0));
            RenderFrame* frame=newFrame();
            transformFrame(frame,reinterpret_cast<Transform*>(&static_cast<RenderFrame*>(m->levels[part]->header.frame)->matrices[0]),0);
            initialize_0895b9c8(level,frame);
            attachClumpLevel(object,level);
            attachFrame(root,frame);
        }
        modelColors->first=part;
        part=chooseSecondPart(m);
        if(part!=-1 && m->levels[part]){
            Level* level=static_cast<Level*>(cloneLevel(m->levels[part],0));
            RenderFrame* frame=newFrame();
            transformFrame(frame,reinterpret_cast<Transform*>(&static_cast<RenderFrame*>(m->levels[part]->header.frame)->matrices[0]),0);
            initialize_0895b9c8(level,frame);
            attachClumpLevel(object,level);
            attachFrame(root,frame);
        }
        modelColors->second=part;
    }else{
        modelColors->first=-1;
        modelColors->second=-1;
    }
    m->paintA.r=m->paintA.g=m->paintA.b=0;
    m->paintB.r=m->paintB.g=m->paintB.b=0;
    retainClumpInstances(object);
    return object;
}
extern "C" void setVehicleAnimation(VehicleModel* m,const char* name){
    if(!compareMotionText(name,noVehicleAnimation)){
        m->vehicleAnimation=-1;
        return;
    }
    m->vehicleAnimation=int(reserveArray(stringBytes(name)+1));
    copyTextureName(reinterpret_cast<char*>(m->vehicleAnimation),name);
}
extern "C" void bindVehicleAnimation(VehicleModel* m){
    if(m->vehicleAnimation==-1)return;
    int id=findAnimation(animations(),reinterpret_cast<char*>(m->vehicleAnimation));
    freeArray(reinterpret_cast<Byte*>(m->vehicleAnimation));
    m->vehicleAnimation=id;
}
extern "C" int partPosition(VehicleModel* m,Axis* out,U id){
    RenderFrame* frame=findClumpFrame(m->clump,id);
    if(frame){
        const FrameMatrix& matrix=frame->matrices[0]; out->x=matrix.m[12]; out->y=matrix.m[13]; out->z=matrix.m[14];
        return 1;
    }
    return 0;
}
extern "C" Level* applyPartMask(Level* level,int mask){
    if(readShort_089452f4(reinterpret_cast<short*>(level))&mask){
        level->header.flags=0;
        goto done;
    }
    level->header.flags=4;
done:
    return level;
}
}
