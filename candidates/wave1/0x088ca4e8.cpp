extern "C" {
extern unsigned g4e8_counter;
extern unsigned g4e8_a[];
extern unsigned g4e8_b[];
unsigned sub_0882ba29c(unsigned);
void func_088ca4e8(unsigned a0, unsigned char i, unsigned val)
{
    g4e8_counter += val;
    g4e8_a[i] = val;
    g4e8_b[i] = sub_0882ba29c(val);
}
}
