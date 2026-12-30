typedef unsigned U;
extern "C" {
void collectParameters_0886589c(void*,U*,int,int*);
void callback_088a974c(U,U,U,float*,U,U,U,U);
extern int scriptParameters_08bc7408[32];
}
extern "C" int handler_0888350c(U* t){
    collectParameters_0886589c(t,t+4,4,scriptParameters_08bc7408);
    float a=*(float*)&scriptParameters_08bc7408[0];
    float b=*(float*)&scriptParameters_08bc7408[1];
    float c=*(float*)&scriptParameters_08bc7408[2];
    U arg=scriptParameters_08bc7408[3];
    float v[4]; v[0]=a; v[1]=b; v[2]=c;
    callback_088a974c(0,0,arg,v,0,1,1,0);
    return 0;
}
