#include "../radar/sprite.hpp"
namespace clean_hud_text {
using clean_radar::Byte;
using clean_radar::Tint;
typedef unsigned short Half;
typedef unsigned U;
// 089baeb8 indexes the slots at +0x21a using 256 halfwords per message.
struct Hud {
    Byte before[0x21a];
    Half message[8][256];
    Byte rest[0x2420-0x121a];
    U stateA,stateB;
};
typedef char validHud[sizeof(Hud)==0x2428 ? 1 : -1];
extern "C" {
    extern float bigLabelProgress[8],bigLabelPosition[8],bigLabelIntensity[8];
    extern float D_08bb3b5c;
    extern int displayWidth,displayHeight;
    void writeWord_08b0c498(U);
    void resetFont();
    void setJustification(U);
    void setFontScale(float);
    void setFontTint(const Tint*);
    void printHudLabel(const Half*,int,int);
}
struct Color:Tint {
    Color(Byte red,Byte green,Byte blue,Byte alpha) {
        r=red;
        g=green;
        b=blue;
        a=alpha;
    }
    const Tint* get() const{return this;}
};

// The active interval is open at each end. The caller at 0897ee30 passes
// a signed scroll converted to float and an unsigned row position.
extern "C" int drawScrollingLabel(const Half* text,U position,float scale,float scroll)
{
    float y=(displayHeight+50.f+position)-scroll;
    if(y>-206.f && y<displayHeight-50.f) {
        float alpha=255.f;
        writeWord_08b0c498(1);
        setFontScale(scale);
        setFontTint(Color(220,220,220,Byte(int(alpha))).get());
        printHudLabel(text,displayWidth/2-14,int(y-1.f));
        return 1;
    }
    return 0;
}

// 089bc1d4. Slot one suppresses six. Leave the intensity untouched on
// initialization. The final printed text can be empty on the fade-out frame.
extern "C" void drawSixthLabel(Hud* hud)
{
    if(hud->message[6][0] && !hud->message[1][0]) {
        if(bigLabelProgress[6]==0.f) {
            bigLabelPosition[6]=-60.f;
            bigLabelProgress[6]=1.f;
            hud->stateB=0;
            hud->stateA=0;
        } else {
            writeWord_08b0c498(0);
            resetFont();
            setJustification(4);
            bigLabelProgress[6]+=U(D_08bb3b5c/50.f*1000.f);
            if(bigLabelPosition[6]<float(displayWidth-20)) {
                bigLabelPosition[6]+=U(D_08bb3b5c/50.f*1000.f)*0.3f;
                bigLabelIntensity[6]+=U(D_08bb3b5c/50.f*1000.f);
                if(bigLabelIntensity[6]>255.f)bigLabelIntensity[6]=255.f;
            } else {
                if(bigLabelProgress[6]>=5000.f) {
                    bigLabelProgress[6]=5000.f;
                    bigLabelIntensity[6]-=U(D_08bb3b5c/50.f*1000.f);
                }
                if(bigLabelIntensity[6]<=0.f) {
                    bigLabelIntensity[6]=0.f;
                    hud->message[6][0]=0;
                    bigLabelProgress[6]=0.f;
                }
            }
            setFontTint(Color(220,172,2,255).get());
            printHudLabel(hud->message[6],0,268);
        }
    } else bigLabelProgress[6]=0.f;
}
}
