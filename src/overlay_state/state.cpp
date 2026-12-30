#include "../ge_projection/columns.hpp"
#include "../radar/sprite.hpp"
namespace clean_effect {
using clean_mesh::Cursor;
using clean_mesh::geDisplay;
using clean_mesh::Word;
using clean_radar::Raster;
using clean_radar::setRadarState;
enum Command {
    Blend=33,WorldStart=58,WorldData=59,CenterZ=71,TextureLevel=200,BlendMode=223,FixedA=224,FixedB=225
};
using clean_display_matrix::float24;
static inline void emit(Cursor* list,Word command,Word bits)
{
    *list->current=(command<<24)|bits;
    ++list->current;
}
static inline void writeUnitBasis(Cursor* list)
{
    emit(list,WorldStart,0);
    emit(list,WorldData,float24(1.f));
    emit(list,WorldData,float24(0.f));
    emit(list,WorldData,float24(0.f));
    emit(list,WorldData,float24(0.f));
    emit(list,WorldData,float24(1.f));
    emit(list,WorldData,float24(0.f));
    emit(list,WorldData,float24(0.f));
    emit(list,WorldData,float24(0.f));
    emit(list,WorldData,float24(1.f));
}

extern "C" void beginOverlayGeometry()
{
    Cursor* list=&geDisplay;
    // This sequence writes only the nine matrix basis components.
    writeUnitBasis(list);
    emit(list,TextureLevel,0xf00000);
    emit(list,BlendMode,0x32);
    emit(list,FixedA,0);
    emit(list,FixedB,0);
    emit(list,Blend,1);
    setRadarState(2,0);
    emit(list,CenterZ,float24(list->centerZ+4.f));
    setRadarState(6,0);
    setRadarState(4,reinterpret_cast<Raster*>(1));
    setRadarState(10,reinterpret_cast<Raster*>(1));
    setRadarState(2,reinterpret_cast<Raster*>(1));
}

using clean_radar::Byte;
extern "C" {
extern Byte resetPending;
extern int displayWidth,displayHeight;
Byte readByte_08935094();
void beginViewBuffer();
void clearBuffers(Cursor*,bool,bool,bool,Word,Word);
void swapViewBuffer();
void stopDisplayCallback();
void setSpriteScale(float,float);
void useViewMode(int,int,int,int,int);
static inline void clearAndSwap()
{
    beginViewBuffer();
    clearBuffers(&geDisplay,true,true,true,0,0);
    swapViewBuffer();
}

// Four clear and swap passes straddle the mode change.
void resetViewMode()
{
    if(resetPending && !readByte_08935094()){
        clearAndSwap();
        clearAndSwap();
        stopDisplayCallback();
        useViewMode(0,3,512,320,512);
        setSpriteScale(displayWidth/480.f,displayHeight/272.f);
        clearAndSwap();
        clearAndSwap();
        resetPending=0;
    }
}
}
}
