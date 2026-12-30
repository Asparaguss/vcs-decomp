#include "session_unlock.hpp"
extern "C" int vehicleUnlockTier(){
    int tier=0;
    int stage1=unlockStage1;
    if(stage1|feature_08baf970)tier=1;
    int stage2=unlockStage2;
    if(stage2|feature_08baf971)tier=2;
    int stage3=unlockStage3;
    if(stage3|feature_08baf972)tier=3;
    if(completionPercent()>=100.f||feature_08baf973||unlockAllVehicles)tier=4;
    return tier;
}
extern "C" int sessionVehicleAllowed(Word model,Byte extended){
    if(model<170)return 0;
    if(model>ferrisModels->lastVehicle)return 0;
    if(extended){
        switch(model){
        case 207:case 226:
            if(vehicleUnlockTier()>=0)return 1;
            break;
        case 174:case 183:case 193:case 227:
            if(vehicleUnlockTier()>=1)return 1;
            break;
        case 184:case 234:
            if(vehicleUnlockTier()>=3)return 1;
            break;
        default:break;
        }
    }
    switch(model){
    case 175:case 182:case 200:case 202:case 205:case 206:case 210:
    case 212:case 232:case 239:case 252:case 254:case 273:
        if(vehicleUnlockTier()>=0)return 1;
        break;
    case 176:case 180:case 186:case 190:case 209:case 224:case 229:
    case 230:case 235:case 256:case 259:case 265:case 267:
        if(vehicleUnlockTier()>=1)return 1;
        break;
    case 171:case 191:case 195:case 204:case 231:case 269:case 270:case 274:case 276:
        if(vehicleUnlockTier()>=2)return 1;
        break;
    case 187:case 196:case 245:case 253:case 255:case 266:case 271:
        if(vehicleUnlockTier()>=3)return 1;
        break;
    case 177:case 192:case 197:case 199:case 201:case 211:
    case 223:case 236:case 238:case 243:case 272:
        if(vehicleUnlockTier()>=4)return 1;
        break;
    }
    return 0;
}
