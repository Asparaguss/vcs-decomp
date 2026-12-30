#ifndef RADAR_DESTROY_HPP
#define RADAR_DESTROY_HPP
#include "../radar/sprite.hpp"
namespace clean_radar_destroy {
typedef unsigned U;
typedef unsigned char Byte;
using clean_radar_icons::Sprite;
// Nodes take 12 bytes. The list does not own the object that a node refers to.
struct MarkerNode {MarkerNode *next,*previous;void* object;};
struct MarkerList {MarkerNode* sentinel;};
// radar/radar_draw.cpp uses the last two members. The original destroys the icons with one call for
// each, last to first, which suggests separate members. The array is a view of them.
struct Radar {
    U prefix;
    const U* methods;
    Byte state[0x19e0-8];
    Sprite icons[54];
    Byte settings[0x1af0-0x1ab8];
    MarkerList markers;
    const U* offsets;
    Byte id[4];
};
typedef char validRadar[sizeof(Radar)==0x1afc && sizeof(MarkerNode)==12?1:-1];
extern "C" {
extern Radar* service_08bb343c;
extern const U vtable_08ba901c[],vtable_08ba900c[],vtable_08ba8f9c[];
void clearMarkers(MarkerList*);
void releaseBytes(Byte*);
void destroyObject_08af42d0(Sprite*,U);
void deleteObject_08abe2c0(void*);
}
}
#endif
