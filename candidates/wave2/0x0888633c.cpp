typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
struct Handle;
struct Node {
    U pad[820];
    U value;
};
struct Holder {
    Node* node;
};
extern "C" {
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*, U*, int, int*);
Handle* resolveHandle_08b65c68(ObjectPool*, int);
Holder* access_089474c4(Handle*);
void writeScriptArguments_08862890(ScriptThread*, U*, short);
int fn_0888633c(ScriptThread* t) {
    collectParameters_0886589c(t, &t->cursor, 1, scriptParameters_08bc7408);
    Handle* handle = resolveHandle_08b65c68(objectPool_08badef8, scriptParameters_08bc7408[0]);
    Holder* holder = access_089474c4(handle);
    scriptParameters_08bc7408[0] = holder->node->value;
    holder->node->value = 0;
    writeScriptArguments_08862890(t, &t->cursor, 1);
    return 0;
}
}
