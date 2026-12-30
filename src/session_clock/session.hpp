#pragma once
namespace clean_session {
typedef unsigned char Byte;
typedef unsigned int U;
typedef unsigned short Half;
struct Link {
    Byte pad[0x34]; Half index;
    Byte tail[0x60-0x36]; short tick;
};
struct Entity;
struct Session {
    Byte status[8],pad8,running,notified;
    Byte padB[5];
    int selected,mode;
    U selection;
    Byte pad1c[0x24-0x1c],area;
    Byte pad25[0x36-0x25];
    Half selectedModel;
    Byte pad38[0x40-0x38];
    U minutes,seconds,secondTick,stepTick,elapsed;
    Byte pad54[0x64-0x54];
    Link* link;
    Byte pad68[0x80-0x68];
    Byte teamMode;
    Byte pad81[0x8d-0x81],active;
    Byte pad8e[0xe0-0x8e];
    Entity* object;
    Byte padE4[5];
    Byte connected;
    Byte padEA[0x100-0xea];
    U teamClock[2];
    Byte teamActive[2],pad10a[0x115-0x10a],marks;
};
typedef char validSessionView[sizeof(Session)==0x118?1:-1];
struct Object;
struct Text {U size;char* data;};
struct Player {Byte id,pad[15];Text name;Byte ready;};
struct Players {Byte pad[16];Player** first;Player** last;};
struct Hub {
    Byte pad[12],active;
    Byte status[0x3c-13],connected;
    Byte pad3d[7];
    U flags;
};
typedef char validHub[sizeof(Hub)==0x48 ? 1 : -1];
}
