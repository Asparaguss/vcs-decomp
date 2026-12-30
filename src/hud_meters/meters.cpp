#include "../radar/sprite.hpp"
namespace clean_hud_meters {
using clean_radar::Byte;
using clean_radar::Tint;
using clean_radar::Box;
using clean_radar_icons::Sprite;
typedef unsigned short Half;
typedef unsigned U;
// Partial views. The actor starts the same 352-byte player record as player.hpp.
struct Actor {
    Byte prefix[0x4e4];
    float health,armour;
};
struct Player {
    Actor* actor;
    Byte prefix[0xe4-4];
    U armourTime;
    Byte gap[0x150-0xe8];
    Byte maxHealth,maxArmour;
    Byte tail[0x160-0x152];
};
struct Hud {
    Byte before[0x21a];
    Half message[8][256];
    Byte toState[0x2424-0x121a];
    U state;
    Byte toFlash[4];
    short flash;
    Byte toArmour[3];
    Byte armourOn,healthOn;
    Byte toTimer[0x2a60-0x2433];
    U timer;
    Byte toSprites[0x2aac-0x2a64];
    Sprite icons[72];
    Byte toAlpha[9];
    Byte alpha;
};
typedef char validLayout[sizeof(Player)==352 && sizeof(Actor)==0x4ec && sizeof(Hud)==0x2bd8 ? 1 : -1];
extern "C" {
    extern Player playerTable[];
    extern Byte currentPlayerIndex;
    extern U healthMeterTicks,armourMeterTicks;
    extern U frameCounter,D_08bb3b4c;
    extern void* service_08bb3454;
    void createService_08b65e44();
    Byte readByte_089c6dbc(const Byte*);
    Box* initRect(Box*,float,float,float,float);
    Tint* radarTint(Tint*,int,int,int,int);
    void drawUvSprite(Sprite*,const Box*,const Tint*,float,float,float,float,float,float,float,float);
    void writeWord_08b0c498(U);
    void resetFont();
    void setJustification(U);
    void setFontScale(float);
    void setFontTint(const Tint*);
    void printHudLabel(const Half*,int,int);
    extern float bigLabelProgress[8],bigLabelIntensity[8];
    extern float D_08bb3b5c;
    void clearBigDisplay(U*,int,int);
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

// The caller at 089bbaf4 passes the truncated health as a signed halfword.
extern "C" void drawHealthMeter(Hud* hud, short value)
{
    if(!hud->healthOn)return;
    if(hud->flash==4 && playerTable[currentPlayerIndex].actor->health>10.f) {
        if(healthMeterTicks--==0) {
            healthMeterTicks=50;
            hud->flash=-1;
        }
    }
    float maximum=playerTable[currentPlayerIndex].maxHealth;
    float amount=value;
    if(amount>maximum)amount=maximum;
    else if(amount<0.f)amount=0.f;
    float width=amount/maximum*40.f+16.f+4.f;
    float uv=width*(1.f/64.f);
    if(value==0) {
        uv=0.f;
        width=0.f;
    } else if(value==maximum) {
        uv=1.f;
        width=64.f;
    }
    float edge=width*1.09f+352.f;
    Tint tint;
    Box temp;
    Box box;
    initRect(&box,352.f,42.f,edge,58.f);
    drawUvSprite(&hud->icons[61],&box,radarTint(&tint,255,255,255,hud->alpha),
                 0.f,0.f,uv,0.f,0.f,1.f,uv,1.f);
    initRect(&temp,edge,42.f,421.76f,58.f);
    box=temp;
    drawUvSprite(&hud->icons[58],&box,radarTint(&tint,255,255,255,hud->alpha),
                 uv,0.f,1.f,0.f,uv,1.f,1.f,1.f);
    initRect(&temp,352.f,42.f,421.76f,58.f);
    box=temp;
    drawUvSprite(&hud->icons[62],&box,radarTint(&tint,255,255,255,hud->alpha),
                 0.f,0.f,1.f,0.f,0.f,1.f,1.f,1.f);
    if(maximum>100.f) {
        writeWord_08b0c498(1);
        resetFont();
        setFontTint(Color(255,255,255,hud->alpha).get());
        Half plus[2];
        plus[0]='+';
        plus[1]=0;
        if(maximum>125.f) {
            setFontScale(1.25f);
            printHudLabel(plus,362,35);
        } else {
            setFontScale(0.75f);
            printHudLabel(plus,366,40);
        }
    }
}

// The optional recent-change flash also depends on the frame counter.
extern "C" void drawArmourMeter(Hud* hud)
{
    if(!hud->armourOn)return;
    if(((hud->flash==3 && (frameCounter&8)) || hud->flash!=3) && playerTable[currentPlayerIndex].actor->armour>1.f) {
        if(!service_08bb3454)createService_08b65e44();
        if(readByte_089c6dbc(static_cast<const Byte*>(service_08bb3454)) &&
           (playerTable[currentPlayerIndex].armourTime==0 || playerTable[currentPlayerIndex].armourTime+2000<D_08bb3b4c || (frameCounter&4))) {
            if(hud->flash==3 && playerTable[currentPlayerIndex].actor->armour>10.f) {
                if(armourMeterTicks--==0) {
                    armourMeterTicks=50;
                    hud->flash=-1;
                }
            }
            short value=short(int(playerTable[currentPlayerIndex].actor->armour));
            float maximum=playerTable[currentPlayerIndex].maxArmour;
            float amount=value;
            if(amount>maximum)amount=maximum;
            else if(amount<0.f)amount=0.f;
            float width=amount/maximum*40.f+16.f+4.f;
            float uv=width*(1.f/64.f);
            if(value==0) {
                uv=0.f;
                width=0.f;
            } else if(value==maximum) {
                uv=1.f;
                width=64.f;
            }
            float edge=width*1.09f+352.f;
            Tint tint;
            Box temp;
            Box box;
            initRect(&box,352.f,25.f,edge,41.f);
            drawUvSprite(&hud->icons[60],&box,radarTint(&tint,255,255,255,hud->alpha),
                         0.f,0.f,uv,0.f,0.f,1.f,uv,1.f);
            initRect(&temp,edge,25.f,421.76f,41.f);
            box=temp;
            drawUvSprite(&hud->icons[57],&box,radarTint(&tint,255,255,255,hud->alpha),
                         uv,0.f,1.f,0.f,uv,1.f,1.f,1.f);
            initRect(&temp,352.f,25.f,421.76f,41.f);
            box=temp;
            drawUvSprite(&hud->icons[62],&box,radarTint(&tint,255,255,255,hud->alpha),
                         0.f,0.f,1.f,0.f,0.f,1.f,1.f,1.f);
            if(maximum>100.f) {
                writeWord_08b0c498(1);
                resetFont();
                setFontTint(Color(255,255,255,hud->alpha).get());
                Half plus[2];
                plus[0]='+';
                plus[1]=0;
                if(maximum>125.f) {
                    setFontScale(1.25f);
                    printHudLabel(plus,362,18);
                } else {
                    setFontScale(0.75f);
                    printHudLabel(plus,366,23);
                }
            }
        }
    }
}

// Label slot two keeps slots zero and two across the clear.
extern "C" void drawSecondLabel(Hud* hud)
{
    if(hud->message[2][0]) {
        clearBigDisplay(reinterpret_cast<U*>(hud),2,0);
        if(bigLabelProgress[2]==0.f) {
            bigLabelProgress[2]=1.f;
            bigLabelIntensity[2]=0.f;
            if(hud->timer)hud->timer=0;
            if(hud->state)hud->state=0;
        } else {
            bigLabelIntensity[2]+=U(D_08bb3b5c/50.f*1000.f)*0.4f;
            if(bigLabelIntensity[2]>255.f)bigLabelIntensity[2]=255.f;
            Byte alpha=Byte(int(bigLabelIntensity[2]));
            if(alpha>hud->alpha)alpha=hud->alpha;
            writeWord_08b0c498(2);
            resetFont();
            setJustification(2);
            setFontTint(Color(0,220,135,alpha).get());
            printHudLabel(hud->message[2],0,76);
        }
    } else bigLabelProgress[2]=0.f;
}
}

