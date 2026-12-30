#ifndef VCS_EMPIRE_RENDER_HPP
#define VCS_EMPIRE_RENDER_HPP
#include "../empire_storage/empire_storage.hpp"
#include "../script/labels.hpp"
namespace clean_empire {
using namespace clean_labels;
typedef unsigned short Half;
typedef clean_radar::Box Rect;
using clean_radar::Tint;
using clean_radar_icons::Sprite;
struct Particle {int id;float value;Byte active;};
extern "C" {
extern int displayWidth,displayHeight;
extern Half hudSpace[2];
extern char empireName[7],particleSlot[9];
Rect* makeRect(Rect*,float,float,float,float);
Rect* initRect(Rect*,float,float,float,float);
Rect* emptyRect(Rect*);
void writeWord_08b0c498(U);
void resetFont();
void setFontEffectA(Byte,const Tint*);
void setFontEffectB(Byte,const Tint*);
void setFontBox(const Rect*);
void printHudLabel(const Half*,int,int);
void setFontScale(float);
void setFontTint(const Tint*);
void setJustification(U);
void setHudClip(int,int,int,int);
Tint* radarTint(Tint*,int,int,int,int);
void drawBox(const Rect*,const Tint*,Byte);
float fontHeight();
int labelLength(const Half*,int,int,const Rect*,Byte);
void insertNumbers(const Half*,int,int,int,int,int,int,Half*);
void saveDictionary();
int findTextureSlot(const char*);
void selectSlot(int);
Sprite* initSprite(Sprite*);
void loadSprite(Sprite*,const char*);
void drawIcon(Sprite*,const Rect*,Tint*);
void restoreDictionary();
void destroyObject_08af42d0(Sprite*,U);
void detachDictionary(int);
void drawHudPanel(Hud*,Panel*);
void paintHudFrame(Hud*,Rect*,int,Tint*);
void drawHudBackdrop(Hud*,Panel*,Item*);
void drawHudContent(Hud*,Panel*,Item*);
void expandHudValues(Hud*,const Half*,Half*,Item*);
void drawEmpireSprite(Hud*,Panel*,Item*);
}

}
#endif
