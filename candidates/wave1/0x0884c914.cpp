struct Inner_0884c914 { char pad[7740]; int values[1]; };
struct Obj_0884c914 { char pad[160]; Inner_0884c914* table; };
extern "C" int get_0884c914(Obj_0884c914* self, int index){
    return self->table->values[index];
}
