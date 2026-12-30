typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08941fe4(B* p0, B* p1, B* p2)
{
    B* prev = ((B**)p2)[21];
    B* next = ((B**)p2)[20];
    if (prev == 0) {
        *(B**)p0 = next;
        next = *(B* volatile*)p0;
        if (next != 0)
            ((B**)next)[21] = 0;
    } else if (next == 0) {
        ((B**)prev)[20] = 0;
    } else {
        ((B**)next)[21] = prev;
        ((B**)prev)[20] = ((B**)p2)[20];
    }
    B* head = *(B**)p1;
    ((B**)p2)[21] = 0;
    ((B**)p2)[20] = head;
    *(B**)p1 = p2;
    next = ((B**)p2)[20];
    if (next != 0)
        ((B**)next)[21] = p2;
}
