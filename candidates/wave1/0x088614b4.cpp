extern "C" unsigned char radarFlag;
extern "C" int readRadarSetting();

extern "C" int func_88614b4(int state, int* out)
{
    switch (state) {
    case 1:
        *out = readRadarSetting();
        return 1;
    case 11:
        return radarFlag;
    }
    return 0;
}
