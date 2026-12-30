// Reads a word field from an entry in a table.
struct E { char pad[20]; void* value; };
extern "C" E** table_08830868;

extern "C" void* get_08830868(unsigned i)
{
    return table_08830868[i]->value;
}
