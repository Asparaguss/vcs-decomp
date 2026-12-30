// Independent compiler controls for ULUS10160. These small functions cover
// several instruction choices, two pointer widths and a PSP relocation pair.
// Keep the names descriptive of observed operations until owners are verified.
// Never link these experiments into the production renderer.

typedef unsigned Word;
typedef char word_size_check[sizeof(Word)==4 && sizeof(void*)==4 ? 1 : -1];
struct Links { Links *previous, *next; };
struct PageTable { Word header[7]; unsigned char* slots; };

extern "C" {
void clearResidentWord(Word* p);
unsigned char* slot32(PageTable* p, Word i);
float readScalar(const float* record);
Word readSecond(const Word* record);
void insertBefore(Links* node, Links* at);
void unlinkRecord(Links* node);
unsigned char readFlag(const unsigned char* p);
unsigned short readUnsigned(const unsigned short* p);
short readSigned(const short* p);
Word hasOwner(const Word* p);
void pairStore(Word* p,Word a,Word b);
Word ownAddress();
}


extern "C" {
void clearResidentWord(Word* p) { p[0x610/4]=0; }
unsigned char* slot32(PageTable* p, Word i) { return p->slots+i*32; }
float readScalar(const float* record) { return record[31]; }
Word readSecond(const Word* record) { return record[1]; }
void insertBefore(Links* node, Links* at) {
    Links* previous=at->previous;
    node->next=at;
    node->previous=previous;
    at->previous=node;
    node->previous->next=node;
}
void unlinkRecord(Links* node) {
    node->previous->next=node->next;
    node->next->previous=node->previous;
}
unsigned char readFlag(const unsigned char* p) { return p[8]; }
unsigned short readUnsigned(const unsigned short* p) { return p[0x2bd8/2]; }
short readSigned(const short* p) { return p[0x242c/2]; }
Word hasOwner(const Word* p) { return p[0x2a44/4]!=0; }
void pairStore(Word* p,Word a,Word b) { p[0]=a; p[1]=b; }
Word ownAddress() { return reinterpret_cast<Word>(&ownAddress); }
}
