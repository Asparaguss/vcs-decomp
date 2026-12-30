typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_089475a8(B* p0)
{
    int index = ((signed char*)p0)[0x789];
    U* entry = (U*)(p0 + 0x574 + index * 0x1c);
    if (!entry)
        return 0;
    U value = entry[1];
    if (value == 0x1c || value == 0x1d || value == 0x15 || value == 0x16 || value == 0x17 || value == 0x20 || value == 0x22 || value == 0x23)
        return 1;
    return 0;
}
