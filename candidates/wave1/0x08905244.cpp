// Validates an object by classifying it against the global table.
extern "C" int classify_08905244(int, void*);
extern int g_class_08905244;
extern "C" bool isValid_08905244(void* p)
{
    if (!p) return false;
    int kind = classify_08905244(g_class_08905244, p) >> 8;
    return kind >= 0 && kind < 71;
}
