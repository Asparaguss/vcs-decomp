// Eligibility predicate for a flagged object: tests it, optionally resolves a
// chained entry, then falls back to a flag / identical-entry-identity check.
extern "C" int testEntry_089051ac(void*);
extern "C" int checkEntry_089051ac(void*);
extern "C" int resolveEntry_089051ac(void*);
extern "C" void* currentEntry_089051ac(void);
extern "C" int isEligible_089051ac(void* p)
{
    void* self = p;
    if (!testEntry_089051ac(self)) return 0;
    void* target = 0;
    if (checkEntry_089051ac(self) && (target = *(void**)((char*)self + 1152)))
        return resolveEntry_089051ac(target);
    int result = 0;
    if (*(int*)((char*)self + 228) || self == currentEntry_089051ac())
        result = 1;
    return result & 0xff;
}
