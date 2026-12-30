#include "emitter.hpp"
namespace clean_script_emitter {
extern "C" {
int numberConstant(Builder* b,float value)
{
    Constant k;
    k.type=3;
    k.data.value=value;
    return rememberValue(b,&k,&k);
}
}
}
