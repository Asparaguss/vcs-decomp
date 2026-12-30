#include "../radar_lists/cursor.hpp"
namespace clean_mesh {
extern "C" {

Cursor* resetCursor(Cursor* list)
{
    list->current=0;
    list->first=0;
    list->limit=0;
    list->top=0;
    list->base=255;
    return list;
}

Cursor* openCursor(Cursor* list,Word* start,int bytes)
{
    list->current=start;
    list->first=start;
    list->limit=start+bytes/4;
    list->top=list->limit;
    list->base=255;
    return list;
}
}
}
