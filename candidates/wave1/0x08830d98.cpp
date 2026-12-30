struct S { char pad[0x58]; float f58; float f5c; };
extern "C" float pick_08830d98(S* p, unsigned char flag) {
    return flag ? p->f58 : p->f5c;
}
