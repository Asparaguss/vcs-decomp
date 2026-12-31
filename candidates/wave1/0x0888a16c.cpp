extern "C" {
extern int sub_0882a7bb4();
extern void sub_08836f424(void* object, int mode);
extern void* D_0888c0c0;
extern void* D_0888c0d4;
void notify_0888a16c()
{
    if(!sub_0882a7bb4()) return;
    sub_08836f424(D_0888c0c0,1);
    sub_08836f424(D_0888c0d4,2);
}
}
