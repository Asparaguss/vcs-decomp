#ifndef VCS_CLEAN_ASYNC_IO_HPP
#define VCS_CLEAN_ASYNC_IO_HPP
namespace clean_read {
typedef unsigned U;
extern "C" {
int seekImage(U,U,int);
int readChannel(U,void*,U);
U openReadChannel(const char*);
void closeChannel(U);
U readChannelSize(U);
U readChannelPosition(U);
void cancelRead(U);
int readResult(U,int*);
int waitArchiveRead(U);
U requestRead(U,void*,U,int,void(*)(U),U);
void tagRead(U,const char*);
}
}
#endif
