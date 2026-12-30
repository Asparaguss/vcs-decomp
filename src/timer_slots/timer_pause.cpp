#include "timer_slots.hpp"
namespace clean_clients {
extern "C" int scriptPauseTimer(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){
        client_08bf9ae0.paused=1;
        goto done;
    }
    client_08bf9ae0.paused=0;
done:
    return 0;
}
}
