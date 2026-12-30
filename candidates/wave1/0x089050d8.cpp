typedef unsigned int Word; typedef unsigned char Byte;
extern "C" Word hasFlag_089050d8(const Word* record)
{
    Word result = 0;
    if (record) { if ((Byte)((record[2] & 0x800) != 0)) result = 1; }
    return (Byte)result;
}
