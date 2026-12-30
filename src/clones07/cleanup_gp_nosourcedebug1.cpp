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
void deleteObject_08abe2c0(void*);
void releaseOwned_089d89e0(void*);
extern const U vtable_08ba5060[];
extern const U vtable_08ba5810[];
extern const U vtable_08ba6c70[];
extern const U vtable_08ba7a68[];
extern const U vtable_08ba7ed0[];
extern const U vtable_08ba83c0[];
extern const U vtable_08ba99c4[];

struct Record_08b6d92c { Byte prefix[36]; const U* methods; };
void destroyDescriptor_08b6d92c(Record_08b6d92c* self,U flags){
    if(self){
        self->methods=vtable_08ba6c70;
        if(self){
            self->methods=vtable_08ba5060;
            if(self)self->methods=vtable_08ba5810;
        }
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b6da14 { Byte prefix[36]; const U* methods; };
void destroyDescriptor_08b6da14(Record_08b6da14* self,U flags){
    if(self){
        self->methods=vtable_08ba99c4;
        if(self){
            self->methods=vtable_08ba5060;
            if(self)self->methods=vtable_08ba5810;
        }
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b70544 { Byte prefix[36]; const U* methods; };
void destroyDescriptor_08b70544(Record_08b70544* self,U flags){
    if(self){
        self->methods=vtable_08ba7a68;
        if(self){
            self->methods=vtable_08ba5060;
            if(self)self->methods=vtable_08ba5810;
        }
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b72808 { Byte prefix[36]; const U* methods; };
void destroyDescriptor_08b72808(Record_08b72808* self,U flags){
    if(self){
        self->methods=vtable_08ba83c0;
        if(self){
            self->methods=vtable_08ba7ed0;
            if(self)self->methods=vtable_08ba5810;
        }
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void releaseOwnedMatrix_08890ee0(Owner* self,U flags){
    if(self){
        if((self->flags&1) && self->owned)releaseOwned_089d89e0(self->owned);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void releaseOwnedMatrix_088aa3f0(Owner* self,U flags){
    if(self){
        if((self->flags&1) && self->owned)releaseOwned_089d89e0(self->owned);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void releaseOwnedMatrix_08a5822c(Owner* self,U flags){
    if(self){
        if((self->flags&1) && self->owned)releaseOwned_089d89e0(self->owned);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void releaseOwnedMatrix_08a65dec(Owner* self,U flags){
    if(self){
        if((self->flags&1) && self->owned)releaseOwned_089d89e0(self->owned);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
