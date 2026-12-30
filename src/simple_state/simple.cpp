#include "../hinges/matrix.hpp"
#include "../controller/pad.hpp"
#include "../label_service/bank.hpp"

namespace original { struct Camera; }
namespace clean_scene {
struct Colour {
    unsigned char prefix[0x2be0];
    unsigned first,second;
    float blend;
};
}
namespace clean_simple {
typedef unsigned U;
typedef unsigned char Byte;
typedef signed char SByte;
typedef unsigned short Half;
using clean_labels::Language;
using clean_cycle_action::controllerForPlayer;
using clean_cycle_action::D_08bade60;

struct Triple { float x,y,z; };
typedef clean_vehicle::Vector Position;
struct Marker { float x,y; };
struct CameraFields {
    Byte base[0x30];
    Triple eye;
    Byte toFirst[0x798-0x3c];
    float first;
    Byte toSecond[0x7b4-0x79c];
    float second;
};
struct RadarFields { Byte base[0x1ad0]; Position position; };

// The SIMP record has no tag or length here. The caller handles both.
// Several ranges, including the first word, are untouched by this writer.
struct Simple {
    U reserved,version;
    int area;
    U state,language,period,clockBase;
    Byte hour,minute;
    Half seconds;
    U timestamp;
    float rate,step,scene,delta;
    U frame;
    short conditionA,conditionB,conditionC;
    Half unused;
    U flags;
    float amount;
    Triple eye;
    float first,second;
    U colourA,colourB;
    float blend;
    U setting;
    Byte enabled,visible;
    Byte alignMode[2];
    U mode;
    Byte option;
    Byte alignAxes[3];
    U xAxis,yAxis;
    SByte channel;
    Byte type,hasChannel;
    Byte unusedArea[0xa8-0x83];
    Half padMode;
    Byte flagA,flagB,cheat,flagD,hasMarker,alignMarker;
    Marker marker;
    SByte index;
    Byte mask;
    Byte alignRadar[2];
    Triple position;
};
typedef char validLayout[sizeof(Simple)==200 && sizeof(Position)==16 &&
    sizeof(CameraFields)==0x7b8 && sizeof(RadarFields)==0x1ae0 ? 1 : -1];

extern "C" {
extern int collisionArea;
extern U D_08bb194c;
extern Language labelLanguage;
extern U labelLanguageCode,labelLanguageReady;
Language* initLabelLanguage(Language*);
extern U D_08bb3b3c,clockStart;
extern Byte D_08bb3b40,D_08bb3b41;
extern Half clockSeconds;
// The same word appears as D_08bb3b4c in game_clock. This view only
// describes its unsigned first word, with no second allocation.
struct Time { U ticks; };
extern Time clockTicks;
extern U D_08bafd94;
extern float D_08bb3b58,D_08bb3b5c,sceneStep,D_08bb143c;
extern U frameCounter;
extern short partConditionA,partConditionB;
extern Half D_08bb458c;
extern U D_08bb4590;
extern float D_08bb3f38;
extern original::Camera sceneCamera;
extern clean_scene::Colour* colourState;
extern Byte* service_08bb3454;
extern void* service_08bb343c;
extern Byte D_08babefe,D_08bade5f,D_08bb2455,codeApplied;
void createService_08b65e44();
void createRadarService();
U readWord_089c6d78(const U*);
Byte readByte_089c6dbc(const Byte*);
Byte readByte_089c6d68(const Byte*);
U readSettingMode(const Byte*);
U readWord_089c70a8(const U*);
U readWord_089c70b8(const U*);
SByte readSignedbyte_089c6f60(const SByte*);
Byte readByte_089c7174(const Byte*);
Byte readByte_089c6dec(const Byte*);
Byte* member_089c7148(Byte*);
U readWord_089c70c8(const U*);
SByte readSignedbyte_089c71a8(const SByte*);
U hasSettingMask(const Byte*);
}

static inline CameraFields& camera(){return reinterpret_cast<CameraFields&>(sceneCamera);}
// Read the signed counterpart of the unsigned halfword written by 08afb4e0.
static inline short signedValue(const short* value){return *value;}
static inline Byte* settings(){
    if(!service_08bb3454)createService_08b65e44();
    return service_08bb3454;
}
static inline U* words(){return reinterpret_cast<U*>(settings());}
static inline RadarFields* radar(){
    if(!service_08bb343c)createRadarService();
    return static_cast<RadarFields*>(service_08bb343c);
}
static inline Marker* waypoint(){return reinterpret_cast<Marker*>(member_089c7148(settings()));}
static inline U language(){
    if(!labelLanguageReady){
        labelLanguageReady=1;
        initLabelLanguage(&labelLanguage);
    }
    return labelLanguageCode;
}

// The caller passes a separate aligned 200-byte stack record.
extern "C" void writeSimpleState(Simple* out){
    out->version=3;
    out->area=collisionArea;
    out->state=D_08bb194c;
    out->language=language();
    out->period=D_08bb3b3c;
    out->clockBase=clockStart;
    out->hour=D_08bb3b40;
    out->minute=D_08bb3b41;
    out->seconds=clockSeconds;
    out->timestamp=clockTicks.ticks+D_08bafd94;
    out->rate=D_08bb3b58;
    out->step=D_08bb3b5c;
    out->scene=sceneStep;
    out->delta=D_08bb143c;
    out->frame=frameCounter;
    out->conditionA=partConditionA;
    out->conditionB=partConditionB;
    out->conditionC=signedValue(reinterpret_cast<const short*>(&D_08bb458c));
    out->flags=D_08bb4590;
    out->amount=D_08bb3f38;
    out->eye.x=camera().eye.x;
    out->eye.y=camera().eye.y;
    out->eye.z=camera().eye.z;
    out->first=camera().first;
    out->second=camera().second;
    out->colourA=colourState->first;
    out->colourB=colourState->second;
    out->blend=colourState->blend;
    out->setting=readWord_089c6d78(words());
    out->enabled=readByte_089c6dbc(settings());
    out->visible=readByte_089c6d68(settings());
    out->mode=readSettingMode(settings());
    out->option=D_08babefe;
    out->xAxis=readWord_089c70a8(words());
    out->yAxis=readWord_089c70b8(words());
    out->channel=readSignedbyte_089c6f60(reinterpret_cast<const SByte*>(settings()));
    out->type=readByte_089c7174(settings());
    out->padMode=controllerForPlayer(0)->mode;
    out->flagA=D_08bade5f;
    out->flagB=D_08bade60;
    out->flagD=D_08bb2455;
    out->hasMarker=readByte_089c6dec(settings());
    out->marker.x=waypoint()->x;
    out->marker.y=waypoint()->y;
    out->hasChannel=readWord_089c70c8(words())!=0;
    out->cheat=codeApplied;
    out->index=readSignedbyte_089c71a8(reinterpret_cast<const SByte*>(settings()));
    out->mask=hasSettingMask(settings());
    // The radar accessor is invoked for each axis. No fourth lane is serialized.
    Position copy;
    copy=radar()->position;
    out->position.x=copy.v.x;
    copy=radar()->position;
    out->position.y=copy.v.y;
    copy=radar()->position;
    out->position.z=copy.v.z;
}
}
