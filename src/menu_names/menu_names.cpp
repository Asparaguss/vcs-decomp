#include "../buckets/types.hpp"
#include "../stream_index/index.hpp"
namespace clean_text {
extern "C" clean_heap::U stringBytes(const char*);
}
namespace clean_menu {
using clean_heap::U;
using clean_buckets::Buffer;
using clean_text::stringBytes;
using clean_index::comparePathPrefix;
static inline bool matches(const Buffer* name,const char* text)
{
    U n=stringBytes(text);
    return U(name->end-name->first)==n && comparePathPrefix(reinterpret_cast<const char*>(name->first),text,n)==0;
}
extern "C" {
extern const char HOOK_NONE[10];
extern const char HOOK_MUSIC_VOLUME[18];
extern const char HOOK_SFX_VOLUME[16];
extern const char HOOK_SHOW_SUBTITLES[20];
extern const char HOOK_BRIGHTNESS[16];
extern const char HOOK_RADAR_MODE[16];
extern const char HOOK_HUD_MODE[14];
extern const char HOOK_CRIMINAL_RATING[21];
extern const char HOOK_PAD_SETUP[15];
extern const char HOOK_PAD_INVERT_LOOK[21];
extern const char HOOK_PAD_SWAP_ANALOGUE_AND_DPAD[32];
extern const char HOOK_PAD_VIEW_ONFOOT[21];
extern const char HOOK_USE_CUSTOM_TRACKS[23];
extern const char HOOK_RADIO_STATION[19];

int hookForName(const Buffer* name)
{
    if(matches(name,HOOK_NONE))return 0;
    if(matches(name,HOOK_MUSIC_VOLUME))return 1;
    if(matches(name,HOOK_SFX_VOLUME))return 2;
    if(matches(name,HOOK_SHOW_SUBTITLES))return 3;
    if(matches(name,HOOK_BRIGHTNESS))return 4;
    if(matches(name,HOOK_RADAR_MODE))return 5;
    if(matches(name,HOOK_HUD_MODE))return 6;
    if(matches(name,HOOK_CRIMINAL_RATING))return 7;
    if(matches(name,HOOK_PAD_SETUP))return 8;
    if(matches(name,HOOK_PAD_INVERT_LOOK))return 9;
    if(matches(name,HOOK_PAD_SWAP_ANALOGUE_AND_DPAD))return 10;
    if(matches(name,HOOK_PAD_VIEW_ONFOOT))return 11;
    if(matches(name,HOOK_USE_CUSTOM_TRACKS))return 12;
    if(matches(name,HOOK_RADIO_STATION))return 13;
    return 14;
}
}
}
