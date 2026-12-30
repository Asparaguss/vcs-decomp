// Point-in-bounds predicate over the counted row table owned by a bounds
// object. Rows are four-float Limits (left,right,bottom,top); the query is a
// Point whose first two lanes are X and Y.
typedef unsigned U;
struct CountedRows {
    unsigned char* elements;
    int count;
};
struct Limits { float left, right, bottom, top; };
struct Point { float x, y, z, pad; };
extern "C" int limitsContainPoint(CountedRows* self, const Point* p) {
    Limits* row = reinterpret_cast<Limits*>(self->elements);
    for (int i = 0; i < self->count; ++i, ++row) {
        if (p->x >= row->left && p->x <= row->right &&
            p->y >= row->bottom && p->y <= row->top)
            return 1;
    }
    return 0;
}
