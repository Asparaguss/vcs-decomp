struct Point { float x, y; };
extern "C" float radarEdgeDistance(const Point* p, int edge)
{
    float v;
    switch (edge) {
    case 0: v = 0.99f + p->y; break;
    case 1: v = 0.99f - p->y; break;
    case 2: v = p->x + 0.99f; break;
    case 3: v = 0.99f - p->x; break;
    }
    return v;
}
