extern "C" {
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct ScriptThread { U prefix[4]; U cursor; };
struct LabelService;
extern "C" {
extern Byte* scriptBuffer;
extern LabelService* labelService;
extern char stat_08bb3d20[8];
extern U stat_08bb3d28;
extern U D_08bb3b4c;
extern U D_08bb3c88;
void collectParameters_0886589c(ScriptThread*, U*, int, int*);
void* reserveObject_08abe278(U);
LabelService* initLabelService_089f620c(LabelService*);
const Half* resolveLabel_089f6390(LabelService*, const char*);
void copyPath_08b58ba0(char*, const char*, U);
void mergeStatCounter_089910c8(U);
void clearByte_089672cc(U);
}

static inline __attribute__((section(".data"))) LabelService* labels() {
    if (!labelService) {
        LabelService* result = 0;
        LabelService* p = static_cast<LabelService*>(reserveObject_08abe278(0x994));
        if (p) { initLabelService_089f620c(p); result = p; }
        labelService = result;
    }
    return labelService;
}

int fn_08886064(ScriptThread* t) {
    const char* key; int off; collectParameters_0886589c(t, &t->cursor, 1, &off); if (!off) key = 0; else key = reinterpret_cast<const char*>(scriptBuffer) + off;
    const Half* label = resolveLabel_089f6390(labels(), key);
    copyPath_08b58ba0(stat_08bb3d20, key, 8);
    mergeStatCounter_089910c8(++stat_08bb3d28);
    D_08bb3c88 = D_08bb3b4c;
    clearByte_089672cc(D_08bb3b4c);
    return 0;
}
}
