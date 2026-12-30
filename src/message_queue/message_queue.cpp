#include "message_queue.hpp"
extern "C" Half wideLength(const Half* p){
    Half n=0;
    while(*p){++p;++n;}
    return n;
}
extern "C" void copyMessageLabel(Half* dst,const Half* p,Half capacity){
    Half i=0;
    if(!p){
        while(i<capacity-1){dst[i]=0;++i;}
    }else{
        while(i<capacity-1 && p[i]){dst[i]=p[i];++i;}
    }
    dst[i]=0;
}
extern "C" bool matchLabel(const Half* a,const Half* b,Half limit){
    Half i=0;
    int m=wideLength(a),n=wideLength(b);
    if(m!=n && (m<limit || n<limit))return false;
    while(a[i] && i<limit){
        if(a[i]!=b[i])return false;
        ++i;
    }
    return true;
}
extern "C" void clearAllQueues(){
    short i;
    for(i=0;i<8;i++){
        for(short j=0;j<4;j++){
            bigQueue[i][j].text=0;
            bigQueue[i][j].extra=0;
        }
    }
    for(i=0;i<8;i++){
        printQueue[i].text=0;
        printQueue[i].extra=0;
    }
}
extern "C" void clearPrintQueue(){
    for(short i=0;i<8;i++){
        printQueue[i].text=0;
        printQueue[i].extra=0;
    }
}
extern "C" void clearBigQueue(){
    for(short i=0;i<8;i++){
        for(short j=0;j<4;j++){
            bigQueue[i][j].text=0;
            bigQueue[i][j].extra=0;
        }
    }
}
extern "C" void clearMessageHistory(){
    for(short i=0;i<20;i++){
        messages[i].format=0;
        messages[i].text=0;
    }
}
extern "C" void postLabelPair(const Half* text,int duration,int style,const Half* extra){
    Half tmp[512];
    copyMessageLabel(tmp,text,256);
    expandMessage(tmp,extra);
    expandControls(tmp);
    wideLength(tmp);
    printQueue[0].text=text;
    printQueue[0].style=style;
    printQueue[0].duration=duration;
    printQueue[0].start=D_08bb3b4c;
    printQueue[0].a=-1;
    printQueue[0].b=-1;
    printQueue[0].c=-1;
    printQueue[0].d=-1;
    printQueue[0].e=-1;
    printQueue[0].f=-1;
    printQueue[0].extra=extra;
    recordFirst();
}
extern "C" void postLabel_08ab8f3c(const Half* text,int duration,Half style){
    Half tmp[512];
    copyMessageLabel(tmp,text,256);
    expandControls(tmp);
    wideLength(tmp);
    short i=0;
    while(i<8 && printQueue[i].text)++i;
    if(i<8){
        printQueue[i].text=text;
        printQueue[i].style=style;
        printQueue[i].duration=duration;
        printQueue[i].start=D_08bb3b4c;
        printQueue[i].a=-1;
        printQueue[i].b=-1;
        printQueue[i].c=-1;
        printQueue[i].d=-1;
        printQueue[i].e=-1;
        printQueue[i].f=-1;
        printQueue[i].extra=0;
        if(i==0)recordFirst();
    }
}
extern "C" void postLabel_08ab9068(const Half* text,int duration,int style,int marked,Byte save){
    Half tmp[512];
    copyMessageLabel(tmp,text,256);
    expandControls(tmp);
    wideLength(tmp);
    printQueue[0].text=text;
    printQueue[0].style=style;
    printQueue[0].duration=duration;
    printQueue[0].start=D_08bb3b4c;
    printQueue[0].a=-1;
    printQueue[0].b=-1;
    printQueue[0].c=-1;
    printQueue[0].d=-1;
    printQueue[0].e=-1;
    printQueue[0].f=-1;
    printQueue[0].extra=0;
    printQueue[0].marked=marked;
    if(save)recordFirst();
}
extern "C" void postLabel_08ab9160(const Half* text,int duration,Half style){
    Half tmp[512];
    copyMessageLabel(tmp,text,256);
    expandControls(tmp);
    wideLength(tmp);
    if(printQueue[0].text){
        for(short i=7;i>=2;--i)printQueue[i]=printQueue[i-1];
        printQueue[1].text=text;
        printQueue[1].style=style;
        printQueue[1].duration=duration;
        printQueue[1].start=D_08bb3b4c;
        printQueue[1].a=-1;
        printQueue[1].b=-1;
        printQueue[1].c=-1;
        printQueue[1].d=-1;
        printQueue[1].e=-1;
        printQueue[1].f=-1;
        printQueue[1].extra=0;
    }else{
        printQueue[0].text=text;
        printQueue[0].style=style;
        printQueue[0].duration=duration;
        printQueue[0].start=D_08bb3b4c;
        printQueue[0].a=-1;
        printQueue[0].b=-1;
        printQueue[0].c=-1;
        printQueue[0].d=-1;
        printQueue[0].e=-1;
        printQueue[0].f=-1;
        printQueue[0].extra=0;
        recordFirst();
    }
}
extern "C" void postLabel_08ab9448(const Half* text,int duration,Half style){
    Half tmp[512];
    copyMessageLabel(tmp,text,256);
    expandControls(tmp);
    wideLength(tmp);
    if(style==1 || style==0 || style==6)duration=4900;
    bigQueue[style][0].text=text;
    bigQueue[style][0].style=0;
    bigQueue[style][0].duration=duration;
    bigQueue[style][0].start=D_08bb3b4c;
    bigQueue[style][0].a=-1;
    bigQueue[style][0].b=-1;
    bigQueue[style][0].c=-1;
    bigQueue[style][0].d=-1;
    bigQueue[style][0].e=-1;
    bigQueue[style][0].f=-1;
    bigQueue[style][0].extra=0;
    if(style==7)rememberLabel(text,-1,-1,-1,-1,-1,-1,0);
}
extern "C" void postLabel_08ab953c(const Half* text,int duration,Half style){
    Half tmp[512];
    copyMessageLabel(tmp,text,256);
    expandControls(tmp);
    wideLength(tmp);
    if(style==1 || style==0 || style==6)duration=4900;
    short i=0;
    while(i<4 && bigQueue[style][i].text)++i;
    if(i<4){
        bigQueue[style][i].text=text;
        bigQueue[style][i].style=0;
        bigQueue[style][i].duration=duration;
        bigQueue[style][i].start=D_08bb3b4c;
        bigQueue[style][i].a=-1;
        bigQueue[style][i].b=-1;
        bigQueue[style][i].c=-1;
        bigQueue[style][i].d=-1;
        bigQueue[style][i].e=-1;
        bigQueue[style][i].f=-1;
        bigQueue[style][i].extra=0;
        if(style==7)rememberLabel(text,-1,-1,-1,-1,-1,-1,0);
    }
}
extern "C" void postLabel_08ab9c74(const Half* text,int duration,Half style,int a,int b,int c,int d,int e,int f){
    Half tmp[512];
    insertNumbers(text,a,b,c,d,e,f,tmp);
    expandControls(tmp);
    wideLength(tmp);
    short i=0;
    while(i<8 && printQueue[i].text)++i;
    if(i<8){
        printQueue[i].text=text;
        printQueue[i].style=style;
        printQueue[i].duration=duration;
        printQueue[i].start=D_08bb3b4c;
        printQueue[i].a=a;
        printQueue[i].b=b;
        printQueue[i].c=c;
        printQueue[i].d=d;
        printQueue[i].e=e;
        printQueue[i].f=f;
        printQueue[i].extra=0;
        if(i==0)recordFirst();
    }
}
extern "C" void postLabel_08ab9de8(const Half* text,int duration,int style,int a,int b,int c,int d,int e,int f,Byte save){
    Half tmp[512];
    insertNumbers(text,a,b,c,d,e,f,tmp);
    expandControls(tmp);
    wideLength(tmp);
    printQueue[0].text=text;
    printQueue[0].style=style;
    printQueue[0].duration=duration;
    printQueue[0].start=D_08bb3b4c;
    printQueue[0].a=a;
    printQueue[0].b=b;
    printQueue[0].c=c;
    printQueue[0].d=d;
    printQueue[0].e=e;
    printQueue[0].f=f;
    printQueue[0].extra=0;
    if(save)recordFirst();
}
extern "C" void postLabel_08ab9f28(const Half* text,int duration,Half style,int a,int b,int c,int d,int e,int f){
    Half tmp[512];
    insertNumbers(text,a,b,c,d,e,f,tmp);
    expandControls(tmp);
    wideLength(tmp);
    if(printQueue[0].text){
        for(short i=7;i>=2;--i)printQueue[i]=printQueue[i-1];
        printQueue[1].text=text;
        printQueue[1].style=style;
        printQueue[1].duration=duration;
        printQueue[1].start=D_08bb3b4c;
        printQueue[1].a=a;
        printQueue[1].b=b;
        printQueue[1].c=c;
        printQueue[1].d=d;
        printQueue[1].e=e;
        printQueue[1].f=f;
        printQueue[1].extra=0;
    }else{
        printQueue[0].text=text;
        printQueue[0].style=style;
        printQueue[0].duration=duration;
        printQueue[0].start=D_08bb3b4c;
        printQueue[0].a=a;
        printQueue[0].b=b;
        printQueue[0].c=c;
        printQueue[0].d=d;
        printQueue[0].e=e;
        printQueue[0].f=f;
        printQueue[0].extra=0;
        rememberLabel(text,a,b,c,d,e,f,0);
    }
}
extern "C" void postLabel_08aba104(const Half* text,int duration,Half style,int a,int b,int c,int d,int e,int f){
    Half tmp[512];
    insertNumbers(text,a,b,c,d,e,f,tmp);
    expandControls(tmp);
    wideLength(tmp);
    if(style==1 || style==0 || style==6)duration=4900;
    bigQueue[style][0].text=text;
    bigQueue[style][0].style=0;
    bigQueue[style][0].duration=duration;
    bigQueue[style][0].start=D_08bb3b4c;
    bigQueue[style][0].a=a;
    bigQueue[style][0].b=b;
    bigQueue[style][0].c=c;
    bigQueue[style][0].d=d;
    bigQueue[style][0].e=e;
    bigQueue[style][0].f=f;
    bigQueue[style][0].extra=0;
}
extern "C" void postLabel_08aba21c(const Half* text,int duration,Half style,int a,int b,int c,int d,int e,int f){
    Half tmp[512];
    insertNumbers(text,a,b,c,d,e,f,tmp);
    expandControls(tmp);
    wideLength(tmp);
    if(style==1 || style==0 || style==6)duration=4900;
    short i=0;
    while(i<4 && bigQueue[style][i].text)++i;
    if(i<4){
        bigQueue[style][i].text=text;
        bigQueue[style][i].style=0;
        bigQueue[style][i].duration=duration;
        bigQueue[style][i].start=D_08bb3b4c;
        bigQueue[style][i].a=a;
        bigQueue[style][i].b=b;
        bigQueue[style][i].c=c;
        bigQueue[style][i].d=d;
        bigQueue[style][i].e=e;
        bigQueue[style][i].f=f;
        bigQueue[style][i].extra=0;
    }
}
extern "C" void rememberLabel(const Half* format,int a,int b,int c,int d,int e,int f,const Half* text){
    Half i=0;
    // The native test reads the next format pointer before checking the logical limit.
    while(messages[i].format && i<20){
        if(messages[i].format==format && messages[i].text==text){
            if(i){
                for(int j=i-1;j>=0 && j<21 && messages[j].format;--j){
                    messages[j+1].format=messages[j].format;
                    messages[j+1].a=messages[j].a;
                    messages[j+1].b=messages[j].b;
                    messages[j+1].c=messages[j].c;
                    messages[j+1].d=messages[j].d;
                    messages[j+1].e=messages[j].e;
                    messages[j+1].f=messages[j].f;
                    messages[j+1].text=messages[j].text;
                }
            }
            messages[0].format=format;
            messages[0].a=a;
            messages[0].b=b;
            messages[0].c=c;
            messages[0].d=d;
            messages[0].e=e;
            messages[0].f=f;
            messages[0].text=text;
            return;
        }
        ++i;
    }
    if(i){
        short j=i-1;
        if(i==20)--j;
        for(;j>=0;--j)messages[j+1]=messages[j];
    }
    messages[0].format=format;
    messages[0].a=a;
    messages[0].b=b;
    messages[0].c=c;
    messages[0].d=d;
    messages[0].e=e;
    messages[0].f=f;
    messages[0].text=text;
}
