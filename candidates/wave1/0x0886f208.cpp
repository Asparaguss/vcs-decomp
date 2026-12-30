typedef unsigned U;
typedef unsigned char Byte;

struct Item {
    Byte text[8];
    U id;
    int x, y;
    U align, style;
    float scale;
    Byte rest[72 - 32];
};
struct List { Item* first, * end, * limit; };
struct Panel {
    Byte active;
    int x, y, w, h, style;
    Byte first[4];
    Byte second[4];
    List items;
};
struct Hud {
    U pad[2];
    Panel** first, ** end, ** limit;
};

struct Cursor { Item* item; U panel; };

extern "C" char vectorError[7];
extern "C" U allocationMessage(const char*);
extern "C" void abortRuntime();

extern "C" Cursor findHudItem(Hud* h, U id) {
    Cursor result = {0, 0};
    for (U i = 0; i < (U)(h->end - h->first); ++i) {
        if (i >= (U)(h->end - h->first)) {
            allocationMessage(vectorError);
            abortRuntime();
        }
        Panel* p = h->first[i];
        for (Item* item = p->items.first; item != p->items.end; ++item) {
            if (item->id == id) {
                result.panel = i;
                result.item = item;
                return result;
            }
        }
    }
    return result;
}
