struct Obj { char pad[1970]; unsigned short field; };
extern "C" int func_8860400(Obj* obj)
{
    if (obj->field == 0x66) return 1;
    return 0;
}
