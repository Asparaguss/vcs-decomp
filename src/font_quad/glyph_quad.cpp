#include "../font_colors/font.hpp"
namespace clean_font {
using clean_radar::Tint;
inline unsigned glyphU(const Glyph* g){return g->u;}
inline unsigned glyphV(const Glyph* g){return g->v;}
inline unsigned glyphHeight(const Glyph* g){return g->height;}
inline int glyphSpan(const Glyph* g){return g->leading+g->width+g->trailing;}
extern "C" {
Box* initRect(Box*,float,float,float,float);
Tint* radarTint(Tint*,int,int,int,int);
void addSpriteQuad(const Box*,const Tint*,float,float,float,float,float,float,float,float);
short readShort_08973874(const short*);
short readShort_08973884(const short*);
}
inline short pixelWidth(const Byte* font){return readShort_08973874(reinterpret_cast<const short*>(font));}
inline short pixelHeight(const Byte* font){return readShort_08973884(reinterpret_cast<const short*>(font));}
extern "C" {

void paintGlyph(Byte* font,const Glyph* g,const Box* rect,const Color* color){
    Tint tint;
    Box box;
    radarTint(&tint,color->r,color->g,color->b,color->a);
    initRect(&box,rect->x0,rect->y1,rect->x1,rect->y0);

    addSpriteQuad(&box,&tint,
        glyphU(g)/float(pixelWidth(font)), glyphV(g)/float(pixelHeight(font)),
        (glyphU(g)+glyphSpan(g))/float(pixelWidth(font)), glyphV(g)/float(pixelHeight(font)),
        glyphU(g)/float(pixelWidth(font)), (glyphV(g)+glyphHeight(g))/float(pixelHeight(font)),
        (glyphU(g)+glyphSpan(g))/float(pixelWidth(font)), (glyphV(g)+glyphHeight(g))/float(pixelHeight(font)));
}
}
}
