#include "scene_layout.hpp"
namespace clean_cycle_action {struct Pad;}
namespace clean_scene {
using clean_cycle_action::Pad;
using clean_heap::Byte;
extern "C" Pad* controllerForPlayer(int);
struct SkipState {Byte prefix[0x2a];short current;Byte gap[0x5c-0x2c];short previous;};
extern "C" bool skipSceneInput(Scene*)
{
    SkipState* pad=reinterpret_cast<SkipState*>(controllerForPlayer(0));
    bool down=pad->current && !pad->previous;
    if(down)return true;
    return false;
}
}
