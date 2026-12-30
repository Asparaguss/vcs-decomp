#include "../ge_projection/columns.hpp"

namespace clean_ge_defaults {
using clean_mesh::geDisplay;
using clean_display_matrix::float24;
using clean_display_matrix::emit;

extern "C" clean_mesh::Byte geStateFlag;

enum State {
    Lighting=23,LightEnable0,LightEnable1,LightEnable2,LightEnable3,
    Clip,Cull,Texture,Fog,Dither,Blend,AlphaTest,DepthTest,Stencil,Antialias,
    ScaleU=72,ScaleV,OffsetU,OffsetV,Shade=80,
    MaterialUpdate=83,MaterialEmissive,MaterialAmbient,MaterialDiffuse,
    MaterialSpecular,MaterialAlpha,Shininess=91,Ambient,AmbientAlpha,
    LightMode,LightType0,LightType1,LightType2,LightType3,
    Position0,Position1=102,Position2=105,Position3=108,
    CullDirection=155,TextureMap=192,TextureShade,TextureFilter=198,
    TextureWrap,TextureLevel,TextureFunction,AlphaFunction=219,DepthFunction=222,
    BlendMode,BlendFixA,BlendFixB,DepthMask=231
};

static inline void set(State state,clean_mesh::Word value)
{
    emit(&geDisplay,state,value);
}

static inline void light(unsigned type,unsigned position)
{
    emit(&geDisplay,type,0);
    *geDisplay.current=float24(0.f)|((position)<<24);
    ++geDisplay.current;
    *geDisplay.current=float24(0.f)|((position+1)<<24);
    ++geDisplay.current;
    *geDisplay.current=float24(1.f)|((position+2)<<24);
    ++geDisplay.current;
}

extern "C" void writeGeDefaults(void* /*service*/)
{
    set(Clip,1);
    set(MaterialUpdate,7);
    set(MaterialEmissive,0);
    set(MaterialAmbient,0xffffff);
    set(MaterialAlpha,255);
    set(MaterialSpecular,0xffffff);
    set(MaterialDiffuse,0xffffff);
    set(BlendMode,0x32);
    set(BlendFixA,0);
    set(BlendFixB,0);
    set(Blend,1);
    set(AlphaFunction,0xff0806);
    set(AlphaTest,1);
    set(DepthFunction,7);
    set(DepthTest,1);
    set(DepthMask,0);
    set(Stencil,0);
    set(CullDirection,1);
    set(Cull,0);
    set(Shade,1);
    set(Antialias,0);
    set(Clip,1);
    set(Ambient,0);
    set(AmbientAlpha,255);
    set(Shininess,float24(10.f));
    light(LightType0,Position0);
    light(LightType1,Position1);
    light(LightType2,Position2);
    light(LightType3,Position3);
    set(LightEnable0,0);
    set(LightEnable1,0);
    set(LightEnable2,0);
    set(LightEnable3,0);
    set(Lighting,0);
    set(LightMode,1);
    set(Texture,0);
    set(TextureFunction,0x100);
    set(TextureMap,0);
    set(TextureShade,0x100);
    set(TextureWrap,0);
    set(TextureLevel,0xf00000);
    set(TextureFilter,0x107);
    set(Dither,0);
    set(OffsetU,float24(0.f));
    set(OffsetV,float24(0.f));
    set(ScaleU,float24(1.f));
    set(ScaleV,float24(1.f));
    set(Fog,0);
    geStateFlag=0;
    set(TextureFunction,0x100);
}
}
