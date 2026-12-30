#include "images.hpp"
namespace clean_images {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
inline ModelManager* animationStore(){
    if(!modelManager)initModelManager();
    return modelManager;
}
inline void* unpack(Image* image,U tag){
    Record record;
    Byte mode=0;
    record.kind=tag;
    record.info=0;
    record.value=openArea(&record,image,mode);
    return record.value;
}
inline int finish(Image* image){
    trimImage(&collisionHeap,image,image->bytes,0);
    int success=1;
    setMovable(&collisionHeap,image,true);
    return success;
}
extern "C" int receiveModel(Manager* m,int id,Image* image,int){
    Model* object=model(id);
    int animation=object->animation();
    int result;
    if(textureSlots->get(object->texture)->dictionary &&
      (animation==-1 || animationStore()->table->entries[animation].loaded)){
        retainSlot(object->texture);
        if(animation!=-1)retainAnimation(animationStore(),animation);
        selectSlot(object->texture);
        result=bindModelImage(m,image,id);
        decrementSlot(object->texture);
        if(animation!=-1)dropAnimation(animationStore(),animation);
    }else result=0;
    return result;
}
extern "C" int receiveTexture(Manager* m,int id,Image* image,int){
    return decodeTexture(m,image,id);
}
extern "C" int decodeTexture(Manager* m,Image* image,int id){
    trimImage(&collisionHeap,image,image->bytes,0);
    decodeDictionary(image,textureIndex(m,id));
    return 1;
}
extern "C" int receiveCollision(Manager* m,int id,Image* image,int){
    return decodeCollision(m,image,id);
}
extern "C" int decodeCollision(Manager* m,Image* image,int id){
    const U tag=('c'<<24)|('o'<<16)|('l'<<8)|'2';
    U bytes=entryAt(m,id)->sectors*2048;
    if(image->tag!=tag || bytes<image->bytes || bytes<image->offset ||
       bytes<image->offset+image->count*4)return 0;
    const vcs::clean_collision::Directory* data=
        static_cast<const vcs::clean_collision::Directory*>(unpack(image,tag));
    installCollisionBank(collisionIndex(m,id),data,image);
    return finish(image);
}
extern "C" int receiveAnimation(Manager* m,int id,Image* image,int){
    decodeAnimation(m,image,id);
    updateAnimations(animationStore());
    return 1;
}
}
