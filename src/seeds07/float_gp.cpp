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
U withXYZ_08860094(void*,float,float,float);

float greaterValue_088303fc(const float* a,const float* b){ return *a<=*b ? *b : *a; }

U applyXYZ_088307b4(void* self,const Axes* p){ return withXYZ_08860094(self,p->x,p->y,p->z); }
}
