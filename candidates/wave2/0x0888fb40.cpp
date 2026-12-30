extern "C" {
extern int global_0888fb40[32];
extern void* sub_08a9c6fc(void*, short, int);
extern void sub_08860358(void*, void*);
extern void sub_08ad065c(void*);
extern void sub_08ad0934(void*);
struct Target { char pad[10]; short value; };
struct Obj { char pad[352]; Target* target; };
void target_0888fb40(Obj* p)
{
    short slots[14];
    short* s = slots;
    Target* t = p->target;
    const short* q = reinterpret_cast<const short*>(reinterpret_cast<const char*>(t) + 10);
    s[8] = *reinterpret_cast<const short*>(q);
    short g = (short)((global_0888fb40[21] << 16) >> 16);
    asm volatile("" ::: "memory");
    s[10] = short(s[8] - g);
    s[12] = s[10];
    void* r = sub_08a9c6fc(t, s[12], 0);
    sub_08860358(p, (char*)r + 16);
    sub_08ad065c(p);
    sub_08ad0934(p);
}
}
