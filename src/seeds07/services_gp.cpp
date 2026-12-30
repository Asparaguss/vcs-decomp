// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
namespace clean_empire {struct Hud;}
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
struct Axes {float x,y,z;};
struct Owner { U matrix[16];void* owned;U state,flags; };
extern "C" {
extern U cleanup_08bae9bc;
void createService_08b65a54();
void createService_08b671d4();
U queryService_088053d0(void*);
void registerHandler_08b60680(U*);
void loadEmpireHud(clean_empire::Hud*);
extern void* service_08bb3440;
extern clean_empire::Hud* service_08bb3460;
void setupInstance_089b6b10(void*);
extern Manager storage_08bc9160;

U serviceValue_08805310(){
    if(!service_08bb3440)createService_08b65a54();
    return queryService_088053d0(service_08bb3440);
}

U serviceAction_0887eb38(){
    if(!service_08bb3460)createService_08b671d4();
    loadEmpireHud(service_08bb3460);
    return 0;
}

void initializeAndRegister_089b9a94(){
    setupInstance_089b6b10(&storage_08bc9160);
    registerHandler_08b60680(&cleanup_08bae9bc);
}
}
