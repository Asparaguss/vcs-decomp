#include "session_area.hpp"
extern "C" void resetSessionArea(Session*){
    writeByte_0882e99c(area(),0);
    escapeStreamLock=0;
    if(!readByte_0882e9b4(area())){
        loadMenuResources(area());
        writeByte_0882e9ac(area(),0);
        resetMenuState(area(),1);
        writeByte_0882e9ac(area(),1);
        setSessionPage(area(),firstSessionPage);
        clearByte_0882e98c(area());
    }
    if(!connected(hub()))constant_088739e4(service());
}
