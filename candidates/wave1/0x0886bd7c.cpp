typedef unsigned U; typedef unsigned char Byte;
struct O;
struct Sub { Byte data[0x190]; Sub(O*); };
struct O { Byte base[108]; const U* methods; Sub* member; };
extern "C" {
void initBase_027bb50(void*);
extern const U vtable_08ba10c0[];
O* construct_0886bd7c(O* self){
  initBase_027bb50(self);
  self->methods=vtable_08ba10c0;
  self->member=new Sub(self);
  return self;
}
}
