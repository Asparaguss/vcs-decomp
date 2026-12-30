#include "../vehicle_model/vehicle_callbacks.hpp"
namespace clean_vehicle {
extern "C" unsigned leaf_08b58b3c(Byte*,Byte*,unsigned);
// The shared bounded comparison at 08b58b3c has a mutable-byte prototype.
// Its verified body only reads the two strings.
static inline unsigned comparePrefix(const char* name,const char* text,unsigned length)
{
    return leaf_08b58b3c(reinterpret_cast<Byte*>(const_cast<char*>(name)),
                         reinterpret_cast<Byte*>(const_cast<char*>(text)),length);
}
// The separate five-character comparison treats a zero result as a match.
static inline int differentPrefix(const char* name,const char* text,unsigned count)
{
    unsigned i;
    for(i=0;i<count;++i){
        if(*name!=*text)return 1;
        if(!*name)return 0;
        ++name;
        ++text;
    }
    return 0;
}
extern "C" {
extern const char extraPrefix[6],screenPrefix[11],tailPrefix[14],rotorPrefix[13],propPrefix[12];
Level* queueNearPart(Level*);
Level* drawNearPart(Level*);
Level* fadeDistantPart(Level*);
Level* queueClosePart(Level*);
Level* drawClosePart(Level*);
Level* queueBlade(Level*);
Level* queueTail(Level*);

// Part is the visitor ABI view of an atomic Level. On a low-detail match
// detach the node, release the level and stop visiting without reading it again.
Object* setRoadPart(Object* part,int context)
{
    const char* name=getMotionFrameName(reinterpret_cast<Level*>(part)->header.frame);
    Byte alpha=0;
    visitLevelMaterials(reinterpret_cast<Level*>(part)->geometry,checkVehicleAlpha,&alpha);
    if(findPartName(name,highName) || !differentPrefix(name,extraPrefix,5)){
        if(alpha)setPartRender(reinterpret_cast<Level*>(part),queueNearPart);
        else if(!comparePrefix(name,screenPrefix,10))setPartRender(reinterpret_cast<Level*>(part),queueNearPart);
        else setPartRender(reinterpret_cast<Level*>(part),drawNearPart);
    }else if(findPartName(name,lowName)){
        detachClumpLevel(reinterpret_cast<Object*>(context),reinterpret_cast<Level*>(part));
        releaseLevel(reinterpret_cast<Level*>(part));
        part=0;
    }else if(findPartName(name,distantName))setPartRender(reinterpret_cast<Level*>(part),fadeDistantPart);
    else setPartRender(reinterpret_cast<Level*>(part),0);
    if(part)markVehicleDamage(reinterpret_cast<Level*>(part),0);
    return part;
}

// The tail name shares the rotor prefix and must be checked first.
// The caller supplies zero context here. Detach uses the level's own links.
Object* setRotorPart(Object* part,int context)
{
    const char* name=getMotionFrameName(reinterpret_cast<Level*>(part)->header.frame);
    Byte alpha=0;
    visitLevelMaterials(reinterpret_cast<Level*>(part)->geometry,checkVehicleAlpha,&alpha);
    if(!comparePrefix(name,tailPrefix,13))setPartRender(reinterpret_cast<Level*>(part),queueTail);
    else if(!comparePrefix(name,rotorPrefix,12))setPartRender(reinterpret_cast<Level*>(part),queueBlade);
    else if(findPartName(name,highName) || !differentPrefix(name,extraPrefix,5)){
        if(alpha)setPartRender(reinterpret_cast<Level*>(part),queueNearPart);
        else if(!comparePrefix(name,screenPrefix,10))setPartRender(reinterpret_cast<Level*>(part),queueNearPart);
        else setPartRender(reinterpret_cast<Level*>(part),drawNearPart);
    }else if(findPartName(name,lowName)){
        detachClumpLevel(reinterpret_cast<Object*>(context),reinterpret_cast<Level*>(part));
        releaseLevel(reinterpret_cast<Level*>(part));
        part=0;
    }else if(findPartName(name,distantName))setPartRender(reinterpret_cast<Level*>(part),fadeDistantPart);
    else setPartRender(reinterpret_cast<Level*>(part),0);
    if(part)markVehicleDamage(reinterpret_cast<Level*>(part),0);
    return part;
}

// Plane low-detail parts remain live and use the mid-distance callbacks.
Object* setPlanePart(Object* part,int)
{
    const char* name=getMotionFrameName(reinterpret_cast<Level*>(part)->header.frame);
    void* geometry=reinterpret_cast<Level*>(part)->geometry;
    Byte alpha=0;
    visitLevelMaterials(geometry,checkVehicleAlpha,&alpha);
    if(!comparePrefix(name,propPrefix,11))setPartRender(reinterpret_cast<Level*>(part),queueBlade);
    else if(findPartName(name,highName) || !differentPrefix(name,extraPrefix,5)){
        if(alpha)setPartRender(reinterpret_cast<Level*>(part),queueClosePart);
        else setPartRender(reinterpret_cast<Level*>(part),drawClosePart);
    }else if(findPartName(name,lowName)){
        if(alpha)setPartRender(reinterpret_cast<Level*>(part),queueMidPart);
        else setPartRender(reinterpret_cast<Level*>(part),drawMidPart);
    }else if(findPartName(name,distantName))setPartRender(reinterpret_cast<Level*>(part),drawDistantPart);
    else setPartRender(reinterpret_cast<Level*>(part),0);
    markVehicleDamage(reinterpret_cast<Level*>(part),0);
    return part;
}
}
}
