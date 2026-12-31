extern "C" void applyState_0890510c_helper(unsigned*, unsigned, int, int, float);
extern "C" void applyState_0890510c(unsigned /*unused*/, unsigned* o)
{
    unsigned* self = o;
    if (self[557] == 0x24)
        applyState_0890510c_helper(self, self[20], 0, 0xa1, 4.0f);
}
