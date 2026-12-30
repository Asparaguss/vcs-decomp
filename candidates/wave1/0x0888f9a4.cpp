extern "C" {
extern char global_0888f9a4[256];
extern void* sub_08933f0c(void*, int);
extern void sub_088bafe8(void*, void*);
struct Inner { char pad[52]; unsigned short value; };
struct Holder { char pad[100]; Inner* inner; };
void match_0888f9a4(char* p)
{
    bool same = (p[3] == ((Inner*)((Holder*)global_0888f9a4)->inner)->value) & 0xff;
    if (same && ((Holder*)p)->inner == 0) {
        void* q = sub_08933f0c(global_0888f9a4 + 116, -1);
        if (q)
            sub_088bafe8(q, p);
    }
}
}
