typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptCounter_08bb3d48;
int handler_8886874(){
    scriptCounter_08bb3d48++;
    return 0;
}
}
