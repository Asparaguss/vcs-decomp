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


int poolOffset_08b66a58(const Pool* p,const Byte* item){ return int(item-p->data)/544; }

void resetEntries_08b67310(Pool* p){
    for(int i=0;i<p->count;++i){
        p->status[i]|=128;
        p->status[i]&=~127;
    }
}

int liveEntries_08b6a294(const Pool* p){
    int n=0;
    for(int i=0;i<p->count;++i)if(!Byte((p->status[i]&128)!=0))++n;
    return n;
}
}
