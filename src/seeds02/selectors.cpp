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

U selectByEvent_08850310(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 118: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,388,2); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,390,3); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,382,3); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,378,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,376,2); break;
        case 145: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,380,2); break;
        case 154: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,393,1); break;
        case 155: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,369,3); break;
        case 156: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,372,4); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,385,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_088515cc(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 109: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,755,2); break;
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,773,6); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,768,2); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,766,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,760,6); break;
        case 155: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,757,3); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,770,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08852de4(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 109: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1163,2); break;
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1182,6); break;
        case 134: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1168,6); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1176,3); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1174,2); break;
        case 155: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1165,3); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1179,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08853b98(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 118: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1459,2); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1461,3); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1453,3); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1449,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1447,2); break;
        case 145: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1451,2); break;
        case 154: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1464,1); break;
        case 156: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1443,4); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1456,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08854044(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 118: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1659,2); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1661,3); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1653,3); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1648,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1646,2); break;
        case 145: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1650,3); break;
        case 154: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1664,1); break;
        case 155: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1643,3); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1656,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08854a1c(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 118: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1839,2); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1841,3); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1836,3); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1832,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1830,2); break;
        case 145: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1834,2); break;
        case 154: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1844,1); break;
        case 155: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1823,3); break;
        case 156: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,1826,4); break;
        default: return defaultVariant_088c971c(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_088564d0(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 118: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2246,3); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2249,3); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2240,3); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2236,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2234,2); break;
        case 145: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2238,2); break;
        case 155: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2227,3); break;
        case 156: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2230,4); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2243,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08857bb8(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2741,3); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2735,3); break;
        case 141: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2731,2); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2729,2); break;
        case 145: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2733,2); break;
        case 154: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2744,1); break;
        case 155: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2722,3); break;
        case 156: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2725,4); break;
        case 158: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,2738,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08859ad4(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3453,13); break;
        case 134: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3388,10); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3408,8); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3416,3); break;
        case 120: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3419,8); break;
        case 127: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3450,3); break;
        case 135: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3388,10); break;
        case 108: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3383,5); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3398,10); break;
        case 116: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3438,12); break;
        case 147: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3435,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08859e54(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3601,13); break;
        case 134: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3546,9); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3565,5); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3570,3); break;
        case 120: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3573,8); break;
        case 135: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3546,9); break;
        case 108: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3541,5); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3555,10); break;
        case 116: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3591,10); break;
        case 147: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3589,2); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}

U selectByEvent_08859ff4(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 115: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3658,9); break;
        case 137: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3620,8); break;
        case 122: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3628,3); break;
        case 120: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3631,8); break;
        case 127: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3655,3); break;
        case 143: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3614,6); break;
        case 116: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3647,8); break;
        case 147: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,3644,3); break;
        default: return defaultVariant_088c9640(&selection_08bc9160,item,event);
    }
    return result;
}
}
