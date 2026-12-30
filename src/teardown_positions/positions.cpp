#include "positions.hpp"

namespace clean_teardown {
extern "C" {

// 08b6cb3c
void destroyPosition_08b6cb3c(Service* self,U flags)
{
    if(self){
        self->methods=vtable_08ba957c;
        if(self){
            self->methods=vtable_08ba902c;
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b6d37c
void destroyPosition_08b6d37c(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba975c;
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

// 08b6d4b8
void destroyPosition_08b6d4b8(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba976c;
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

// 08b6d794
void destroyPosition_08b6d794(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba983c;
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

// 08b6d984
void destroyPosition_08b6d984(Service* self,U flags)
{
    if(self){
        self->methods=vtable_08ba99b4;
        if(self){
            self->methods=vtable_08ba902c;
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b6db40
void destroyPosition_08b6db40(Service* self,U flags)
{
    if(self){
        self->methods=vtable_08ba9acc;
        if(self){
            self->methods=vtable_08ba902c;
        }
        if(flags&1)releaseImage(&positionHeap,reinterpret_cast<Byte*>(self));
    }
}

// 08b7059c
void destroyPosition_08b7059c(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba9b0c;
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

// 08b72c8c
void destroyPosition_08b72c8c(Positioned* self,U flags)
{
    if(self){
        self->methods=vtable_08ba9c9c;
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
}
}
