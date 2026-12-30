typedef unsigned U; typedef unsigned char Byte;
struct Part { Byte data[0x760]; Part(); };
struct O { Byte b[92]; const U* m; Byte t[284]; int flag; Part* first; Part* second; };
extern "C" {
void init_027e198(void*);
extern const U vt_08ba5180[];
O* construct_0886c4a0(O* self){
  init_027e198(self);
  self->m=vt_08ba5180;
  self->flag=1;
  self->first=new Part();
  self->second=new Part();
  return self;
}
}
