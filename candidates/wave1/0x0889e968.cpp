extern "C" void* visitor_0889e95c(void*, int);
extern "C" void* visit_08a61998(void*, void*(*)(void*, int), int);
extern "C" void* collect_0889e968(void* self)
{
    void* found = 0;
    visit_08a61998(self, visitor_0889e95c, (int)&found);
    return found;
}
