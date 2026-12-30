// Draws a HUD time value as minutes and seconds.
#include "timer.hpp"
namespace clean_hud_timer {
static inline Hud* hud()
{
    if(!service_08bb3438)createService_08b657e8();
    return service_08bb3438;
}
static inline MapIcons* radar()
{
    if(!service_08bb343c)createRadarService();
    return service_08bb343c;
}

extern "C" void drawHudTimer(U milliseconds,const Tint* color)
{
    formatPath(archivePath,timeFormat,milliseconds/60000,milliseconds%60000/1000);
    float right=475.0f;
    selectFont_089bb298(hud());
    Color tint(color->r,color->g,color->b,color->a);
    tint.a=readByte_089baa68(hud());
    setFontTint(&tint);
    widenLabel(archivePath,lineLeft);
    if(escapeStreamLock){
        // Game types 7 and 9 move the row down. A time limit moves it further.
        int offset=0;
        if(readWord_08adc734(&storage_08bc8fc0)==9 || readWord_08adc734(&storage_08bc8fc0)==7){
            offset=23;
            if(readWord_08adc774(&storage_08bc8fc0)>0)offset=53;
        }
        drawMapIcon(radar(),12,423.0f,offset+69,255,255,255,0);
        resetFont();
        setJustification(1);
        writeWord_08b0c498(1);
        setFontScale(0.56f);
        Rect box;
        makeRect(&box,440.0f,5.0f,right,272.0f);
        drawLabel(lineLeft,0,offset+63,Color(255,255,0,255).get(),&box,1);
    }else{
        Rect box;
        setFontFlag(0);
        float width=labelLength(lineLeft,0,0,makeRect(&box,0.0f,0.0f,478.0f,270.0f),1)+4;
        setFontFlag(1);
        setFontBox(makeRect(&box,0.0f,100.0f,right-width,fontHeight()+100.0f));
        printHudLabel(resolveLabel(labels(),timeLabel),0,0);
        setFontTint(&tint);
        setFontFlag(0);
        setFontBox(makeRect(&box,0.0f,100.0f,right,fontHeight()+100.0f));
        printHudLabel(lineLeft,0,0);
    }
}
}
