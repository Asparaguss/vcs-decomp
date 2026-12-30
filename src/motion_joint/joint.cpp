namespace clean_cycle_action {
extern "C" {
// Small-data symbols denote the initial character of each label.
extern char labelRoot;
extern char labelPelvis;
extern char labelSpine;
extern char labelSpine1;
extern char labelNeck;
extern char labelHead;
extern char labelJaw;
extern char labelRightClavicle[];
extern char labelRightUpperArm;
extern char labelRightForearm;
extern char labelRightHand;
extern char labelRightFingers;
extern char labelLeftClavicle[];
extern char labelLeftUpperArm;
extern char labelLeftForearm;
extern char labelLeftHand;
extern char labelLeftFingers;
extern char labelLeftThigh;
extern char labelLeftCalf;
extern char labelLeftFoot;
extern char labelRightThigh;
extern char labelRightCalf;
extern char labelRightFoot;

const char* jointLabel(unsigned id){
    switch(id){
    case 6:return &labelJaw;
    case 5:return &labelHead;
    case 4:return &labelNeck;
    case 3:return &labelSpine1;
    case 2:return &labelSpine;
    case 1:return &labelPelvis;
    case 0:return &labelRoot;
    case 21:return labelRightClavicle;
    case 22:return &labelRightUpperArm;
    case 23:return &labelRightForearm;
    case 24:return &labelRightHand;
    case 25:return &labelRightFingers;
    case 31:return labelLeftClavicle;
    case 32:return &labelLeftUpperArm;
    case 33:return &labelLeftForearm;
    case 34:return &labelLeftHand;
    case 35:return &labelLeftFingers;
    case 41:return &labelLeftThigh;
    case 42:return &labelLeftCalf;
    case 43:return &labelLeftFoot;
    case 51:return &labelRightThigh;
    case 52:return &labelRightCalf;
    case 53:return &labelRightFoot;
    }
    return 0;
}
}
}
