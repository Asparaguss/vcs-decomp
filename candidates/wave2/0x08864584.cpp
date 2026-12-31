typedef unsigned int U; typedef unsigned short H;
struct Entry { char pad[24]; unsigned short count; char rest[6]; };
extern "C" { extern Entry gTable[]; }
extern "C" U f(U idx){
    Entry* e = &gTable[idx];
    int n = e->count;
    U r;
    if (n < 0xfffe) {
        e->count = n + 1;
        r = idx | ((U)e->count << 16);
    } else {
        e->count = 1;
        r = idx | ((U)e->count << 16);
    }
    return r;
}
