#pragma once
namespace clean_session {
typedef unsigned char Byte;
typedef unsigned short Half;
struct ModelIds {
    Half lastVehicle;
    Byte pad[0x84-2]; Half vehicle;
    Byte pad2[0x92-0x86];
    Half megaDamage,regenHealth,invisible,raceGood,raceBad;
    Byte toArmour[2]; Half armour;
    Byte toHealth[2]; Half health;
    Byte toFrenzy[4]; Half killFrenzy;
    Byte afterPickups[0x126-0xaa]; Half extra[3];
    Byte pad3[0x132-0x12c]; Half wheel,cabin;
};
typedef char validModelIds[sizeof(ModelIds)==0x136 ? 1 : -1];
}
