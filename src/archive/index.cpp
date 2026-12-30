#include "archive.hpp"
namespace vcs { namespace archive {
extern "C" {

ModelObject* markModelObject(ModelObject* object,int id){
    if(object->id==-1)object->id=id;
    return object;
}

void requestBaseVehicle(Manager* m){
    m->count=0;
    m->cursor=0;
    requestImage(m,207,1,0);
}

void clearArchiveLock(Manager* m){m->locked=false;}
void setArchiveLock(Manager* m){m->locked=true;}
bool isArchiveLocked(Manager* m){return m->locked;}

Entry* entryAt(Manager* m,int id){return &m->entries[id];}
Byte hasImage(Manager* m,int id){
    int exists=0;
    if(id>=0 && id<m->total && m->entries[id].sectors>0)exists=1;
    return Byte(exists);
}
bool imageReady(Manager* m,int id){return entryAt(m,id)->status==1;}

int vehicleAt(Manager* m,int index){
    int* slots=m->slots;
    return slots[index];
}
int collisionImageId(Manager* m,int index){return index+m->collisions;}
int textureId(Manager* m,int index){return index+m->textures;}
int animationId(Manager* m,int index){return index+m->animations;}
int collisionIndex(Manager* m,int id){return id-m->collisions;}
int textureIndex(Manager* m,int id){return id-m->textures;}
int animationIndex(Manager* m,int id){return id-m->animations;}
clean_index::Archive* archiveExtra(Manager* m){return &m->extra;}
void archiveNoop(Manager*){}

int emptyVehicleSlot(Manager* m){
    int* slots=m->slots;
    for(int i=0;i<20;i++)if(slots[i]==-1)return i;
    return -1;
}

void adjustImageCharge(Manager* m,int,int delta){m->used+=delta;}

}
} }
