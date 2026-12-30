#include "record.hpp"
namespace clean_heap {
extern "C" {
void* allocateImage(Heap*,U);
extern Heap positionHeap;
}
}
namespace clean_text {
using namespace clean_heap;
extern "C" {
void initText(Text*,const char*,U);
extern char emptyText;
}
}
namespace clean_channels {
using clean_text::initText;
using clean_text::emptyText;
using clean_heap::positionHeap;
using clean_heap::allocateImage;
extern "C" Record* createRecord(){
    Record* result=0;
    Record* object=static_cast<Record*>(allocateImage(&positionHeap,sizeof(Record)));
    if(object){
        initRecord(object);
        result=object;
    }
    return result;
}
}
