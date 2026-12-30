namespace clean_cycle_action {
extern "C" {

int jointForSlot(int slot){
    int id=-1;
    switch(slot){
    case 1:id=3;break;
    case 2:id=5;break;
    case 3:id=32;break;
    case 4:id=22;break;
    case 5:id=34;break;
    case 6:id=24;break;
    case 7:id=41;break;
    case 8:id=51;break;
    case 9:id=43;break;
    case 10:id=53;break;
    case 12:id=42;break;
    case 11:id=52;break;
    case 13:id=33;break;
    case 14:id=23;break;
    case 15:id=31;break;
    case 16:id=21;break;
    case 17:id=4;break;
    default:break;
    }
    return id;
}
}
}
