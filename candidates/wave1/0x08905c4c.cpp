typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08905c4c(U* record, B value)
{
    record[18] = (record[18] & ~0x1000u) | ((value & 1u) << 12);
}
