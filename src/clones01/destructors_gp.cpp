// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
#include "../radar/sprite.hpp"
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
void deleteObject_0882b9cc(void*);
void deleteObject_0887f0e4(void*);
void deleteObject_08906308(void*);
void deleteObject_08a1963c(void*);
void deleteObject_08a3cc04(void*);
void deleteObject_08abe2c0(void*);
void deleteObject_08aff2e0(void*);
void dispose_08807c14(void*);
void dispose_088ba6ac(void*);
void dispose_088e25c4(void*);
void dispose_089086dc(void*);
void dispose_089904b0(void*);
void dispose_089fd6c4(void*);
void dispose_08a9b6a8(void*);
void dispose_08a9fedc(void*);
void clearSprite(clean_radar_icons::Sprite*);
void dispose_08b70814(void*);
void finishBase_0882b854(void*,U);
void finishBase_08831598(void*,U);
void finishBase_0888e5e4(void*,U);
void finishBase_088babb4(void*,U);
void finishBase_08905fec(void*,U);
void finishBase_089843c4(void*,U);
void finishBase_089e815c(void*,U);
void finishBase_08a3cba8(void*,U);
void finishBase_08a58bc8(void*,U);
void finishBase_08a66220(void*,U);
void finishBase_08a7fb94(void*,U);
void finishBase_08a9a87c(void*,U);
void finishBase_08aacb80(void*,U);
void finishBase_08ac5ae8(void*,U);
void finishBase_08acf9bc(void*,U);
void finishBase_08aff300(void*,U);
extern void* service_08bb3430;
extern void* service_08bb3434;
extern void* service_08bb3438;
extern void* service_08bb343c;
extern void* service_08bb3440;
extern void* service_08bb3444;
extern void* service_08bb344c;
extern void* service_08bb3450;
extern void* service_08bb3454;
extern void* service_08bb3458;
extern void* service_08bb345c;
extern void* service_08bb3460;
extern void* service_08bb3464;
extern void* service_08bb3468;
extern void* service_08bb346c;
extern void* service_08bb3470;
extern void* service_08bb3474;
extern const U vtable_08ba4e20[];
extern const U vtable_08ba5258[];
extern const U vtable_08ba5900[];
extern const U vtable_08ba5d08[];
extern const U vtable_08ba5ed0[];
extern const U vtable_08ba6148[];
extern const U vtable_08ba61a8[];
extern const U vtable_08ba61d8[];
extern const U vtable_08ba6580[];
extern const U vtable_08ba6748[];
extern const U vtable_08ba6910[];
extern const U vtable_08ba6cd0[];
extern const U vtable_08ba7128[];
extern const U vtable_08ba71e8[];
extern const U vtable_08ba7410[];
extern const U vtable_08ba7d38[];
extern const U vtable_08ba7fe8[];
extern const U vtable_08ba8850[];
extern const U vtable_08ba88c8[];
extern const U vtable_08ba8f9c[];
extern const U vtable_08ba8fcc[];
extern const U vtable_08ba8fec[];
extern const U vtable_08ba900c[];
extern const U vtable_08ba914c[];
extern const U vtable_08ba91f4[];
extern const U vtable_08ba92d4[];
extern const U vtable_08ba92f4[];
extern const U vtable_08ba93c4[];
extern const U vtable_08ba93e4[];
extern const U vtable_08ba9404[];
extern const U vtable_08ba945c[];
extern const U vtable_08ba946c[];
extern const U vtable_08ba948c[];
extern const U vtable_08ba953c[];
extern const U vtable_08ba958c[];
extern const U vtable_08ba964c[];
extern const U vtable_08ba966c[];
extern const U vtable_08ba968c[];
extern const U vtable_08ba969c[];
extern const U vtable_08ba977c[];
extern const U vtable_08ba982c[];
extern const U vtable_08ba984c[];
extern const U vtable_08ba9a24[];
extern const U vtable_08ba9adc[];
extern const U vtable_08ba9aec[];
extern const U vtable_08ba9b1c[];
extern const U vtable_08ba9bdc[];
extern const U vtable_08ba9cac[];

struct Record_08831598 { Byte base[92]; const U* methods; };
void destroyDerived_08831598(Record_08831598* self,U flags){
    if(self){
        self->methods=vtable_08ba4e20;
        finishBase_08aff300(self,0);
        if(flags&1)deleteObject_08aff2e0(self);
    }
}

struct Record_0887f06c { Byte base[92]; const U* methods; };
void destroyDerived_0887f06c(Record_0887f06c* self,U flags){
    if(self){
        self->methods=vtable_08ba5258;
        finishBase_08a66220(self,0);
        if(flags&1)deleteObject_0887f0e4(self);
    }
}

struct Record_088f9b44 { Byte base[12]; const U* methods; };
void destroyDerived_088f9b44(Record_088f9b44* self,U flags){
    if(self){
        self->methods=vtable_08ba5900;
        finishBase_089843c4(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089697f0 { Byte base[92]; const U* methods; };
void destroyDerived_089697f0(Record_089697f0* self,U flags){
    if(self){
        self->methods=vtable_08ba5d08;
        finishBase_08a58bc8(self,0);
        if(flags&1)deleteObject_08aff2e0(self);
    }
}

struct Record_08971bb4 { Byte base[92]; const U* methods; };
void destroyDerived_08971bb4(Record_08971bb4* self,U flags){
    if(self){
        self->methods=vtable_08ba5ed0;
        finishBase_0882b854(self,0);
        if(flags&1)deleteObject_0882b9cc(self);
    }
}

struct Record_08985214 { Byte base[12]; const U* methods; };
void destroyDerived_08985214(Record_08985214* self,U flags){
    if(self){
        self->methods=vtable_08ba6148;
        finishBase_089843c4(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08985734 { Byte base[12]; const U* methods; };
void destroyDerived_08985734(Record_08985734* self,U flags){
    if(self){
        self->methods=vtable_08ba61a8;
        finishBase_089843c4(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089b9dbc { Byte base[36]; const U* methods; };
void destroyDerived_089b9dbc(Record_089b9dbc* self,U flags){
    if(self){
        self->methods=vtable_08ba61d8;
        finishBase_08ac5ae8(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089d91a4 { Byte base[92]; const U* methods; };
void destroyDerived_089d91a4(Record_089d91a4* self,U flags){
    if(self){
        self->methods=vtable_08ba6580;
        finishBase_08831598(self,0);
        if(flags&1)deleteObject_08aff2e0(self);
    }
}

struct Record_089edab4 { Byte base[92]; const U* methods; };
void destroyDerived_089edab4(Record_089edab4* self,U flags){
    if(self){
        self->methods=vtable_08ba6910;
        finishBase_08831598(self,0);
        if(flags&1)deleteObject_08aff2e0(self);
    }
}

struct Record_08a195e0 { Byte base[92]; const U* methods; };
void destroyDerived_08a195e0(Record_08a195e0* self,U flags){
    if(self){
        self->methods=vtable_08ba7128;
        finishBase_08a3cba8(self,0);
        if(flags&1)deleteObject_08a1963c(self);
    }
}

struct Record_08a19738 { Byte base[92]; const U* methods; };
void destroyDerived_08a19738(Record_08a19738* self,U flags){
    if(self){
        self->methods=vtable_08ba71e8;
        finishBase_0882b854(self,0);
        if(flags&1)deleteObject_0882b9cc(self);
    }
}

struct Record_08a3cba8 { Byte base[92]; const U* methods; };
void destroyDerived_08a3cba8(Record_08a3cba8* self,U flags){
    if(self){
        self->methods=vtable_08ba7410;
        finishBase_08acf9bc(self,0);
        if(flags&1)deleteObject_08a3cc04(self);
    }
}

struct Record_08aacb80 { Byte base[108]; const U* methods; };
void destroyDerived_08aacb80(Record_08aacb80* self,U flags){
    if(self){
        self->methods=vtable_08ba7d38;
        finishBase_08a7fb94(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08ab3424 { Byte base[60]; const U* methods; };
void destroyDerived_08ab3424(Record_08ab3424* self,U flags){
    if(self){
        self->methods=vtable_08ba7fe8;
        finishBase_088babb4(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b1f970 { Byte base[36]; const U* methods; };
void destroyDerived_08b1f970(Record_08b1f970* self,U flags){
    if(self){
        self->methods=vtable_08ba8850;
        finishBase_08ac5ae8(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b21a78 { Byte base[92]; const U* methods; };
void destroyDerived_08b21a78(Record_08b21a78* self,U flags){
    if(self){
        self->methods=vtable_08ba88c8;
        finishBase_08905fec(self,0);
        if(flags&1)deleteObject_08906308(self);
    }
}

struct Record_08823794 { Byte base[108]; const U* methods; };
void destroyMember_08823794(Record_08823794* self,U flags){
    if(self){
        self->methods=vtable_08ba914c;
        dispose_08a9b6a8(self);
        finishBase_08a9a87c(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08825c8c { Byte base[108]; const U* methods; };
void destroyMember_08825c8c(Record_08825c8c* self,U flags){
    if(self){
        self->methods=vtable_08ba91f4;
        dispose_08a9b6a8(self);
        finishBase_08a7fb94(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0886bc08 { Byte base[108]; const U* methods; };
void destroyMember_0886bc08(Record_0886bc08* self,U flags){
    if(self){
        self->methods=vtable_08ba92f4;
        dispose_08a9b6a8(self);
        finishBase_08a7fb94(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0896540c { Byte base[108]; const U* methods; };
void destroyMember_0896540c(Record_0896540c* self,U flags){
    if(self){
        self->methods=vtable_08ba958c;
        dispose_08a9b6a8(self);
        finishBase_089e815c(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089ce2d8 { Byte base[108]; const U* methods; };
void destroyMember_089ce2d8(Record_089ce2d8* self,U flags){
    if(self){
        self->methods=vtable_08ba969c;
        dispose_08a9b6a8(self);
        finishBase_08aacb80(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089d27e8 { Byte base[108]; const U* methods; };
void destroyMember_089d27e8(Record_089d27e8* self,U flags){
    if(self){
        self->methods=vtable_08ba977c;
        dispose_08a9b6a8(self);
        finishBase_0888e5e4(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089e2654 { Byte base[92]; const U* methods; };
void destroyMember_089e2654(Record_089e2654* self,U flags){
    if(self){
        self->methods=vtable_08ba6748;
        dispose_089086dc(self);
        finishBase_08905fec(self,0);
        if(flags&1)deleteObject_08906308(self);
    }
}

struct Record_089f72f0 { Byte base[108]; const U* methods; };
void destroyMember_089f72f0(Record_089f72f0* self,U flags){
    if(self){
        self->methods=vtable_08ba984c;
        dispose_08a9b6a8(self);
        finishBase_08aacb80(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089fd660 { Byte base[92]; const U* methods; };
void destroyMember_089fd660(Record_089fd660* self,U flags){
    if(self){
        self->methods=vtable_08ba6cd0;
        dispose_089fd6c4(self);
        finishBase_08aff300(self,0);
        if(flags&1)deleteObject_08aff2e0(self);
    }
}

struct Record_08a3ebac { Byte base[108]; const U* methods; };
void destroyMember_08a3ebac(Record_08a3ebac* self,U flags){
    if(self){
        self->methods=vtable_08ba9a24;
        dispose_08a9b6a8(self);
        finishBase_08a9a87c(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08aa4a54 { Byte base[108]; const U* methods; };
void destroyMember_08aa4a54(Record_08aa4a54* self,U flags){
    if(self){
        self->methods=vtable_08ba9b1c;
        dispose_08a9b6a8(self);
        finishBase_08a7fb94(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b1bd28 { Byte base[108]; const U* methods; };
void destroyMember_08b1bd28(Record_08b1bd28* self,U flags){
    if(self){
        self->methods=vtable_08ba9bdc;
        dispose_08a9b6a8(self);
        finishBase_08aacb80(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b1e6dc { Byte base[108]; const U* methods; };
void destroyMember_08b1e6dc(Record_08b1e6dc* self,U flags){
    if(self){
        self->methods=vtable_08ba9cac;
        dispose_08a9b6a8(self);
        finishBase_089e815c(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_088918fc(void* self,U flags){
    if(self){
        dispose_08807c14(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_088ba62c(void* self,U flags){
    if(self){
        dispose_088ba6ac(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_088e1edc(void* self,U flags){
    if(self){
        dispose_088e25c4(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_08990464(void* self,U flags){
    if(self){
        dispose_089904b0(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_08a9f8bc(void* self,U flags){
    if(self){
        dispose_08a9fedc(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_08af42d0(clean_radar_icons::Sprite* self,U flags){
    if(self){
        clearSprite(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_08b707c8(void* self,U flags){
    if(self){
        dispose_08b70814(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08804108 { U data; const U* methods; };
void destroyService_08804108(Record_08804108* self,U flags){
    if(self){
        self->methods=vtable_08ba8fcc;
        service_08bb3430=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_088062b8 { U data; const U* methods; };
void destroyService_088062b8(Record_088062b8* self,U flags){
    if(self){
        self->methods=vtable_08ba8fec;
        service_08bb3440=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0880cbf0 { U data; const U* methods; };
void destroyService_0880cbf0(Record_0880cbf0* self,U flags){
    if(self){
        self->methods=vtable_08ba900c;
        service_08bb343c=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0884c7fc { U data; const U* methods; };
void destroyService_0884c7fc(Record_0884c7fc* self,U flags){
    if(self){
        self->methods=vtable_08ba92d4;
        service_08bb345c=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0886f900 { U data; const U* methods; };
void destroyService_0886f900(Record_0886f900* self,U flags){
    if(self){
        self->methods=vtable_08ba93c4;
        service_08bb3460=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08875058 { U data; const U* methods; };
void destroyService_08875058(Record_08875058* self,U flags){
    if(self){
        self->methods=vtable_08ba93e4;
        service_08bb3458=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_088850bc { U data; const U* methods; };
void destroyService_088850bc(Record_088850bc* self,U flags){
    if(self){
        self->methods=vtable_08ba9404;
        service_08bb3464=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0889e6f4 { U data; const U* methods; };
void destroyService_0889e6f4(Record_0889e6f4* self,U flags){
    if(self){
        self->methods=vtable_08ba945c;
        service_08bb346c=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_088b72b8 { U data; const U* methods; };
void destroyService_088b72b8(Record_088b72b8* self,U flags){
    if(self){
        self->methods=vtable_08ba946c;
        service_08bb3468=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_088c5940 { U data; const U* methods; };
void destroyService_088c5940(Record_088c5940* self,U flags){
    if(self){
        self->methods=vtable_08ba948c;
        service_08bb3470=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0893a0bc { U data; const U* methods; };
void destroyService_0893a0bc(Record_0893a0bc* self,U flags){
    if(self){
        self->methods=vtable_08ba953c;
        service_08bb3474=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_0897509c { U data; const U* methods; };
void destroyService_0897509c(Record_0897509c* self,U flags){
    if(self){
        self->methods=vtable_08ba964c;
        service_08bb3444=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089ba51c { U data; const U* methods; };
void destroyService_089ba51c(Record_089ba51c* self,U flags){
    if(self){
        self->methods=vtable_08ba966c;
        service_08bb3438=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089c6360 { U data; const U* methods; };
void destroyService_089c6360(Record_089c6360* self,U flags){
    if(self){
        self->methods=vtable_08ba968c;
        service_08bb3454=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089ebad8 { U data; const U* methods; };
void destroyService_089ebad8(Record_089ebad8* self,U flags){
    if(self){
        self->methods=vtable_08ba982c;
        service_08bb3434=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08a526e0 { U data; const U* methods; };
void destroyService_08a526e0(Record_08a526e0* self,U flags){
    if(self){
        self->methods=vtable_08ba9adc;
        service_08bb3450=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08a568b0 { U data; const U* methods; };
void destroyService_08a568b0(Record_08a568b0* self,U flags){
    if(self){
        self->methods=vtable_08ba9aec;
        service_08bb344c=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
