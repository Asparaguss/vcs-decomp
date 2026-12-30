extern "C" void* firstLevelVisitor(void* object, int context)
{
    *(void**)context = object;
    return 0;
}
