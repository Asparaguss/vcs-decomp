#include "../menu_rows/menu.hpp"

namespace clean_rows {
extern "C" {
U rowCount(Menu*);
void rebuildExtraLines(Menu*);

void resetRows(Menu* self)
{
    if(self->kind==3)self->offset=0.0f;
    self->count=rowCount(self);
    rebuildExtraLines(self);
}
}
}
