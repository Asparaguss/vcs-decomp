typedef unsigned Word;
extern "C" Word clearFlags_08905db8(short* record) {
  record[4] &= ~0x10;
  record[4] &= ~0x20;
  record[4] &= ~0x40;
  record[4] &= ~0x80;
  record[4] &= ~0x100;
  record[4] &= ~0x200;
  record[4] &= ~0xc00;
  record[4] &= ~0x3000;
  record[4] &= ~0x4000;
  return (Word)record;
}
