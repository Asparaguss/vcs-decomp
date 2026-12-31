#include "../../src/vectors/store.hpp"
namespace clean_vectors {
extern "C" Kind zeroByte_088b95ec();
}
namespace text_append {
using namespace clean_vectors;
// Growable character buffer: [first,end) holds the text, *end is the
// terminator and limit is one past the allocation.
struct Text {
    char *first,*end,*limit;
    U size() const { return end-first; }
    U capacity() const { return (limit-first)-1; }
    U maximum() const { return U(-1)-1; }
};
extern "C" void invalidBuffer(Text*);

// Helpers are class members so that -g does not emit out-of-line copies.
struct TextSteps {
    static void* getBytes(U bytes)
    {
        void* p=allocateBytes(bytes);
        if(!p)p=retryAllocation(bytes);
        return p;
    }
    static char* storage(U count)
    {
        return count?static_cast<char*>(getBytes(count)):0;
    }
    static void release(char* p)
    {
        if(p)releaseBytes(reinterpret_cast<Byte*>(p));
    }
    static int measure(const char* const& first,const char* const& last,const Kind&)
    {
        return last-first;
    }
    static int measure(const char* const& first,const char* const& last)
    {
        const Kind& tag=Kind();
        return measure(first,last,tag);
    }
    static const U& greaterCount(const U& a,const U& b)
    {
        return a<b?b:a;
    }
    // The guest retains the copies of the empty category objects.
    static Kind selectKind(){return Kind();}
    static void checkCopy(const Kind& type){Kind copy(type);(void)copy;}
    static char* transfer(char* first,char* last,char* dest,const Kind&)
    {
        if(last==first)return dest;
        U bytes=last-first;
        return static_cast<char*>(moveStorage(dest,first,bytes))+bytes;
    }
    static char* copyRange(char* first,char* last,char* dest,const Kind&)
    {
        return transfer(first,last,dest,(checkCopy(Kind()),zeroByte_088b95ec()));
    }
    static char* copyValues(char* first,char* last,char* dest,const Kind&)
    {
        return copyRange(first,last,dest,selectKind());
    }
    static char* createRange(char* first,char* last,char* dest)
    {
        const Kind& tag=Kind();
        return copyValues(first,last,dest,tag);
    }
    static char* createRange(const char* first,const char* last,char* dest)
    {
        if(last==first)return dest;
        U bytes=last-first;
        return static_cast<char*>(moveStorage(dest,first,bytes))+bytes;
    }
    static void assign(char& to,const char& from){to=from;}
    static void terminate(char* p,const Kind&){*p=0;}
    static void terminate(char* p){terminate(p,Kind());}
};

// Append the characters in [first,last) and keep the text terminated.
extern "C" Text* appendRange_088b8720(Text* self,const char* first,const char* last)
{
    if(first!=last){
        const U old=self->size();
        int n=TextSteps::measure(first,last);
        if(U(n)>self->maximum() || old>self->maximum()-U(n))invalidBuffer(self);
        if(old+n>self->capacity()){
            const U count=old+TextSteps::greaterCount(old,U(n))+1;
            char* fresh=TextSteps::storage(count);
            char* end=fresh;
            end=TextSteps::createRange(self->first,self->end,fresh);
            end=TextSteps::createRange(first,last,end);
            TextSteps::terminate(end);
            TextSteps::release(self->first);
            self->first=fresh;
            self->end=end;
            self->limit=fresh+count;
        }else{
            char* dest=self->end+1;
            const char* next=first;
            ++next;
            TextSteps::createRange(next,last,dest);
            TextSteps::terminate(self->end+n);
            TextSteps::assign(*self->end,*first);
            self->end+=n;
        }
    }
    return self;
}
}
