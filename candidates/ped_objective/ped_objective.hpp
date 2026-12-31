// Working declarations for processObjective_08ac811c (US v1.03, ai\peds\objectivefunctions.cpp).
// Names with an address suffix are provisional. Offsets are the ones the function uses.
#ifndef PED_OBJECTIVE_HPP
#define PED_OBJECTIVE_HPP

typedef unsigned Word;
typedef unsigned char Byte;
typedef signed char SignedByte;

struct Vec {                             // 16-byte vector; the out-of-line helpers use VFPU
    float x, y, z, w;
    Vec() {}
    Vec(const Vec& from);                // 0x08ac75b0
    Vec(float x, float y, float z);      // 0x08ac759c
    Vec& operator=(const Vec& from);     // 0x08ac7610
    Vec& operator*=(float scale);        // 0x08ac7620
} __attribute__((aligned(16)));
struct Vec2 {
    float x, y;
    Vec2() {}
    Vec2(const Vec& from);               // 0x08ac76c0
};
struct Matrix;
struct Entity;
struct Ped;
struct Vehicle;
struct ListNode;
struct EntityList;
struct Sector;
struct Registry;
struct Anim;
struct ItemRecord;
struct ZoneMap;
struct Zone { char data[0x50]; };
struct ColPoint { char data[0x20]; };
struct Weapon { int type; char pad[24]; };
struct AutoPilot { char data[0x20]; };
struct Controller { char pad[0x9a]; unsigned short field9a; };

struct Stance {                          // what Ped::stance() returns
    char pad00[0x24];
    virtual int action();                // vtable +0x08
};

struct Group {                           // Ped +0x53c
    char pad00[0x70];
    virtual float duration();            // vtable +0x08
};

struct PathNode {                        // 10 bytes
    short x, y;
    SignedByte z;
    char pad5[5];
    Vec position_08ac78a8() const;
    Vec position_08ac78ec() const;
};
struct Paths {
    PathNode* nodes;
    int nearestNode_08976fbc(Vec where, float range, int a, int b, int c, int d, int e, int f);
};

struct ActionEntry { char pad[0x40]; };
struct Actions { char pad[8]; ActionEntry* entries; };
struct Settings_08bb3b04 { char pad[0xa4]; int fieldA4; };

struct PedBase {
    char pad000[0x50];
    Word model;                 // 0x50
    char pad054[8];
    // vtable pointer at 0x5c
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
    virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
    virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25();
    virtual Stance* stance();            // vtable +0xd8
    virtual void slot28(); virtual void slot29();
    virtual void lookAt(void* entity);   // vtable +0xf0
    virtual void stopLooking(int value); // vtable +0xf8
};

struct Ped : PedBase {
    char pad060[0x168];
    Word flags1c8;              // 0x1c8
    Word flags1cc;              // 0x1cc
    Word flags1d0;              // 0x1d0
    Word flags1d4;              // 0x1d4
    char pad1d8[0x8c];
    Byte kind264;               // 0x264
    char pad265[0x17];
    float health;               // 0x27c
    int previousObjective;      // 0x280
    char pad284[0xc];
    Vec seekPosition;           // 0x290
    float heading2a0;           // 0x2a0
    Ped* leader;                // 0x2a4
    char pad2a8[0x1d8];
    Vehicle* vehicle;           // 0x480
    Vehicle* targetVehicle;     // 0x484
    char pad488[0x5c];
    float field4e4;             // 0x4e4
    char pad4e8[0x2c];
    Vehicle* standingOn;        // 0x514
    char pad518[0x1c];
    float headingTolerance;     // 0x534
    char pad538[0x4];
    Group* group;               // 0x53c
    char pad540[0x14];
    int field554;               // 0x554
    char pad558[0x1c];
    Weapon weapons[10];         // 0x574 28 bytes each
    char pad68c[0x28];
    Ped* lookTarget;            // 0x6b4
    char pad6b8[0x8];
    Word timer6c0;              // 0x6c0
    char pad6c4[0x4];
    Word timer6c8;              // 0x6c8
    char pad6cc[0x4];
    Word timer6d0;              // 0x6d0
    char pad6d4[0x4];
    Word timer6d8;              // 0x6d8
    Word timer6dc;              // 0x6dc
    char pad6e0[0xa9];
    SignedByte currentWeapon;   // 0x789
    SignedByte wanderDirection; // 0x78a
    char pad78b[0x8d];
    Word timer818;              // 0x818
    char pad81c[0x14];
    Vec guardPosition;          // 0x830
    float guardRadius;          // 0x840
    char pad844[0x50];
    int objective;              // 0x894
    char pad898[0x1c];
    int state;                  // 0x8b4
    char pad8b8[0x50];
    Byte field908;              // 0x908
    char pad909[0x7];
    int field910;               // 0x910
    char pad914[0x340];
    float fieldC54;             // 0xc54
    Vec routePoint_08910074();
    Vec routeTarget_089105e8();
    Vec formationPosition_08ac5124();
};

struct Vehicle {
    char pad000[0x30];
    Vec position;               // 0x30
    char pad040[0x120];
    void* handling;             // 0x160
    char pad164[0x1c];
    AutoPilot autoPilot;        // 0x180
    char pad1a0[0x93];
    Byte doorFlags;             // 0x233
    char pad234[0x1];
    Byte seats;                 // 0x235
    char pad236[0x30];
    SignedByte flags266;        // 0x266
    SignedByte flags267;        // 0x267
    char pad268[0x2];
    SignedByte flags26a;        // 0x26a
    char pad26b[0x11];
    float health;               // 0x27c
    char pad280[0x3b0];
    static void* operator new(unsigned size);        // 0x08aff2c4
};
struct Bike : Vehicle {                  // 0x630 bytes
    Bike(int model, Byte createdBy);     // 0x08a5a7fc
};
struct Car : Vehicle {                   // 0x780 bytes
    char pad630[0x45];
    SignedByte flags675;                 // 0x675
    char pad676[0x780 - 0x676];
    Car(int model, Byte createdBy, Byte setup);      // 0x08834a84
};
struct PlayerSlot { Ped* ped; char pad[0x15c]; };

extern "C" {
// out-of-line helpers of the original unit (0x08ac740c..0x08ac8114)
float absolute_08ac740c(const float& value);
Vec transform_08ac7434(const Matrix& matrix, const Vec& v);
Vec vecAdd_08ac745c(const Vec& a, const Vec& b);
Vec vecSub_08ac7474(const Vec& a, const Vec& b);
Vec vecScale_08ac748c(const Vec& v, float scale);
int smaller_08ac74a8(const int& a, const int& b);
int larger_08ac74d0(const int& a, const int& b);
float sine_08ac74f4(float angle);
float cosine_08ac7518(float angle);
float arcSine_08ac753c(float value);
float arcCosine_08ac7564(float value);
float absolute_08ac7590(float value);
float vecLength_08ac75c0(const Vec& v);
float vecLength2d_08ac75dc(const Vec& v);
float vecLengthSquared_08ac75f8(const Vec& v);
void empty_08ac763c(Vec* v);
Vec& member_08ac7644(void* self);            // forward
Matrix& identity_08ac764c(void* self);       // matrix
void setPosition_08ac7654(void* self, const Vec& from);
Vec& member_08ac7670(void* self);            // position
void setOrientation_08ac7678(void* self, float x, float y, float z);
Word readWord_08ac76dc();                    // time in milliseconds
float readFloat_08ac76e4();                  // time step
void orFlags_08ac76ec(Anim* anim, unsigned int flags);
int testFlags_08ac76fc(const Anim* anim, int mask);
void writeFloat_08ac770c(Anim* anim, float value);
float readFloat_08ac7714(const Anim* anim);
float duration_08ac771c(const Anim* anim);
int entityKind_08ac7728(const void* self);
int entityKind_08ac773c(const void* self);
int entityKind_08ac7750(const void* self);
int field_08ac7764(const void* self);
void setStatus_08ac7774(void* self, int status);
int field_08ac7794(const void* self);
ListNode* readWord_08ac77a4(EntityList* list);
EntityList* member_08ac77ac(Sector* sector);
int readWord_08ac77b4(const ItemRecord* record);
float readFloat_08ac77bc(const ItemRecord* record);
Sector* sectorAt_08ac77c4(int x, int y, const char* file, int line);
float angleBetween_08ac77f0(float x1, float y1, float x2, float y2);
int random16_08ac7810();
int randomRange_08ac7830(int low, int high);
Vec& member_08ac7930(void* self);            // move speed
float readFloat_08ac7938(const void* self);
int readWord_08ac7940(const Weapon* weapon);
float readFloat_08ac7948(const void* handling);
void writeByte_08ac7950(AutoPilot* pilot, int value);
int readSignedbyte_08ac7958(const AutoPilot* pilot);
void writeByte_08ac7960(AutoPilot* pilot, int value);
void writeByte_08ac7968(AutoPilot* pilot, SignedByte value);
Ped* readWord_08ac7970(const void* vehicle); // driver
int readWord_08ac7978(const void* vehicle);
void writeWord_08ac7980(void* self, int value);
ActionEntry* entry_08ac7988(Actions* table, int index);
int flag4_08ac7998(const ActionEntry* entry);
void* readWord_08ac79a8(const Stance* stance);
Weapon* weapon_08ac79b0(Ped* self);
void* readWord_08ac79cc(const Ped* self);
int& member_08ac79d4(void* self);            // state
int isDead_08ac79dc(const void* ped);
int readWord_08ac7a04(const void* ped);      // move state
int readWord_08ac7a0c(const void* ped);      // ped type
void setFlag_08ac7a14(Ped* self, bool on);
int hasFlag_08ac7a38(const Ped* self);
int readWord_08ac7a48(const void* ped);      // objective
void writeWord_08ac7a50(Ped* self, int objective);
Vehicle* readWord_08ac7c50(const void* ped); // vehicle
Vehicle* readWord_08ac7c58(const Ped* self); // target vehicle
void clearTarget_08ac7c60(Ped* self);
void storeObjective_08ac7e98(Ped* self, int objective);
void setTimer_08ac7f30(Ped* self, int time);
void restoreObjective_08ac7f64(Ped* self);
Ped* readWord_08ac8054(const void* ped);     // target ped
float readFloat_08ac80ac(const Ped* self);
int readWord_08ac80b4(const Ped* self);
Word readWord_08ac80bc(const Ped* self);
void writeWord_08ac80c4(Ped* self, Word value);
void* readWord_08ac80cc(const Ped* self);
float readFloat_08ac80d4(const Ped* self);
void writeFloat_08ac80dc(Ped* self, float value);
void writeFloat_08ac80e4(Ped* self, float value);
int readHalf_08ac80ec(const Ped* self);
void writeHalf_08ac80f4(Ped* self, int value);
int readWord_08ac80fc(const void* ped);
int readWord_08ac8104(const Group* group);
Vehicle* readWord_08ac810c(ListNode* node);
ListNode* readWord_08ac8114(ListNode* node);
void assignAction_08acd4bc(Ped* self, int objective);
void assignTask_08acd698(Ped* self, int objective, void* target);
void assignPoint_08acdf58(Ped* self, int objective, Vec where);

// other units
void say_08860424(Ped* self, int phrase);
int call_088634f8();
void updateFromLeader_088829f8(Ped* self);
void addToWorld_08891a2c(void* entity);
int lineHit_0889786c(const Vec& from, const Vec& to, ColPoint& point, void*& hit, bool a, bool b, bool c, bool d,
                     bool e, bool f, bool g, bool h, bool i);
int findInRange_08899758(const Vec& centre, float range, bool a, short* count, short limit, void** found,
                         bool b, bool c, bool d, bool e, bool f, bool g);
int findInArea_0889a004(const Vec& centre, float range, bool a, short* count, short limit, void** found,
                        bool b, bool c, bool d, bool e, bool f);
int fight_0889f400(Ped* self, Vec* own, Vec* target, Vec* offset);
int shoot_088a0920(Ped* self, Vec* own, Vec* target, Vec* offset);
void call_088e76d4(Ped* self, void* entity);
void call_088eb074(Ped* self, Ped* other, int value);
void call_08906484(Ped* self, int value);
int leaf_08906de4(Ped* self);                // state allows control
int call_08906e38(Ped* ped);
void setPair_0890816c(Ped* self, int value);
Anim* call_089088f4(Ped* self, Word model, int group, int animation, float blend);
Anim* call_08908c10(Ped* self, Word model, int animation);
void call_08908d60(Ped* self, int state);
void writeWord_08908e78(Ped* self, int value);
void call_0890905c(Ped* self);
void call_089092dc(Ped* self, int time);
void call_0890932c(Ped* self);
void call_08909880(Ped* self);
void call_08909a64(Ped* self, void* entity, int a, int b, int c);
void applySecond_08909b60(Ped* self);
void call_08909c28(Ped* self);
void call_0890a484(Ped* self, int time);
void call_0890a5bc(Ped* self, int time);
void call_0890a728(Ped* self, SignedByte direction);
void call_0890aa84(Ped* self, const Vec& where, float distance);
void call_0890aed8(Ped* self, void* entity, float distance);
void call_0890b0a8(Ped* self, const Vec2& where, int time);
void call_0890b27c(Ped* self, void* entity, int time);
void call_0890b488(Ped* self);
void writeWord_0890be50(Ped* self, int value);
void call_0890c604(Ped* self, Vehicle* vehicle, int value);
int keepPed(const void* ped);
void call_0890d7c0(Ped* self);
void call_0890fc94(Ped* self, int value);
int call_0890fcd8(Ped* self);
void clearWord_0890ff64(Ped* self);
Ped* call_08910150(Ped* self);
Vehicle* readWord_089101a4(const Ped* self);
void call_08910218(Ped* self, Vec* where);
void call_0891034c(Ped* self, Vehicle* vehicle);
void call_08910890(Ped* self, float value);
void call_08910a24(Ped* self, Vehicle* vehicle);
void swapReference_08910ad4(Ped* self, Vehicle* vehicle);
int isInVehicle(const void* ped);
void empty_08910bdc(Ped* self, int value);
int call_0891826c(Ped* self);
int call_0892f140(Ped* self, int event, int* time, int a, int b);
void call_089387ac(Ped* victim, Ped* self);
Vehicle* currentVehicle();
Ped* playerState();
Controller* controllerForPlayer(int index);
int call_0898d2d8(Controller* controller);
void call_089a95b8(Ped* self, Vehicle* vehicle, int door, int value);
void call_089a9810(Ped* self, Vehicle* vehicle);
void call_089aa5b8(Ped* self);
void call_089ac664(Ped* self, Vehicle* vehicle, int value);
void call_089ad800(Ped* self, Vehicle* vehicle);
void call_089ae4f4(Ped* self, Vehicle* vehicle, int door, int value);
Vec call_089b16e4(Vehicle* vehicle, int door, Ped* ped);
int call_089b5a20(Ped* self, const Vec& from, Vec* out);
Registry* registry_08a01528();
void call_08a02ec8(Registry* registry, Ped* ped, Group* group, int value);
void promoteRegistered(Registry* registry, Ped* ped, Group* group);
void detachRegistered(Registry* registry, Ped* ped, Group* group);
int queryRegistered(Registry* registry, Ped* ped, Group* group);
Vehicle* leaf_08a03c9c(Registry* registry, int index);
int call_08a08884(Ped* self);
int call_08a08974(Ped* self, float distance);
void applyFirst_08a08ae0(Ped* self);
void call_08a0cad4(Ped* self, Vehicle* vehicle);
void call_08a346b4(Ped* self, Ped* other);
int isItemCategoryZero(const Weapon* weapon);
SignedByte call_08a8efb4(float x, float y);
void readZone(const ZoneMap* map, const Vec* where, Zone* out);
void addActorReference(void* entity, void* slot);
void removeActorReference(void* entity, void* slot);
void vecAddTo_08a931b8(Vec* a, const Vec* b);
void vecSubFrom_08a931d0(Vec* a, const Vec* b);
Vec call_08ab4d44(int node);
int call_08ad0530(const void* entity);
int vehicleKind6(int model);
Ped* call_08afef7c(Vehicle* vehicle, int seat);
int call_08b00a50(Vehicle* vehicle, Ped* ped);
int call_08b00b68(Vehicle* vehicle, Ped* ped);
int call_08b00d78(Vehicle* vehicle);
int call_08b01088(void* vehicle, Ped* self);
int call_08b012bc(Vehicle* vehicle, int value);
int call_08b021b0(Vehicle* vehicle);
void call_08b0dd44(Vehicle* vehicle, Vec* where);
int call_08b0e454();
ItemRecord* itemRecord(int type);
void call_08b41608(Vehicle* vehicle);
void call_08b4214c(Vehicle* vehicle);
int call_08b4237c(Zone* zone, int* out);

extern const char assertFile_08b837e0[];     // "ai\peds\objectivefunctions.cpp"
extern PlayerSlot playerTable[];
extern Actions* actionTable;
extern Paths* D_08badb40;
extern short D_08bae92c;
extern const ZoneMap* collisionZones;
extern Settings_08bb3b04* D_08bb3b04;
extern Byte currentPlayerIndex;
extern float D_08bb3c38;
extern bool D_08bb3ce8;
}
#endif
