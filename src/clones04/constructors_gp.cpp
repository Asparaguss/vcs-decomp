namespace clean_slots {struct World;}
// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
void attachService_08a06918(void*,void*);
void* getRegistry_08a06930();
void initializeBase_08806200(void*);
void initializeBase_0880feac(void*);
void initializeBase_0884c764(void*);
void initializeBase_0886ed40(void*);
void initializeBase_08873c40(void*);
void initializeBase_08885304(void*);
void initializeBase_0889e664(void*);
void initializeBase_088b6f88(void*);
void initializeBase_088c5928(void*);
void initializeBase_08939ce4(void*);
clean_slots::World* constructWorld(clean_slots::World*);
void initializeBase_089750ec(void*);
void initializeBase_089ba4a0(void*);
void initializeBase_089c6328(void*);
void initializeBase_08a52b60(void*);
void initializeBase_08a55458(void*);
void* reserveObject_08abe278(U);
extern void* service_08bb3438;
extern void* service_08bb343c;
extern void* service_08bb3440;
extern void* service_08bb3444;
extern void* service_08bb3448;
extern void* service_08bb344c;
extern void* service_08bb3450;
extern void* service_08bb3454;
extern void* service_08bb3458;
extern void* service_08bb345c;
extern void* service_08bb3460;
extern void* service_08bb3464;
extern void* service_08bb3468;
extern void* service_08bb346c;
extern void* service_08bb3470;
extern void* service_08bb3474;

void createService_08b657e8(){
    void* result=0;
    void* object=reserveObject_08abe278(11256);
    if(object){
        initializeBase_089ba4a0(object);
        result=object;
    }
    service_08bb3438=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3438);
}

void createService_08b65844(){
    void* result=0;
    void* object=reserveObject_08abe278(6912);
    if(object){
        initializeBase_0880feac(object);
        result=object;
    }
    service_08bb343c=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb343c);
}

void createService_08b65a54(){
    void* result=0;
    void* object=reserveObject_08abe278(64);
    if(object){
        initializeBase_08806200(object);
        result=object;
    }
    service_08bb3440=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3440);
}

void createService_08b65ab0(){
    void* result=0;
    void* object=reserveObject_08abe278(24);
    if(object){
        initializeBase_089750ec(object);
        result=object;
    }
    service_08bb3444=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3444);
}

void createService_08b65b0c(){
    void* result=0;
    void* object=reserveObject_08abe278(11776);
    if(object){
        constructWorld(static_cast<clean_slots::World*>(object));
        result=object;
    }
    service_08bb3448=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3448);
}

void createService_08b65d8c(){
    void* result=0;
    void* object=reserveObject_08abe278(3188);
    if(object){
        initializeBase_08a55458(object);
        result=object;
    }
    service_08bb344c=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb344c);
}

void createService_08b65de8(){
    void* result=0;
    void* object=reserveObject_08abe278(36);
    if(object){
        initializeBase_08a52b60(object);
        result=object;
    }
    service_08bb3450=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3450);
}

void createService_08b65e44(){
    void* result=0;
    void* object=reserveObject_08abe278(80);
    if(object){
        initializeBase_089c6328(object);
        result=object;
    }
    service_08bb3454=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3454);
}

void createService_08b66b84(){
    void* result=0;
    void* object=reserveObject_08abe278(428);
    if(object){
        initializeBase_08873c40(object);
        result=object;
    }
    service_08bb3458=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3458);
}

void createService_08b66dbc(){
    void* result=0;
    void* object=reserveObject_08abe278(176);
    if(object){
        initializeBase_0884c764(object);
        result=object;
    }
    service_08bb345c=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb345c);
}

void createService_08b671d4(){
    void* result=0;
    void* object=reserveObject_08abe278(36);
    if(object){
        initializeBase_0886ed40(object);
        result=object;
    }
    service_08bb3460=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3460);
}

void createService_08b67230(){
    void* result=0;
    void* object=reserveObject_08abe278(20);
    if(object){
        initializeBase_08885304(object);
        result=object;
    }
    service_08bb3464=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3464);
}

void createService_08b68290(){
    void* result=0;
    void* object=reserveObject_08abe278(60);
    if(object){
        initializeBase_088b6f88(object);
        result=object;
    }
    service_08bb3468=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3468);
}

void createService_08b6833c(){
    void* result=0;
    void* object=reserveObject_08abe278(16);
    if(object){
        initializeBase_0889e664(object);
        result=object;
    }
    service_08bb346c=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb346c);
}

void createService_08b6a238(){
    void* result=0;
    void* object=reserveObject_08abe278(12);
    if(object){
        initializeBase_088c5928(object);
        result=object;
    }
    service_08bb3470=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3470);
}

void createService_08b6b650(){
    void* result=0;
    void* object=reserveObject_08abe278(6928);
    if(object){
        initializeBase_08939ce4(object);
        result=object;
    }
    service_08bb3474=result;
    attachService_08a06918(getRegistry_08a06930(),service_08bb3474);
}
}
