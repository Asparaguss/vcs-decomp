#include "../grid_checks/grid_checks.hpp"
struct ObjectPool;
extern "C" {
extern ObjectPool* objectPool_08badefc;
U* resolveHandle_08b65cc4(ObjectPool*,int);
extern Byte records_08c645b0[];
extern U recordMask6,recordMask7,recordMask8,recordMask20;
extern int selectedRecord;
int recordContainsObject(Byte*,U*,float);
int recordState5(short);
int recordMaskSet(short,U);
bool recordState1or4(short);
int recordState0(short);
int takeRecordFlag(short);
int recordContainsVehicle(short,U*);
int recordIsSelected(int);

// Collection supplies a signed short record index, except for the full selection ID.
int testAndClearRecordFlag(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    int ok=0;
    if(takeRecordFlag(short(scriptParameters_08bc7408[0])))ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int testRecordState1or4(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    int ok=0;
    if(recordState1or4(short(scriptParameters_08bc7408[0])))ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int testRecordState0(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    int ok=0;
    if(recordState0(short(scriptParameters_08bc7408[0])))ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int testRecordMask(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    int ok=0;
    if(recordMaskSet(short(scriptParameters_08bc7408[0]),U(scriptParameters_08bc7408[1])-1))ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int testRecordVehicle(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* vehicle=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    int ok=0;
    if(recordContainsVehicle(short(scriptParameters_08bc7408[0]),vehicle))ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int testRecordSelection(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    int ok=0;
    if(recordIsSelected(scriptParameters_08bc7408[0]))ok=1;
    combineTest(t,ok!=0);
    return 0;
}

// visitRecords_0896f3e4 walks 32 records of 176 bytes each.
int readRecordA9(short index)
{
    return records_08c645b0[index*176+0xa9];
}
int recordState5(short index)
{
    return records_08c645b0[index*176+0x3e]==5;
}
// Script bit numbers are 1 through 32. The internal bit is 0 through 31.
int recordMaskSet(short index,U bit)
{
    int result=0;
    switch(records_08c645b0[index*176+0x3d]){
    case 6: if(recordMask6&(1u<<bit))result=1; break;
    case 7: if(recordMask7&(1u<<bit))result=1; break;
    case 8: if(recordMask8&(1u<<bit))result=1; break;
    case 20: if(recordMask20&(1u<<bit))result=1; break;
    default: break;
    }
    return result;
}
bool recordState1or4(short index)
{
    int state=records_08c645b0[index*176+0x3e];
    if(state==1 || state==4)return true;
    return false;
}
int recordState0(short index)
{
    if(!records_08c645b0[index*176+0x3e])return 1;
    return 0;
}
int takeRecordFlag(short index)
{
    Byte result=records_08c645b0[index*176+0x41];
    records_08c645b0[index*176+0x41]=0;
    return result;
}
int recordContainsVehicle(short index,U* vehicle)
{
    return recordContainsObject(&records_08c645b0[index*176],vehicle,0.0f);
}
int recordIsSelected(int id)
{
    if(id==selectedRecord)return 1;
    return 0;
}
}
