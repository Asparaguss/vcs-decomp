#include "../radar/sprite.hpp"
#include "../script/labels.hpp"
namespace clean_hud_caption {
using namespace clean_labels;
using clean_radar::Byte;
using clean_radar::Box;
using clean_radar::Tint;
extern "C" {
extern U D_08bb3b4c,bigLabelSetting,activeBigLabelSetting;
extern void* service_08bb343c;
extern char timedCaptionKey[8];
extern int captionFirst,captionSecond;
extern Half lineLeft[];
void createRadarService();
void writeWord_08b0c498(U);
void resetFont();
void setJustification(U);
void setFontTint(const Tint*);
void printHudLabel(const Half*,int,int);
void setFontBox(const Box*);
Box* makeRect(Box*,float,float,float,float);
void insertNumbers(const Half*,int,int,int,int,int,int,Half*);
}
struct Color:Tint {
    Color(Byte red,Byte green,Byte blue,Byte opacity){
        Byte rr=red,gg=green,bb=blue,aa=opacity;
        r=rr;
        g=gg;
        b=bb;
        a=aa;
    }
    const Tint* get() const{return this;}
};
struct Bounds:Box {
    Bounds(){}
    Box* get(){return this;}
};

// The visible interval excludes both endpoints. A negative secondary
// value suppresses its substitution, then the first selects the fallback.
extern "C" void drawTimedCaption()
{
    if(bigLabelSetting<D_08bb3b4c && D_08bb3b4c<activeBigLabelSetting){
        const char* key=timedCaptionKey;
        if(!service_08bb343c)createRadarService();
        static_cast<Byte*>(service_08bb343c)[0x1ac1]=1;
        writeWord_08b0c498(1);
        resetFont();
        setJustification(2);
        setFontTint(Color(27,89,130,255).get());
        setFontBox(makeRect(Bounds().get(),13.f,0.f,467.f,272.f));
        if(captionSecond>=0){
            insertNumbers(resolveLabel(labels(),key),captionFirst,captionSecond,-1,-1,-1,-1,lineLeft);
            printHudLabel(lineLeft,0,140);
        }else if(captionFirst>=0){
            insertNumbers(resolveLabel(labels(),key),captionFirst,-1,-1,-1,-1,-1,lineLeft);
            printHudLabel(lineLeft,0,140);
        }else printHudLabel(resolveLabel(labels(),key),0,170);
    }
}
}
namespace clean_district {struct Area;}
namespace clean_hud_caption {
using clean_district::Area;
// Read the same byte as the HUD queue update. The camera header used
// elsewhere describes a shorter prefix of this existing storage.
struct CameraView { Byte prefix[0x804],suppressed; };
typedef char validCaptionView[sizeof(CameraView)==0x805?1:-1];
extern "C" {
extern const CameraView captionCamera;
extern Byte missingController,controllerMuted,wrongController;
extern U areaServiceReady,captionCleanup;
extern Area areaService;
extern int displayWidth,displayHeight;
extern const char missingControllerKey[8],wrongControllerKey[8];
void initAreaService(Area*);
void registerHandler_08b60680(U*);
Byte readByte_0882e9b4(const Area*);
Box* initRect(Box*,float,float,float,float);
Tint* radarTint(Tint*,int,int,int,int);
void drawBox(const Box*,const Tint*,Byte);
}
struct Background:Tint {
    Background(){}
    Tint* get(){return this;}
};
struct Controller {
    static Area* service(){
        if(!areaServiceReady){
            areaServiceReady=1;
            initAreaService(&areaService);
            registerHandler_08b60680(&captionCleanup);
        }
        return &areaService;
    }
};

extern "C" void drawControllerCaption()
{
    if(captionCamera.suppressed)return;
    if(missingController && !controllerMuted && !readByte_0882e9b4(Controller::service())){
        drawBox(initRect(Bounds().get(),20.f,160.f,displayWidth-20,displayHeight-148.57144f),
                radarTint(Background().get(),50,50,50,210),1);
        writeWord_08b0c498(1);
        resetFont();
        setJustification(2);
        setFontTint(Color(255,255,200,200).get());
        printHudLabel(resolveLabel(labels(),missingControllerKey),displayWidth/2,displayHeight/2-40);
    }else if(wrongController){
        drawBox(initRect(Bounds().get(),20.f,160.f,displayWidth-20,displayHeight-148.57144f),
                radarTint(Background().get(),50,50,50,210),1);
        writeWord_08b0c498(1);
        resetFont();
        setJustification(2);
        setFontTint(Color(255,255,200,200).get());
        printHudLabel(resolveLabel(labels(),wrongControllerKey),displayWidth/2,displayHeight/2-40);
    }
}
}
