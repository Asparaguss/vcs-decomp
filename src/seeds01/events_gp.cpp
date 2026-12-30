// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
void chooseVariant_088c95d8(Manager*,U*,U*,U,U);
U defaultVariant_088c9640(Manager*,EventObject*,Half);
extern Manager selection_08bc9160;

U selectVariant_08850180(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,356,3); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,353,3); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,350,3); break;
        case 159: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,359,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}
}
