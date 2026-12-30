#ifndef VCS_EMPIRE_STORAGE_HPP
#define VCS_EMPIRE_STORAGE_HPP
#include "../text/types.hpp"
#include "../radar/sprite.hpp"
#include "../vectors/store.hpp"
#include "../readers/async_io.hpp"
namespace clean_images {struct Image;}
#include "../vectors/placement.hpp"
namespace clean_empire {
using clean_heap::Heap;
using clean_heap::Byte;
using clean_heap::U;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::Kind;
using namespace clean_read;
extern "C" char emptyText;

struct Text:clean_text::Text {
    Text(){count=0;data=&emptyText;}
    Text(const Text& other);
    Text& operator=(const Text& other);
};
struct Color:clean_radar::Tint {
    Color(){}
    Color(Byte red,Byte green,Byte blue,Byte alpha){r=red;g=green;b=blue;a=alpha;}
    Color(const Color& c){r=c.r;g=c.g;b=c.b;a=c.a;}
    Color& operator=(const Color& incoming){
        Color& dst=*this;
        const Color& c=incoming;
        U red=c.r,green=c.g,blue=c.b;
        dst.r=red;
        U alpha=c.a;
        dst.g=green;
        dst.b=blue;
        dst.a=alpha;
        return dst;
    }
};
struct Item {
    Text text;
    U id;
    int x,y;
    U align,style;
    float scale;
    Color first;
    signed char mode;
    Color second;
    signed char count;
    Byte kind;
    short width,height;
    // The simple constructor leaves the six substitution words untouched.
    int values[6];
    Item():x(0),y(0),align(0),style(1),scale(1.0f),first(255,255,255,255),
           mode(0),second(255,0,0,64),count(0),kind(0),width(0),height(0){}
};
struct List {Item *first,*end,*limit;};
struct Panel {Byte active;int x,y,w,h,style;Color first,second;List items;};
struct Hud {U pad[2];Panel **first,**end,**limit; U nextId;float sx,sy;int skip;};
typedef char validLayout[sizeof(Text)==8 && sizeof(Color)==4 && sizeof(Panel)==44 && sizeof(Item)==72 && sizeof(Hud)==36 ? 1 : -1];
extern "C" {
extern Heap object_08bc6500,collisionHeap;
extern char empireName[7],empirePath[];
void assignText(clean_text::Text*,const char*,U);
void initText(clean_text::Text*,const char*,U);
void releaseImage(Heap*,void*);
int findTextureSlot(const char*);
void appendChars(clean_text::Text*,const char*);
void reserveStreaming(U);
void* allocateImage(Heap*,U);
void decodeDictionary(clean_images::Image*,int);
void growHudItems(List*,Item*,const Item&,const Kind&,U,bool);
}
static inline void* getBytes(U n){
    void* p=allocateBytes(n);
    if(!p)p=retryAllocation(n);
    return p;
}
static inline Item* reserveItems(U n){return n?static_cast<Item*>(getBytes(sizeof(Item)*n)):0;}
static inline const U& maxCount(const U& a,const U& b){return a<b?b:a;}
inline Text::Text(const Text& other){initText(this,other.data,other.count);}
inline Text& Text::operator=(const Text& other){
    assignText(this,other.data,other.count);
    return *this;
}
static inline void construct(Item* p,const Item& src){new (p) Item(src);}
static inline Item* cloneRange(Item* first,Item* last,Item* dest,const Kind&){
    for(;first!=last;++first,++dest)construct(dest,*first);
    return dest;
}
static inline Item* fill(Item* dest,U n,const Item& src,const Kind&){
    for(;n;--n,++dest)construct(dest,src);
    return dest;
}
static inline void drop(Text* t){
    if(t && t->data!=&emptyText)releaseImage(&object_08bc6500,t->data);
}
static inline void discard(Item* first,Item* last,const Kind&){
    for(;first!=last;++first)if(first)drop(&first->text);
}
static inline void destroyRange(Item* first,Item* last){
    const Kind& tag=Kind();
    discard(first,last,tag);
}
static inline U itemCount(const List* l){return l->end-l->first;}

}
#endif
