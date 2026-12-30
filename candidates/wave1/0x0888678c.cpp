typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptCounter_08bb3d40;
int handler_888678c(){
    scriptCounter_08bb3d40++;
    return 0;
}
}
