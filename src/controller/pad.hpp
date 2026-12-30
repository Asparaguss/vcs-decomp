#ifndef VCS_CONTROLLER_PAD_HPP
#define VCS_CONTROLLER_PAD_HPP
#include "../memory/allocator.hpp"
namespace clean_cycle_action {
using clean_heap::Byte;
typedef unsigned short Half;
struct Buttons {
    short x,y;
    Byte unused[12];
    short up,down,left,right;
    short altUp,altDown,altLeft,altRight;
    Byte tail[0x32-0x20];
};
struct Pad {
    bool downHeld()const{return current.down!=0;}
    bool upHeld()const{return current.up!=0;}
    bool leftHeld()const{return current.left!=0;}
    bool rightHeld()const{return current.right!=0;}
    short status;
    Buttons current,previous;
    short savedX[10],savedY[10];
    short unused;
    int delay;
    Half state,mode,extra,disabled;
    bool blocked()const{return disabled!=0;}
};
typedef char validPadView[sizeof(Buttons)==0x32 && sizeof(Pad)==0x9c?1:-1];
extern "C" {
extern Byte D_08bade60;
Pad* controllerForPlayer(int);
int jumpHeld(Pad*);
short menuX(Pad*);
short menuY(Pad*);
}
}
#endif
