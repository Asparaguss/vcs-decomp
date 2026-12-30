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
void applyToRecords_08b60c7c(void*,U,U,const U*);
extern const U methodInfo_08b32da4[];
extern Byte records_08c645b0[];

void visitRecords_0896f3e4(){
    applyToRecords_08b60c7c(records_08c645b0,32,176,methodInfo_08b32da4);
}
}
