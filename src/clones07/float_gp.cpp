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
U withXYZ_0885ffe4(void*,float,float,float);
U withXYZ_08860094(void*,float,float,float);
U withXYZ_08931a34(void*,float,float,float);
U withXYZ_08a66cd8(void*,float,float,float);

float greaterValue_088a274c(const float* a,const float* b){ return *a<=*b ? *b : *a; }

float greaterValue_08904cac(const float* a,const float* b){ return *a<=*b ? *b : *a; }

float greaterValue_08998c28(const float* a,const float* b){ return *a<=*b ? *b : *a; }

float greaterValue_08a1a6c8(const float* a,const float* b){ return *a<=*b ? *b : *a; }

float greaterValue_08a57fe4(const float* a,const float* b){ return *a<=*b ? *b : *a; }

float greaterValue_08a65d0c(const float* a,const float* b){ return *a<=*b ? *b : *a; }

float greaterValue_08afea10(const float* a,const float* b){ return *a<=*b ? *b : *a; }

U applyXYZ_08830b44(void* self,const Axes* p){ return withXYZ_08a66cd8(self,p->x,p->y,p->z); }

U applyXYZ_088a2938(void* self,const Axes* p){ return withXYZ_08a66cd8(self,p->x,p->y,p->z); }

U applyXYZ_08905eec(void* self,const Axes* p){ return withXYZ_08a66cd8(self,p->x,p->y,p->z); }

U applyXYZ_08931ad0(void* self,const Axes* p){ return withXYZ_08931a34(self,p->x,p->y,p->z); }

U applyXYZ_08a582b4(void* self,const Axes* p){ return withXYZ_0885ffe4(self,p->x,p->y,p->z); }

U applyXYZ_08a582d8(void* self,const Axes* p){ return withXYZ_08860094(self,p->x,p->y,p->z); }

U applyXYZ_08a58604(void* self,const Axes* p){ return withXYZ_08a66cd8(self,p->x,p->y,p->z); }

U applyXYZ_08afee3c(void* self,const Axes* p){ return withXYZ_08a66cd8(self,p->x,p->y,p->z); }
}
