// US 1.03. Key comparisons in observed short-circuit order.
// The incoming receiver is opaque and untouched.
namespace clean_identity_tests {
typedef unsigned U;
typedef unsigned char Byte;
extern "C" {
U identityAddress_0881af4c();
U identityAddress_08823710();
U identityAddress_08825bb8();
U identityAddress_0886bb34();
U ownAddress();
U identityAddress_08980688();
U identityAddress_089ce1dc();
U identityAddress_089f71f4();
U identityAddress_08a3eb28();
U identityAddress_08a7faa4();
U identityAddress_08a9a6cc();
U identityAddress_08aa4980();
U identityAddress_08aaca60();
U identityAddress_08ac5950();
U identityAddress_08b1bc2c();

Byte acceptsType_0881af74(void*,U key)
{
    return identityAddress_0881af4c()==key || Byte(identityAddress_08aaca60()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key))));
}

Byte acceptsType_08823738(void*,U key)
{
    return identityAddress_08823710()==key || Byte(identityAddress_08a9a6cc()==key);
}

Byte acceptsType_08825be0(void*,U key)
{
    return identityAddress_08825bb8()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key)));
}

Byte acceptsType_0886bb5c(void*,U key)
{
    return identityAddress_0886bb34()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key)));
}

Byte acceptsType_0888e544(void*,U key)
{
    return ownAddress()==key || Byte(identityAddress_08a9a6cc()==key);
}

Byte acceptsType_089806b0(void*,U key)
{
    return identityAddress_08980688()==key;
}

Byte acceptsType_089ce204(void*,U key)
{
    return identityAddress_089ce1dc()==key || Byte(identityAddress_08aaca60()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key))));
}

Byte acceptsType_089f721c(void*,U key)
{
    return identityAddress_089f71f4()==key || Byte(identityAddress_08aaca60()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key))));
}

Byte acceptsType_08a3eb50(void*,U key)
{
    return identityAddress_08a3eb28()==key || Byte(identityAddress_08a9a6cc()==key);
}

Byte acceptsType_08a9a6f4(void*,U key)
{
    return identityAddress_08a9a6cc()==key;
}

Byte acceptsType_08aa49a8(void*,U key)
{
    return identityAddress_08aa4980()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key)));
}

Byte acceptsType_08aaca88(void*,U key)
{
    return identityAddress_08aaca60()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key)));
}

Byte acceptsType_08ac5978(void*,U key)
{
    return identityAddress_08ac5950()==key || Byte(identityAddress_08980688()==key);
}

Byte acceptsType_08b1bc54(void*,U key)
{
    return identityAddress_08b1bc2c()==key || Byte(identityAddress_08aaca60()==key || Byte(identityAddress_08a7faa4()==key || Byte(ownAddress()==key || Byte(identityAddress_08a9a6cc()==key))));
}
}
}
