typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void callback_0894004c(float*);
extern float scriptParameters_08bc7408[32];
}
extern "C" int setVec3_08883d30(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,3,reinterpret_cast<int*>(scriptParameters_08bc7408));
    float a=scriptParameters_08bc7408[0];
    float b=scriptParameters_08bc7408[1];
    float c=scriptParameters_08bc7408[2];
    float v[4]; v[0]=a; v[1]=b; v[2]=c;
    callback_0894004c(v);
    return 0;
}
