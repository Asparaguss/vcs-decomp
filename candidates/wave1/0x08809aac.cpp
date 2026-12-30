extern "C" void* initOffsetSlot(void* slot) {
    *(int*)slot = -1;
    return slot;
}
