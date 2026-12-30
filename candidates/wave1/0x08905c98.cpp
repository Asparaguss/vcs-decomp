typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08905c98(U* record, B value)
{
    record[18] = (record[18] & ~0x20000u) | ((value & 1u) << 17);
}
