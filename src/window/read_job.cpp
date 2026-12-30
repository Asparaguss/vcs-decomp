#include "window.hpp"
namespace clean_slots {
extern "C" void startRead(World* w,const Job* job){
    if(!job)return;
    switch(job->kind){
        case 1:readPrimary(w,static_cast<Request*>(job->row));break;
        case 2:readSecondary(w,static_cast<Area*>(job->row));break;
        default: break;
    }
}
}
