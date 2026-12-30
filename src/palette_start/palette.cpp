#include "../vehicle_paint/vehicle_paint.hpp"
#include "../memory/allocator.hpp"
#include "../vectors/placement.hpp"

extern "C" {
void* getRegistry_08a06930();
void attachService_08a06918(void*,void*);
extern const unsigned vtable_08ba8fdc[];
}

namespace clean_vehicle {
typedef char checkedServiceLayout[sizeof(PaletteService)==12 && sizeof(U)==sizeof(void*) ? 1 : -1];

extern "C" void createPaletteService()
{
    PaletteService* result=0;
    void* storage=clean_heap::reserveObject(sizeof(PaletteService));
    if(storage){
        PaletteService* service=new(storage) PaletteService;
        service->prefix[1]=reinterpret_cast<U>(vtable_08ba8fdc);
        result=service;
    }
    service_08bb3430=result;
    void* registry=getRegistry_08a06930();
    attachService_08a06918(registry,service_08bb3430);
}
}
