// Copies three floats from source to destination and returns destination.
extern "C" void* copyVec3_0890599c(void* dst, const void* src)
{
    *(float*)((char*)dst + 0) = *(const float*)((const char*)src + 0);
    *(float*)((char*)dst + 4) = *(const float*)((const char*)src + 4);
    *(float*)((char*)dst + 8) = *(const float*)((const char*)src + 8);
    return dst;
}
