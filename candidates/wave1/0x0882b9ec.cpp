typedef unsigned U;
typedef unsigned char Byte;
struct Obj { Byte pad[476]; Byte f476; };
U state476_0882b9ec(Obj* self){
    switch(self->f476){
        case 1: return 1;
        case 2: return 0;
        case 3: return 1;
        case 4: return 0;
        case 5: return 0;
        case 0: break;
    }
    return 1;
}
