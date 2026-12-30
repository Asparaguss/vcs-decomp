#pragma once
typedef unsigned char Byte;
typedef unsigned int U;
typedef unsigned short Half;
struct Message {
    const Half* format;
    int a,b,c,d,e,f;
    const Half* text;
};
struct Pending {
    const Half* text;
    Half style;
    int duration;
    U start;
    int a,b,c,d,e,f;
    const Half* extra;
    Byte marked;
};
typedef char validQueueSize[sizeof(Pending)==48 && sizeof(Message)==32?1:-1];
extern "C" {
extern Message messages[20];
extern Pending printQueue[8],bigQueue[8][4];
extern U D_08bb3b4c;
void expandControls(Half*);
void expandMessage(Half*,const Half*);
void insertNumbers(const Half*,int,int,int,int,int,int,Half*);
void rememberLabel(const Half*,int,int,int,int,int,int,const Half*);
}
static inline void recordFirst(){
    rememberLabel(printQueue[0].text,printQueue[0].a,printQueue[0].b,printQueue[0].c,
        printQueue[0].d,printQueue[0].e,printQueue[0].f,printQueue[0].extra);
}
