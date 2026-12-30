namespace clean_packets {
typedef unsigned U;
struct Ring;
struct Decode {
    int length;
    U semaphore;
    Ring* ring;
    int* status;
};
enum State { Reading=0,Failed=1,Ready=2,Stopped=255 };
extern "C" {
    extern int decodeStatus;
    extern U mainThread;
    extern const char decodeSleepName[]; // "decode_sleep_sema"
    U newSemaphore(const char*,U,int,int,void*);
    int deleteSemaphore(U);
    U currentThread();
    int waitDecodeSemaphore(U,int,U*);
    int serviceEvents();
    int packetRoom(Ring*);
    int freePackets(Decode*);
}

// 08aaf568
extern "C" int initDecode(Decode* d,Ring* ring) {
    d->ring=ring;
    d->status=&decodeStatus;
    d->semaphore=newSemaphore(decodeSleepName,0,0,1,0);
    return 0;
}

// 08aaf5b8
extern "C" int beginDecode(Decode* d,int bytes) {
    *d->status=Reading;
    d->length=bytes;
    return 0;
}

// 08aaf5cc
extern "C" int decodeState(Decode* d) {return *d->status;}

// 08aaf5d8
extern "C" int finishDecode(Decode* d) {
    deleteSemaphore(d->semaphore);
    return 0;
}

// 08aaf5f8
extern "C" void waitDecode(Decode* d) {
    if(currentThread()==mainThread) {
        U timeout=5000;
        serviceEvents();
        int result=waitDecodeSemaphore(d->semaphore,1,&timeout);
        while(result==int(0x800201a8)) {
            serviceEvents();
            timeout=5000;
            result=waitDecodeSemaphore(d->semaphore,1,&timeout);
        }
    } else waitDecodeSemaphore(d->semaphore,1,0);
}

// 08aaf6a0
extern "C" int decodeReady(Decode* d) {return *d->status==Ready;}

// 08aaf6b4
extern "C" int decodeFull(Decode* d) {return *d->status==Ready || !freePackets(d);}

// 08aaf6fc
extern "C" int stopDecode(Decode* d) {*d->status=Stopped;return 0;}

// 08aaf710
extern "C" int freePackets(Decode* d) {return packetRoom(d->ring);}
}
