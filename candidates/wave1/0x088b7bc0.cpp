extern "C" {
extern unsigned int* g_ptr;
}
extern "C" void f_088b7bc0() {
  *g_ptr = 0x18000000;
  *++g_ptr = 0x19000000;
  *++g_ptr = 0x1a000000;
  *++g_ptr = 0x1b000000;
  *++g_ptr = 0x54000000;
  ++g_ptr;
}
