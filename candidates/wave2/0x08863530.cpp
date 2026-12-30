struct PlayerState;
struct Entry { char pad0[4]; int id; char pad1[8]; int amount; char pad2[8]; };
struct Table { int ids[10]; int amounts[10]; int count; };
extern "C" {
PlayerState* playerState();
extern Table gPlayerEntries;
}
extern "C" void gatherPlayerEntries(){
    PlayerState* p = playerState();
    gPlayerEntries.count = 0;
    int i = 0;
    Entry* e = reinterpret_cast<Entry*>(reinterpret_cast<char*>(p) + 1396);
    while (i < 10) {
        if (e->id != 0 && e->amount > 0) {
            int n = gPlayerEntries.count;
            gPlayerEntries.ids[n] = *(int*)((char*)e + 4);
            gPlayerEntries.amounts[n] = e->amount;
            gPlayerEntries.count = n + 1;
        }
        i++;
        e++;
    }
}
