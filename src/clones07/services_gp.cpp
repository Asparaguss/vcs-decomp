namespace clean_empire {struct Hud;}
// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
struct Axes {float x,y,z;};
struct Owner { U matrix[16];void* owned;U state,flags; };
extern "C" {
extern U cleanup_08bae9d0;
extern U cleanup_08baf730;
extern U cleanup_08bb01cc;
extern U cleanup_08bb1220;
extern U cleanup_08bb2bb8;
void createService_08b65844();
void createService_08b65b0c();
void createService_08b66b84();
void createService_08b66dbc();
void createService_08b671d4();
U passToService_089563c0(void*,U);
U queryService_088736e8(void*);
U queryService_0887394c(void*);
void registerHandler_08b60680(U*);
void runService_0880dcb8(void*);
void runService_0884c8f8(void*);
void clearEmpireHud(clean_empire::Hud*);
void delayEmpireRelease(clean_empire::Hud*);
void runService_08b3b948(void*);
extern void* service_08bb343c;
extern void* service_08bb3448;
extern void* service_08bb3458;
extern void* service_08bb345c;
extern clean_empire::Hud* service_08bb3460;
void setupInstance_08887cfc(void*);
void setupInstance_089b9c54(void*);
void setupInstance_089f4f38(void*);
void setupInstance_08adadfc(void*);
void setupInstance_08b20bec(void*);
extern Manager storage_08bc7230;
extern Manager storage_08bc8fc0;
extern Manager storage_08bcfc10;
extern Manager storage_08c65bb0;
extern Manager storage_08e80930;

U serviceParameter_08953990(U param){
    if(!service_08bb3448)createService_08b65b0c();
    return passToService_089563c0(service_08bb3448,param);
}

U serviceParameter_089539cc(U param){
    if(!service_08bb3448)createService_08b65b0c();
    return passToService_089563c0(service_08bb3448,param);
}

U serviceValue_08b1f9dc(){
    if(!service_08bb3458)createService_08b66b84();
    return queryService_0887394c(service_08bb3458);
}

U serviceValue_08b1fa0c(){
    if(!service_08bb3458)createService_08b66b84();
    return queryService_0887394c(service_08bb3458);
}

U serviceValue_08b1fa3c(){
    if(!service_08bb3458)createService_08b66b84();
    return queryService_088736e8(service_08bb3458);
}

U serviceAction_0887eb6c(){
    if(!service_08bb3460)createService_08b671d4();
    delayEmpireRelease(service_08bb3460);
    return 0;
}

U serviceAction_08975678(){
    if(!service_08bb345c)createService_08b66dbc();
    runService_08b3b948(service_08bb345c);
    return 0;
}

U serviceAction_08975efc(){
    if(!service_08bb3460)createService_08b671d4();
    clearEmpireHud(service_08bb3460);
    return 0;
}

U serviceAction_089dd804(){
    if(!service_08bb345c)createService_08b66dbc();
    runService_08b3b948(service_08bb345c);
    return 0;
}

U serviceAction_089dd8f4(){
    if(!service_08bb345c)createService_08b66dbc();
    runService_0884c8f8(service_08bb345c);
    return 0;
}

U serviceAction_08a79a24(){
    if(!service_08bb343c)createService_08b65844();
    runService_0880dcb8(service_08bb343c);
    return 0;
}

void initializeAndRegister_089b9c90(){
    setupInstance_089b9c54(&storage_08bc7230);
    registerHandler_08b60680(&cleanup_08bae9d0);
}

void initializeAndRegister_089f5a34(){
    setupInstance_089f4f38(&storage_08c65bb0);
    registerHandler_08b60680(&cleanup_08baf730);
}

void initializeAndRegister_08a3128c(){
    setupInstance_08adadfc(&storage_08bc8fc0);
    registerHandler_08b60680(&cleanup_08bb01cc);
}

void initializeAndRegister_08aac3c0(){
    setupInstance_08887cfc(&storage_08bcfc10);
    registerHandler_08b60680(&cleanup_08bb1220);
}

void initializeAndRegister_08b21200(){
    setupInstance_08b20bec(&storage_08e80930);
    registerHandler_08b60680(&cleanup_08bb2bb8);
}
}
