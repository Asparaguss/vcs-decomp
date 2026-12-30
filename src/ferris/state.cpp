#include "ferris.hpp"
namespace clean_ferris {
extern "C" void resetFerrisFlags(){
    if(ferrisState==1)return;
    ferrisState=0;
    ferrisFlag=0;
}
extern "C" void markFerrisFlag(){ferrisFlag=1;}
extern "C" int isFerrisStateThree(){return ferrisState==3;}
extern "C" Cabin* ferrisCabin(int index){return ferrisCabins[index];}
}
