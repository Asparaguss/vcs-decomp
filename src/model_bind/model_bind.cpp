#include "model_bind.hpp"
namespace clean_binding {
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
extern "C" int bindModelImage(Manager* m,Image* image,int id){
    Model* modelInfo=model(id);
    const U tag=('m'<<16)|('d'<<8)|'l';
    U bytes=entryAt(m,id)->sectors*2048;
    Image* header=image;
    if(header->tag!=tag || bytes<header->bytes || bytes<header->offset ||
       bytes<header->offset+header->count*4)return 0;
    void* data=unpack(image,tag);
    modelInfo->bind(data,image);
    if(modelInfo->object()->type==2)visitModelObjects(modelInfo->object(),markModelObject,id);
    else if(modelInfo->object()->type==1)markModelObject(modelInfo->object(),id);
    modelInfo->object();
    modelDictionaryReferences(modelInfo);
    modelDictionaryReferences(modelInfo);
    retainModelTexture(modelInfo);
    if(modelInfo->animation()!=-1)retainAnimation(animationStore(),modelInfo->animation());
    // Retain a fixup only when its field and target both refer into the model.
    U* first=reinterpret_cast<U*>(reinterpret_cast<Byte*>(image)+header->offset);
    for(U* it=first;it!=first+header->count;++it){
        U offset=*it;
        U* slot=reinterpret_cast<U*>(reinterpret_cast<U>(image)+offset);
        if(offset<32 || offset>=header->extra ||
            *slot<reinterpret_cast<U>(image)+32 || *slot>=reinterpret_cast<U>(image)+header->extra)*it=0;
    }
    trimImage(&collisionHeap,image,header->bytes,0);
    int result=1;
    setMovable(&collisionHeap,image,true);
    return result;
}
}
