// Reads a classification query and records the matching state.
struct Cell { unsigned char pad0, pad1; volatile unsigned char kind; };

extern "C" int queryKind_08830390(Cell*, int);

extern "C" Cell* classifyCell_08830390(Cell* cell, int kind)
{
    int wanted = kind;
    if ((queryKind_08830390(cell, kind) & 3) == wanted)
        cell->kind = 4;
    else
        cell->kind = 0;
    return cell;
}
