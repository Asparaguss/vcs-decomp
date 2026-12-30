#include "lifetime.hpp"
namespace clean_arrays {
extern "C" {
extern ArrayScope* arrayScope;
void linkArrayScope(ArrayScope* scope,ArrayProgress* progress,int creating){
    scope->previous=arrayScope;
    arrayScope=scope;
    scope->kind=4;
    scope->progress=progress;
    progress->first=0;
    progress->count=0;
    progress->stride=0;
    progress->done=0;
    progress->constructing=creating;
    progress->release=0;
    progress->destructor=0;
    progress->freeData=0;
    progress->hasSize=0;
}

}
}
