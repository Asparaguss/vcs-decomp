typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089eddb0(U p0, B* p1, U p2)
{
    float *v = (float *)p1;
    switch ((int)p2) {
    case 0: {
        float z = -0.5f;
        float y = -1.0f;
        float x = -1.2f;
        v[0] = x;
        v[1] = y;
        v[2] = z;
        break;
    }
    case 2:
        v[0] = -1.2f;
        v[1] = 1.0f;
        v[2] = -0.5f;
        break;
    case 3:
        v[0] = 1.2f;
        v[1] = 1.0f;
        v[2] = -0.5f;
        break;
    case 1: {
        float z = -0.5f;
        float y = -1.0f;
        float x = 1.2f;
        v[0] = x;
        v[1] = y;
        v[2] = z;
        break;
    }
    default:
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        break;
    }
}
