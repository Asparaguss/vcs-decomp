#include "../font_colors/font.hpp"
namespace clean_font {
using clean_radar_icons::Sprite;
using clean_radar::Texture;
struct FontRaster {
    Byte base[10];
    signed char xShift,yShift;
};
extern "C" {
unsigned readWord_08973864(const unsigned*);
void selectSlot(int);
extern Sprite* fontSprite;
extern const char fontSpriteMask[1];
void* reserveObject(unsigned);
Sprite* initSprite(Sprite*);
Byte* member_089748d0(Byte*);
void loadMaskedSprite(Sprite*,const char*,const char*);
void writeHalf_0897386c(Half*,unsigned);
void writeHalf_0897387c(Half*,unsigned);
void bindSpriteTexture(Texture* const*);
}
inline const FontRaster* pixels(){
    return reinterpret_cast<const FontRaster*>(fontSprite->texture->raster);
}
extern "C" {

void beginTextBatch(Byte* font){
    selectSlot(readWord_08973864(reinterpret_cast<const unsigned*>(font)));
    if(!fontSprite){
        Sprite* sprite=0;
        Sprite* storage=static_cast<Sprite*>(reserveObject(sizeof(Sprite)));
        if(storage){
            initSprite(storage);
            sprite=storage;
        }
        fontSprite=sprite;
    }
    loadMaskedSprite(fontSprite,reinterpret_cast<const char*>(member_089748d0(font)),fontSpriteMask);
    // Valid font rasters use the six-bit log2 fields at +10 and +11.
    writeHalf_0897386c(reinterpret_cast<Half*>(font),short(1u<<(pixels()->xShift&63)));
    writeHalf_0897387c(reinterpret_cast<Half*>(font),short(1u<<(pixels()->yShift&63)));
    bindSpriteTexture(&fontSprite->texture);
}
}
}
