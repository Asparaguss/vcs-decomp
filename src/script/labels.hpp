#ifndef VCS_SCRIPT_LABEL_SERVICE
#define VCS_SCRIPT_LABEL_SERVICE
struct LabelService;
namespace clean_labels {
typedef unsigned U;
typedef unsigned short Half;
extern "C" {
extern LabelService* labelService;
void* reserveObject_08abe278(U);
LabelService* initLabelService(LabelService*);
const Half* resolveLabel(LabelService*,const char*);
}
static inline LabelService* labels(){
    if(!labelService){
        LabelService* result=0;
        LabelService* p=static_cast<LabelService*>(reserveObject_08abe278(0x994));
        if(p){
            initLabelService(p);
            result=p;
        }
        labelService=result;
    }
    return labelService;
}
}
#endif
