extern "C" float f_8871710(float* r, float x)
{
    if (r[1] > r[0]) {
        if (x > r[1]) return 1.0f;
        if (x < r[0]) return 0.0f;
    } else {
        if (x < r[1]) return 1.0f;
        if (x > r[0]) return 0.0f;
    }
    return (x - r[0]) / (r[1] - r[0]);
}
