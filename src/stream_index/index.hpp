#ifndef VCS_STREAM_INDEX_HPP
#define VCS_STREAM_INDEX_HPP
#include "../readers/async_io.hpp"
namespace clean_index {
using clean_read::openReadChannel;
using clean_read::closeChannel;
using clean_read::seekImage;
using clean_read::readChannel;
typedef unsigned U;
typedef long long Offset;
typedef unsigned char Byte;
struct Record {U sector;int sectors;char name[24];};
struct Archive {Record* records;int capacity,count;};
struct Path {U channel;};
typedef char sizes[sizeof(Record)==32 && sizeof(Archive)==12 ? 1 : -1];
extern "C" {
extern const char characterFlags[];
extern const char hostLabel,discLabel,prfatLabel,msLabel;
int comparePathPrefix(const char*,const char*,U);
int findArchiveEntry(Archive*,const char*,U*,int*);
int openPath(Path*,const char*);
int releasePath(Path*);
int readPath(Path*,void*,U);
Offset seekPath(Path*,Offset,int);
}
}
#endif
