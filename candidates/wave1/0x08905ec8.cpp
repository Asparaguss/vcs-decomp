typedef unsigned Word;
typedef unsigned short Half;
typedef unsigned char Byte;
extern "C" {
void clearState_08905ec8(Byte* record) {
  ((Half*)record)[153]=0;
  ((float*)record)[67]=0.0f;
  ((Word*)record)[84]=0;
}
}
