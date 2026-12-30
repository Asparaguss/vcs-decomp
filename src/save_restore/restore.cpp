#include "../world_owner/world_owner.hpp"

// Only the directory ABI from collision/collision_exact.hpp is needed here.
// Keep this declaration identical to that header. The two headers disagree
// on an unrelated initArray callback type and cannot be included together.
namespace vcs { namespace clean_collision {
typedef unsigned char Byte;
struct DirEntry {
    unsigned mode,attributes;
    unsigned long long bytes;
    Byte timestamps[48];
    unsigned location;
    unsigned detail[5];
    char name[256];
    unsigned privateData,dummy;
};
typedef char validEntry[sizeof(DirEntry)==352?1:-1];
extern "C" {
int openDirectory(const char*);
int nextEntry(int,DirEntry*);
void closeDirectory(int);
unsigned stringBytes(const char*);
}
}}

namespace clean_save_restore {
using vcs::clean_collision::DirEntry;
using vcs::clean_collision::openDirectory;
using vcs::clean_collision::nextEntry;
using vcs::clean_collision::closeDirectory;
using vcs::clean_collision::stringBytes;
using clean_heap::fillBytes;
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
extern "C" {
extern const char saveRoot[17],titlePrefix[10],savePrefix[5];
extern Byte* scriptBuffer;
extern Half* scriptWordOffsets;
extern int scriptWordCount;
extern Byte saveHeader[28];
extern Byte sceneSavePending;
U readWord_08ab4ec8();
void* copyList(void*,const void*,U);
void closeSaveBuffer();
int compareLabelPrefix(const char*,const char*,U);
}

extern "C" int findScriptWord(U offset){
    int i;
    for(i=0;i<scriptWordCount;++i)
        if(scriptWordOffsets[i]==offset)return i;
    return -1;
}

// The SRPT payload starts with four byte fields, a word and a byte count.
// The outer size is not consulted. The staging buffer must contain a live,
// aligned count and enough disjoint storage for all complete words.
extern "C" int readScriptBytes(const Byte* src,U /*length*/){
    U offset;
    ++src;
    ++src;
    ++src;
    ++src;
    src+=4;
    U bytes=*reinterpret_cast<const U*>(src);
    src+=4;
    U first=src[0];
    if(scriptBuffer[0]!=first || scriptBuffer[4]!=src[4])return 0;
    for(offset=0;offset<bytes;offset+=4){
        if(offset<8)copyList(scriptBuffer+offset,src,4);
        else if(findScriptWord(offset)!=-1)copyList(scriptBuffer+offset,src,4);
        else fillBytes(scriptBuffer+offset,0,4);
        src+=4;
    }
    return 1;
}

// The three rows end at +0x19e0 before the radar icons.
// The caller supplies the complete 2400-byte payload.
extern "C" void restoreOverlayRows(void* service,const Byte* src,U /*length*/){
    const Byte* cursor=src;
    for(int i=0;i<3;++i){
        copyList(static_cast<Byte*>(service)+0x1080+i*0x320,cursor,0x320);
        cursor+=0x320;
    }
}

extern "C" int restoreSaveHeader(){
    copyList(saveHeader,reinterpret_cast<const void*>(readWord_08ab4ec8()),sizeof(saveHeader));
    closeSaveBuffer();
    return 1;
}

// Only the two prefixes matter. A matching entry may have a suffix.
// Stock zeroes a second 20-byte local that is unused after clearing.
extern "C" int hasSaveDirectory(){
    U titleSize=stringBytes(titlePrefix);
    U saveSize=stringBytes(savePrefix);
    char scratch[20];
    DirEntry entry;
    fillBytes(scratch,0,sizeof(scratch));
    fillBytes(&entry,0,sizeof(entry));
    int fd=openDirectory(saveRoot);
    if(fd>=0){
        for(int rc=nextEntry(fd,&entry);rc>0;rc=nextEntry(fd,&entry)){
            if(!compareLabelPrefix(titlePrefix,entry.name,titleSize) &&
               !compareLabelPrefix(savePrefix,entry.name+titleSize,saveSize)){
                closeDirectory(fd);
                return 1;
            }
        }
        closeDirectory(fd);
    }
    return 0;
}

extern "C" void markSceneSave(){
    if(sceneSavePending)
        static_cast<clean_world_owner::Heap&>(clean_slots::sceneHeap).pending=1;
}
}
