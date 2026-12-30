#include "record.hpp"
namespace clean_channels {
extern "C" {
void readCommon(History*,Stream*,Record*);
void compareCommon(History*,const Record*,const Record*,Word*);
void readVec2(Stream*,Vec2*);
void readTextField(Stream*,Text*);
}

static inline bool differs(const Text& a,const Text& b){return !sameText(a,b);}
static inline bool differs(const Vec2& a,const Vec2& b){return !samePair(a,b);}

extern "C" {
void readRecord(History* history,Stream* in,Record* dest)
{
    Record* out=dest;
    const Byte** here=&in->at;
    Word fields=getWord(*here);
    readCommon(history,in,out);
    if(fields&2)readTextField(in,&out->text);
    if(fields&8)readVec2(in,&out->first);
    if(fields&0x10)out->value=getLong(*here);
    if(fields&0x20)readVec2(in,&out->second);
    if(fields&0x40)readVec2(in,&out->third);
    if(fields&0x80)out->mode=getByte(*here);
    if(fields&4)out->kind=getByte(*here);
    if(fields&0x100)out->tail=getLong(*here);
}
void compareRecord(History* history,const Record* a,const Record* b,RecordMask* mask)
{
    Word* shared=&mask->shared;
    Word& fields=mask->fields;
    compareCommon(history,a,b,shared);
    if(differs(b->text,a->text))fields|=2;
    if(differs(b->first,a->first))fields|=8;
    if(b->value!=a->value)fields|=0x10;
    if(differs(b->second,a->second))fields|=0x20;
    if(differs(b->third,a->third))fields|=0x40;
    if(b->mode!=a->mode)fields|=0x80;
    if(b->kind!=a->kind)fields|=4;
    if(b->tail!=a->tail)fields|=0x100;
}
}
}
