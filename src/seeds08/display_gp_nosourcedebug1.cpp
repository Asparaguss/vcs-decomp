#include "../clients/services.hpp"
using namespace clean_clients;
extern "C" {
void displayLabel(U*,const unsigned short*,int,int,int);
void opcodeShort_08afb4e8(short);
extern const char codeKey1[8],codeKey7[8];
extern Byte codeApplied;
extern U codeCount;
extern Byte feature_08bad856;

void toggleCode_089895c4(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08bad856=!feature_08bad856;
    codeApplied=enabled;
    codeCount+=1000;
}

void selectCode_0898a4a8(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey7);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    opcodeShort_08afb4e8(4);
    codeApplied=enabled;
    codeCount+=1000;
}
}
