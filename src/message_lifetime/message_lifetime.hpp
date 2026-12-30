#pragma once
#include "../message_queue/message_queue.hpp"
extern "C" {
extern U* service_08bb3438;
extern float bigLabelProgress[8];
extern Byte client_08c72308[];
void createService_08b657e8();
void renderLabelState();
void showBigLabel(U*,Half*,Half);
void showPrint(U*,Half*,Byte);
void clearAllQueues();
void clearMessageHistory();
void resetLabelDisplay(U*);
void resetLabelClient(Byte*);
}
static inline U* display(){
    if(!service_08bb3438)createService_08b657e8();
    return service_08bb3438;
}
