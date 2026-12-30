#include "../font_colors/font.hpp"
namespace clean_font {
extern "C" {
unsigned readWord_0897415c(const unsigned*);
int measureLine(Byte*,const Half*,int*,int,const Box*,Byte);
}
inline unsigned alignment(const Byte* font){return readWord_0897415c(reinterpret_cast<const unsigned*>(font));}
extern "C" {

int countTextLines(Byte* font,const Half* text,int x,const Box* box,Byte wrap){
    int consumed=0;
    int next=0;
    int lines=0;
    int start=x;
    while(*text){
        if(measureLine(font,text,&consumed,x,box,wrap)<=0)break;
        text+=consumed;
        ++lines;
        if(alignment(font)&1){
            x=int(box->x0);
            continue;
        }
        if(alignment(font)&2){
            x=int(box->x0+((box->x1-box->x0)*0.5f-
                measureLine(font,text,&next,int(box->x0),box,wrap)/2));
            continue;
        }
        if(alignment(font)&4){
            x=int(box->x1-measureLine(font,text,&next,int(box->x0),box,wrap));
            continue;
        }
        x=start;
    }
    return lines;
}
}
}
