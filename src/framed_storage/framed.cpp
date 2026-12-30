#include "../vectors/store.hpp"
#include "../vectors/placement.hpp"
#include "../radar/sprite.hpp"

namespace clean_float_growth {
using clean_vectors::Kind;
using clean_heap::U;
using clean_heap::Byte;
namespace framedvector {
struct FramedVector {
    U first;
    float x,y,z;
    Byte tail[4];
};
typedef FramedVector Entry;
struct Store {
    Entry *first,*end,*limit;
    U size()const{return end-first;}
};
extern "C" void growFramedVectorRecords(Store* self,Entry* position,const Entry& value,const Kind&,U n,Byte atEnd);
}}

namespace clean_framed_storage {
using clean_float_growth::framedvector::Store;
using clean_float_growth::framedvector::Entry;
using clean_float_growth::framedvector::growFramedVectorRecords;
using clean_vectors::Kind;
using clean_heap::U;
using clean_heap::Byte;
using clean_radar::Box;
typedef unsigned short Half;
struct Menu {
    Byte prefix[192];
    int width,span,spacing;
    Store rows;
    U selected;
    float speed;
};
struct Item {
    U before;
    const char* path;
    U after;
};
struct Directory {
    Byte prefix[12];
    Item *first,*end,*limit;
    Byte middle[12];
    U* order;
    U size()const{return end-first;}
};
typedef char validLayout[sizeof(Menu)==224 && sizeof(Item)==12 && sizeof(Entry)==20 && sizeof(Directory)==40 ? 1 : -1];
extern "C" {
extern void* service_08bb3468;
void createService_08b68290();
float leaf_08b514a8(Byte*);
U allocationMessage(const char*);
void abortRuntime();
extern char framedVectorError[7];
const Half* formatFramedPath(Directory*,const char*);
Half* copyLabel(Half*,const Half*);
Byte* currentFramedFont();
void ensureGlyphs(Byte*,Half*);
Box* makeRect(Box*,float,float,float,float);
int labelLength(const Half*,int,int,const Box*,Byte);
}
static inline Directory* directory(){
    if(!service_08bb3468)createService_08b68290();
    return static_cast<Directory*>(service_08bb3468);
}
static inline Entry& at(const Store& rows,U index){
    if(index>=rows.size()){
        allocationMessage(framedVectorError);
        abortRuntime();
    }
    return rows.first[index];
}
static inline Item& item(const Directory& owner,U index){
    if(index>=owner.size()){
        allocationMessage(framedVectorError);
        abortRuntime();
    }
    return owner.first[index];
}

// Use only live ranges with representable counts. Growth may invalidate
// the previous range, so no reference is retained across an append.
static inline Entry* transfer(Entry* first,Entry* last,Entry* out,const Kind&,const Kind&){
    for(int count=last-first;count>0;++first,--count,++out)*out=*first;
    return out;
}
static inline void destroy(Entry* first,Entry* last,const Kind&){
    while(first!=last){
        first->~Entry();
        ++first;
    }
}
static inline void erase(Store& rows,Entry* first,Entry* last){
    const Kind& a=Kind();
    const Kind& b=Kind();
    Entry* next=transfer(last,rows.end,first,a,b);
    const Kind& c=Kind();
    destroy(next,rows.end,c);
    rows.end=next;
}
static inline void append(Store& rows,const Entry& value){
    if(rows.end!=rows.limit){
        new(static_cast<void*>(rows.end))Entry(value);
        ++rows.end;
    }else{
        growFramedVectorRecords(&rows,rows.end,value,Kind(),1,1);
    }
}
extern "C" void rebuildFramedRows(Menu* menu)
{
    erase(menu->rows,menu->rows.first,menu->rows.end);
    for(U i=0;i<directory()->size();++i){
        Entry row;
        row.first=directory()->order[i];
        row.x=float(int(i)*menu->spacing);
        row.y=0.f;
        row.z=0.f;
        row.tail[0]=1;
        append(menu->rows,row);
    }
}

extern "C" void scrollFramedRows(Menu* menu)
{
    int selected=int(at(menu->rows,menu->selected).x);
    float step=0.f;
    int target=int(leaf_08b514a8(reinterpret_cast<Byte*>(menu)));
    for(U i=0;i<menu->rows.size();++i){
        if(i==menu->selected && selected==target){
            Box bounds;
            Half name[68];
            U key=at(menu->rows,i).first;
            const char* path=item(*directory(),key).path;
            copyLabel(name,formatFramedPath(directory(),path));
            ensureGlyphs(currentFramedFont(),name);
            int length=labelLength(name,0,0,makeRect(&bounds,0.f,0.f,10000.f,10000.f),1);
            int extra=length-menu->width;
            if(extra<12)extra+=12;
            if(length>=2)--length;
            if(menu->width<length){
                step=menu->speed;
                if(extra<25)step*=0.5f;
                if(at(menu->rows,i).z>0.f){
                    if(at(menu->rows,i).y<extra)at(menu->rows,i).z=step;
                    else at(menu->rows,i).z=-step;
                }else{
                    if(at(menu->rows,i).y>0.f)at(menu->rows,i).z=-step;
                    else at(menu->rows,i).z=step;
                }
            }
            at(menu->rows,i).y+=at(menu->rows,i).z;
        }else{
            at(menu->rows,i).y-=at(menu->rows,i).y*0.25f;
        }
    }
}
}
