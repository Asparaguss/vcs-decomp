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

U selectVariant_08850650(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,458,2); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,455,3); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,453,2); break;
        case 159: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,460,2); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08855f14(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2146,2); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2143,3); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2140,3); break;
        case 159: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2148,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08856f4c(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2429,2); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2427,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2425,2); break;
        case 159: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2431,1); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_088586fc(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2909,2); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2906,3); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2903,3); break;
        case 159: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2911,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_088599f8(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3221,2); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3219,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3216,3); break;
        case 159: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3223,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08859520(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 111: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3151,2); break;
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3153,5); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3148,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_088595d4(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 111: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3161,2); break;
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3163,5); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3158,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08858b74(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2967,3); break;
        default: return defaultVariant_088c971c(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08858bd0(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2970,3); break;
        default: return defaultVariant_088c971c(&selection_08bc9160,item,event);
    }
    return result;
}

U selectVariant_08858c2c(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2973,5); break;
        default: return defaultVariant_088c971c(&selection_08bc9160,item,event);
    }
    return result;
}
}
