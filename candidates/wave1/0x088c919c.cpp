extern "C" {
struct GA919c {
    unsigned char pad[1536];
    int val;
    unsigned char flag;
};
struct GB919c {
    unsigned char pad[24];
    int val;
};
extern GA919c ga919c;
extern GB919c gb919c;
int sub_088848d8(GA919c*, int);
int func_088c919c()
{
    GA919c* p = &ga919c;
    unsigned char z = 0;
    if (p->flag) {
        int r = sub_088848d8(p, 0x17);
        if (r == 0)
            return p->val;
        p->flag = z;
        return r;
    }
    return gb919c.val;
}
}
