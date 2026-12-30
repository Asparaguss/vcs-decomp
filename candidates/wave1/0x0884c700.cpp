// Candidate reconstruction for 0x0884c700.
// Thin forwarder: calls a service routine with a small-data global pointer.
extern "C" void target_0884c700(void*);
extern void* service_08bb345c;
extern "C" void forward_0884c700(){
    target_0884c700(service_08bb345c);
}
