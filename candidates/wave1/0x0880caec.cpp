struct Point { float x, y; };

extern "C" void radarCorners(int x, int y, Point* p)
{
    int a = x - 4, b = 3 - y;
    p[0].x = a * 500;       p[0].y = b * 500;
    p[1].x = a * 500 + 500; p[1].y = b * 500;
    p[2].x = a * 500 + 500; p[2].y = b * 500 + 500;
    p[3].x = a * 500;       p[3].y = b * 500 + 500;
}
