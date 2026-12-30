#include "emitter.hpp"
namespace clean_script_emitter {
extern "C" {
Constant* lookupConstant(void*,Constant*);
Constant* insertConstant(void*,void*,Constant*);
void* growVector(void*,void*,int*,int,int,const char*);
extern const char constantOverflow[];

int rememberValue(Builder* b,Constant* key,Constant* value)
{
    Constant* old=lookupConstant(b->constants,key);
    if(old->type==3)return int(old->data.value); else {
        Prototype* proto=b->proto;
        if(b->constantCount+1>proto->constantCapacity)
            proto->values=static_cast<Constant*>(growVector(b->state,proto->values,&proto->constantCapacity,
                sizeof(Constant),0x3ffff,constantOverflow));
        Constant* out=&proto->values[b->constantCount];
        out->type=value->type;
        out->data=value->data;
        Constant* index=insertConstant(b->state,b->constants,key);
        index->type=3;
        index->data.value=float(b->constantCount);
        return b->constantCount++;
    }
}
}
}
