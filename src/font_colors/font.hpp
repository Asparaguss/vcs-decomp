#ifndef VCS_CLEAN_FONT_HPP
#define VCS_CLEAN_FONT_HPP
#include "../radar/sprite.hpp"
namespace clean_font {
typedef unsigned char Byte;
struct Color {
    Byte r,g,b,a;
    Color(Byte red,Byte green,Byte blue,Byte alpha):r(red),g(green),b(blue),a(alpha){}
};
using clean_radar::Box;
typedef unsigned short Half;
struct Glyph { short leading,width,trailing; Half height,code,u,v; };
typedef char glyphSize[sizeof(Glyph)==14 ? 1 : -1];
}
#endif
