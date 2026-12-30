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
extern const U methodInfo_0898b328[];
extern const U methodInfo_089cf184[];
extern const U methodInfo_08a86064[];
extern const U methodInfo_08b1fffc[];
extern const U methodInfo_08b3e26c[];
extern Byte records_08bde610[];
extern Byte records_08c67150[];
extern Byte records_08e746c0[];
extern Byte records_08e84eb0[];
extern Byte records_08e88bc0[];

void visitRecords_0898f5c8(){
    applyToRecords_08b60c7c(records_08bde610,2,216,methodInfo_0898b328);
}

void visitRecords_089cf534(){
    applyToRecords_08b60c7c(records_08e746c0,8,208,methodInfo_089cf184);
}

void visitRecords_08a873f4(){
    applyToRecords_08b60c7c(records_08c67150,3,544,methodInfo_08a86064);
}

void visitRecords_08b208dc(){
    applyToRecords_08b60c7c(records_08e84eb0,32,416,methodInfo_08b1fffc);
}

void visitRecords_08b3e468(){
    applyToRecords_08b60c7c(records_08e88bc0,96,56,methodInfo_08b3e26c);
}
}
