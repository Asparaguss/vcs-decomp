#include "../player/player.hpp"
namespace clean_player {
typedef unsigned U;
extern "C" {
extern Byte currentPlayerIndex;
void* copyList(void*,const void*,U);
}

// Each field resolves the active player again. The two leading pointers are
// outside the opaque part of PlayerInfo, while offsets are record-relative.
extern "C" void savePlayerFields(PlayerInfo*,Byte* cursor,U* length) {
    // Report the full record size even though the packed fields occupy 100 bytes.
    *length=sizeof(PlayerInfo);
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0xac-8],4);
    cursor+=4;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0xd0-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0xd4-8],4);
    cursor+=4;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x12c-8],2);
    cursor+=2;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x130-8],4);
    cursor+=4;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0xb0-8],4);
    cursor+=4;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x14d-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x14e-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x14f-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x150-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x151-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x152-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x153-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x154-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x64-8],70);
    cursor+=70;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x155-8],1);
    cursor+=1;
    copyList(cursor,&playerTable[currentPlayerIndex].gap[0x156-8],2);
    cursor+=2;
}

extern "C" void loadPlayerFields(PlayerInfo*,const Byte* cursor,U /*length*/) {
    copyList(&playerTable[currentPlayerIndex].gap[0xac-8],cursor,4);
    cursor+=4;
    copyList(&playerTable[currentPlayerIndex].gap[0xd0-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0xd4-8],cursor,4);
    cursor+=4;
    copyList(&playerTable[currentPlayerIndex].gap[0x12c-8],cursor,2);
    cursor+=2;
    copyList(&playerTable[currentPlayerIndex].gap[0x130-8],cursor,4);
    cursor+=4;
    copyList(&playerTable[currentPlayerIndex].gap[0xb0-8],cursor,4);
    cursor+=4;
    copyList(&playerTable[currentPlayerIndex].gap[0x14d-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x14e-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x14f-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x150-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x151-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x152-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x153-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x154-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x64-8],cursor,70);
    cursor+=70;
    copyList(&playerTable[currentPlayerIndex].gap[0x155-8],cursor,1);
    cursor+=1;
    copyList(&playerTable[currentPlayerIndex].gap[0x156-8],cursor,2);
    cursor+=2;
}

}
