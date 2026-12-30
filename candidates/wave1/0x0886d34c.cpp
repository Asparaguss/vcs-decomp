typedef unsigned char Byte;
struct MotionList {
    void* first;
    void* previous;
    int count;
    unsigned extra;
    void* rows;
};
// A motion clump: 24 bytes of model base data followed by the motion list.
struct Object {
    Byte base[24];
    MotionList* list;
};
extern "C" bool hasMotionRows(Object* clump) {
    return clump->list && clump->list->count;
}
