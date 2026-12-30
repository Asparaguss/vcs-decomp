#ifndef VCS_RADAR_GRID_HPP
#define VCS_RADAR_GRID_HPP
namespace clean_mesh {
typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned Word;
struct Vertex {
    Byte u,v;
    Byte tail[14];
    float x,y,z;
};
struct Grid {
    Byte active,pad[3];
    Word* commands[2];
    unsigned bytes;
    Word tint;
    Vertex points[2][289];
    Word extra;
    Half indices[544];
};
typedef char checkLayout[sizeof(Vertex)==28 && sizeof(Grid)==0x4390?1:-1];
}
#endif
