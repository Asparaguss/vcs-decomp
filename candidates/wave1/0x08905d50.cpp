typedef unsigned Word;
extern "C" Word hasFlag_08905d50(Word* record) {
  Word f = (record[0] & 0x8000) != 0;
  return (f & 0xff) ? 0xd8 : 0;
}
