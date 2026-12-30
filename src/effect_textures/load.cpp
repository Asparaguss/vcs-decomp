#include "../radar/sprite.hpp"
namespace clean_effect_textures {
using clean_radar::Texture;
using clean_radar::Byte;
typedef unsigned short Half;
struct StoredShadow {unsigned first,second;Byte rest[0x70-8];};
struct StaticShadow {Byte fields[0x36];Byte active;Byte rest[9];};
struct Corona {Byte header[0x10];unsigned id;Byte rest[0x70-0x14];};
typedef char ValidShadows[sizeof(StoredShadow)==0x70 && sizeof(StaticShadow)==0x40 ? 1:-1];
typedef char ValidCorona[sizeof(Corona)==0x70 ? 1:-1];
extern "C" {
void saveDictionary();
int findTextureSlot(const char*);
void selectSlot(int);
Texture* acquireSpriteTexture(const char*,const char*);
void restoreDictionary();
extern const char shadowSlot[9];
extern StoredShadow storedShadows[48];
extern StaticShadow staticShadows[48];
extern const char image_shad_car[9];
extern Texture* texture_shad_car;
extern const char image_shad_ped[9];
extern Texture* texture_shad_ped;
extern const char image_shad_heli[10];
extern Texture* texture_shad_heli;
extern const char image_shad_bike[10];
extern Texture* texture_shad_bike;
extern const char image_shad_rcbaron[13];
extern Texture* texture_shad_rcbaron;
extern const char image_shad_exp[9];
extern Texture* texture_shad_exp;
extern const char image_headlight_single[17];
extern Texture* texture_headlight_single;
extern const char image_outline_64[11];
extern Texture* texture_outline_64;
extern const char image_outline2_64[12];
extern Texture* texture_outline2_64;
extern const char image_outline3_64[12];
extern Texture* texture_outline3_64;
extern const char image_bloodpool_64[13];
extern Texture* texture_bloodpool_64;
extern const char image_footprint[10];
extern Texture* texture_footprint;
extern const char image_walk_dont[10];
extern Texture* texture_walk_dont;
extern const char image_lamp_shad_64[13];
extern Texture* texture_lamp_shad_64;
extern const char image_fight_ring[11];
extern Texture* texture_fight_ring;
extern const char coronaSlot[9];
extern Texture* coronaTextures[9];
extern const char coronaNames[9][32];
extern Corona coronaNodes[56];

// These slots are refreshed even when an entry is already populated.
void loadShadowTextures()
{
    saveDictionary();
    selectSlot(findTextureSlot(shadowSlot));
    texture_shad_car=acquireSpriteTexture(image_shad_car,0);
    texture_shad_ped=acquireSpriteTexture(image_shad_ped,0);
    texture_shad_heli=acquireSpriteTexture(image_shad_heli,0);
    texture_shad_bike=acquireSpriteTexture(image_shad_bike,0);
    texture_shad_rcbaron=acquireSpriteTexture(image_shad_rcbaron,0);
    texture_shad_exp=acquireSpriteTexture(image_shad_exp,0);
    texture_headlight_single=acquireSpriteTexture(image_headlight_single,0);
    texture_outline_64=acquireSpriteTexture(image_outline_64,0);
    texture_outline2_64=acquireSpriteTexture(image_outline2_64,0);
    texture_outline3_64=acquireSpriteTexture(image_outline3_64,0);
    texture_bloodpool_64=acquireSpriteTexture(image_bloodpool_64,0);
    texture_footprint=acquireSpriteTexture(image_footprint,0);
    texture_walk_dont=acquireSpriteTexture(image_walk_dont,0);
    texture_lamp_shad_64=acquireSpriteTexture(image_lamp_shad_64,0);
    texture_fight_ring=acquireSpriteTexture(image_fight_ring,0);
    restoreDictionary();
    for(int i=0;i<48;++i){
        storedShadows[i].first=0;
        storedShadows[i].second=0;
    }
    for(int i=0;i<48;++i)staticShadows[i].active=0;
}

// Retain live corona textures and acquire only the missing slots.
void loadCoronaTextures()
{
    saveDictionary();
    selectSlot(findTextureSlot(coronaSlot));
    for(Half i=0;i<9;++i){
        Texture*& record=coronaTextures[i];
        if(!record)record=acquireSpriteTexture(coronaNames[i],0);
    }
    restoreDictionary();
    for(Half i=0;i<56;++i)coronaNodes[i].id=0;
}
}
}
