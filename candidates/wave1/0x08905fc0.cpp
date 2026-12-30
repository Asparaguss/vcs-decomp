typedef unsigned Word;
extern "C" {
void clearFlags_08905fc0(Word* record, Word mask) { record[11] &= ~mask; }
}
