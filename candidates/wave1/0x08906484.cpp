typedef unsigned char Byte;
struct R { Byte base[1364]; void* current; };
extern "C" {
extern void* manager_08b6b3e0;
extern void** table_08b0c1a4;
int ready_010944c(R*);
void* resolveEntry_06d6c0(void*, void*);
void replaceMember_02d59cc(void*, void*);
void selectEntry_08906484(R* rec, int index) {
    int changed = 0;
    if (ready_010944c(rec) == 0 && rec->current) {
        void* a = resolveEntry_06d6c0(manager_08b6b3e0, (void*)index);
        void* b = resolveEntry_06d6c0(manager_08b6b3e0, *(void**)rec->current);
        if (a != b) changed = 1;
    }
    rec->current = table_08b0c1a4[index];
    if (changed) replaceMember_02d59cc((Byte*)rec + 2016, rec);
}
}
