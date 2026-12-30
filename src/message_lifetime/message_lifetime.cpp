#include "message_lifetime.hpp"
extern "C" void advanceMessages(){
    Half i;
    short j;
    for(i=0;i<8;i++){
        if(bigQueue[i][0].text)if(bigQueue[i][0].start+bigQueue[i][0].duration<D_08bb3b4c){
            bigQueue[i][0].text=0;
            j=0;
            while(j<3 && bigQueue[i][j+1].text){
                bigQueue[i][j]=bigQueue[i][j+1];
                ++j;
            }
            bigQueue[i][j].text=0;
            bigQueue[i][0].start=D_08bb3b4c;
        }
    }
    if(printQueue[0].text)if(printQueue[0].start+printQueue[0].duration<D_08bb3b4c){
        printQueue[0].text=0;
        j=0;
        while(j<7 && printQueue[j+1].text){
            printQueue[j]=printQueue[j+1];
            ++j;
        }
        printQueue[j].text=0;
        printQueue[0].start=D_08bb3b4c;
        if(printQueue[0].text)recordFirst();
    }
}
extern "C" void displayMessages(){
    Half text[256];
    renderLabelState();
    Half i;
    for(i=0;i<8;i++){
        insertNumbers(bigQueue[i][0].text,bigQueue[i][0].a,bigQueue[i][0].b,bigQueue[i][0].c,
                      bigQueue[i][0].d,bigQueue[i][0].e,bigQueue[i][0].f,text);
        expandMessage(text,bigQueue[i][0].extra);
        expandControls(text);
        showBigLabel(display(),text,i);
    }
    insertNumbers(printQueue[0].text,printQueue[0].a,printQueue[0].b,printQueue[0].c,
                  printQueue[0].d,printQueue[0].e,printQueue[0].f,text);
    expandMessage(text,printQueue[0].extra);
    expandControls(text);
    showPrint(display(),text,printQueue[0].marked);
}
// The original compares through the first shared terminator of nonempty text.
extern "C" void removePrint(const Half* text){
    int again;
    do{
        again=false;
        short j;
        bool found=false;
        short i=0;
        while(i<8 && printQueue[i].text && !found){
            const Half* q=printQueue[i].text;
            const Half* p=text;
            while(*q==*p && !found){
                ++p;
                ++q;
                if(!*p && !*q){found=true;again=true;}
            }
            if(!found)++i;
        }
        if(found){
            if(i==0){
                printQueue[0].text=0;
                j=0;
                while(j<7 && printQueue[j+1].text){
                    printQueue[j]=printQueue[j+1];
                    ++j;
                }
                printQueue[j].text=0;
                printQueue[0].start=D_08bb3b4c;
                if(printQueue[0].text)recordFirst();
            }else{
                printQueue[i].text=0;
                j=i;
                while(j<7 && printQueue[j+1].text){
                    printQueue[j]=printQueue[j+1];
                    ++j;
                }
                printQueue[j].text=0;
            }
        }
    }while(again);
}
// The first matching bank wins, even when the caller supplied a different bank's text.
extern "C" void removeBig(const Half* text){
    short k;
    bool found=false;
    short i=0;
    short j=0;
    while(i<8 && j<4 && !found){
        if(bigQueue[i][j].text){
            const Half* q=bigQueue[i][j].text;
            const Half* p=text;
            while(*q==*p && !found){
                ++p;
                ++q;
                if(!*p && !*q)found=true;
            }
        }
        if(!found){
            ++j;
            if(j==4){j=0;++i;}
        }
    }
    if(found){
        if(j==0){
            bigQueue[i][0].text=0;
            bigLabelProgress[i]=0.0f;
            showBigLabel(display(),0,i);
            k=0;
            while(k<3 && bigQueue[i][k+1].text){
                bigQueue[i][k]=bigQueue[i][k+1];
                ++k;
            }
            bigQueue[i][k].text=0;
            bigQueue[i][0].start=D_08bb3b4c;
        }else{
            bigQueue[i][j].text=0;
            k=j;
            while(k<3 && bigQueue[i][k+1].text){
                bigQueue[i][k]=bigQueue[i][k+1];
                ++k;
            }
            bigQueue[i][k].text=0;
        }
    }
}
extern "C" void dismissBig(int i){
    if(bigQueue[i][0].text)removeBig(bigQueue[i][0].text);
    showBigLabel(display(),0,i);
    bigLabelProgress[i]=0.0f;
}
extern "C" void resetMessageQueue(){
    clearAllQueues();
    clearMessageHistory();
    resetLabelDisplay(display());
    resetLabelClient(client_08c72308);
}
extern "C" void showMarkedMessage(){
    Half text[256];
    if(printQueue[0].marked){
        renderLabelState();
        insertNumbers(printQueue[0].text,printQueue[0].a,printQueue[0].b,printQueue[0].c,
                      printQueue[0].d,printQueue[0].e,printQueue[0].f,text);
        expandMessage(text,printQueue[0].extra);
        expandControls(text);
        showPrint(display(),text,printQueue[0].marked);
    }
}
