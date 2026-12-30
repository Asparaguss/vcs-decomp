#include "../session_clock/session.hpp"
#include "../vectors/placement.hpp"
namespace clean_session_handlers {
using clean_session::Session;
using clean_session::Byte;
using clean_session::U;
struct Dispatch;
// Only the address is stored. No indirect call signature is assumed.
struct Routine;
struct Handler {
    U references;
    const Dispatch* dispatch;
    const Routine* callback;
};
typedef char validHandler[sizeof(Handler)==12?1:-1];
// The setter spills its word key into the caller argument area.
// Keep the shared owner above those four words throughout registration.
struct RegistrationCall {
    U callArea[4];
    Handler* owner;
};
typedef char validCall[sizeof(RegistrationCall)==20?1:-1];
extern "C" {
extern Session storage_08bc8fc0;
extern const Dispatch referenceDispatch,handlerDispatch;
void* reserveObject(U);
void deleteObject_08abe2c0(void*);
void setSessionHandler(Session*,int,Handler**);
extern signed char sessionEvent_08bb4437;
extern signed char sessionEvent_08bb4373;
extern signed char sessionEvent_08bb4015;
extern signed char sessionEvent_08bb4014;
extern signed char sessionEvent_08bb4438;
extern signed char sessionEvent_08bb4439;
extern signed char sessionEvent_08bb443a;
extern signed char sessionEvent_08bb3f74;
extern signed char sessionEvent_08bb443b;
extern signed char sessionEvent_08bb443c;
extern Byte timerMessage;
extern Byte selectionMessage;
extern signed char sessionEvent_08bb443f;
extern signed char sessionEvent_08bb3f49;
extern signed char sessionEvent_08bb4305;
extern signed char sessionEvent_08bb430a;
extern signed char sessionEvent_08bb4306;
extern signed char sessionEvent_08bb4307;
extern signed char sessionEvent_08bb4308;
extern signed char sessionEvent_08bb3ce0;
extern signed char sessionEvent_08bb3e51;
extern signed char sessionEvent_08bb4309;
extern signed char sessionEvent_08bb430b;
extern signed char sessionEvent_08bb430d;
extern signed char sessionEvent_08bb430e;
extern signed char sessionEvent_08bb4371;
extern signed char sessionEvent_08bb4370;
extern signed char sessionEvent_08bb4372;
extern signed char sessionEvent_08bb4334;
extern signed char sessionEvent_08bb4304;
extern signed char sessionEvent_08bb3c2c;
extern signed char sessionEvent_08bb4444;
extern signed char sessionEvent_08bb4442;
extern signed char sessionEvent_08bb4443;
extern signed char sessionEvent_08bb4448;
extern signed char sessionEvent_08bb4449;
extern signed char sessionEvent_08bb3f48;
extern signed char sessionEvent_08bb4441;
extern signed char sessionEvent_08bb430c;
extern signed char sessionEvent_08bb3bcc;
extern signed char sessionEvent_08bb3bcd;
extern signed char sessionEvent_08bb4445;
extern signed char sessionEvent_08bb3f09;
extern signed char sessionEvent_08bb4440;
extern signed char sessionEvent_08bb4446;
extern signed char sessionEvent_08bb4447;
extern const Routine handler_08a36d90;
extern const Routine handler_08a36e78;
extern const Routine handler_08a36ecc;
extern const Routine handler_08a36f24;
extern const Routine handler_08a36f60;
extern const Routine handler_08a37040;
extern const Routine handler_08a370e0;
extern const Routine handler_08a3716c;
extern const Routine handler_08a37318;
extern const Routine handler_08a373d0;
extern const Routine handler_08a37470;
extern const Routine handler_08a374ec;
extern const Routine handler_08a37518;
extern const Routine handler_088e5190;
extern const Routine handler_08a43df4;
extern const Routine handler_08a403e0;
extern const Routine handler_08a3fc44;
extern const Routine handler_08a400d4;
extern const Routine handler_08a3fdd4;
extern const Routine handler_0887ffc8;
extern const Routine handler_088918dc;
extern const Routine handler_08a3ffc0;
extern const Routine handler_08a4072c;
extern const Routine handler_08a40984;
extern const Routine handler_08a44600;
extern const Routine handler_08a0aeb8;
extern const Routine handler_08a0ade0;
extern const Routine handler_08a0b214;
extern const Routine handler_089e95b0;
extern const Routine handler_089d0498;
extern const Routine handler_08a37600;
extern const Routine handler_08a377a4;
extern const Routine handler_08a37870;
extern const Routine handler_08a37a10;
extern const Routine handler_08a3fa50;
extern const Routine handler_08a3faac;
extern const Routine handler_088e2918;
extern const Routine handler_08a37bb8;
extern const Routine handler_089d4ac4;
extern const Routine handler_08825204;
extern const Routine handler_08825280;
extern const Routine handler_08a37ce0;
extern const Routine handler_08a37540;
extern const Routine handler_08a37d80;
extern const Routine handler_08a37d90;
extern const Routine handler_08a37e2c;
}

struct Registry {
    static int eventKey(Byte* value)
    {
        // The existing message globals also serve as signed event keys.
        return *reinterpret_cast<signed char*>(value);
    }

    static void registerHandler(Session* session,int key,const Routine* callback,Handler** out)
    {
        Handler* selected=0;
        void* memory=reserveObject(sizeof(Handler));
        if(memory){
            Handler* node=new (memory) Handler;
            node->dispatch=&referenceDispatch;
            node->references=0;
            node->dispatch=&handlerDispatch;
            node->callback=callback;
            selected=node;
        }
        *out=selected;
        if(*out)++(*out)->references;
        setSessionHandler(session,key,out);
        Handler* local=*out;
        if(local && --local->references==0)deleteObject_08abe2c0(local);
    }
};

extern "C" void registerSessionHandlers()
{
    Session* session=&storage_08bc8fc0;
    RegistrationCall call;
    Registry::registerHandler(session,sessionEvent_08bb4437,&handler_08a36d90,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4373,&handler_08a36e78,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4015,&handler_08a36ecc,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4014,&handler_08a36f24,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4438,&handler_08a36f60,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4439,&handler_08a37040,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb443a,&handler_08a370e0,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3f74,&handler_08a3716c,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb443b,&handler_08a37318,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb443c,&handler_08a373d0,&call.owner);
    Registry::registerHandler(session,Registry::eventKey(&timerMessage),&handler_08a37470,&call.owner);
    Registry::registerHandler(session,Registry::eventKey(&selectionMessage),&handler_08a374ec,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb443f,&handler_08a37518,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3f49,&handler_088e5190,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4305,&handler_08a43df4,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb430a,&handler_08a403e0,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4306,&handler_08a3fc44,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4307,&handler_08a400d4,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4308,&handler_08a3fdd4,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3ce0,&handler_0887ffc8,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3e51,&handler_088918dc,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4309,&handler_08a3ffc0,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb430b,&handler_08a4072c,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb430d,&handler_08a40984,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb430e,&handler_08a44600,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4371,&handler_08a0aeb8,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4370,&handler_08a0ade0,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4372,&handler_08a0b214,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4334,&handler_089e95b0,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4304,&handler_089d0498,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3c2c,&handler_08a37600,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4444,&handler_08a377a4,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4442,&handler_08a37870,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4443,&handler_08a37a10,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4448,&handler_08a3fa50,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4449,&handler_08a3faac,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3f48,&handler_088e2918,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4441,&handler_08a37bb8,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb430c,&handler_089d4ac4,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3bcc,&handler_08825204,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3bcd,&handler_08825280,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4445,&handler_08a37ce0,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb3f09,&handler_08a37540,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4440,&handler_08a37d80,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4446,&handler_08a37d90,&call.owner);
    Registry::registerHandler(session,sessionEvent_08bb4447,&handler_08a37e2c,&call.owner);
}
}
