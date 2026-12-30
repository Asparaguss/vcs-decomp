#include "../radar/sprite.hpp"
namespace clean_markers {
using clean_radar::Byte;
using clean_radar::Tint;
using clean_radar::Box;
struct Page;
extern "C" {
    Box* initRect(Box*,float,float,float,float);
    void drawScaledQuad(float,float,float,float,float,float,float,float,const Tint*);
    void drawBox(const Box*,const Tint*,Byte);
}

// The draw helpers consume these four bytes and the rectangle during the
// call. The temporary area is initialized by initRect before it is read.
struct Color:Tint {
    Color(unsigned rgba) {
        r=rgba>>24;
        g=rgba>>16;
        b=rgba>>8;
        a=rgba;
    }
    const Tint* get() const {return this;}
};
struct Area:Box {
    Area(){}
    Box* get(){return this;}
};

// 089bcc20. The page pointer is unused. All 22 calls in 089c20e4 use
// x=120 or 240 and y in {161,175,189,203}. Integer offsets precede the
// conversion to float. The fourth vertex repeats the first for a triangle.
extern "C" void drawIndicator(Page*,int x,int y,int kind,unsigned rgba)
{
    switch(kind) {
    case 0:
        drawScaledQuad(x-3,y+5,x+3,y+5,x,y-2,x-3,y+5,Color(rgba).get());
        break;
    case 1:
        drawScaledQuad(x-3,y-2,x+3,y-2,x,y+5,x-3,y-2,Color(rgba).get());
        break;
    case 2:
        drawBox(initRect(Area().get(),x-2,y-2,x+2,y+2),Color(rgba).get(),1);
        break;
    }
}
}
