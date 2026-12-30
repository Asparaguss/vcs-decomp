#pragma once
#include "../script_labels/script_labels.hpp"
extern "C" {
extern U* service_08bb3438;
extern Byte* service_08bb3454;
extern Byte service_08bb3bb8;
extern U bigLabelSetting,activeBigLabelSetting;
void createService_08b657e8();
void createService_08b65e44();
void postLabelPair(const Half*,int,int,const Half*);
void removePrint(const Half*);
void removeBig(const Half*);
void clearPrintQueue();
void clearBigQueue();
void clearDisplay(U*);
void clearBigDisplay(U*,int,int);
void displayLabel(U*,const Half*,int,int,int);
void writeByte_089baeb0(Byte*,U);
void writeWord_089bb200(U*,U);
U readWord_089baa78(const U*);
Byte readByte_089c6d68(const Byte*);
void notifyLabelChanged(Byte*,int,U);
void rememberLabel(const Half*,int,int,int,int,int,int,const Half*);
}
static inline U* display(){
    if(!service_08bb3438)createService_08b657e8();
    return service_08bb3438;
}
static inline Byte* settings(){
    if(!service_08bb3454)createService_08b65e44();
    return service_08bb3454;
}
