#include "../clump_list/clump.hpp"
namespace clean_atomic {struct Frame;}
namespace clean_clump {
using clean_atomic::drawDefaultLevel;
typedef Level* (*Draw)(Level*);
extern "C" {
void syncFrame(clean_atomic::Frame*);

void drawClump(Object* self){
    Clump* clump=reinterpret_cast<Clump*>(self);
    FrameLink* node=clump->levels.next;
    while(node!=&clump->levels){
        Level* level=reinterpret_cast<Level*>(reinterpret_cast<Byte*>(node)-(unsigned)&((Membership*)0)->link);
        if(level->header.flags&4){
            syncFrame(static_cast<clean_atomic::Frame*>(level->header.frame));
            // A null callback and the 0xaaaaaaaa sentinel both select the default draw.
            Draw callback=level->draw;
            if(callback && reinterpret_cast<unsigned>(callback)!=0xaaaaaaaaU)callback(level);
            else drawDefaultLevel(level);
        }
        node=node->next;
    }
}
}
}
