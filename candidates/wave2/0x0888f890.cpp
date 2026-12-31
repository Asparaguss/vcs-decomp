extern "C" {
extern void sub_08b65de8();
extern void* sub_08a53098(void*, int);
extern int sub_0888f814(void*, unsigned char);
struct List { char pad[16]; int* begin; int* end; };
extern List* service_0888f890;
#define SERV() (service_0888f890 ? service_0888f890 : (sub_08b65de8(), service_0888f890))
int check_0888f890(void* self)
{
    List* s = service_0888f890;
    asm volatile("" : : "r"(s));
    int i = 0;
    while (i < ((s = SERV(), (s->end - s->begin)) & 0xff)) {
        s = SERV();
        unsigned char b = *reinterpret_cast<unsigned char*>(sub_08a53098(s, i & 0xff));
        if (!sub_0888f814(self, b)) return 0;
        i++;
    }
    return 1;
}
}
