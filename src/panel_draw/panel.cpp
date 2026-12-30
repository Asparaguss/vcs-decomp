#include "../menu_actions/widget.hpp"
namespace clean_panel_draw {
using namespace clean_menu_actions;
using clean_radar::Texture;
using clean_radar::setRadarState;
using clean_labels::labels;
using clean_labels::resolveLabel;
extern "C" {
void applyRowFont(Widget*);
Box* initRect(Box*,float,float,float,float);
Tint* radarTint(Tint*,int,int,int,int);
void emitBox(const Box*,const Tint*);
Text* allocateMenuText(Text*,const Text*);
Half* copyLabel(Half*,const Half*);
void expandControls(Half*);
void setJustification(U);
Box* makeRect(Box*,float,float,float,float);
int labelLength(const Half*,int,int,const Box*,Byte);
const Tint* getFontTint();
void drawLabel(const Half*,int,int,const Tint*,const Box*,Byte);
}
struct Name:Text {
    ~Name(){if(first)releaseBytes(reinterpret_cast<Byte*>(first));}
    Name(const Name& src){allocateMenuText(this,&src);}
};
struct Entry {Byte code;int x,y,width,height;Texture* texture;Name name;};
struct Caption {Byte code;int x,y;char key[8];Byte right;};
struct Panel:Widget {
    Text slot,name;
    Texture* image;
    Entry *first,*last,*limit;
    Entry footer;
    Caption *begin,*end,*capacity;
    Byte unused,selected;
};
typedef char validLayout[sizeof(Panel)==0x114 && sizeof(Entry)==36 && sizeof(Caption)==24 ? 1:-1];
static inline Tint* copyTint(Tint* dest,const Tint* source)
{
    dest->r=source->r;
    dest->g=source->g;
    dest->b=source->b;
    dest->a=source->a;
    return dest;
}
extern "C" void drawPanel(Panel* self)
{
    applyRowFont(self);
    Tint white;
    setRadarState(1,self->image->raster);
    Box back;
    initRect(&back,float(self->x),float(self->y),float(self->x+self->width),float(self->y+self->height));
    emitBox(&back,radarTint(&white,255,255,255,255));
    Entry entry=self->first[self->selected];
    setRadarState(1,entry.texture->raster);
    Box leftSide;
    initRect(&leftSide,float(self->x+entry.x),float(self->y+entry.y),float(self->x+entry.x)+float(entry.width)*0.5f,float(self->y+entry.y+entry.height));
    emitBox(&leftSide,radarTint(&white,255,255,255,255));
    Entry footer=self->footer;
    setRadarState(1,footer.texture->raster);
    Box rightSide;
    initRect(&rightSide,float(self->x+footer.x)+float(footer.width)*0.5f,float(self->y+footer.y),float(self->x+footer.x+footer.width),float(self->y+footer.y+footer.height));
    emitBox(&rightSide,radarTint(&white,255,255,255,255));
    for(U i=0;i<U((reinterpret_cast<int>(self->end)-reinterpret_cast<int>(self->begin))/int(sizeof(Caption)));++i){
        Caption row=self->begin[i];
        if(row.code!=self->selected)continue;
        Half name[256];
        copyLabel(name,resolveLabel(labels(),row.key));
        expandControls(name);
        Box rect;
        Tint tint;
        float x,y,right,bottom;
        if(row.right){
            setJustification(4);
            right=float(self->x+row.x);
            Box bounds;
            x=right-float(labelLength(name,0,0,makeRect(&bounds,0.f,0.f,478.f,270.f),1));
            y=float(self->y+row.y);
            bottom=y+10.f;
        }else{
            setJustification(1);
            x=float(self->x+self->width+row.x);
            right=475.f;
            y=float(self->y+row.y);
            bottom=y+10.f;
        }
        makeRect(&rect,x,y,right,bottom);
        drawLabel(name,int(x),int(y),copyTint(&tint,getFontTint()),&rect,0);
    }
}
}
