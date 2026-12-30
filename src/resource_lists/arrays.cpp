#include "../vectors/pointer_list.hpp"
namespace clean_front {
using namespace clean_heap;
using clean_vectors::PointerList;
struct Widget;
struct Front {Byte prefix[0x24];PointerList<Widget> widgets;Byte tail[8];};
struct FrontList {Front* current;PointerList<Front> a,b;};
struct ColorRange {Byte data[64];};
struct ColorRanges {unsigned short next;PointerList<ColorRange> items;};
struct Vec4 {float x,y,z,w;};
typedef char validLayout[sizeof(Front)==0x38 && sizeof(FrontList)==0x1c && sizeof(ColorRanges)==0x10 ? 1 : -1];
extern "C" {
Front* initFront(Front*,const char*);
ColorRange* initColorRange(ColorRange*,unsigned short,const Vec4*,const Vec4*,U,float);
static inline Front* createFront(const char* name)
{
    Front* p=0;
    Front* slot=static_cast<Front*>(reserveObject(sizeof(Front)));
    if(slot){initFront(slot,name);p=slot;}
    return p;
}
static inline ColorRange* createColorRange(U id,const Vec4* a,const Vec4* b,U color,float factor)
{
    ColorRange* p=0;
    ColorRange* slot=static_cast<ColorRange*>(reserveObject(sizeof(ColorRange)));
    if(slot){initColorRange(slot,id,a,b,color,factor);p=slot;}
    return p;
}
bool loadFrontA(FrontList* host,const char* name)
{
    host->a.append(createFront(name));
    return true;
}
bool loadFrontB(FrontList* host,const char* name)
{
    host->b.append(createFront(name));
    return true;
}
U addColorRange(ColorRanges* list,const Vec4* a,const Vec4* b,U color,float factor)
{
    U id=list->next;
    list->next=(id+1)&0x7fff;
    list->items.append(createColorRange(id,a,b,color,factor));
    return id;
}
}
}
