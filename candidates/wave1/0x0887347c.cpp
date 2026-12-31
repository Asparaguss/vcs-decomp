typedef unsigned U;
struct Obj_0887347c { char data[0x40]; };
extern "C" void sub_08873418(Obj_0887347c*);
extern "C" U gFlag_0887347c;
static Obj_0887347c gObj_0887347c;
extern "C" Obj_0887347c* sub_0887347c()
{
    if (gFlag_0887347c == 0) {
        gFlag_0887347c = 1;
        sub_08873418(&gObj_0887347c);
    }
    return &gObj_0887347c;
}
