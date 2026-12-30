#include "../radar/sprite.hpp"
namespace clean_hud_fade {
using clean_radar::Byte;
typedef unsigned U;

struct Fade {
    int time,level,state;
};
struct Hud {
    Byte before[0x2a68];
    int last1;
    Fade fade1;
    int last2;
    Fade fade2;
    int last0;
    Fade fade0;
    int last3;
    Fade fade3;
};
typedef char validLayout[sizeof(Fade)==12 && sizeof(Hud)==0x2aa8 ? 1 : -1];
extern "C" float D_08bb3b5c;

// HUD prefix through the last fade is 0x2aa8 bytes. Slot zero follows
// slots one and two. The renderer uses the caller's slot as a signed index.
// Time and level are signed, the per-frame increment truncates to unsigned.
extern "C" float updateHudFade(Hud* hud,int slot,Byte changed)
{
    float alpha=255.f;
    int state=0,time=0,level=0;
    switch(slot) {
    case 0:state=hud->fade0.state; time=hud->fade0.time; level=hud->fade0.level; break;
    case 1:state=hud->fade1.state; time=hud->fade1.time; level=hud->fade1.level; break;
    case 2:state=hud->fade2.state; time=hud->fade2.time; level=hud->fade2.level; break;
    case 3:state=hud->fade3.state; time=hud->fade3.time; level=hud->fade3.level; break;
    }
    if(changed) {
        switch(state) {
        case 0:
            level=0;
            // Fall through and start the fade at zero.
        case 1: {
            // A refreshed, visible item keeps its current level.
        }
        case 3:
            state=2;
            time=5;
            break;
        }
    }
    if(state!=0 && state!=5) {
        switch(state) {
        case 2:
            level+=U(D_08bb3b5c/50.f*1000.f);
            if(level>1000.f) {
                level=1000;
                state=1;
            }
            alpha=level/1000.f*255.f;
            break;
        case 3:
            level-=U(D_08bb3b5c/50.f*1000.f);
            if(level<0.f) {
                level=0;
                state=0;
            }
            alpha=level/1000.f*255.f;
            break;
        case 1:
            level=1000;
            if(time>10000.f) {
                state=3;
                level=3000;
            }
            break;
        }
        time+=U(D_08bb3b5c/50.f*1000.f);
    }
    switch(slot) {
    case 0:hud->fade0.state=state; hud->fade0.time=time; hud->fade0.level=level; break;
    case 1:hud->fade1.state=state; hud->fade1.time=time; hud->fade1.level=level; break;
    case 2:hud->fade2.state=state; hud->fade2.time=time; hud->fade2.level=level; break;
    case 3:hud->fade3.state=state; hud->fade3.time=time; hud->fade3.level=level; break;
    }
    if(alpha<0.f)alpha=0.f;
    if(alpha>255.f)alpha=255.f;
    return alpha;
}
}
