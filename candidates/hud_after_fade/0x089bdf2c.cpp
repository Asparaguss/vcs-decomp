// 0x089bdf2c: the HUD pass drawn after the screen fade. In order: the help
// box, the script text lines and script rectangles/sprites that are not
// flagged "before fade", the subtitle, two big-message slots and the
// sliding mission title in slot one.
#include "../../src/screen_labels/screen_labels.hpp"
#include "../../src/radar/sprite.hpp"
namespace hud_after_fade {
using clean_radar::Tint;
using clean_radar::Box;
using clean_radar::Raster;
using clean_radar_icons::Sprite;
struct Hud {
    Byte before[0x14];
    U pending;
    Half help[256];
    Byte helpState;
    Byte pad219;
    Half message[8][256];
    Byte toState[0x2420-0x121a];
    U stateA,stateB;
    Byte subtitleWide;
    Byte toTimer[0x2a60-0x2429];
    U timer;
    Byte toAlpha[0x2bd5-0x2a64];
    Byte alpha;
    Byte toMode[0x2be8-0x2bd6];
    U mode;
};
struct Shape {
    float x0,y0,x1,y1;
    Tint tint;
    Byte active,visible;
    short index;
};
struct CameraView {Byte prefix[0x804],wide;};
struct ModeService {Byte prefix[0x12],enabled;};
struct RadarService {Byte prefix[0x1ac1],dirty;};
typedef char validLayout[sizeof(Hud)==0x2bec && sizeof(Shape)==24?1:-1];
extern "C" {
    extern Byte D_08bb3e08,escapeStreamLock;
    extern Byte helpWasWide_08baee0b;
    extern short slideState_08bae9f2,slideTime_08bb4296;
    extern float slideOffset_08bb4298,slideDelay_08bb429c;
    extern float D_08bb3b5c;
    extern int displayWidth,displayHeight;
    extern CameraView sceneCamera;
    extern Byte* service_08bb3454;
    extern ModeService* service_08bb345c;
    extern RadarService* service_08bb343c;
    extern Shape screenShapes[16];
    extern Sprite screenSprites[];
    extern float bigLabelProgress[8],bigLabelPosition[8],bigLabelIntensity[8];
    void setRadarState(int,Raster*);
    void updateHud_089c57b4(Hud*);
    float radarWidth_089baad0(Hud*);
    float radarLeft_089baa88(Hud*);
    void createService_08b65e44();
    void createService_08b66dbc();
    void createRadarService();
    Byte readByte_089c6d68(const Byte*);
    U readSettingMode(const Byte*);
    int fadeState(CameraView*);
    void writeWord_08b0c498(U);
    void resetFont();
    void setJustification(U);
    void setFontScale(float);
    void setFontTint(const Tint*);
    void setFontFlag(U);
    void setFontBox(const Box*);
    float fontHeight();
    int labelLength(const Half*,int,int,const Box*,Byte);
    void printHudLabel(const Half*,int,int);
    void drawLabel(const Half*,int,int,const Tint*,const Box*,Byte);
    Box* makeRect(Box*,float,float,float,float);
    Box* initRect(Box*,float,float,float,float);
    void drawBox(const Box*,const Tint*,Byte);
    void drawIcon(Sprite*,const Box*,Tint*);
}
struct Color:Tint {
    Color(Byte red,Byte green,Byte blue,Byte alpha) {
        Byte rValue=red,gValue=green,bValue=blue,aValue=alpha;
        r=rValue;
        g=gValue;
        b=bValue;
        a=aValue;
    }
    const Tint* get() const{return this;}
};
// Colour built from integer components. The fixed HUD colours below keep
// their components in named locals: SNC then loads every component before
// the first store, which is the order and register use of the original.
struct Rgba:Tint {
    Rgba(int red,int green,int blue,int alpha) {
        r=red;
        g=green;
        b=blue;
        a=alpha;
    }
    const Tint* get() const{return this;}
};
struct Area:Box {
    Area(){}
    Box* get(){return this;}
};
struct Limits {
    static int larger(const int& a,const int& b){return b<a?a:b;}
};
struct Services {
    static ModeService* mode() {
        if(!service_08bb345c)createService_08b66dbc();
        return service_08bb345c;
    }
};

extern "C" void drawHudAfterFade_089bdf2c(Hud* hud)
{
    setRadarState(7,reinterpret_cast<Raster*>(1));
    setRadarState(2,reinterpret_cast<Raster*>(1));
    setRadarState(10,0);
    if(D_08bb3e08)return;
    if(hud->pending)updateHud_089c57b4(hud);

    if(hud->help[0] && !hud->message[2][0] && hud->helpState==1) {
        if(hud->timer)hud->timer=3;
        if(hud->stateB)hud->stateB=3;
        writeWord_08b0c498(1);
        resetFont();
        setJustification(2);
        if(escapeStreamLock)setFontScale(1.f);
        if(sceneCamera.wide) {
            helpWasWide_08baee0b=1;
            if(!service_08bb3454)createService_08b65e44();
            if(readByte_089c6d68(service_08bb3454)) {
                if(Services::mode()->enabled) {
                    setFontBox(makeRect(Area().get(),30.f,0.f,450.f,272.f));
                    printHudLabel(hud->help,0,217);
                }
            }
        } else {
            Box bounds;
            if(helpWasWide_08baee0b)hud->help[0]=0;
            helpWasWide_08baee0b=0;
            setFontBox(makeRect(&bounds,0.f,221.f,10000.f,272.f));
            int length=labelLength(hud->help,0,0,makeRect(&bounds,0.f,0.f,478.f,270.f),1);
            if(!service_08bb3454)createService_08b65e44();
            if(readSettingMode(service_08bb3454)!=2 && hud->mode!=2 && float(length)>320.4f) {
                float width=radarWidth_089baad0(hud);
                int margin=int((480.f-(467.f-(radarLeft_089baa88(hud)+5.f+width)))*0.5f);
                setFontBox(makeRect(Area().get(),margin,0.f,480-margin,272.f));
                printHudLabel(hud->help,0,221);
            } else {
                int margin=13;
                setFontBox(makeRect(Area().get(),margin,0.f,480-margin,272.f));
                printHudLabel(hud->help,0,221);
            }
            if(!service_08bb343c)createRadarService();
            service_08bb343c->dirty=1;
        }
    }

    for(Half i=0;i<20;i++) {
        Box labelBounds;
        if(screenLabels[i].text[0] && !(screenLabels[i].flags&32)) {
            writeWord_08b0c498(screenLabels[i].attribute);
            resetFont();
            setFontScale(screenLabels[i].scaleY);
            setFontTint(Color(screenLabels[i].colour.r,screenLabels[i].colour.g,screenLabels[i].colour.b,screenLabels[i].colour.a).get());
            if(screenLabels[i].flags&1)setJustification(1);
            if(screenLabels[i].flags&64)setJustification(4);
            if(screenLabels[i].flags&2)setJustification(2);
            int x=int(screenLabels[i].x);
            int wrap=int(screenLabels[i].wrap);
            setFontBox(makeRect(&labelBounds,0.f,0.f,10000.f,272.f));
            setFontFlag(Byte((screenLabels[i].flags&16)!=0));
            int length=labelLength(screenLabels[i].text,0,0,makeRect(&labelBounds,0.f,0.f,478.f,270.f),1);
            if(length+x>480)x=Limits::larger(0,480-length);
            setFontBox(makeRect(&labelBounds,0.f,0.f,wrap,272.f));
            printHudLabel(screenLabels[i].text,x,int(screenLabels[i].y));
        }
    }
    for(Half i=0;i<16;i++) {
        if(screenShapes[i].active && !screenShapes[i].visible) {
            if(screenShapes[i].index<0)
                drawBox(initRect(Area().get(),screenShapes[i].x0,screenShapes[i].y0,screenShapes[i].x1,screenShapes[i].y1),&screenShapes[i].tint,1);
            else
                drawIcon(&screenSprites[screenShapes[i].index],initRect(Area().get(),screenShapes[i].x0,screenShapes[i].y0,screenShapes[i].x1,screenShapes[i].y1),&screenShapes[i].tint);
        }
    }

    if(hud->message[3][0]) {
        Box bounds;
        writeWord_08b0c498(1);
        resetFont();
        setJustification(10);
        int alpha=hud->alpha;
        int red=0,green=106,blue=164;
        setFontTint(Rgba(red,green,blue,Byte(alpha)).get());
        setFontBox(makeRect(&bounds,0.f,196.f,10000.f,272.f));
        int length=labelLength(hud->message[3],0,0,makeRect(&bounds,0.f,0.f,478.f,270.f),1);
        if(!service_08bb3454)createService_08b65e44();
        if(readSettingMode(service_08bb3454)!=2 && hud->mode!=2 && hud->subtitleWide==1 && float(length)>320.4f) {
            float width=radarWidth_089baad0(hud);
            setFontBox(makeRect(Area().get(),radarLeft_089baa88(hud)+5.f+width,196.f,480.f,272.f));
        } else {
            setFontBox(makeRect(Area().get(),0.f,196.f,480.f,272.f));
        }
        printHudLabel(hud->message[3],0,0);
    }

    if(!hud->message[1][0] && !hud->message[6][0] && hud->message[4][0]) {
        writeWord_08b0c498(1);
        resetFont();
        setJustification(2);
        int alpha=hud->alpha;
        int red=8,green=143,blue=59;
        setFontTint(Rgba(red,green,blue,Byte(alpha)).get());
        printHudLabel(hud->message[4],0,196);
    }

    if(slideDelay_08bb429c>0.f)slideDelay_08bb429c-=U(D_08bb3b5c/50.f*1000.f);
    if(hud->message[5][0] && slideDelay_08bb429c<=0.f) {
        switch(slideState_08bae9f2) {
        case 0:
            slideOffset_08bb4298=380.f;
            slideState_08bae9f2=1;
            break;
        case 1:
            if(slideOffset_08bb4298>2.f) {
                float step=slideOffset_08bb4298/6.f;
                if(step>40.f)step=40.f;
                slideOffset_08bb4298-=step;
            } else {
                slideState_08bae9f2=2;
                slideTime_08bb4296=0;
            }
            break;
        case 2:
            slideTime_08bb4296+=U(D_08bb3b5c/50.f*1000.f);
            if(slideTime_08bb4296>1500)slideState_08bae9f2=3;
            break;
        case 3: {
            float step=slideOffset_08bb4298/5.f;
            if(step<30.f)step=30.f;
            slideOffset_08bb4298-=step;
            if(slideOffset_08bb4298<-380.f) {
                slideState_08bae9f2=0;
                slideDelay_08bb429c=5000.f;
            }
            break;
        }
        }
        if(!hud->message[1][0] && !hud->message[6][0]) {
            writeWord_08b0c498(1);
            resetFont();
            setJustification(2);
            printHudLabel(hud->message[5],0,int(210.f/(displayWidth*3.f*0.25f/displayHeight)));
        }
    }

    if(hud->message[1][0]) {
        if(bigLabelProgress[1]==0.f) {
            bigLabelPosition[1]=-60.f;
            bigLabelProgress[1]=1.f;
            hud->stateB=0;
            hud->stateA=0;
        } else {
            bigLabelProgress[1]+=U(D_08bb3b5c/50.f*1000.f);
            if(bigLabelPosition[1]<float(displayWidth-20)) {
                bigLabelPosition[1]+=U(D_08bb3b5c/50.f*1000.f)*0.3f;
                bigLabelIntensity[1]+=U(D_08bb3b5c/50.f*1000.f);
                if(bigLabelIntensity[1]>255.f)bigLabelIntensity[1]=255.f;
            } else {
                if(bigLabelProgress[1]>=5000.f) {
                    bigLabelProgress[1]=5000.f;
                    if(fadeState(&sceneCamera)!=2)
                        bigLabelIntensity[1]-=U(D_08bb3b5c/50.f*1000.f);
                }
                if(bigLabelIntensity[1]<=0.f) {
                    bigLabelIntensity[1]=0.f;
                    hud->message[1][0]=0;
                    bigLabelProgress[1]=0.f;
                }
            }
            int red=220,green=172,blue=2,alpha=255;
            Rgba tint(red,green,blue,alpha);
            Box bounds;
            writeWord_08b0c498(0);
            resetFont();
            setJustification(4);
            setFontTint(&tint);
            setFontScale(1.2f);
            float inset=20.f;
            makeRect(&bounds,0.f,0.f,480.f-inset,272.f);
            drawLabel(hud->message[1],0,int(268.f-fontHeight()),&tint,&bounds,0);
        }
    } else bigLabelProgress[1]=0.f;
}
}
