// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
struct Axes {float x,y,z;};
struct Owner { U matrix[16];void* owned;U state,flags; };
extern "C" {


int poolOffset_08b66e60(const Pool* p,const Byte* item){ return int(item-p->data)/544; }

int poolOffset_08b66e7c(const Pool* p,const Byte* item){ return int(item-p->data)/96; }

int poolOffset_08b66e98(const Pool* p,const Byte* item){ return int(item-p->data)/96; }

int poolOffset_08b66eb4(const Pool* p,const Byte* item){ return int(item-p->data)/96; }

int poolOffset_08b673b0(const Pool* p,const Byte* item){ return int(item-p->data)/352; }

int poolOffset_08b6dab0(const Pool* p,const Byte* item){ return int(item-p->data)/96; }

int poolOffset_08b7095c(const Pool* p,const Byte* item){ return int(item-p->data)/28; }

int poolOffset_08b70a78(const Pool* p,const Byte* item){ return int(item-p->data)/96; }

int poolOffset_08b727ec(const Pool* p,const Byte* item){ return int(item-p->data)/2080; }

void resetEntries_08b70a94(Pool* p){
    for(int i=0;i<p->count;++i){
        p->status[i]|=128;
        p->status[i]&=~127;
    }
}

void resetEntries_08b70aec(Pool* p){
    for(int i=0;i<p->count;++i){
        p->status[i]|=128;
        p->status[i]&=~127;
    }
}

void resetEntries_08b70b44(Pool* p){
    for(int i=0;i<p->count;++i){
        p->status[i]|=128;
        p->status[i]&=~127;
    }
}

int liveEntries_08b6b464(const Pool* p){
    int n=0;
    for(int i=0;i<p->count;++i)if(!Byte((p->status[i]&128)!=0))++n;
    return n;
}

int liveEntries_08b6b4b4(const Pool* p){
    int n=0;
    for(int i=0;i<p->count;++i)if(!Byte((p->status[i]&128)!=0))++n;
    return n;
}
}
