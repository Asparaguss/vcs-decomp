// The compiler emits its own SNC virtual call sequence.
// Unobserved virtual slots and actual type names are provisional.
struct OwnedObject {
    unsigned tag;
    virtual ~OwnedObject();
};
extern "C" {


void deleteOwned_0881b100(void*,OwnedObject* p){
    delete p;
}

struct Record_0884edb0 {
    unsigned char state[36];
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
};
void dispatchVirtual4_0884edb0(Record_0884edb0* p){
    p->method4();
}

struct Record_08a7a638 {
    unsigned char state[92];
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
    virtual void method8();
    virtual void method9();
    virtual void method10();
    virtual void method11();
    virtual void method12();
    virtual void method13();
    virtual void method14();
    virtual void method15();
    virtual void method16();
};
void dispatchVirtual16_08a7a638(Record_08a7a638* p){
    p->method16();
}

struct Record_08b2477c {
    unsigned char state[8];
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
};
void dispatchVirtual7_08b2477c(Record_08b2477c* p){
    p->method7();
}
}
