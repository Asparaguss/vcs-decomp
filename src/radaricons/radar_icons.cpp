#include "../radar/sprite.hpp"
namespace clean_radar_icons {
struct RadarAtlas {
    unsigned char prefix[0x19e0];
    Sprite icon[54];
};
extern "C" {
    extern void* service_08bb343c;
    extern Sprite* radarIconTable[];
    void createRadarService();
}
inline RadarAtlas* atlas() {
    if(!service_08bb343c)createRadarService();
    return static_cast<RadarAtlas*>(service_08bb343c);
}

// 08817190. The lookup is one-based. Every entry asks the service for
// its own address, retaining each lazy creation check and leaving ID 0 alone.
#define ICON(i) radarIconTable[(i)+1]=&atlas()->icon[(i)]
#define SIX(i) ICON(i); ICON(i+1); ICON(i+2); ICON(i+3); ICON(i+4); ICON(i+5)
extern "C" void assignRadarIcons() {
    SIX(0);
    SIX(6);
    SIX(12);
    SIX(18);
    SIX(24);
    SIX(30);
    SIX(36);
    SIX(42);
    SIX(48);
}
#undef SIX
#undef ICON
}
