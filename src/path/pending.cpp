#include "../archive/archive.hpp"
namespace vcs { namespace archive {
extern "C" U countLinks(const Link* head){
    const Pending* start=reinterpret_cast<const Pending*>(reinterpret_cast<const Byte*>(head)-reinterpret_cast<U>(&reinterpret_cast<Pending*>(0)->link));
    const Pending* p=reinterpret_cast<const Pending*>(head->next);
    U n=0;
    while(p!=start){
        p=reinterpret_cast<const Pending*>(p->link.next);
        ++n;
    }
    return n;
}
} }
