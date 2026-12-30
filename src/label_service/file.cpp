#include "file.hpp"
#include "../text/types.hpp"
#include "../readers/async_io.hpp"
namespace clean_heap {
extern "C" void freeObject(Byte*);
extern "C" void releaseImage(Heap*,void*);
}
namespace clean_text {
extern "C" {
extern char emptyText;
Text* joinText(Text*,const char*,U,const char*,U);
void assignText(Text*,const char*,U);
U stringBytes(const char*);
}
}
namespace clean_labels {
using namespace clean_heap;
using namespace clean_text;
using namespace clean_read;
extern "C" {
extern Text streamDirectory;
// GP 08bb44fc is the data member of the 8-byte streamDirectory at 08bb44f8.
extern char* streamDirectoryData;
void empty_08941910();
static inline void clearTemporary(Text* name)
{
    if(name->data!=&emptyText)releaseImage(&mainHeap,reinterpret_cast<Byte*>(name->data));
}
int readGameStream(void*,U,U,Stream*);
int readLabelBytes(Stream* file,void* out,U bytes)
{
    return readGameStream(out,1,bytes,file);
}
static inline Stream* newStream(U channel)
{
    Stream* file=static_cast<Stream*>(reserveObject(sizeof(Stream)));
    file->channel=channel;
    file->base=-1; // First access triggers a refill before valid is used.
    file->position=0;
    file->buffer=0;
    return file;
}
// Mode reaches the entry but the channel is always opened for reading.
Stream* openGameStream(const char* path,const char*)
{
    Text joined;
    Text name;
    char* initial=&emptyText;
    name.count=0;
    name.data=initial;
    joinText(&joined,streamDirectoryData,streamDirectory.count,path,stringBytes(path));
    assignText(&name,joined.data,joined.count);
    clearTemporary(&joined);
    U channel=openReadChannel(name.data);
    if(channel){
        Stream* file=newStream(channel);
        clearTemporary(&name);
        return file;
    }
    clearTemporary(&name);
    return 0;
}
int closeGameStream(Stream* file)
{
    int result=1;
    closeChannel(file->channel);
    freeArray(file->buffer);
    freeObject(reinterpret_cast<Byte*>(file));
    return result;
}
void setFileDirectory(const char* path)
{
    assignText(&streamDirectory,path,path?stringBytes(path):0);
    empty_08941910();
}
}
}
