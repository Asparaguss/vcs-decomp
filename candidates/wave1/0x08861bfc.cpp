extern "C" unsigned char* func_8861bfc(unsigned char* input)
{
    unsigned char* entry = input;
    unsigned short count = 0;
    do {
        if (entry[4] == 0)
            return entry;
        ++count;
        entry += 8;
    } while (count < 50);
    return 0;
}
