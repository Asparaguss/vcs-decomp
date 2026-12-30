#include "../motion_groups/group.hpp"
#include "../clump_list/clump.hpp"

namespace clean_cycle_action {
using clean_clump::visitModelObjects;
using clean_images::ModelManager;
using clean_atomic::Level;
using clean_atomic::readWord_08968f88;
struct MotionBank {
    char name[24];
    int first,count;
    Byte extra[12];
};
struct MotionEntry {
    AnimationInfo info;
    unsigned reserved;
    const char* name()const{return reinterpret_cast<const char*>(info.prefix);}
};
struct MotionDirectory {
    Byte prefix[0x1013c];
    MotionEntry* motions;
    MotionBank* banks;
    int motionCount,bankCount;
};
struct DirectoryManager {unsigned prefix[2];MotionDirectory* table;};
struct AssetModel {
    unsigned pad[2],key;
    Byte fields[24];
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual Object* instance();
    virtual void method5();
    virtual Object* object();
};
struct PoseTree { Byte prefix[8];void* pose; };
typedef char validBank[sizeof(MotionBank)==44 && sizeof(MotionEntry)==40 && sizeof(MotionGroup)==20 && sizeof(AssetModel)==40 ? 1 : -1];
inline void giveMotionIndex(Animation* clip,int id){ clip->index=id; }
inline ModelManager* getMotionManager(){
    if(!modelManager)initModelManager();
    return modelManager;
}
inline void giveMotionGroup(Animation* clip,int id){ clip->group=id; }
inline MotionRange* getRangeByGroup(MotionGroup* group){
    if(!modelManager)initModelManager();
    return &reinterpret_cast<SetManager*>(modelManager)->table->ranges[group->kind];
}
extern "C" {
extern const char* playerNames[17];
extern const char* cutsceneNames[17];
extern const char playerLabel,motionCutsceneLabel;
extern const char pedBank,fightBank,swimBank,driveByBank;
extern int modelCount;
extern AssetModel** models;
unsigned nameKey(const char*);
void dispose_088e25c4(void*);
// This use consumes the pointer returned by the native array constructor.
MotionAsset* initArray(void*,unsigned,unsigned,void* (*)(void*));
void* initMotionAsset(void*);
int hasAnimation(Object*);
int releaseClump(Object*);
void mapClumpMotion(Object*);
void bindMotionTracks(Animation*,Object*,AnimationInfo*,Byte,Byte);
unsigned dispatchAndClear_089694d0(void*);
unsigned readWord_0896950c(const unsigned*);
int compareMotionText(const char*,const char*);
MotionBank* findMotionBank(ModelManager*,const char*);
AnimationInfo* findBankMotion(ModelManager*,const char*,MotionBank*);
AssetModel* findMotionInfo(const char*);
Object* clearSkinPose(Object*,int);
void loadMotionGroup(MotionGroup*,const char*);

AssetModel* findMotionInfo(const char* name){
    unsigned key=nameKey(name);
    unsigned player=nameKey(&playerLabel);
    if(key==nameKey(&motionCutsceneLabel)){
        for(int i=0;cutsceneNames[i][0];++i){
            if(player==nameKey(playerNames[i])){
                name=cutsceneNames[i];
                break;
            }
        }
    }
    key=nameKey(name);
    for(int i=0;i<modelCount;++i){
        AssetModel* model=i<modelCount?models[i]:0;
        if(model && model->object() && *reinterpret_cast<Byte*>(model->object())==2 && model->key==key)return model;
    }
    return 0;
}

MotionBank* findMotionBank(ModelManager* manager,const char* name){
    for(int i=0;i<reinterpret_cast<DirectoryManager*>(manager)->table->bankCount;++i){
        if(!compareMotionText(reinterpret_cast<DirectoryManager*>(manager)->table->banks[i].name,name))return &reinterpret_cast<DirectoryManager*>(manager)->table->banks[i];
    }
    return 0;
}

AnimationInfo* findBankMotion(ModelManager* manager,const char* name,MotionBank* bank){
    DirectoryManager* data=reinterpret_cast<DirectoryManager*>(manager);
    MotionEntry* motion=&data->table->motions[bank->first];
    for(int i=0;i<bank->count;++i,++motion){
        if(!compareMotionText(motion->name(),name))return &motion->info;
    }
    return 0;
}

Object* clearSkinPose(Object* object,int context){
    if(readWord_08968f88(reinterpret_cast<const unsigned*>(reinterpret_cast<Level*>(object)->geometry))){
        PoseTree* tree=reinterpret_cast<PoseTree*>(readWord_0896950c(reinterpret_cast<const unsigned*>(object)));
        if(tree){
            if(tree->pose)dispatchAndClear_089694d0(tree->pose);
            tree->pose=0;
        }
    }
    return object;
}

void loadMotionGroup(MotionGroup* group,const char* name){
    if(group->entries)dispose_088e25c4(group);
    group->bank=findMotionBank(getMotionManager(),name);
    group->entries=initArray(0,group->bank->count,sizeof(MotionAsset),initMotionAsset);
    group->count=0;
    for(int i=0;i<group->bank->count;++i){
        if(!modelManager)initModelManager();
        MotionDirectory* table=reinterpret_cast<DirectoryManager*>(modelManager)->table;
        MotionEntry* motion=&table->motions[i+group->bank->first];
        AssetModel* model=findMotionInfo(motion->name());
        if(!model){
            // Preserve the original bank ordinal. A missing model still uses a slot.
            ++group->count;
            continue;
        }
        Object* instance=model->instance();
        mapClumpMotion(instance);
        bindMotionTracks(&group->entries[i].clip,instance,&motion->info,0,1);
        if(hasAnimation(instance))visitModelObjects(instance,clearSkinPose,0);
        releaseClump(instance);
        giveMotionIndex(&group->entries[i].clip,i+group->kind);
        group->entries[i].clip.group=group->id;
        ++group->count;
    }
    group->count=group->bank->count;
}

void loadMaskedGroup(MotionGroup* group,const char* name,const char* names,const char* modelsByName,int stride){
    if(!modelsByName){
        loadMotionGroup(group,name);
        return;
    }
    if(group->entries)dispose_088e25c4(group);
    group->bank=findMotionBank(getMotionManager(),name);
    group->entries=initArray(0,group->bank->count,sizeof(MotionAsset),initMotionAsset);
    group->count=0;
    for(int i=0;i<group->bank->count;++i){
        if(!modelManager)initModelManager();
        int id=i+group->bank->first;
        MotionDirectory* table=reinterpret_cast<DirectoryManager*>(modelManager)->table;
        MotionEntry* motion=&table->motions[id];
        int match=-1;
        const char* text=names;
        for(int j=0;j<group->bank->count;++j,text+=stride){
            if(!compareMotionText(motion->name(),text))match=j;
        }
        if(match==-1)continue;
        AssetModel* model=findMotionInfo(modelsByName+match*stride);
        if(!model)continue;
        Object* instance=model->instance();
        mapClumpMotion(instance);
        bindMotionTracks(&group->entries[group->count].clip,instance,&motion->info,1,1);
        if(hasAnimation(instance))visitModelObjects(instance,clearSkinPose,0);
        releaseClump(instance);
        giveMotionIndex(&group->entries[group->count].clip,i+group->kind);
        giveMotionGroup(&group->entries[group->count].clip,group->id);
        ++group->count;
    }
}

void loadMotionList(MotionGroup* group,const char* name,Object* instance,int count){
    if(group->entries)dispose_088e25c4(group);
    group->bank=findMotionBank(getMotionManager(),name);
    group->entries=initArray(0,count,sizeof(MotionAsset),initMotionAsset);
    bool direct=true;
    if(name && (!compareMotionText(name,&pedBank) || !compareMotionText(name,&fightBank)
        || !compareMotionText(name,&swimBank) || !compareMotionText(name,&driveByBank)))direct=false;
    group->count=0;
    for(int i=0;i<count;++i){
        if(!modelManager)initModelManager();
        SetTable* table=reinterpret_cast<SetManager*>(modelManager)->table;
        MotionRange* range=&table->ranges[i+group->kind];
        const char* label=reinterpret_cast<const char*>(range->reserved);
        if(!modelManager)initModelManager();
        AnimationInfo* info=findBankMotion(modelManager,label,group->bank);
        bindMotionTracks(&group->entries[i].clip,instance,info,0,direct);
        giveMotionIndex(&group->entries[i].clip,i+getRangeByGroup(group)->first);
        giveMotionGroup(&group->entries[i].clip,group->id);
        ++group->count;
    }
    group->count=count;
}
}
}
