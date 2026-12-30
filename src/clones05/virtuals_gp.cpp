// The compiler emits its own SNC virtual call sequence.
// Unobserved virtual slots and actual type names are provisional.
struct OwnedObject {
    unsigned tag;
    virtual ~OwnedObject();
};
extern "C" {


void deleteOwned_0882384c(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_08825d44(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_0886bcc0(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_089654c4(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_089ce390(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_089d28a0(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_089f73f0(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_08a3ec64(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_08aa4b0c(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_08b1bde0(void*,OwnedObject* p){
    delete p;
}

void deleteOwned_08b1e794(void*,OwnedObject* p){
    delete p;
}

struct Record_08b3f3ac {
    unsigned char state[36];
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
};
void dispatchVirtual4_08b3f3ac(Record_08b3f3ac* p){
    p->method4();
}

struct Record_08b50320 {
    unsigned char state[36];
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
};
void dispatchVirtual4_08b50320(Record_08b50320* p){
    p->method4();
}
}
