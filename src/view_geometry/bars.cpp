#include "../camera_core/view.hpp"
#include "../radar/sprite.hpp"
namespace clean_view {
using clean_radar::Tint;
using clean_radar::Box;
struct MapView {
    Byte base[12];
    int left;
    Byte gap[4];
    int right,bottom;
    Byte toCenter[0xd0-0x1c];
    float offsetX,offsetY;
    static inline int half(int size){return size/2;}
};
typedef char validMapView[sizeof(MapView)==0xd8 ? 1 : -1];
extern "C" {
extern int displayWidth,displayHeight;
Box* initRect(Box*,float,float,float,float);
Tint* radarTint(Tint*,int,int,int,int);
void drawBox(const Box*,const Tint*,Byte);

void drawViewBars(Camera* camera)
{
    View* v=view(camera);
    Box area;
    Tint black;
    drawBox(initRect(&area,0.f,v->smoothing/100.f*136.f,480.f,0.f),radarTint(&black,0,0,0,255),1);
    drawBox(initRect(&area,0.f,272.f,480.f,272.f-v->smoothing/100.f*136.f),radarTint(&black,0,0,0,255),1);
}

// The two half-sizes use signed division, including for negative extents.
void drawMapAxes(const MapView* map)
{
    Box area;
    Tint tint;
    drawBox(initRect(&area,map->left,MapView::half(map->bottom)+map->offsetY-1.f,
                     map->right,MapView::half(map->bottom)+map->offsetY+1.f),radarTint(&tint,255,139,194,180),1);
    drawBox(initRect(&area,MapView::half(map->right)+map->offsetX-1.f,0.f,
                     MapView::half(map->right)+map->offsetX+1.f,displayHeight-47),radarTint(&tint,255,139,194,180),1);
}

// The drawing calls may update the display dimensions between rectangles.
void drawLoadProgress(float fraction)
{
    Box area;
    Tint tint;
    drawBox(initRect(&area,28.f,291.f/(displayWidth*3.f*0.25f/displayHeight),
                     142.f,307.f/(displayWidth*3.f*0.25f/displayHeight)),
            radarTint(&tint,0,0,0,204),1);
    drawBox(initRect(&area,25.f,288.f/(displayWidth*3.f*0.25f/displayHeight),
                     139.f,304.f/(displayWidth*3.f*0.25f/displayHeight)),
            radarTint(&tint,0,0,0,255),1);
    drawBox(initRect(&area,26.f,289.f/(displayWidth*3.f*0.25f/displayHeight),
                     138.f,303.f/(displayWidth*3.f*0.25f/displayHeight)),
            radarTint(&tint,255,255,255,255),1);
    drawBox(initRect(&area,26.f,289.f/(displayWidth*3.f*0.25f/displayHeight),
                     fraction*112.f+26.f,303.f/(displayWidth*3.f*0.25f/displayHeight)),
            radarTint(&tint,255,140,255,255),1);
}
}
}
