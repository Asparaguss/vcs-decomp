struct Entry { char pad[20]; unsigned value; };
extern Entry** table_08905b14;
extern "C" unsigned lookupEntry_08905b14(int index)
{
    return table_08905b14[index]->value;
}
