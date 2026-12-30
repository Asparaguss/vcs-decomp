#include "../clients/services.hpp"
using namespace clean_clients;
extern "C" {
void displayLabel(U*,const unsigned short*,int,int,int);
void opcodeShort_08afb4e8(short);
extern const char codeKey1[8],codeKey7[8];
extern Byte codeApplied;
extern U codeCount;
extern Byte feature_08baef2c;
extern Byte feature_08baf970;
extern Byte feature_08baf971;
extern Byte feature_08baf972;
extern Byte feature_08baf973;
extern Byte feature_08bb2452;
extern Byte feature_08bb2db4;

void toggleCode_08989e38(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08baef2c=!feature_08baef2c;
    codeApplied=enabled;
    codeCount+=1000;
}

void toggleCode_0898a778(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08bb2db4=!feature_08bb2db4;
    codeApplied=enabled;
    codeCount+=1000;
}

void toggleCode_0898a830(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08bb2452=!feature_08bb2452;
    codeApplied=enabled;
    codeCount+=1000;
}

void toggleCode_0898a8e8(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08baf970=!feature_08baf970;
    codeApplied=enabled;
    codeCount+=1000;
}

void toggleCode_0898a9a0(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08baf971=!feature_08baf971;
    codeApplied=enabled;
    codeCount+=1000;
}

void toggleCode_0898aa58(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08baf972=!feature_08baf972;
    codeApplied=enabled;
    codeCount+=1000;
}

void toggleCode_0898ab10(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey1);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    feature_08baf973=!feature_08baf973;
    codeApplied=enabled;
    codeCount+=1000;
}

void selectCode_0898a55c(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey7);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    opcodeShort_08afb4e8(1);
    codeApplied=enabled;
    codeCount+=1000;
}

void selectCode_0898a610(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey7);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    opcodeShort_08afb4e8(2);
    codeApplied=enabled;
    codeCount+=1000;
}

void selectCode_0898a6c4(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),codeKey7);
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    opcodeShort_08afb4e8(3);
    codeApplied=enabled;
    codeCount+=1000;
}
}
