struct Node;
extern "C" {
extern Node* gCurrentThread;
extern Node* gThreadList;
extern int gThreadSerial;
void detachThread(Node*,Node**);
void prepareThreadFrame(Node*,int);
void prependThread(Node*,Node**);
}
struct Node {
    char pad0[8];
    int serial;
    char pad1[4];
    void* argument;
    char pad2[500];
    unsigned char started;
};
extern "C" Node* startScriptThread(int argument){
    Node* t=gCurrentThread;
    detachThread(t,&gCurrentThread);
    int serial=gThreadSerial++;
    t->serial=serial;
    prepareThreadFrame(t,serial);
    t->argument=reinterpret_cast<void*>(argument);
    prependThread(t,&gThreadList);
    t->started=1;
    return t;
}
