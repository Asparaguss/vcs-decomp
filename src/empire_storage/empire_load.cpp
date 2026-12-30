#include "empire_storage.hpp"
using namespace clean_empire;

extern "C" void loadEmpireHud(Hud* h){
    if(h->skip)h->skip=0;
    else{
        int slot=findTextureSlot(empireName);
        Text t;
        appendChars(&t,empirePath);
        U channel=openReadChannel(t.data);
        U size=readChannelSize(channel);
        reserveStreaming(size);
        void* image=allocateImage(&collisionHeap,size);
        readChannel(channel,image,size);
        closeChannel(channel);
        decodeDictionary(static_cast<clean_images::Image*>(image),slot);
        if(t.data!=&emptyText)releaseImage(&object_08bc6500,t.data);
    }
}
