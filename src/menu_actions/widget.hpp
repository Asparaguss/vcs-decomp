#pragma once
#include "../vectors/pointer_list.hpp"
#include "../radar/sprite.hpp"
#include "../script/labels.hpp"
namespace clean_menu_actions {
using namespace clean_heap;
using clean_labels::Half;
using clean_radar::Tint;
using clean_radar::Box;
using clean_vectors::PointerList;
struct Text { char *first,*end,*limit; };
struct Command {U code;Text a,b;const U* methods;};
typedef PointerList<Command> Commands;
union Color {Tint tint;U value;};
struct Widget {
    Byte base[12];
    int x,y,width,height;
    Byte unused[8];
    const U* methods;
    Byte padding[8];
    Byte visible;
    Text label;
    int xOffset,yOffset;
    Color normal,highlight;
    float widthScale,scale;
    U alignment,unused2;
    Half font;
    Commands lists[7];
};
typedef char validLayout[sizeof(Command)==0x20 && sizeof(Commands)==12 && sizeof(Widget)==0xb8?1:-1];
}
