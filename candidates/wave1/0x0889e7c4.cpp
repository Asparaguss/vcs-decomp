typedef unsigned U;
struct Raster;
extern "C" void setRadarState(int, Raster*);
struct Cursor { U* current; U* first; U* limit; U* top; float centerZ; U base; };
extern "C" Cursor geDisplay;
struct Settings { char pad[11092]; U f0; U f1; U f2; };
extern "C" Settings* settings;
extern "C" void renderLabelState()
{
    setRadarState(2, 0);
    setRadarState(3, (Raster*)1);
    setRadarState(4, (Raster*)1);
    setRadarState(6, (Raster*)1);
    setRadarState(5, (Raster*)2);
    setRadarState(7, (Raster*)2);
    setRadarState(10, 0);
    setRadarState(8, (Raster*)5);
    setRadarState(9, (Raster*)6);
    setRadarState(14, 0);
    setRadarState(11, 0);
    if (settings) {
        U v = (settings->f1 << 8) | settings->f0 | (settings->f2 << 16) | 0xff000000u;
        setRadarState(12, (Raster*)v);
    }
    setRadarState(13, (Raster*)1);
    float z = 0.0f;
    *geDisplay.current = (74u << 24) | (reinterpret_cast<U&>(z) >> 8);
    ++geDisplay.current;
    *geDisplay.current = (75u << 24) | (reinterpret_cast<U&>(z) >> 8);
    ++geDisplay.current;
}
