#include "../text/types.hpp"
namespace clean_heap {
extern "C" void releaseImage(Heap*,void*);
}
namespace clean_text {
extern "C" {
extern char emptyText;
U stringBytes(const char*);
void initText(Text*,const char*,U);
Text* joinText(Text*,const char*,U,const char*,U);
void appendText(Text*,const Text*);
}
}
namespace clean_script_state { struct State; }
namespace clean_log {
using namespace clean_text;
struct Service { Byte prefix[8]; Text message; clean_script_state::State* state; };
typedef char LogSize[sizeof(Service)==20?1:-1];
extern "C" {
extern void* service_08bb3464;
void createService_08b67230();
extern char prefixSeparator[3];
extern char lineEnding[3];
}
static inline void clear(Text* t)
{
    if(t->data!=&emptyText)releaseImage(&mainHeap,t->data);
}

// Prefix is optional. The line itself must be a valid terminated string.
extern "C" void appendLogLine(const char* prefix,const char* line)
{
    void* current=service_08bb3464;
    Text lastJoined,lastSuffix,firstJoined,firstSuffix;
    if(prefix){
        if(!current)createService_08b67230();
        initText(&firstSuffix,prefixSeparator,stringBytes(prefixSeparator));
        joinText(&firstJoined,prefix,stringBytes(prefix),firstSuffix.data,firstSuffix.count);
        appendText(&static_cast<Service*>(service_08bb3464)->message,&firstJoined);
        clear(&firstJoined);
        clear(&firstSuffix);
        current=service_08bb3464;
    }
    if(!current)createService_08b67230();
    initText(&lastSuffix,lineEnding,stringBytes(lineEnding));
    joinText(&lastJoined,line,stringBytes(line),lastSuffix.data,lastSuffix.count);
    appendText(&static_cast<Service*>(service_08bb3464)->message,&lastJoined);
    clear(&lastJoined);
    clear(&lastSuffix);
}
}
