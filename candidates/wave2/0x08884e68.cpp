typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
struct Node { Node* next; U pad; U flags; U pad2[6]; float value; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(void*,int);
extern int scriptParameters_08bc7408[32];
extern void* objectPool_08badef8;
}
extern "C" int handler_08884e68(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* rec=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    float f=*(float*)&scriptParameters_08bc7408[1];
    U* p=*(U**)((Byte*)rec+80);
    Node* n=**(Node***)((Byte*)p+24);
    while(n){
        Node* c=n;
        Byte b=((c->flags & 0x40000)!=0)&0xff;
        if(b){
            c->flags |= 4;
            c->flags |= 8;
            c->value = f;
        }
        n=n->next;
    }
    return 0;
}
