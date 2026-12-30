#pragma once
typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned int Word;
#include "../session_clock/model_ids.hpp"
using clean_session::ModelIds;
extern "C" {
extern ModelIds* ferrisModels;
extern Byte feature_08baf970,feature_08baf971,feature_08baf972,feature_08baf973;
extern int unlockStage1,unlockStage2,unlockStage3;
extern Byte unlockAllVehicles;
float completionPercent();
int vehicleUnlockTier();
int sessionVehicleAllowed(Word,Byte);
}
