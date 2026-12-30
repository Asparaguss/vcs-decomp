extern "C" int dispatchByte_089867f8(int, int);
extern "C" int dispatchLowByte(int x, int v)
{
    return dispatchByte_089867f8(v & 0xff, 0xff);
}

extern "C" int dispatchValue_08987958(int, int);
extern "C" int dispatchDefault(int x, int v)
{
    return dispatchValue_08987958(v, 0xff);
}

extern "C" int dispatchSelected(int unused, int v, int x)
{
    if ((v & 0xff) < 8) {
        return dispatchValue_08987958(x, v & 0xff);
    }
    return 0;
}
