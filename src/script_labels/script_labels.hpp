#pragma once
typedef unsigned char Byte;
typedef unsigned int U;
typedef unsigned short Half;
struct ScriptThread {
    U prefix[4],cursor;
    Byte pad[0x206-20];
    Half remaining;
    Byte unused,accepted,reserved[2],inverted;
};
struct ScriptWait {Byte pad[0x200];U resume;Byte reserved[7];Byte flag;};
#include "../script/labels.hpp"
using clean_labels::labels;
using clean_labels::resolveLabel;
extern "C" {
extern U D_08bb3b4c;
extern Byte* scriptBuffer;
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void postLabel_08ab9448(const Half*,int,Half);
void postLabel_08ab8f3c(const Half*,int,Half);
void postLabel_08ab9068(const Half*,int,int,int,Byte);
void postLabel_08ab9160(const Half*,int,Half);
void postLabel_08aba104(const Half*,int,Half,int,int,int,int,int,int);
void postLabel_08ab9c74(const Half*,int,Half,int,int,int,int,int,int);
void postLabel_08ab9de8(const Half*,int,int,int,int,int,int,int,int,Byte);
void postLabel_08ab9f28(const Half*,int,Half,int,int,int,int,int,int);
void postLabel_08ab953c(const Half*,int,Half);
void postLabel_08aba21c(const Half*,int,Half,int,int,int,int,int,int);
}
static inline const char* readLabelKey(ScriptThread* t){
    int offset;
    collectParameters_0886589c(t,&t->cursor,1,&offset);
    if(!offset)return 0;
    return reinterpret_cast<const char*>(U(scriptBuffer)+U(offset));
}
static inline const Half* readLabel(ScriptThread* t){
    LabelService* service=labels();
    return resolveLabel(service,readLabelKey(t));
}
