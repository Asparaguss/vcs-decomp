extern unsigned char g_state_088c6fa4;

extern "C" void setFlagIfUsed_088c6fa4(unsigned char* p0)
{
    if (*p0)
        g_state_088c6fa4 = 1;
}
