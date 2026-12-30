#include "dictionary_visit.hpp"
namespace clean_prepare {
extern "C" void* selectDictionary(void* dictionary){
    D_08bb06e8=U(dictionary);
    return dictionary;
}
extern "C" void* visitTextures(void* object,void* (*visit)(void*,void*),void* context){
    Dictionary* dictionary=static_cast<Dictionary*>(object);
    Link* end=&dictionary->names;
    Link* node=dictionary->names.next;
    while(node!=end){
        TextureRef* item=reinterpret_cast<TextureRef*>(reinterpret_cast<Byte*>(node)-(unsigned)&((TextureRef*)0)->entry);
        node=node->next;
        if(!visit(item,context))break;
    }
    return object;
}
}
