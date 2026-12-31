typedef unsigned int U; typedef unsigned char B;
extern "C" U gp_7660;
extern "C" void sub_10c440(B* self, int);
extern "C" B* sub_11426c(B* self);
extern "C" int sub_10c1a4(B* self);
extern "C" void leaf_089079cc(B* self)
{
    if (((U*)self)[475] == 0) {
        sub_10c440(self, 0);
        ((U*)self)[173] = 0;
        U p = (U)sub_11426c(self);
        ((U*)self)[475] = p;
        if (p != 0) {
            if (!sub_10c1a4(self) && ((U*)self)[173] == 0) {
                ((U*)self)[475] = 0;
                ((U*)self)[476] = 0;
            } else {
                ((U*)self)[476] = gp_7660 + ((U*)self)[477];
            }
        } else {
            ((U*)self)[476] = 0;
        }
    }
}
