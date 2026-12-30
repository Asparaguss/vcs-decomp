#include "source.hpp"
#include "../collision/collision_exact.hpp"
namespace clean_heap {
extern "C" {
void freeObject(Byte*);
void* copyImage(void*,const void*,U);
}
}
namespace vcs {namespace clean_collision {
extern "C" NameEntry* findPathEntry(const char*);
}}
namespace clean_labels {
extern "C" {
Stream* openGameStream(const char*,const char*);
int closeGameStream(Stream*);
int seekFilePosition(Stream*,U,int);
int readGameStream(void*,U,U,Stream*);

char* strcpy(char*,const char*);
extern const char defaultDirectory[24];
void setFileDirectory(const char*);
char* appendDirectory(char*,const char*);
void initFileDirectory()
{
    setFileDirectory(defaultDirectory);
}
int findFileSector(const char* name,U* sector,U* bytes)
{
    char path[256];
    strcpy(path,"DISC0:/PSP_GAME/USRDIR/");
    appendDirectory(path,name);
    vcs::clean_collision::setCase(path);
    vcs::clean_collision::NameEntry* entry=vcs::clean_collision::findPathEntry(path);
    if(!entry)return 0;
    *bytes=entry->length;
    *sector=entry->offset;
    return 1;
}
Source* openSource(int type,U flags,void* input)
{
    char mode[8];
    if(type==2){
        char* dest=mode;
        if(flags&1)*dest++='r';
        if(flags&2)*dest++='w';
        *dest++='b';
        *dest=0;
        input=openGameStream(static_cast<const char*>(input),mode);
        if(!input)return 0;
        type=1;
    }
    if(type==1){
        Source* source=static_cast<Source*>(reserveObject(sizeof(Source)));
        source->type=1;
        source->flags=flags;
        source->file=static_cast<Stream*>(input);
        return source;
    }else if(type==3){
        Source* source=static_cast<Source*>(reserveObject(sizeof(Source)));
        source->type=3;
        source->flags=flags;
        source->data=static_cast<MemorySource*>(input)->data;
        source->length=static_cast<MemorySource*>(input)->bytes;
        source->position=0;
        return source;
    }
    return 0;
}
int closeSource(Source* source,void*)
{
    if(source){
        if(source->type==1){
            closeGameStream(source->file);
            freeObject(reinterpret_cast<Byte*>(source));
            return 1;
        }else if(source->type==3){
            freeObject(reinterpret_cast<Byte*>(source));
            return 1;
        }
    }else return 1;
    return 0;
}
Source* skipSource(Source* source,U bytes)
{
    if(source->type==1){
        seekFilePosition(source->file,bytes,1);
        return source;
    }else if(source->type==3){
        U available=source->length-source->position;
        if(bytes>available)bytes=available;
        source->position+=bytes;
        return source;
    }
    return 0;
}
U readSource(Source* source,void* dest,U bytes)
{
    if(source->type==1)return readGameStream(dest,1,bytes,source->file);
    else if(source->type==3){
        U available=source->length-source->position;
        if(bytes>available)bytes=available;
        copyImage(dest,source->data+source->position,bytes);
        source->position+=bytes;
        return bytes;
    }
    return 0;
}
}
}
