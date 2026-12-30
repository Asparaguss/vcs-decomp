#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" {
void releaseImage(Heap*,Byte*);
void freeObject(Byte*);
extern Heap positionHeap;
}
}
namespace clean_teardown {
using namespace clean_heap;
struct MatrixOwner { U matrix[16];void* owned;U state,flags; };
struct Positioned { U prefix;const U* methods;U data[2];MatrixOwner transform; };
struct Service { U prefix;const U* methods; };
struct TextService { U prefix;const U* methods;U length;char* data; };
typedef char matrixLayout[sizeof(MatrixOwner)==76 && sizeof(Positioned)==92?1:-1];
extern "C" {
void releaseMatrix(void*);
extern char emptyText;
extern void* service_08bb342c;
extern void* service_08bb3430;
extern void* service_08bb3464;
extern const U vtable_08ba8f9c[];
extern const U vtable_08ba8fac[];
extern const U vtable_08ba8fbc[];
extern const U vtable_08ba8fcc[];
extern const U vtable_08ba8fdc[];
extern const U vtable_08ba902c[];
extern const U vtable_08ba903c[];
extern const U vtable_08ba904c[];
extern const U vtable_08ba905c[];
extern const U vtable_08ba906c[];
extern const U vtable_08ba913c[];
extern const U vtable_08ba92b4[];
extern const U vtable_08ba93b4[];
extern const U vtable_08ba9404[];
extern const U vtable_08ba9414[];

// 08b654ac
void destroyManager_08b654ac(Service* self,U flags)
{
    if(self){
        self->methods=vtable_08ba8fbc;
        if(self){
            self->methods=vtable_08ba8fac;
            service_08bb342c=0;
            if(self){
                self->methods=vtable_08ba8f9c;
            }
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

// 08b65508
void destroyManager_08b65508(Service* self,U flags)
{
    if(self){
        self->methods=vtable_08ba8fdc;
        if(self){
            self->methods=vtable_08ba8fcc;
            service_08bb3430=0;
            if(self){
                self->methods=vtable_08ba8f9c;
            }
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

// 08b661b4
void destroyPosition_08b661b4(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba903c;
        
        if(&self->transform && (self->transform.flags&1) && self->transform.owned)releaseMatrix(self->transform.owned);
        if(self){
            self->methods=vtable_08ba902c;
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b6624c
void destroyPosition_08b6624c(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba904c;
        if(self){
            self->methods=vtable_08ba903c;
            
            if(&self->transform && (self->transform.flags&1) && self->transform.owned)releaseMatrix(self->transform.owned);
            if(self){
                self->methods=vtable_08ba902c;
            }
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b662f4
void destroyPosition_08b662f4(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba905c;
        if(self){
            self->methods=vtable_08ba904c;
            if(self){
                self->methods=vtable_08ba903c;
                
                if(&self->transform && (self->transform.flags&1) && self->transform.owned)releaseMatrix(self->transform.owned);
                if(self){
                    self->methods=vtable_08ba902c;
                }
            }
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b663ac
void destroyPosition_08b663ac(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba906c;
        if(self){
            self->methods=vtable_08ba905c;
            if(self){
                self->methods=vtable_08ba904c;
                if(self){
                    self->methods=vtable_08ba903c;
                    
                    if(&self->transform && (self->transform.flags&1) && self->transform.owned)releaseMatrix(self->transform.owned);
                    if(self){
                        self->methods=vtable_08ba902c;
                    }
                }
            }
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b66650
void destroyPosition_08b66650(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba913c;
        if(self){
            self->methods=vtable_08ba902c;
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b6669c
void destroyPosition_08b6669c(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba92b4;
        if(self){
            self->methods=vtable_08ba904c;
            if(self){
                self->methods=vtable_08ba903c;
                
                if(&self->transform && (self->transform.flags&1) && self->transform.owned)releaseMatrix(self->transform.owned);
                if(self){
                    self->methods=vtable_08ba902c;
                }
            }
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b66efc
void destroyPosition_08b66efc(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba93b4;
        if(self){
            self->methods=vtable_08ba904c;
            if(self){
                self->methods=vtable_08ba903c;
                
                if(&self->transform && (self->transform.flags&1) && self->transform.owned)releaseMatrix(self->transform.owned);
                if(self){
                    self->methods=vtable_08ba902c;
                }
            }
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b667c8
void destroyMatrix_08b667c8(MatrixOwner* self,U flags)
{
    if(self){
        if(self && (self->flags&1) && self->owned)releaseMatrix(self->owned);
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

// 08b68398
void destroyMatrix_08b68398(MatrixOwner* self,U flags)
{
    if(self){
        if(self && (self->flags&1) && self->owned)releaseMatrix(self->owned);
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

// 08b681f0
void destroyTextService(TextService* self,U flags)
{
    if(self){
        self->methods=vtable_08ba9414;
        if(&self->length && self->data!=&emptyText)
            releaseImage(&mainHeap,reinterpret_cast<Byte*>(self->data));
        if(self){
            self->methods=vtable_08ba9404;
            service_08bb3464=0;
            if(self){
                self->methods=vtable_08ba8f9c;
            }
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
}
