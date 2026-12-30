typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_08a1eac8_p0 { B pad0[52]; float field52; float field56; B pad60[12]; B field72; B pad73[3]; U field76; U field80; B pad84[32]; B field116; B pad117[3]; U field120; U field124; B pad128[20]; float field148; B field152; B field153; B pad154[6]; B field160; };
extern "C" void leaf_08a1eac8(Layout_08a1eac8_p0* p0)
{
    p0->field72 = 0;
    p0->field116 = 0;
    p0->field152 = 0;
    p0->field153 = 0;
    p0->field148 = (p0->field52 - p0->field56);
    p0->field124 = p0->field120;
    p0->field76 = p0->field80;
    p0->field160 = 0;
}
