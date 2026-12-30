#include "display_users.hpp"
extern "C" int scriptBigTwo(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    postLabel_08aba104(label,scriptParameters_08bc7408[2],U(scriptParameters_08bc7408[3])-1u,
         scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],-1,-1,-1,-1);
    return 0;
}
extern "C" int scriptBigThree(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,5,scriptParameters_08bc7408);
    postLabel_08aba104(label,scriptParameters_08bc7408[3],U(scriptParameters_08bc7408[4])-1u,
         scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],scriptParameters_08bc7408[2],-1,-1,-1);
    return 0;
}
extern "C" int scriptPrintPair(ScriptThread* t){
    const Half* label=readLabel(t);
    const Half* extra=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    postLabelPair(label,scriptParameters_08bc7408[0],Half(scriptParameters_08bc7408[1]),extra);
    return 0;
}
extern "C" int scriptRemovePrint(ScriptThread* t){
    removePrint(readLabel(t));
    return 0;
}
extern "C" int scriptRemoveBig(ScriptThread* t){
    removeBig(readLabel(t));
    return 0;
}
extern "C" int scriptDisplay(ScriptThread* t){
    const Half* label=readLabel(t);
    displayLabel(display(),label,0,0,1);
    return 0;
}
extern "C" int scriptHideDisplay(ScriptThread*){
    writeWord_089bb200(display(),0);
    displayLabel(display(),0,0,0,1);
    return 0;
}
extern "C" int scriptClearPrints(ScriptThread*){
    clearPrintQueue();
    clearDisplay(display());
    return 0;
}
extern "C" int scriptDisplayOnce(ScriptThread* t){
    const Half* label=readLabel(t);
    displayLabel(display(),label,0,1,1);
    if(U(label)!=readWord_089baa78(display())){
        writeWord_089bb200(display(),U(label));
        notifyLabelChanged(&service_08bb3bb8,180,0);
    }
    return 0;
}
extern "C" int scriptClearBig(ScriptThread*){
    clearBigQueue();
    clearBigDisplay(display(),2,2);
    activeBigLabelSetting=bigLabelSetting;
    return 0;
}
extern "C" int scriptMarkDisplay(ScriptThread* t){
    writeByte_089baeb0(reinterpret_cast<Byte*>(display()),1);
    const Half* label=readLabel(t);
    displayLabel(display(),label,0,0,1);
    return 0;
}
extern "C" int scriptMarkDisplayOnce(ScriptThread* t){
    writeByte_089baeb0(reinterpret_cast<Byte*>(display()),1);
    const Half* label=readLabel(t);
    displayLabel(display(),label,0,1,1);
    return 0;
}
extern "C" int scriptPrintIfEnabled(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    if(readByte_089c6d68(settings()))
        postLabel_08ab9068(label,scriptParameters_08bc7408[0],Half(scriptParameters_08bc7408[1]),0,1);
    else rememberLabel(label,-1,-1,-1,-1,-1,-1,0);
    return 0;
}
extern "C" int scriptPrintMarkedIfEnabled(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    if(readByte_089c6d68(settings()))
        postLabel_08ab9068(label,scriptParameters_08bc7408[0],Half(scriptParameters_08bc7408[1]),1,1);
    else rememberLabel(label,-1,-1,-1,-1,-1,-1,0);
    return 0;
}
extern "C" int scriptPrintSilent(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    postLabel_08ab9068(label,scriptParameters_08bc7408[0],Half(scriptParameters_08bc7408[1]),0,0);
    return 0;
}
