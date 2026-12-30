typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptCounter_08bb3d50;
int handler_888689c(){
    scriptCounter_08bb3d50++;
    return 0;
}
}
