extern void** g_table;
extern "C" float f_88a29e4(void* self){
  short i=*(short*)((char*)self+86);
  void* t=((void**)g_table)[i];
  char* p=*(char**)((char*)t+20);
  float* fp=(float*)(p+16);
  return -fp[2];
}
