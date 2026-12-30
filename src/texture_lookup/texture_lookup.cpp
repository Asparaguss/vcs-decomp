#include "texture_lookup.hpp"
namespace clean_prepare {
extern "C" TextureRef* dictionaryByName(Dictionary* dictionary,const char* name){
    Link* end=&dictionary->names;
    Link* node=dictionary->names.next;
    while(node!=end){
        TextureRef* item=reinterpret_cast<TextureRef*>(reinterpret_cast<Byte*>(node)-(unsigned)&((TextureRef*)0)->entry);
        const char* text=item->name;
        if(text && !compareMotionText(text,name))return item;
        node=node->next;
    }
    return 0;
}
extern "C" TextureRef* dictionaryByKey(Dictionary* dictionary,U key){
    Link* end=&dictionary->names;
    Link* node=dictionary->names.next;
    while(node!=end){
        TextureRef* item=reinterpret_cast<TextureRef*>(reinterpret_cast<Byte*>(node)-(unsigned)&((TextureRef*)0)->entry);
        const char* text=item->name;
        if(text && nameKey(text)==key)return item;
        node=node->next;
    }
    return 0;
}
extern "C" TextureRef* findNamedTexture(const char* name,const char*){
    Dictionary* current=reinterpret_cast<Dictionary*>(D_08bb06e8);
    if(current){
        TextureRef* result=dictionaryByName(current,name);
        if(!result){
            int id=findTextureSlot(genericTexture);
            if(id!=-1)result=dictionaryByName(static_cast<Dictionary*>(textureSlots->get(id)->dictionary),name);
        }
        return result;
    }
    Link* node=dictionaries.next;
    Link* end=&dictionaries;
    while(node!=end){
        Dictionary* dictionary=reinterpret_cast<Dictionary*>(reinterpret_cast<Byte*>(node)-(unsigned)&((Dictionary*)0)->link);
        TextureRef* result=dictionaryByName(dictionary,name);
        if(result)return result;
        node=node->next;
    }
    return 0;
}
extern "C" Texture* acquireSpriteTexture(const char* name,const char* mask){
    TextureRef* result=findNamedTexture(name,mask);
    if(result){
        ++result->references;
        return reinterpret_cast<Texture*>(result);
    }
    return 0;
}
}
