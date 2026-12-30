#include "manager.hpp"
namespace clean_read {
extern "C" {
Reader* channelManager(){return reader();}
Reader* ensureChannels(){reader();return channelManager();}
U openReadChannel(const char* path){return acquireChannel(reader(),path);}
void closeChannel(U handle){returnChannel(reader(),handle);}
int seekImage(U handle,U offset,int origin){return seekPosition(reader(),handle,offset,origin);}
U readChannelSize(U handle){return channelLength(reader(),handle);}
U readChannelPosition(U handle){return channelPosition(reader(),handle);}
int readChannel(U handle,void* data,U count){return blockingRead(reader(),handle,data,count);}
U requestRead(U handle,void* data,U count,int delay,Callback callback,U movable){
    Byte mode=Byte(movable); return queueRead(reader(),reinterpret_cast<Channel*>(handle),data,count,delay,callback,mode);
}
void cancelRead(U key){cancelTicket(reader(),reinterpret_cast<Ticket*>(key));}
int readResult(U key,int* result){return pollTicket(reader(),reinterpret_cast<Ticket*>(key),result);}
int waitArchiveRead(U key){return waitTicket(reader(),reinterpret_cast<Ticket*>(key));}
void expediteRead(U key){expediteTicket(reader(),key);}
int pendingReads(){return hasPendingReads(reader());}
Byte readBlocked(){return readerBlocked(reader());}
Byte readerState(){return readByte_08939a18(reinterpret_cast<const Byte*>(reader()));}
void yieldRead(){waitReadIdle(reader());}
void tagRead(U key,const char* label){empty_08939a10(reader(),key,label);}
void setReadPause(Byte pause,Byte block){pauseReads(reader(),pause,block);}
}
}
