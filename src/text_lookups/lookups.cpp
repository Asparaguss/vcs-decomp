#include "../buckets/types.hpp"
#include "../stream_index/index.hpp"
#include "../text/types.hpp"
namespace clean_text {
extern "C" clean_heap::U stringBytes(const char*);
}
namespace clean_menu {
using clean_heap::U;
using clean_buckets::Buffer;
using clean_text::stringBytes;
using clean_index::comparePathPrefix;
static inline bool matches(const Buffer* name,const char* text)
{
    U n=stringBytes(text);
    return U(name->end-name->first)==n && comparePathPrefix(reinterpret_cast<const char*>(name->first),text,n)==0;
}
extern "C" {
extern const char HOOK_TYPE_STRING[17];
extern const char HOOK_TYPE_INT[14];

int hookTypeForName(const Buffer* name)
{
    if(matches(name,HOOK_TYPE_INT))return 0;
    if(matches(name,HOOK_TYPE_STRING))return 1;
    return 2;
}

extern const char TEXT_SOURCE_NONE[17];
extern const char TEXT_SOURCE_STATS_TITLES[25];
extern const char TEXT_SOURCE_STATS_VALUES[25];
extern const char TEXT_SOURCE_BRIEF[18];

int sourceForName(const Buffer* name)
{
    if(matches(name,TEXT_SOURCE_NONE))return 0;
    if(matches(name,TEXT_SOURCE_STATS_TITLES))return 1;
    if(matches(name,TEXT_SOURCE_STATS_VALUES))return 2;
    if(matches(name,TEXT_SOURCE_BRIEF))return 3;
    return 4;
}

}
}

namespace clean_text {
extern "C" {
U stringBytes(const char*);
void assignText(Text*,const char*,U);
extern const char luaChunkError[31];
extern const char luaSyntaxError[41];
extern const char luaAllocationError[29];
extern const char luaHandlerError[72];
extern const char luaOpenError[39];
extern const char luaUnknownError[19];
}

static inline void describe(Text* out,const char* text)
{
    assignText(out,text,stringBytes(text));
}

extern "C" int describeLuaStatus(int status,Text* out)
{
    switch(status){
    case 0: break;
    case 1:
        if(out)describe(out,luaChunkError);
        return 0;
    case 3:
        if(out)describe(out,luaSyntaxError);
        return 0;
    case 4:
        if(out)describe(out,luaAllocationError);
        return 0;
    case 5:
        if(out)describe(out,luaHandlerError);
        return 0;
    case 2:
        if(out)describe(out,luaOpenError);
        return 0;
    default:
        if(out)describe(out,luaUnknownError);
        return 0;
    }
    return 1;
}
}
