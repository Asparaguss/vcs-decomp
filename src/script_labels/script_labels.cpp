#include "script_labels.hpp"
extern "C" int scriptBig(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    postLabel_08ab9448(label,scriptParameters_08bc7408[0],U(scriptParameters_08bc7408[1])-1u);
    return 0;
}
extern "C" int scriptPrint(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    postLabel_08ab8f3c(label,scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}
extern "C" int scriptPriority(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    postLabel_08ab9068(label,scriptParameters_08bc7408[0],Half(scriptParameters_08bc7408[1]),0,1);
    return 0;
}
extern "C" int scriptSoon(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    postLabel_08ab9160(label,scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}
extern "C" int scriptBigNumber(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    postLabel_08aba104(label,scriptParameters_08bc7408[1],U(scriptParameters_08bc7408[2])-1u,scriptParameters_08bc7408[0],-1,-1,-1,-1,-1);
    return 0;
}
extern "C" int scriptPrintOne(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    postLabel_08ab9c74(label,scriptParameters_08bc7408[1],scriptParameters_08bc7408[2],scriptParameters_08bc7408[0],-1,-1,-1,-1,-1);
    return 0;
}
extern "C" int scriptPriorityOne(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    postLabel_08ab9de8(label,scriptParameters_08bc7408[1],Half(scriptParameters_08bc7408[2]),scriptParameters_08bc7408[0],-1,-1,-1,-1,-1,1);
    return 0;
}
extern "C" int scriptSoonOne(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    postLabel_08ab9f28(label,scriptParameters_08bc7408[1],scriptParameters_08bc7408[2],scriptParameters_08bc7408[0],-1,-1,-1,-1,-1);
    return 0;
}
extern "C" int scriptQueueBig(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    postLabel_08ab953c(label,scriptParameters_08bc7408[0],U(scriptParameters_08bc7408[1])-1u);
    return 0;
}
extern "C" int scriptQueueBigOne(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    postLabel_08aba21c(label,scriptParameters_08bc7408[1],U(scriptParameters_08bc7408[2])-1u,scriptParameters_08bc7408[0],-1,-1,-1,-1,-1);
    return 0;
}
extern "C" int scriptWait(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    reinterpret_cast<ScriptWait*>(t)->resume=D_08bb3b4c+scriptParameters_08bc7408[0];
    if(scriptParameters_08bc7408[1])reinterpret_cast<ScriptWait*>(t)->flag=1;
    return 1;
}
extern "C" int scriptPrintTwo(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    postLabel_08ab9c74(label,scriptParameters_08bc7408[2],scriptParameters_08bc7408[3],scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],-1,-1,-1,-1);
    return 0;
}
extern "C" int scriptPriorityTwo(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    postLabel_08ab9de8(label,scriptParameters_08bc7408[2],Half(scriptParameters_08bc7408[3]),scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],-1,-1,-1,-1,1);
    return 0;
}
extern "C" int scriptSoonTwo(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    postLabel_08ab9f28(label,scriptParameters_08bc7408[2],scriptParameters_08bc7408[3],scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],-1,-1,-1,-1);
    return 0;
}
extern "C" int scriptPrintThree(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,5,scriptParameters_08bc7408);
    postLabel_08ab9c74(label,scriptParameters_08bc7408[3],scriptParameters_08bc7408[4],scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],scriptParameters_08bc7408[2],-1,-1,-1);
    return 0;
}
extern "C" int scriptPriorityThree(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,5,scriptParameters_08bc7408);
    postLabel_08ab9de8(label,scriptParameters_08bc7408[3],Half(scriptParameters_08bc7408[4]),scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],scriptParameters_08bc7408[2],-1,-1,-1,1);
    return 0;
}
extern "C" int scriptPrintFour(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,6,scriptParameters_08bc7408);
    postLabel_08ab9c74(label,scriptParameters_08bc7408[4],scriptParameters_08bc7408[5],scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],scriptParameters_08bc7408[2],scriptParameters_08bc7408[3],-1,-1);
    return 0;
}
extern "C" int scriptPrintSix(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,8,scriptParameters_08bc7408);
    postLabel_08ab9c74(label,scriptParameters_08bc7408[6],scriptParameters_08bc7408[7],scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],scriptParameters_08bc7408[2],scriptParameters_08bc7408[3],scriptParameters_08bc7408[4],scriptParameters_08bc7408[5]);
    return 0;
}
