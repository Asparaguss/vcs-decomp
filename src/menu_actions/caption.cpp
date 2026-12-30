#include "widget.hpp"
namespace clean_menu_actions {
using clean_labels::labels;
using clean_labels::resolveLabel;
extern "C" {
void writeWord_08b0c498(U);
void resetFont();
void setFontTint(const Tint*);
void setFontScale(float);
void setJustification(U);
const Tint* getFontTint();
Box* makeRect(Box*,float,float,float,float);
void drawLabel(const Half*,int,int,const Tint*,const Box*,Byte);
}
static inline Tint* tintColor(Tint* tint,Byte r,Byte g,Byte b,Byte a)
{
    Byte red=r,green=g,blue=b,alpha=a;
    tint->r=red;
    tint->g=green;
    tint->b=blue;
    tint->a=alpha;
    return tint;
}
static inline Tint* copyTint(Tint* dest,const Tint* source)
{
    dest->r=source->r;
    dest->g=source->g;
    dest->b=source->b;
    dest->a=source->a;
    return dest;
}
static inline Color getTint(const Color& c){return c;}
extern "C" {
void drawWidgetCaption(Widget* self)
{
    writeWord_08b0c498(self->font);
    setJustification(4);
    Box rect;
    float right=float(self->x+self->xOffset);
    float left=right-float(self->width);
    float top=float(self->y+self->yOffset);
    float bottom=top+float(self->height);
    makeRect(&rect,left,top,right,bottom);
    Tint color;
    Tint* tint=copyTint(&color,getFontTint());
    const Half* name=resolveLabel(labels(),self->label.first);
    drawLabel(name,self->x+self->xOffset,self->y+self->yOffset,tint,&rect,0);
}
void applyRowFont(Widget* self)
{
    writeWord_08b0c498(self->font);
    resetFont();
    Tint tint;
    Color packed=getTint(self->normal);
    setFontTint(tintColor(&tint,packed.tint.r,packed.tint.g,packed.tint.b,packed.tint.a));
    setFontScale(self->scale);
    setJustification(1u<<self->alignment);
}
void drawHighlight(Widget* self)
{
    if(self->visible){
        applyRowFont(self);
        Tint tint;
        Color packed=getTint(self->highlight);
        setFontTint(tintColor(&tint,packed.tint.r,packed.tint.g,packed.tint.b,packed.tint.a));
        drawWidgetCaption(self);
    }
}
}
}
