// Bounds-checked table lookup.
extern "C" int count_08830840;
extern "C" void** table_08830840;

extern "C" void* lookup_08830840(int i)
{
    return i < count_08830840 ? table_08830840[i] : 0;
}
