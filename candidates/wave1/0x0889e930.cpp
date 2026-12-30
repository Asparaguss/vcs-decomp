extern "C" void* visitor_0889e924(void*, int);
extern "C" void* visit_0896ee68(void*, void*(*)(void*, int), int);
extern "C" void* collect_0889e930(void* self)
{
    void* found = 0;
    visit_0896ee68(self, visitor_0889e924, (int)&found);
    return found;
}
