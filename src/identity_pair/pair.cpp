// US 1.03. Distinct prologue, same ordered key comparisons.
namespace clean_identity_pair {
typedef unsigned U;
typedef unsigned char Byte;
extern "C" {
U identityAddress_08a09f78();
U identityAddress_08a9a6cc();

Byte acceptsType_08a09fa0(void*,U key)
{
    return identityAddress_08a09f78()==key || Byte(identityAddress_08a9a6cc()==key);
}
}
}
