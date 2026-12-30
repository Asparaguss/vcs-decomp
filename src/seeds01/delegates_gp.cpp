// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
U delegate_0881af4c(U,U,U,U);
U dispatch_08830190(void*);
void invoke_089e76e4(U,U,U,U);
extern Manager object_08be38e0;
void withCursor_08865a64(Byte*,U,Byte*);

U callWithObject_088301fc(){ return dispatch_08830190(&object_08be38e0); }

U forward_0881af58(U a,U b,U c,U d){ return delegate_0881af4c(a,b,c,d); }

U dispatchAndClear_08807890(U a,U b,U c,U d){
    invoke_089e76e4(a,b,c,d);
    return 0;
}

U dispatchWithCursor_08a11758(Byte* thread,U arg){
    withCursor_08865a64(thread,arg,thread+16);
    return 0;
}
}
