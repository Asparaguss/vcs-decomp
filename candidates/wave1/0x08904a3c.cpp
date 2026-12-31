typedef unsigned short H; typedef unsigned char B;
extern "C" {
H* getB(void*);
H* getA(void*);
void leaf_08904a3c(void* unused, void* p)
{
    H* a = getB(p);
    H* b = getA(p);
    if (a) *a = *(H*)p;
    if (b) *(H*)((B*)b + 2) = *(H*)((B*)p + 2);
    *(H*)p = 0xffff;
    *(H*)((B*)p + 2) = 0xffff;
}
}
