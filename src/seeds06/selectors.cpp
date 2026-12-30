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
extern Manager selection_08bc9160;
void chooseVariant_088c95d8(Manager*,U*,U*,U,U);
U defaultVariant_088c9640(Manager*,EventObject*,Half);
U defaultVariant_088c971c(Manager*,EventObject*,Half);

U selectVariant_0885025c(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,367,2); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,364,3); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,362,2); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08853fac(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1551,5); break;
        case 140: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1556,2); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08858154(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 139: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2847,4); break;
        case 140: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2843,4); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2840,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08858218(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 139: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2855,4); break;
        case 140: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2851,4); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08858b18(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2964,3); break;
        default: return defaultVariant_088c971c(&selection_08bc9160,item,event);
    }
    return result;
}
}
