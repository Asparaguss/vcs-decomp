typedef unsigned int U; typedef unsigned char B;
extern "C" int sub_10c1a4(B* self);
extern "C" int sub_2cb8f4(U x);
extern "C" void sub_10c440(B* self, int);
extern "C" void leaf_08907a54(B* self)
{
    if (sub_10c1a4(self)) {
        if (sub_2cb8f4((U)sub_10c1a4(self)) == 0) {
            ((U*)self)[475] = 0;
            sub_10c440(self, 0);
        }
    }
    if (((U*)self)[173] != 0 && sub_2cb8f4(((U*)self)[173]) == 0) {
        ((U*)self)[475] = 0;
        ((U*)self)[173] = 0;
    }
    if (!sub_10c1a4(self) && ((U*)self)[173] == 0) {
        ((U*)self)[475] = 0;
    }
}
