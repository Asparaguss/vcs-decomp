namespace clean_vehicle {
extern "C" {
extern short partConditionA,partConditionB;

int enabledPartRule(int rule)
{
    if(rule==2){
        if(partConditionA==2 || partConditionB==2)return 1;
        return 0;
    }
    return 1;
}
}
}
