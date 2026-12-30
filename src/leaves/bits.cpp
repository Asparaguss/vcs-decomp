// Inferred accessors for complete US routines. Types describe the observed
// transfer width. Provisional entry names preserve address identity until
// callers establish class and field names. These are M1 candidates only.
typedef unsigned Word;
typedef unsigned char Byte;
typedef signed char SignedByte;
typedef unsigned short Half;
extern "C" {
Word entityKind_0883090c(const Word* record) { return (record[18] & 14)==6; }
Word field_08830934(const Word* record) { return (record[18] & 0x1f0) >> 4; }
Word hasFlag_0883098c(const Word* record) { return (record[18] & 0x4000)!=0; }
Word hasFlag_088309c4(const Word* record) { return (record[18] & 0x8000)!=0; }
Word hasFlag_08830c94(const Byte* record) { return (record[340] & 0x4)!=0; }
Word testFlags_08830cd4(const Word* record, Word mask) { return (record[51] & mask)!=0; }
Word testFlags_08830ce4(const Word* record, Word mask) { return (record[52] & mask)!=0; }
Word hasFlag_08833f5c(const Byte* record) { return (record[3330] & 0x10)!=0; }
Word field_088a28b8(const Word* record) { return (record[18] & 0x1f0) >> 4; }
Word testFlags_089050c8(const Word* record, Word mask) { return (record[2] & mask)!=0; }
Word entityKind_08905bc8(const Word* record) { return (record[18] & 14)==2; }
Word entityKind_08905bdc(const Word* record) { return (record[18] & 14)==6; }
Word entityKind_08905bf0(const Word* record) { return (record[18] & 14)==8; }
Word entityKind_08905c04(const Word* record) { return (record[18] & 14)==14; }
Word field_08905c2c(const Word* record) { return (record[18] & 0x1f0) >> 4; }
Word hasFlag_08905c3c(const Word* record) { return (record[18] & 0x200)!=0; }
Word hasFlag_08905fd4(const Word* record) { return (record[2] & 0x200)!=0; }
Word hasFlag_08907350(const Word* record) { return (record[59] & 0x100)!=0; }
Word hasFlag_0890bed4(const Word* record) { return (record[114] & 0x2)!=0; }
Word hasFlag_089476c8(const Byte* record) { return (record[3330] & 0x4)!=0; }
Word hasFlag_089476d8(const Byte* record) { return (record[3330] & 0x2)!=0; }
Word hasFlag_089476e8(const Byte* record) { return (record[3330] & 0x20)!=0; }
Word entityKind_08a1ad90(const Word* record) { return (record[18] & 14)==4; }
Word entityKind_08a1ada4(const Word* record) { return (record[18] & 14)==6; }
Word testFlags_08a1ae54(const Word* record, Word mask) { return (record[52] & mask)!=0; }
Word field_08a583ec(const Word* record) { return (record[18] & 0x1f0) >> 4; }
Word hasFlag_08a58468(const Word* record) { return (record[18] & 0x4000)!=0; }
Word hasFlag_08a584a0(const Word* record) { return (record[18] & 0x8000)!=0; }
Word testFlags_08a586f0(const Word* record, Word mask) { return (record[51] & mask)!=0; }
Word testFlags_08a58700(const Word* record, Word mask) { return (record[52] & mask)!=0; }
Word entityKind_08a65e8c(const Word* record) { return (record[18] & 14)==4; }
Word entityKind_08a65ea0(const Word* record) { return (record[18] & 14)==6; }
Word entityKind_08a65eb4(const Word* record) { return (record[18] & 14)==8; }
Word entityKind_08a65ec8(const Word* record) { return (record[18] & 14)==14; }
Word field_08a65efc(const Word* record) { return (record[18] & 0x1f0) >> 4; }
Word hasFlag_08a65f0c(const Word* record) { return (record[18] & 0x200)!=0; }
Word hasFlag_08a65f40(const Word* record) { return (record[18] & 0x1000)!=0; }
Word testFlags_08ac76fc(const Word* record, Word mask) { return (record[2] & mask)!=0; }
Word entityKind_08ac7728(const Word* record) { return (record[18] & 14)==4; }
Word entityKind_08ac773c(const Word* record) { return (record[18] & 14)==6; }
Word entityKind_08ac7750(const Word* record) { return (record[18] & 14)==14; }
Word field_08ac7764(const Word* record) { return (record[18] & 0xe) >> 1; }
Word field_08ac7794(const Word* record) { return (record[18] & 0x1f0) >> 4; }
Word hasFlag_08ac7a38(const Word* record) { return (record[59] & 0x100)!=0; }
Word testFlags_08afef10(const Word* record, Word mask) { return (record[159] & mask)!=0; }
}
