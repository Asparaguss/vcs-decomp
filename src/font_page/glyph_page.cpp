#include "../font_colors/font.hpp"

namespace clean_font {
struct Page {
    Half firstCount,secondCount,width,height;
    Glyph *first,*second;
    signed char style;
};
typedef char validPage[sizeof(Page)==20 ? 1 : -1];
extern "C" {
Half readHalf_08afd768(const Half*);
Half readHalf_08afd770(const Half*);
}
inline int primaryCount(const Page* page){return readHalf_08afd768(reinterpret_cast<const Half*>(page));}
inline int alternateCount(const Page* page){return readHalf_08afd770(reinterpret_cast<const Half*>(page));}
extern "C" {
void foldCode(Byte*,Half*);
const Glyph* firstGlyph(Byte*,Half);

const Glyph* firstGlyph(Byte* font,Half code){
    if(reinterpret_cast<Page*>(font)->style==2)foldCode(font,&code);
    Page* p=reinterpret_cast<Page*>(font);
    const Glyph* first=p->first;
    const Glyph* end=first+primaryCount(p);
    // Primary text codes normally begin at space. The native fast path
    // checks only the upper bound before reading the predicted entry.
    const Glyph* row=reinterpret_cast<const Glyph*>(
        reinterpret_cast<unsigned>(p->first)+code*sizeof(Glyph)-32*sizeof(Glyph));
    if(row<end && row->code==code)return row;
    for(row=first;row!=end;++row)if(row->code==code)return row;
    return 0;
}

const Glyph* secondGlyph(Byte* font,Half code){
    const Glyph* row;
    for(int i=0;i<alternateCount(reinterpret_cast<Page*>(font));++i){
        row=&reinterpret_cast<Page*>(font)->second[i];
        if(row->code==code)return row;
    }
    return 0;
}

void ensureGlyphs(Byte* font,Half* text){
    while(text && *text){
        if(!firstGlyph(font,*text))*text=reinterpret_cast<Page*>(font)->style==0?'?':0xff80;
        ++text;
    }
}

void foldCode(Byte*,Half* code){
    if((*code>='a' && *code<='z') || (*code>=0xe0 && *code<=0xfe && *code!=0xf7))*code-=32;
}
}
}
