// Deleting-destructor style setter for a service object whose vtable is
// installed at offset +4. Mirrors destroyService_088040b8 in the sibling
// seeds.
typedef unsigned U;
struct Record_08804080 {
    void* prefix;
    const U* methods;
};
extern "C" {
extern const U vtable_08ba8f9c[];
void deleteObject_08abe2c0(void*);
void destroyService_08804080(Record_08804080* self, U flags) {
    if (self) {
        self->methods = vtable_08ba8f9c;
        if (flags & 1) deleteObject_08abe2c0(self);
    }
}
}
