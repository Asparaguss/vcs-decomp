#include "screen_labels.hpp"
extern "C" int writeScreenLabel(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    // The truncation write below changes the resolved text before copying it.
    Half* label=const_cast<Half*>(readLabel(t));
    if(screenLabelCount>=20)return 0;
    screenLabels[screenLabelCount].x=scalar(0);
    screenLabels[screenLabelCount].y=scalar(1);
    screenLabels[screenLabelCount].flags&=~0x20;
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
extern "C" int scaleScreenLabel(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    screenLabels[screenLabelCount].scaleX=scalar(0);
    screenLabels[screenLabelCount].scaleY=scalar(1);
    return 0;
}
extern "C" int colourScreenLabel(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    Colour tmp;
    Colour c;
    c=*radarTint(&tmp,scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],
                        scriptParameters_08bc7408[2],scriptParameters_08bc7408[3]);
    screenLabels[screenLabelCount].colour=c;
    return 0;
}
extern "C" int wrapScreenLabel(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    screenLabels[screenLabelCount].wrap=scalar(0);
    if(screenLabels[screenLabelCount].wrap>480.0f)screenLabels[screenLabelCount].wrap=480.0f;
    return 0;
}
extern "C" int setScreenLabelMode(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        screenLabelMode=2;
        goto done;
    }
    screenLabelMode=1;
done:
    return 0;
}
extern "C" int flagScreenLabel(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        screenLabels[screenLabelCount].flags|=1;
        goto done;
    }
    screenLabels[screenLabelCount].flags&=~1;
done:
    return 0;
}
extern "C" int flagScreenLabelTwo(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        screenLabels[screenLabelCount].flags|=2;
        goto done;
    }
    screenLabels[screenLabelCount].flags&=~2;
done:
    return 0;
}
extern "C" int flagScreenLabelFour(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        screenLabels[screenLabelCount].flags|=4;
        goto done;
    }
    screenLabels[screenLabelCount].flags&=~4;
done:
    return 0;
}
extern "C" int flagScreenLabelSixteen(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        screenLabels[screenLabelCount].flags|=16;
        goto done;
    }
    screenLabels[screenLabelCount].flags&=~16;
done:
    return 0;
}
extern "C" int flagScreenLabelSixtyFour(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        screenLabels[screenLabelCount].flags|=64;
        goto done;
    }
    screenLabels[screenLabelCount].flags&=~64;
done:
    return 0;
}
extern "C" int writeScreenNumber(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    const Half* label=readLabel(t);
    screenLabels[screenLabelCount].x=scalar(0);
    screenLabels[screenLabelCount].y=scalar(1);
    screenLabels[screenLabelCount].flags&=~0x20;
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    // The original checks capacity only after writing position and consuming substitutions.
    if(screenLabelCount>=20)return 0;
    insertNumbers(label,scriptParameters_08bc7408[0],-1,-1,-1,-1,-1,screenLabels[screenLabelCount].text);
    ++screenLabelCount;
    return 0;
}
extern "C" int writeScreenNumbers(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    const Half* label=readLabel(t);
    screenLabels[screenLabelCount].x=scalar(0);
    screenLabels[screenLabelCount].y=scalar(1);
    screenLabels[screenLabelCount].flags&=~0x20;
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    // The original checks capacity only after writing position and consuming substitutions.
    if(screenLabelCount>=20)return 0;
    insertNumbers(label,scriptParameters_08bc7408[0],scriptParameters_08bc7408[1],-1,-1,-1,-1,screenLabels[screenLabelCount].text);
    ++screenLabelCount;
    return 0;
}
