extern "C" void releaseState_0890514c(unsigned*, int);
extern "C" void resetState_0890514c(unsigned*, unsigned);
extern "C" void clearState_0890514c(unsigned /*unused*/, unsigned* o)
{
    unsigned* self = o;
    unsigned next = 0x30;
    if (self[419] != next) {
        releaseState_0890514c(self, 0x14a);
        resetState_0890514c(self, self[419]);
        self[419] = next;
    }
    self[434] = 0;
}
