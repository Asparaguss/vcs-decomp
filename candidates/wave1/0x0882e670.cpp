typedef unsigned U;
struct Obj { U pad; U* begin; U* end; };
extern "C" void call_02ddf78(U);
void iterate_0882e670(Obj* self){
    for(U i=0; i < (U)(self->end - self->begin); ++i)
        call_02ddf78(self->begin[i]);
}
