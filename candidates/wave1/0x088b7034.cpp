extern "C" {
int call_a(void*);
int call_b(void*);
void call_c(void*, int);
extern char target_obj[];
}
extern "C" void f_088b7034(void* obj) {
  int r = call_a(obj);
  call_b(obj);
  if (r) call_c(target_obj, 1);
}
