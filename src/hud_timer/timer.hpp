#ifndef HUD_TIMER_HPP
#define HUD_TIMER_HPP
#include "../script/labels.hpp"
#include "../radar/sprite.hpp"
#include "../session_clock/session.hpp"
namespace clean_hud_timer {
using namespace clean_labels;
using clean_radar::Byte;
typedef clean_radar::Box Rect;
using clean_radar::Tint;
using clean_session::Session;
// Same form as the accepted HUD colour helper. The byte copies do not change any value.
struct Color:Tint {
    Color(Byte red,Byte green,Byte blue,Byte alpha)
    {
        Byte redValue=red,greenValue=green,blueValue=blue,alphaValue=alpha;
        r=redValue;
        g=greenValue;
        b=blueValue;
        a=alphaValue;
    }
    const Tint* get() const{return this;}
};
struct Hud;
struct MapIcons;
extern "C" {
extern Hud* service_08bb3438;
extern MapIcons* service_08bb343c;
extern const Session storage_08bc8fc0;
extern char archivePath[256]; // Shared text buffer, used as scratch space here.
extern Half lineLeft[256];
extern Byte escapeStreamLock;
extern const char timeFormat[8],timeLabel[5];
void createService_08b657e8();
void createRadarService();
int formatPath(char*,const char*,...);
void selectFont_089bb298(Hud*);
Byte readByte_089baa68(const Hud*);
void setFontTint(const Tint*);
void widenLabel(const char*,Half*);
int readWord_08adc734(const Session*);
int readWord_08adc774(const Session*);
void drawMapIcon(MapIcons*,unsigned short icon,float x,float y,Byte alpha,Byte red,Byte green,Byte blue);
void resetFont();
void setJustification(U);
void writeWord_08b0c498(U);
void setFontScale(float);
void setFontFlag(U);
void setFontBox(const Rect*);
Rect* makeRect(Rect*,float,float,float,float);
void drawLabel(const Half*,int,int,const Tint*,const Rect*,Byte);
int labelLength(const Half*,int,int,const Rect*,Byte);
void printHudLabel(const Half*,int,int);
float fontHeight();
}
}
#endif
