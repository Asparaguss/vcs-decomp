#include "district_labels.hpp"
extern "C" int scriptPrioritySilentOne(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    postLabel_08ab9de8(label,scriptParameters_08bc7408[1],Half(scriptParameters_08bc7408[2]),scriptParameters_08bc7408[0],-1,-1,-1,-1,-1,0);
    return 0;
}
extern "C" int scriptPrioritySilentTwo(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    postLabel_08ab9de8(label,scriptParameters_08bc7408[2],Half(scriptParameters_08bc7408[3]),scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],-1,-1,-1,-1,0);
    return 0;
}
extern "C" int scriptDisplaySilentOnce(ScriptThread* t){
    const Half* label=readLabel(t);
    displayLabel(display(),label,0,1,0);
    return 0;
}
extern "C" int scriptMarkDisplaySilent(ScriptThread* t){
    writeByte_089baeb0(reinterpret_cast<Byte*>(display()),1);
    const Half* label=readLabel(t);
    displayLabel(display(),label,0,0,0);
    return 0;
}
extern "C" int scriptMarkDisplaySilentOnce(ScriptThread* t){
    writeByte_089baeb0(reinterpret_cast<Byte*>(display()),1);
    const Half* label=readLabel(t);
    displayLabel(display(),label,0,1,0);
    return 0;
}
extern "C" int scriptCopyKey(ScriptThread* t){
    char* dest=const_cast<char*>(readLabelKey(t));
    const char* src=readLabelKey(t);
    copyTextureName(dest,src);
    return 0;
}
extern "C" int scriptLabelLength(ScriptThread* t){
    const Half* label=readLabel(t);
    scriptParameters_08bc7408[0]=0;
    while(*label){
        ++scriptParameters_08bc7408[0];
        ++label;
    }
    writeScriptArguments(t,&t->cursor,1);
    return 0;
}
extern "C" int scriptDistrictLabel(ScriptThread* t){
    const Half* label=readLabel(t);
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        writeWord_089bb290(display(),U(label));
        showDistrict(&district);
        // The helper obtains the receiver before a second lazy service lookup.
        writeWord_089bb280(display(),(display(),1));
    }else{
        writeWord_089bb290(display(),0);
        showDistrict(&district);
        writeWord_089bb288(display(),readWord_089babb4(display()));
        writeWord_089bb280(display(),(display(),3));
    }
    return 0;
}
extern "C" int writeScreenLabelMarked(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    // The truncation write below changes the resolved text before copying it.
    Half* label=const_cast<Half*>(readLabel(t));
    if(screenLabelCount>=20)return 0;
    screenLabels[screenLabelCount].x=scalar(0);
    screenLabels[screenLabelCount].y=scalar(1);
    screenLabels[screenLabelCount].flags|=0x20;
    int length=0;
    Half* p=label;
    while(*p){++length;++p;}

    if(length>=64){
        label[63]=0;
        length=63;
    }
    int i=0;
    for(;i<length;i++)screenLabels[screenLabelCount].text[i]=*label++;
    for(;i<64;i++)screenLabels[screenLabelCount].text[i]=0;
    ++screenLabelCount;
    return 0;
}
extern "C" int setScreenLabelAttribute(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    screenLabels[screenLabelCount].attribute=Byte(scriptParameters_08bc7408[0]);
    return 0;
}
