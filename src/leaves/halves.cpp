// Inferred accessors for complete US routines. Types describe the observed
// transfer width. Provisional entry names preserve address identity until
// callers establish class and field names. These are M1 candidates only.
typedef unsigned Word;
typedef unsigned char Byte;
typedef signed char SignedByte;
typedef unsigned short Half;
extern "C" {
short readShort_08830a20(const short* record) { return record[43]; }
short readShort_088a28c8(const short* record) { return record[43]; }
short readShort_08905ce4(const short* record) { return record[43]; }
void writeHalf_0890ef8c(Half* record, Word value) { record[958]=value; }
Half readHalf_0890ef94(const Half* record) { return record[958]; }
short readShort_089452f4(const short* record) { return record[21]; }
void writeHalf_0897386c(Half* record, Word value) { record[12]=value; }
short readShort_08973874(const short* record) { return record[12]; }
void writeHalf_0897387c(Half* record, Word value) { record[13]=value; }
short readShort_08973884(const short* record) { return record[13]; }
void writeHalf_089bb010(Half* record, Word value) { record[5612]=value; }
void writeHalf_089d3450(Half* record, Word value) { record[108]=value; }
Half readHalf_089d3458(const Half* record) { return record[108]; }
short readShort_08a1adb8(const short* record) { return record[43]; }
Half readHalf_08a58344(const Half* record) { return record[75]; }
short readShort_08a584fc(const short* record) { return record[43]; }
Half readHalf_08ac80ec(const Half* record) { return record[1137]; }
void writeHalf_08ac80f4(Half* record, Word value) { record[1137]=value; }
short readShort_08acfcb0(const short* record) { return record[44]; }
Half readHalf_08afd768(const Half* record) { return record[0]; }
Half readHalf_08afd770(const Half* record) { return record[1]; }
Half readHalf_08afd778(const Half* record) { return record[2]; }
Half readHalf_08afd780(const Half* record) { return record[3]; }
short readShort_08afee2c(const short* record) { return record[43]; }
}
