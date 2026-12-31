// Copies a cell pointer out when the pending bit is set.
struct Cell { unsigned char pad0, pad1, kind; };

extern "C" Cell* takeCell_088303e0(Cell* cell, Cell** out)
{
    if (cell->kind & 4)
        *out = cell;
    return cell;
}
