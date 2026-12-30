#include "../radar_lists/cursor.hpp"
namespace clean_state {
using clean_mesh::Cursor;
using clean_mesh::Word;
enum Register {
    Vertex=1,Index=2,Base=16,VertexType=18,Offset=19,RegionStart=21,RegionEnd,
    Lighting,EnableLight0,ClipDepth=28,CullFace,Texture,Fog,Dither,Blend,AlphaTest,DepthTest,
    StencilTest,Antialias,PatchCull,ColorTest,LogicEnable,
    BoneStart=42,BoneData,Morph0,PatchDivision=54,PatchPrimitive,PatchFacing,
    WorldStart=58,WorldData,ViewStart,ViewData,TextureMatrixStart=64,TextureMatrixData,
    ScaleX,ScaleY,ScaleZ,CenterX,CenterY,CenterZ,ScaleU,ScaleV,OffsetU,OffsetV,OffsetX,OffsetY,
    Shade=80,ReverseNormal,MaterialUpdate=83,Emissive,Ambient,Diffuse,Specular,AmbientAlpha,
    SpecularPower=91,AmbientLight,AmbientLightAlpha,LightMode,LightType0,
    Position0=99,Direction0=111,Attenuation0=123,Exponent0=135,Cutoff0=139,LightColors0=143,
    Cull=155,FrameAddress,FrameWidth,ZAddress,ZWidth,TextureAddress0,
    TexturePitch0=168,Palette=176,PaletteUpper,TextureSize0=184,
    TextureMap=192,TextureShade,TextureMode,TextureFormat,PaletteLoad,PaletteFormat,TextureFilter,
    TextureWrap,TextureLevel,TextureFunction,Environment,Flush,Sync,FogSlope,FogEnd,FogColor,LodSlope,
    FrameFormat=210,ClearMode,ScissorStart,ScissorEnd,MinDepth,MaxDepth,ColorFunction,ColorRef,
    ColorMask,AlphaFunction,StencilFunction,StencilOp,DepthFunction,BlendMode,FixedA,FixedB,
    Dither0,Dither1,Dither2,Dither3,LogicOp,DepthMask,WriteColorMask,WriteAlphaMask
};
static inline void emit(Cursor* list,Word op,Word argument)
{
    *list->current=(op<<24)|argument;
    ++list->current;
}
static inline void send(Cursor* list,Word packed){*list->current=packed;++list->current;}
static inline Word packFloat(float value){return reinterpret_cast<Word&>(value)>>8;}
static inline void viewportOffset(Cursor* list,int x,int y)
{
    emit(list,OffsetX,x<<4);
    emit(list,OffsetY,y<<4);
}
// Compute the integral origin before converting to the GE 12.4 format.
static inline int centeredOrigin(int pixels)
{
    int margin=4096-pixels;
    return margin/2;
}
static inline void scissor(Cursor* list,int x,int y,int w,int h)
{
    send(list,((y&1023)<<10)|(Word(ScissorStart)<<24)|(x&1023));
    send(list,((h&1023)<<10)|(Word(ScissorEnd)<<24)|(w&1023));
}
static inline void region(Cursor* list,int x,int y,int w,int h)
{
    send(list,(y<<10)|(Word(RegionStart)<<24)|x);
    send(list,((h-1)<<10)|(Word(RegionEnd)<<24)|(w-1));
}
static inline void dither(Cursor* list,Word op,int low,int a,int b,int c)
{
    send(list,((c&15)<<12)|((b&15)<<8)|((a&15)<<4)|(op<<24)|(low&15));
}
extern "C" {
extern int displayWidth,displayHeight;
extern const int defaultDither[16];
extern const float identity4x4[16];
void* copyList(void*,const void*,Word);
void writeDisplayProjection(Cursor*,const float*);
void writeAffineMatrix(Cursor*,Word,const float*);

void resetDisplayState(Cursor* list)
{
    float matrix[16];
    copyList(matrix,identity4x4,sizeof(matrix));
    // Reset GE state without issuing a primitive or starting a transfer.
    #define RESET(reg) emit(list,reg,0)
    #define RESET4(reg) RESET(reg);RESET(reg+1);RESET(reg+2);RESET(reg+3)
    #define RESET8(reg) RESET4(reg);RESET4(reg+4)
    #define RESET12(reg) RESET8(reg);RESET4(reg+8)
    RESET(Vertex);RESET(Index);RESET(Base);RESET(VertexType);RESET(Offset);
    RESET(RegionStart);RESET(RegionEnd);
    RESET(Lighting);RESET4(EnableLight0);
    RESET(ClipDepth);RESET(CullFace);RESET(Texture);RESET(Fog);RESET(Dither);RESET(Blend);
    RESET(AlphaTest);RESET(DepthTest);RESET(StencilTest);RESET(Antialias);
    RESET(PatchCull);RESET(ColorTest);RESET(LogicEnable);
    RESET8(Morph0);
    RESET(PatchDivision);RESET(PatchPrimitive);RESET(PatchFacing);
    RESET(ScaleX);RESET(ScaleY);RESET(ScaleZ);RESET(CenterX);RESET(CenterY);RESET(CenterZ);
    RESET(ScaleU);RESET(ScaleV);RESET(OffsetU);RESET(OffsetV);RESET(OffsetX);RESET(OffsetY);
    RESET(Shade);RESET(ReverseNormal);RESET(MaterialUpdate);RESET(Emissive);RESET(Ambient);
    RESET(Diffuse);RESET(Specular);RESET(AmbientAlpha);RESET(SpecularPower);
    RESET(AmbientLight);RESET(AmbientLightAlpha);RESET(LightMode);
    RESET4(LightType0);
    RESET12(Position0);RESET12(Direction0);RESET12(Attenuation0);
    RESET4(Exponent0);RESET4(Cutoff0);RESET12(LightColors0);
    RESET(Cull);RESET(FrameAddress);RESET(FrameWidth);RESET(ZAddress);RESET(ZWidth);
    RESET8(TextureAddress0);RESET8(TexturePitch0);RESET(Palette);RESET(PaletteUpper);
    RESET8(TextureSize0);
    RESET(TextureMap);RESET(TextureShade);RESET(TextureMode);RESET(TextureFormat);
    RESET(PaletteLoad);RESET(PaletteFormat);RESET(TextureFilter);RESET(TextureWrap);
    RESET(TextureLevel);RESET(TextureFunction);RESET(Environment);RESET(Flush);RESET(Sync);
    RESET(FogSlope);RESET(FogEnd);RESET(FogColor);RESET(LodSlope);
    RESET(FrameFormat);RESET(ClearMode);RESET(ScissorStart);RESET(ScissorEnd);
    RESET(MinDepth);RESET(MaxDepth);RESET(ColorFunction);RESET(ColorRef);RESET(ColorMask);
    RESET(AlphaFunction);RESET(StencilFunction);RESET(StencilOp);RESET(DepthFunction);
    RESET(BlendMode);RESET(FixedA);RESET(FixedB);
    RESET(LogicOp);RESET(DepthMask);RESET(WriteColorMask);RESET(WriteAlphaMask);
    #undef RESET12
    #undef RESET8
    #undef RESET4
    #undef RESET
    // Projection keeps all sixteen elements. The other transforms send twelve.
    writeDisplayProjection(list,matrix);
    emit(list,ViewStart,0);
    writeAffineMatrix(list,ViewData,matrix);
    emit(list,WorldStart,0);
    writeAffineMatrix(list,WorldData,matrix);
    emit(list,TextureMatrixStart,0);
    writeAffineMatrix(list,TextureMatrixData,matrix);
    for(int i=0;i<8;i++){
        emit(list,BoneStart,i*12);
        writeAffineMatrix(list,BoneData,matrix);
    }
    const int* ditherValues=defaultDither;
    #define ROW(op,i) dither(list,op,ditherValues[(i)],ditherValues[(i)+1],ditherValues[(i)+2],ditherValues[(i)+3])
    ROW(Dither0,0);
    ROW(Dither1,4);
    ROW(Dither2,8);
    ROW(Dither3,12);
    #undef ROW
    int width=displayWidth,height=displayHeight;
    float halfWidth=float(width/2),halfHeight=float(height/2);
    emit(list,ScaleX,packFloat(halfWidth));
    emit(list,ScaleY,packFloat(-halfHeight));
    emit(list,CenterX,packFloat(2048.0f));
    emit(list,CenterY,packFloat(2048.0f));
    viewportOffset(list,centeredOrigin(displayWidth),centeredOrigin(displayHeight));
    // Scissor uses the dimensions. Region uses the final pixel coordinates.
    scissor(list,0,0,displayWidth,displayHeight);
    region(list,0,0,displayWidth,displayHeight);
}
}
}
