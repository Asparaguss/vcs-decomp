namespace clean_empire {struct Hud;}
// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
#include "../frame_index/parts.hpp"
#include "../hinges/vehicle_parts.hpp"
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
U delegate_08823710(U,U,U,U);
U delegate_08825bb8(U,U,U,U);
U delegate_08831bf8(U,U,U,U);
U delegate_0884e958(U,U,U,U);
U delegate_0886a6ec(U,U,U,U);
U delegate_0886a964(U,U,U,U);
U delegate_0886bb34(U,U,U,U);
void releaseEmpireHud(clean_empire::Hud*);
U delegate_088703ec(U,U,U,U);
U delegate_0888594c(U,U,U,U);
U delegate_0888ce54(U,U,U,U);
U delegate_0888e51c(U,U,U,U);
U delegate_088b7894(U,U,U,U);
U delegate_088b8950(U,U,U,U);
U delegate_089041ac(U,U,U,U);
U delegate_08965360(U,U,U,U);
U delegate_08971ec8(U,U,U,U);
U delegate_0897b4b0(U,U,U,U);
U delegate_0897b8ec(U,U,U,U);
U delegate_0897be30(U,U,U,U);
U delegate_0897f774(U,U,U,U);
U delegate_08980688(U,U,U,U);
U delegate_089847f4(U,U,U,U);
U delegate_0898d354(U,U,U,U);
U delegate_089b9cc8(U,U,U,U);
U delegate_089ce1dc(U,U,U,U);
U delegate_089d273c(U,U,U,U);
U delegate_089e7f48(U,U,U,U);
U delegate_089f71f4(U,U,U,U);
U delegate_089f89bc(U,U,U,U);
U delegate_08a09f78(U,U,U,U);
U delegate_08a3eb28(U,U,U,U);
U delegate_08a666dc(U,U,U,U);
U delegate_08a7faa4(U,U,U,U);
void applyFirst_08a7fc34(clean_vehicle::Vehicle*);
U delegate_08a823a0(U,U,U,U);
U delegate_08a95acc(U,U,U,U);
U delegate_08a9a6cc(U,U,U,U);
U delegate_08a9ae40(U,U,U,U);
U delegate_08aa4980(U,U,U,U);
U delegate_08aaca60(U,U,U,U);
U delegate_08aacbdc(U,U,U,U);
U delegate_08aacccc(U,U,U,U);
U delegate_08aad998(U,U,U,U);
U delegate_08ac5950(U,U,U,U);
U delegate_08ac5cc8(U,U,U,U);
U delegate_08acffd0(U,U,U,U);
U delegate_08ad9c78(U,U,U,U);
void flushSpriteBatch();
using clean_frame::applyVehicleModel;
U delegate_08b10fa0(U,U,U,U);
U delegate_08b1bc2c(U,U,U,U);
U delegate_08b1e630(U,U,U,U);
U delegate_08b1f874(U,U,U,U);
U delegate_08b3c350(U,U,U,U);
U delegate_08b3d594(U,U,U,U);
U delegate_08b3ed98(U,U,U,U);
U delegate_08b4fecc(U,U,U,U);
U delegate_08b576c0(U,U,U,U);
U delegate_08b7320c(U,U,U,U);
U delegate_08b73224(U,U,U,U);
U dispatch_08888198(void*);
U dispatch_08888208(void*);
U dispatch_088883e0(void*);
U dispatch_08888418(void*);
U dispatch_08888420(void*);
U dispatch_08888438(void*);
U dispatch_0888859c(void*);
U dispatch_088885b4(void*);
U dispatch_088886cc(void*);
U dispatch_088c9184(void*);
U dispatch_088c918c(void*);
U dispatch_088c919c(void*);
U dispatch_088c9200(void*);
U dispatch_088c922c(void*);
U dispatch_088c924c(void*);
U dispatch_08985ef8(void*);
U dispatch_08986108(void*);
U dispatch_089b6da4(void*);
U dispatch_089b6e14(void*);
U dispatch_089b6eec(void*);
U dispatch_089b6fc8(void*);
U dispatch_089b7090(void*);
U dispatch_089b738c(void*);
U dispatch_089b74ec(void*);
U dispatch_08a39b08(void*);
U dispatch_08abfe80(void*);
U dispatch_08adb348(void*);
U dispatch_08adb4c4(void*);
void invoke_0886309c(U,U,U,U);
void invoke_088635ac(U,U,U,U);
void invoke_0886a658(U,U,U,U);
void invoke_0886a680(U,U,U,U);
void invoke_0887cd60(U,U,U,U);
void invoke_088f3ac4(U,U,U,U);
void invoke_08936810(U,U,U,U);
void invoke_08941b8c(U,U,U,U);
void invoke_08941bb0(U,U,U,U);
void invoke_0897f774(U,U,U,U);
void invoke_08990ba4(U,U,U,U);
void invoke_08990bb4(U,U,U,U);
void invoke_08990bc4(U,U,U,U);
void invoke_08a139a4(U,U,U,U);
void invoke_08a36418(U,U,U,U);
void clearAllQueues();
void freeArray(Byte*);
void archiveIntention();
void invoke_08afb4f8(U,U,U,U);
void invoke_08afc0d4(U,U,U,U);
void invoke_08afc100(U,U,U,U);
void invoke_08b735f4(U,U,U,U);
extern Manager object_08bc6500;
extern Manager object_08bc8e40;
extern Manager object_08bc8fc0;
extern Manager object_08bc9160;
extern Manager object_08bcfc10;
void withCursor_08862a04(Byte*,U,Byte*);
void withCursor_08865a64(Byte*,U,Byte*);
void withCursor_08865f48(Byte*,U,Byte*);
void withCursor_0886638c(Byte*,U,Byte*);
void withCursor_088667a8(Byte*,U,Byte*);
void withCursor_08866bc4(Byte*,U,Byte*);
void withCursor_08866f20(Byte*,U,Byte*);
void withCursor_088671e0(Byte*,U,Byte*);
void withCursor_0886769c(Byte*,U,Byte*);
void withCursor_08867a20(Byte*,U,Byte*);
void withCursor_08867d0c(Byte*,U,Byte*);
void withCursor_088681f8(Byte*,U,Byte*);
void withCursor_088686d4(Byte*,U,Byte*);
void withCursor_08868b8c(Byte*,U,Byte*);

U callWithObject_088c922c(){ return dispatch_08888420(&object_08bcfc10); }

U callWithObject_08a05ebc(){ return dispatch_089b6da4(&object_08bc9160); }

U callWithObject_08a05edc(){ return dispatch_089b6e14(&object_08bc9160); }

// 08ad6228 places a transition service in a0. This body ignores it.
U callWithObject_08a05efc(void*){ return dispatch_089b6eec(&object_08bc9160); }

U callWithObject_08a05f1c(){ return dispatch_089b6fc8(&object_08bc9160); }

U callWithObject_08a05f3c(){ return dispatch_089b7090(&object_08bc9160); }

U callWithObject_08a0603c(){ return dispatch_089b74ec(&object_08bc9160); }

U callWithObject_08a0618c(){ return dispatch_08985ef8(&object_08bc9160); }

U callWithObject_08a06208(){ return dispatch_089b7090(&object_08bc9160); }

U callWithObject_08a062a8(){ return dispatch_08986108(&object_08bc9160); }

U callWithObject_08a0638c(){ return dispatch_088883e0(&object_08bcfc10); }

U callWithObject_08a063ac(){ return dispatch_089b738c(&object_08bc9160); }

U callWithObject_08a06414(){ return dispatch_08888198(&object_08bcfc10); }

U callWithObject_08a06434(){ return dispatch_08888208(&object_08bcfc10); }

U callWithObject_08a06454(){ return dispatch_08888418(&object_08bcfc10); }

U callWithObject_08a06474(){ return dispatch_08888438(&object_08bcfc10); }

U callWithObject_08a06778(){ return dispatch_088885b4(&object_08bcfc10); }

U callWithObject_08a06798(){ return dispatch_088886cc(&object_08bcfc10); }

U callWithObject_08a06838(){ return dispatch_088c9184(&object_08bc9160); }

U callWithObject_08a06858(){ return dispatch_088c918c(&object_08bc9160); }

U callWithObject_08a06878(){ return dispatch_088c919c(&object_08bc9160); }

U callWithObject_08a06898(){ return dispatch_088c9200(&object_08bc9160); }

U callWithObject_08a068b8(){ return dispatch_088c922c(&object_08bc9160); }

U callWithObject_08a068d8(){ return dispatch_088c924c(&object_08bc9160); }

U callWithObject_08a068f8(){ return dispatch_0888859c(&object_08bcfc10); }

U callWithObject_08a30754(){ return dispatch_08adb348(&object_08bc8fc0); }

U callWithObject_08a30774(){ return dispatch_08adb4c4(&object_08bc8fc0); }

U callWithObject_08a39b34(){ return dispatch_08a39b08(&object_08bc8e40); }

U callWithObject_08ac0218(){ return dispatch_08abfe80(&object_08bc6500); }

U forward_0881b384(U a,U b,U c,U d){ return delegate_08aacbdc(a,b,c,d); }

U forward_0881c794(U a,U b,U c,U d){ return delegate_08aad998(a,b,c,d); }

U forward_0882371c(U a,U b,U c,U d){ return delegate_08823710(a,b,c,d); }

U forward_08825bc4(U a,U b,U c,U d){ return delegate_08825bb8(a,b,c,d); }

void forward_08825fb8(clean_vehicle::Vehicle* self){ applyFirst_08a7fc34(self); }

U forward_08826c18(U a,U b,U c,U d){ return delegate_08a823a0(a,b,c,d); }

U forward_0884c8f8(U a,U b,U c,U d){ return delegate_08b3d594(a,b,c,d); }

U forward_0884c928(U a,U b,U c,U d){ return delegate_08b3c350(a,b,c,d); }

U forward_0884e964(U a,U b,U c,U d){ return delegate_0884e958(a,b,c,d); }


U forward_0886a6b4(U a,U b,U c,U d){ return delegate_0886a6ec(a,b,c,d); }

U forward_0886a6d0(U a,U b,U c,U d){ return delegate_0886a964(a,b,c,d); }

U forward_0886bb40(U a,U b,U c,U d){ return delegate_0886bb34(a,b,c,d); }

void forward_0886dac0(clean_empire::Hud* self){releaseEmpireHud(self);}

U forward_088703d0(U a,U b,U c,U d){ return delegate_088703ec(a,b,c,d); }

U forward_08885930(U a,U b,U c,U d){ return delegate_0888594c(a,b,c,d); }

U forward_0888e528(U a,U b,U c,U d){ return delegate_0888e51c(a,b,c,d); }

U forward_0888fbc8(U a,U b,U c,U d){ return delegate_08a666dc(a,b,c,d); }

U forward_088b895c(U a,U b,U c,U d){ return delegate_088b8950(a,b,c,d); }

U forward_088b950c(U a,U b,U c,U d){ return delegate_08ac5cc8(a,b,c,d); }

U forward_089041b8(U a,U b,U c,U d){ return delegate_089041ac(a,b,c,d); }

U forward_08906328(U a,U b,U c,U d){ return delegate_08acffd0(a,b,c,d); }

U forward_0893441c(U a,U b,U c,U d){ return delegate_08b73224(a,b,c,d); }

U forward_08934d94(U a,U b,U c,U d){ return delegate_0888ce54(a,b,c,d); }

U forward_0896536c(U a,U b,U c,U d){ return delegate_08965360(a,b,c,d); }

U forward_08971ed4(U a,U b,U c,U d){ return delegate_08971ec8(a,b,c,d); }

U forward_0897b4bc(U a,U b,U c,U d){ return delegate_0897b4b0(a,b,c,d); }

U forward_0897b78c(U a,U b,U c,U d){ return delegate_0897b8ec(a,b,c,d); }

U forward_0897b7a8(U a,U b,U c,U d){ return delegate_0897b8ec(a,b,c,d); }

U forward_0897b80c(U a,U b,U c,U d){ return delegate_0897be30(a,b,c,d); }

U forward_0897f7fc(U a,U b,U c,U d){ return delegate_0897f774(a,b,c,d); }

U forward_08980694(U a,U b,U c,U d){ return delegate_08980688(a,b,c,d); }

U forward_089852f4(U a,U b,U c,U d){ return delegate_089847f4(a,b,c,d); }

U forward_08985404(U a,U b,U c,U d){ return delegate_089847f4(a,b,c,d); }

U forward_08985814(U a,U b,U c,U d){ return delegate_089847f4(a,b,c,d); }

U forward_0898d3f4(U a,U b,U c,U d){ return delegate_0898d354(a,b,c,d); }

U forward_089b9cd4(U a,U b,U c,U d){ return delegate_089b9cc8(a,b,c,d); }

U forward_089ce1e8(U a,U b,U c,U d){ return delegate_089ce1dc(a,b,c,d); }

U forward_089ce5d4(U a,U b,U c,U d){ return delegate_08aacbdc(a,b,c,d); }

U forward_089ce940(U a,U b,U c,U d){ return delegate_08aacccc(a,b,c,d); }

U forward_089cef78(U a,U b,U c,U d){ return delegate_08aad998(a,b,c,d); }

U forward_089d2748(U a,U b,U c,U d){ return delegate_089d273c(a,b,c,d); }

U forward_089e7f54(U a,U b,U c,U d){ return delegate_089e7f48(a,b,c,d); }

U forward_089f7200(U a,U b,U c,U d){ return delegate_089f71f4(a,b,c,d); }

U forward_089f7cb0(U a,U b,U c,U d){ return delegate_089f89bc(a,b,c,d); }

U forward_089f8a6c(U a,U b,U c,U d){ return delegate_08a823a0(a,b,c,d); }

void forward_089fd75c(clean_frame::EntityBase* self,int id){ applyVehicleModel(self,id); }

U forward_08a07200(U a,U b,U c,U d){ return delegate_08b7320c(a,b,c,d); }

U forward_08a09f84(U a,U b,U c,U d){ return delegate_08a09f78(a,b,c,d); }

U forward_08a3eb34(U a,U b,U c,U d){ return delegate_08a3eb28(a,b,c,d); }

U forward_08a7fab0(U a,U b,U c,U d){ return delegate_08a7faa4(a,b,c,d); }

U forward_08a7fd34(U a,U b,U c,U d){ return delegate_08a9ae40(a,b,c,d); }

U forward_08a95bb0(U a,U b,U c,U d){ return delegate_08a95acc(a,b,c,d); }

U forward_08a9a6d8(U a,U b,U c,U d){ return delegate_08a9a6cc(a,b,c,d); }

U forward_08aa498c(U a,U b,U c,U d){ return delegate_08aa4980(a,b,c,d); }

U forward_08aaca6c(U a,U b,U c,U d){ return delegate_08aaca60(a,b,c,d); }

void forward_08ac2958(){ flushSpriteBatch(); }

U forward_08ac595c(U a,U b,U c,U d){ return delegate_08ac5950(a,b,c,d); }

U forward_08ad9d28(U a,U b,U c,U d){ return delegate_08ad9c78(a,b,c,d); }

U forward_08b15fa8(U a,U b,U c,U d){ return delegate_08b10fa0(a,b,c,d); }

U forward_08b19b24(U a,U b,U c,U d){ return delegate_08831bf8(a,b,c,d); }

U forward_08b1bc38(U a,U b,U c,U d){ return delegate_08b1bc2c(a,b,c,d); }

U forward_08b1c024(U a,U b,U c,U d){ return delegate_08aacbdc(a,b,c,d); }

U forward_08b1e63c(U a,U b,U c,U d){ return delegate_08b1e630(a,b,c,d); }

U forward_08b1f880(U a,U b,U c,U d){ return delegate_08b1f874(a,b,c,d); }

U forward_08b26030(U a,U b,U c,U d){ return delegate_088b7894(a,b,c,d); }

U forward_08b3eda4(U a,U b,U c,U d){ return delegate_08b3ed98(a,b,c,d); }

U forward_08b4fed8(U a,U b,U c,U d){ return delegate_08b4fecc(a,b,c,d); }

U forward_08b607fc(U a,U b,U c,U d){ return delegate_08b576c0(a,b,c,d); }

U dispatchAndClear_08883b98(U a,U b,U c,U d){
    invoke_0897f774(a,b,c,d);
    return 0;
}

U dispatchAndClear_08886128(U a,U b,U c,U d){
    invoke_08990ba4(a,b,c,d);
    return 0;
}

U dispatchAndClear_08886148(U a,U b,U c,U d){
    invoke_08990bb4(a,b,c,d);
    return 0;
}

U dispatchAndClear_088861a4(U a,U b,U c,U d){
    invoke_08990bc4(a,b,c,d);
    return 0;
}

U dispatchAndClear_08932a60(){
    archiveIntention();
    return 0;
}

U dispatchAndClear_08946a90(U a,U b,U c,U d){
    invoke_088f3ac4(a,b,c,d);
    return 0;
}

U dispatchAndClear_089694d0(void* data){
    freeArray(static_cast<Byte*>(data));
    return 0;
}

U dispatchAndClear_08975730(U a,U b,U c,U d){
    invoke_08936810(a,b,c,d);
    return 0;
}

U dispatchAndClear_089dea20(U a,U b,U c,U d){
    invoke_08a36418(a,b,c,d);
    return 0;
}

U dispatchAndClear_089e145c(U a,U b,U c,U d){
    invoke_088635ac(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a146a8(U a,U b,U c,U d){
    invoke_08a139a4(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a57770(U a,U b,U c,U d){
    invoke_0887cd60(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a87968(U a,U b,U c,U d){
    invoke_08afb4f8(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a87988(U a,U b,U c,U d){
    invoke_08afc0d4(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a879a8(U a,U b,U c,U d){
    invoke_08afc100(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a879c8(U a,U b,U c,U d){
    invoke_08941b8c(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a879e8(U a,U b,U c,U d){
    invoke_08941bb0(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a9f2d4(U a,U b,U c,U d){
    invoke_0886a658(a,b,c,d);
    return 0;
}

U dispatchAndClear_08a9f2f4(U a,U b,U c,U d){
    invoke_0886a680(a,b,c,d);
    return 0;
}

U dispatchAndClear_08abbaf4(U a,U b,U c,U d){
    invoke_0886309c(a,b,c,d);
    return 0;
}

U dispatchAndClear_08aef39c(U a,U b,U c,U d){
    clearAllQueues();
    return 0;
}

U dispatchAndClear_08b1d658(U a,U b,U c,U d){
    invoke_0887cd60(a,b,c,d);
    return 0;
}

U dispatchAndClear_08b1dcc0(U a,U b,U c,U d){
    invoke_08936810(a,b,c,d);
    return 0;
}

U dispatchAndClear_08b3ac60(U a,U b,U c,U d){
    invoke_08b735f4(a,b,c,d);
    return 0;
}

U dispatchWithCursor_08a11778(Byte* thread,U arg){
    withCursor_08865f48(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a11798(Byte* thread,U arg){
    withCursor_08865a64(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a117b8(Byte* thread,U arg){
    withCursor_08865f48(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a117d8(Byte* thread,U arg){
    withCursor_08866bc4(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a117f8(Byte* thread,U arg){
    withCursor_0886638c(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a11818(Byte* thread,U arg){
    withCursor_088667a8(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a11838(Byte* thread,U arg){
    withCursor_08866f20(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a11858(Byte* thread,U arg){
    withCursor_08862a04(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08a12f8c(Byte* thread,U arg){
    withCursor_08867a20(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08ae5224(Byte* thread,U arg){
    withCursor_0886769c(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08af37d4(Byte* thread,U arg){
    withCursor_08867d0c(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08af37f4(Byte* thread,U arg){
    withCursor_088681f8(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08af3814(Byte* thread,U arg){
    withCursor_088686d4(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08af3834(Byte* thread,U arg){
    withCursor_08868b8c(thread,arg,thread+16);
    return 0;
}

U dispatchWithCursor_08b282b8(Byte* thread,U arg){
    withCursor_088671e0(thread,arg,thread+16);
    return 0;
}
}
