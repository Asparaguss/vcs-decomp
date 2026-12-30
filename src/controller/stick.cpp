#include "pad.hpp"
namespace clean_cycle_action {
extern "C" {
short stickX(Pad* pad)
{
    if(D_08bade60)return (pad->current.right-pad->current.left)/2;
    return pad->current.x;
}
short stickY(Pad* pad)
{
    if(D_08bade60)return (pad->current.down-pad->current.up)/2;
    return pad->current.y;
}
short previousStickX(Pad* pad)
{
    if(D_08bade60)return (pad->previous.right-pad->previous.left)/2;
    return pad->previous.x;
}
short previousStickY(Pad* pad)
{
    if(D_08bade60)return (pad->previous.down-pad->previous.up)/2;
    return pad->previous.y;
}
int heldUp(Pad* pad)
{
    if(D_08bade60)return pad->current.altUp;
    return pad->current.up;
}
int jumpHeld(Pad* pad)
{
    if(D_08bade60)return pad->current.altDown;
    return pad->current.down;
}
int heldLeft(Pad* pad)
{
    if(D_08bade60)return pad->current.altLeft;
    return pad->current.left;
}
int heldRight(Pad* pad)
{
    if(D_08bade60)return pad->current.altRight;
    return pad->current.right;
}
short delayedX(Pad* pad)
{
    if(pad->blocked())return 0;
    if(pad->status>=7)return 0;
    switch(pad->mode){
    case 0:case 1:case 2:case 3:
        pad->savedX[0]=stickX(pad);
        return pad->savedX[pad->delay];
    }
    return 0;
}
short delayedY(Pad* pad)
{
    if(pad->blocked())return 0;
    if(pad->status>=7)return 0;
    switch(pad->mode){
    case 0:case 1:case 2:case 3:
        pad->savedY[0]=stickY(pad);
        return pad->savedY[pad->delay];
    }
    return 0;
}
}
}

