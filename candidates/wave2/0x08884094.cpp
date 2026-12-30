typedef unsigned U; typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
union Params { U i[32]; float f[32]; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern Params scriptParameters_08bc7408;
float callback_08f3e8(float,float);
extern float data_089cc0c0[8];
void callback_01cd734(void*,float*,float);
void callback_01cc284(void*,float*,float);
}
extern "C" int handler_08884094(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,5,reinterpret_cast<int*>(scriptParameters_08bc7408.i));
    float a=scriptParameters_08bc7408.f[0];
    float b=scriptParameters_08bc7408.f[1];
    float c=scriptParameters_08bc7408.f[2];
    c = (c == -100.0f || c <= -250.0f) ? callback_08f3e8(a,b) : c;
    U flag=scriptParameters_08bc7408.i[4];
    float w=scriptParameters_08bc7408.f[3];
    if(flag){
        float v[4]; v[0]=a;v[1]=b;v[2]=c;
        callback_01cd734(data_089cc0c0,v,w);
    } else {
        float v[4]; v[0]=a;v[1]=b;v[2]=c;
        callback_01cc284(data_089cc0c0,v,w);
    }
    return 0;
}
