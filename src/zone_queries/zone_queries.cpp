namespace clean_scene {
typedef unsigned char Byte;
struct Zone;
extern "C" {
    extern int zoneCount;
    extern Zone* zones;
    extern Byte lastCameraZone;
    extern int cameraZoneFlags,playerZoneFlags;
    extern unsigned D_08bb4574;
}

// 08aae3b0. Install the zone records before the first sampled sector.
extern "C" void setZones(int count,Zone* records) {
    zoneCount=count;
    zones=records;
    D_08bb4574=0;
    playerZoneFlags=0;
    cameraZoneFlags=0;
    lastCameraZone=0;
}

// Boolean queries over the most recent samples. Suffixes are decimal
// flag masks. The two masks of 8 use different sampled positions.
extern "C" int playerZoneBit1() {if(playerZoneFlags&1)return 1;return 0;}

extern "C" int playerZoneBit2() {if(playerZoneFlags&2)return 1;return 0;}

extern "C" int playerZoneBit4() {if(playerZoneFlags&4)return 1;return 0;}

extern "C" int playerZoneBit16() {if(playerZoneFlags&16)return 1;return 0;}

extern "C" int playerZoneBit256() {if(playerZoneFlags&256)return 1;return 0;}

extern "C" int cameraZoneBit512() {if(cameraZoneFlags&512)return 1;return 0;}

extern "C" int cameraZoneBit8() {if(cameraZoneFlags&8)return 1;return 0;}

extern "C" int playerZoneBit8() {if(playerZoneFlags&8)return 1;return 0;}
}
