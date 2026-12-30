#include "../font_colors/font.hpp"
namespace clean_font {
extern "C" {
unsigned identity_0897385c(unsigned);
const Glyph* firstGlyph(Byte*,Half);
const Glyph* secondGlyph(Byte*,Half);
int emitGlyph(Byte*,const Glyph*,int,int,const Color*,const Box*);

int drawTextGlyph(Byte* font,Half code,int x,int y,const Color* color,const Box* box){
    if(identity_0897385c(reinterpret_cast<unsigned>(font))){
        Byte* page=reinterpret_cast<Byte*>(identity_0897385c(reinterpret_cast<unsigned>(font)));
        return emitGlyph(font,firstGlyph(page,code),x,y,color,box);
    }
    return x;
}

int drawSecondGlyph(Byte* font,Half code,int x,int y,const Color* color,const Box* box){
    if(identity_0897385c(reinterpret_cast<unsigned>(font))){
        Byte* page=reinterpret_cast<Byte*>(identity_0897385c(reinterpret_cast<unsigned>(font)));
        return emitGlyph(font,secondGlyph(page,code),x,y,color,box);
    }
    return x;
}

Half tokenCharacter(Byte*,const Half* text){
    if(*text=='~'){
        Half tag=text[1];
        if(text[2]=='~')return tag;
    }
    return 0;
}

void setTokenColor(Byte* font,const Color* color){
    Color* out=reinterpret_cast<Color*>(font+28);
    Byte r=color->r;
    Byte g=color->g;
    Byte b=color->b;
    out->r=r;
    Byte a=color->a;
    out->g=g;
    out->b=b;
    out->a=a;
}
}
}
