#include "../script_state/script_state.hpp"
namespace clean_script_input {
using namespace clean_script_state;
struct Stream {
    U remaining;
    const char* next;
    const char* (*read)(State*,void*,U*);
    void* opaque;
    const char* label;
};
struct Buffer { char* data; U bytes; };
// The lexical cursor and line are the first two words. The token fields,
// lookahead and current builder are opaque here.
struct Scanner {
    int current,line;
    U pending[6];
    State* state;
    Stream* stream;
    Buffer* buffer;
    void* source;
};
typedef char SizesStream[sizeof(Scanner)==48 && sizeof(Stream)==20 && sizeof(Buffer)==8 ? 1:-1];

extern "C" {
int fillScriptStream(Stream*);
char* reserveScriptBuffer(State*,Buffer*,U);
void reportScriptLexeme(Scanner*,const char*,int);
int parseScriptNumber(const char*,float*);
extern const char characterFlags[],ambiguousScriptNumber[],malformedScriptNumber[];
}
struct Input {
    static inline void advance(Scanner* s){
        s->current=s->stream->remaining-- ? (*s->stream->next++ & 255) : fillScriptStream(s->stream);
    }
    static inline void room(Scanner* s,U n){
        if(s->buffer->bytes<n+5)reserveScriptBuffer(s->state,s->buffer,n+32);
    }
};

// The input cursor is EOF (-1) or an unsigned byte. Table slot zero covers EOF.
// A consumed leading point is supplied separately. The stream and buffer
// remain valid across callbacks and all growth requests fit the word size.
extern "C" void scanScriptNumber(Scanner* s,int leadingPoint,float* result)
{
    U n=0;
    Input::room(s,n);
    if(leadingPoint)s->buffer->data[n++]='.';
    while((characterFlags+1)[s->current]&4){
        Input::room(s,n);
        s->buffer->data[n++]=s->current;
        Input::advance(s);
    }
    if(s->current=='.'){
        s->buffer->data[n++]=s->current;
        Input::advance(s);
        if(s->current=='.'){
            s->buffer->data[n++]=s->current;
            Input::advance(s);
            s->buffer->data[n++]=0;
            reportScriptLexeme(s,ambiguousScriptNumber,286);
        }
    }
    while((characterFlags+1)[s->current]&4){
        Input::room(s,n);
        s->buffer->data[n++]=s->current;
        Input::advance(s);
    }
    if(s->current=='e'||s->current=='E'){
        s->buffer->data[n++]=s->current;
        Input::advance(s);
        if(s->current=='+'||s->current=='-'){
            s->buffer->data[n++]=s->current;
            Input::advance(s);
        }
        while((characterFlags+1)[s->current]&4){
            Input::room(s,n);
            s->buffer->data[n++]=s->current;
            Input::advance(s);
        }
    }
    s->buffer->data[n]=0;
    if(!parseScriptNumber(s->buffer->data,result))
        reportScriptLexeme(s,malformedScriptNumber,286);
}
}
