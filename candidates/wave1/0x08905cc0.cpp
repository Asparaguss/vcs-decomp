typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08905cc0(U* record, B value)
{
    record[19] = (record[19] & ~0x2u) | ((value & 1u) << 1);
}
