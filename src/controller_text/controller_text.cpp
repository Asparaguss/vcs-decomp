#include "controller_text.hpp"
extern "C" NarrowKey narrowControllerLabel(const Half* input){
    char* out;
    const Half* p=input;
    int i=0;
    char missing='#';
    Half ch;
    out=controllerLabelScratch;
    while(p && i<255 && (ch=*p)){
        volatile char* target=out;
        if(ch>=128)*target=missing;
        else *target=ch;
        ++i;
        ++p;
        out=&controllerLabelScratch[i];
    }
    *out=0;
    return controllerLabelScratch;
}
