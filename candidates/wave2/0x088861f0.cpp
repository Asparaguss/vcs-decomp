typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
struct Handle;
struct Record {
    U pad[69];
    int i276;
    float f280;
    int i284;
    float f288;
    int i292;
    float f296;
};
extern "C" {
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*, U*, int, int*);
Handle* resolveHandle_08b65c68(ObjectPool*, int);
Record* access_089474c4(Handle*);
void writeScriptArguments_08862890(ScriptThread*, U*, short);
int fn_088861f0(ScriptThread* t) {
    collectParameters_0886589c(t, &t->cursor, 1, scriptParameters_08bc7408);
    Handle* handle = resolveHandle_08b65c68(objectPool_08badef8, scriptParameters_08bc7408[0]);
    Record* r = access_089474c4(handle);
    scriptParameters_08bc7408[0] = r->i276;
    scriptParameters_08bc7408[1] = reinterpret_cast<int&>(r->f280);
    scriptParameters_08bc7408[2] = r->i284;
    scriptParameters_08bc7408[3] = reinterpret_cast<int&>(r->f288);
    scriptParameters_08bc7408[4] = r->i292;
    scriptParameters_08bc7408[5] = reinterpret_cast<int&>(r->f296);
    writeScriptArguments_08862890(t, &t->cursor, 6);
    r->i276 = 0;
    r->f280 = 0.0f;
    r->i284 = 0;
    r->f288 = 0.0f;
    r->i292 = 0;
    r->f296 = 0.0f;
    return 0;
}
}
