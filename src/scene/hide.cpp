#include "scene_objects.hpp"
namespace clean_scene {
using namespace clean_heap;
struct __attribute__((aligned(16))) SearchPosition:Offset {
    SearchPosition(float a,float b,float c){x=a;y=b;z=c;}
};
extern "C" {
clean_pressure::Model* findModelByName(const char*,int*);
void findNearScene(int,const Offset*,float,Byte,short*,short,RemovedEntity**,Byte,Byte,Byte,Byte,Byte);
}
static inline void registerIndex(Scene* self)
{
    if(self->definitions->removalState[self->removals])
        registerReference(self->definitions->removalState[self->removals],&self->definitions->removalState[self->removals]);
}
extern "C" void hideSceneObjects(Scene* self)
{
    int count=self->removals;
    self->removals=0;
    for(int i=0;i<count;++i){
        int id;
        if(findModelByName(self->definitions->removed[i].name,&id)){
            short n;
            RemovedEntity* list[32];
            SearchPosition pos(self->definitions->removed[i].x,self->definitions->removed[i].y,self->definitions->removed[i].z);
            findNearScene(id,&pos,1.5f,1,&n,32,list,1,0,0,1,1);
            for(int j=0;j<n;++j){
                if(list[j]->enabled()){
                    self->definitions->removalState[self->removals]=list[j];
                    registerIndex(self);
                    self->definitions->removalState[self->removals]->setActive(false);
                    ++self->removals;
                }
            }
        }
    }
}
}
