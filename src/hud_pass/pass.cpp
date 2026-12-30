#include "../screen_labels/screen_labels.hpp"
#include "../radar/sprite.hpp"
namespace clean_hud_pass {
using clean_radar::Tint;
using clean_radar::Box;
using clean_radar_icons::Sprite;
struct Hud;
struct Shape {
    float x0,y0,x1,y1;
    Tint tint;
    Byte active,visible;
    short index;
};
typedef char validShape[sizeof(Shape)==24?1:-1];
extern "C" {
    extern Shape screenShapes[16];
    extern Sprite screenSprites[];
    void writeWord_08b0c498(U);
    void resetFont();
    void setJustification(U);
    void setFontScale(float);
    void setFontTint(const Tint*);
    void setFontFlag(U);
    void setFontBox(const Box*);
    void printHudLabel(const Half*,int,int);
    Box* makeRect(Box*,float,float,float,float);
    Box* initRect(Box*,float,float,float,float);
    void drawBox(const Box*,const Tint*,Byte);
    void drawIcon(Sprite*,const Box*,Tint*);
}
struct Color:Tint {
    Color(Byte red,Byte green,Byte blue,Byte alpha) {
        Byte rValue=red,gValue=green,bValue=blue,aValue=alpha;
        r=rValue;
        g=gValue;
        b=bValue;
        a=aValue;
    }
    const Tint* get() const{return this;}
};
struct Area:Box {
    Area(){}
    Box* get(){return this;}
};
// 089bbf60. All 20 labels precede the 16 graphics slots. Independent
// justification flags can overwrite each other in the order shown.
extern "C" void drawScreenPass(Hud*)
{
    Box bounds;
    
    for(int i=0;i<20;i++) {
        if(screenLabels[i].text[0] && (screenLabels[i].flags&32)) {
            writeWord_08b0c498(screenLabels[i].attribute);
            resetFont();
            setFontScale(screenLabels[i].scaleY);
            setFontTint(Color(screenLabels[i].colour.r,screenLabels[i].colour.g,screenLabels[i].colour.b,screenLabels[i].colour.a).get());
            int x=int(screenLabels[i].x);
            int wrap=int(screenLabels[i].wrap);
            if(screenLabels[i].flags&1)setJustification(1);
            if(screenLabels[i].flags&64)setJustification(4);
            if(screenLabels[i].flags&2)setJustification(2);
            setFontBox(makeRect(&bounds,x,0.f,wrap+x,272.f));
            setFontFlag(Byte((screenLabels[i].flags&16)!=0));
            printHudLabel(screenLabels[i].text,int(screenLabels[i].x),int(screenLabels[i].y));
        }
    }
    for(int i=0;i<16;i++) {
        if(screenShapes[i].active && screenShapes[i].visible) {
            if(screenShapes[i].index<0)
                drawBox(initRect(Area().get(),screenShapes[i].x0,screenShapes[i].y0,screenShapes[i].x1,screenShapes[i].y1),&screenShapes[i].tint,1);
            else
                drawIcon(&screenSprites[screenShapes[i].index],initRect(Area().get(),screenShapes[i].x0,screenShapes[i].y0,screenShapes[i].x1,screenShapes[i].y1),&screenShapes[i].tint);
        }
    }
}
}
