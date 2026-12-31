// Vehicle per-frame update at 0x08837b78.
#include "car.hpp"

struct PlayerSlot {
    int w0;
    Car* remote;          // 0x04
    char pad8[8];
    ColModel colModel;   // 0x10
    char pad50[0xac];
    unsigned airTime;     // 0xfc
    char pad100[0x60];
};
struct Camera { char pad[0x804]; unsigned char b804; };
struct Model { char pad[0x14]; ColModel* colModel; };
struct Service { int w; };
struct ColPoint { char pad[0x20]; };
struct PadState { char pad[0x9e]; unsigned char horn[8]; unsigned char current; };
// INFERENCE: a statement that compiles to nothing (a release-build assert or debug print) stands before the
// store in one arm of six float if/else statements. Without it the front end merges the two stores into one
// (pre_irb TO_LOGIF -> TO_SELECT); the original keeps a store per arm. Which arm held it and what it was
// cannot be read from the bytes.
#define COMPILED_OUT() do {} while (0)

struct Rgba {
    unsigned char r, g, b, a;
};

extern "C" {
extern unsigned char escapeStreamLock, D_08bb2dcb, currentPlayerIndex, D_08bb2455, feature_08bb2452;
extern unsigned char D_08bb245a, D_08bb245b, D_08bb3c34, D_08bb3c35;
extern int D_08bb32ac, D_08bb32b0;
extern unsigned frameCounter;
extern Camera sceneCamera;
extern PlayerSlot playerTable[];
extern Model** models;
extern Service service_08bb3bb8;
extern float D_08baa8bc, D_08baa8f0, D_08baa8f4, D_08baa890, D_08baa8e8, D_08baa8e4, D_08baa8a0, D_08baa8a8, D_08bb3c30;

int keepPed(Ped*);
Ped* playerState();
Pad* fn_08946b3c(Ped*);
void clearSceneInput(Pad*, int);
void fn_08912a70(Ped*);
Ped* fn_08afef7c(Car*, int);
void* fn_08b020d0(Car*);
void fn_0893fa88(Car*, void*, const Vec&, Car*, int);
void fn_08a0ba78(void*);
void fn_089dd3c4(Vec, int, float);
int field_08830934(Car*);
Vec* member_088307e0(Car*);
Car* currentVehicle();
int readWord_08833f54(Ped*);
int readSignedbyte_08830d4c(AutoPilot*);
Vec* playerVelocity();
Vec* member_08830b10(Car*);
Vec activePlayerPosition();
int readShort_08830a20(Car*);
void fn_088479dc(Car*);
void fn_08b015f0(Car*);
void fn_088329ac(Car*);
Ped* fn_08830e14(Car*);
void addActorReference(Entity*, Entity**);
void actionSound(Service*, void*, int, float, float);
int fn_08b00d78(Car*);
int fn_08b011c8(Car*);
int isInVehicle(void*);
int readWord_08833f4c(Ped*);
void assignTask_08acd698(Ped*, int, Car*);
int fn_08b021b0(Car*);
void fn_08a919a4(Car*);
void fn_08affa50(Car*);
void fn_08830d54(AutoPilot*, int);
void fn_08830d74(AutoPilot*, int);
int testFlags_08830cd4(Handling*, int);
int testFlags_08830ce4(Handling*, int);
Vec* member_08830d3c(Handling*);
Vec* member_08830880(ColModel*);
Vec* member_08830888(ColModel*);
Vec* member_0883079c(Entity*);
Vec* identity_08830794(Entity*);
Vec* member_088307a4(Entity*);
Entity* identity_088307d8(Entity*);
int fn_0889786c(const Vec&, const Vec&, ColPoint&, Entity*&, int, int, int, int, int, int, int, int, int);
void fn_08b0dea0(Car*, const Vec&);
Pad* controllerForPlayer(int);
int leaf_0898cfb8(Pad*);
void fn_0897fd10(int);
int fn_08831070(Car*);
int* member_08833d04(Ped*);
int readWord_08833d0c(Ped*);
void pruneReferences(Car*);
void fn_08a51e10(Car*);
unsigned fn_08830470(const unsigned&, const unsigned&);
int fn_0898f36c(Pad*);
int fn_0898c1c8(Pad*);
int fn_0898d050(Pad*);
int fn_0898d2d8(Pad*);
int leaf_08b01e00(Car*);
int readWord_08830e24(Car*);
float fn_088305bc(float, float);
float readFloat_08830904();
void fn_08830b68(Car*, const Vec&, const Vec&);
Vec fn_08830288(const Matrix&, const Vec&);
Vec fn_08830268(const Matrix&, const Vec&);
void fn_08847c68(Car*);
void fn_08832b18(Car*);
void fn_08835560(Car*);
int fn_0898cf00(Pad*);
Vec3* identity_08830a50(Contact*);
void fn_088ff060(int, const Vec&, const Vec&, void*, float, int, int, int, int);
int hasFlag_08830c94(Car*);
void fn_08830944(Car*, int);
void fn_0883099c(Car*, int);
void fn_088309fc(Car*, int);
void fn_08830968(Car*, int);
void clearByte_08830b18(Car*);
void leaf_08830b20(Car*);
int fn_08a67b3c(Car*);
void fn_08860358(Car*, const Matrix&);
void fn_08860314(Car*);
void fn_08836a24(Car*);
float fn_088305b0(float);
int fn_08b0d8f8(Damage*, int);
int fn_08830a98(int, int);
float readFloat_08830d24(Handling*);
float readFloat_08830d14(Handling*);
float readFloat_08830d1c(Handling*);
Vec3* member_08830a58(Contact*);
void fn_08a68118(Car*, float, const Vec&, const Vec&, float, float, const Vec3&, float*);
void fn_08a6828c(Car*, float, float, const Vec&, const Vec&, const Vec&);
int readSignedbyte_08830ca4(Handling*);
float fn_088dbc28(Handling*, float*, unsigned char*, float*, float*, float*, float*, unsigned char, bool);
float readFloat_08830cf4(Handling*);
Model* fn_08830e6c(Car*);
int fn_08830dc4(Model*, int);
int fn_08830de4(Car*);
float readFloat_08830cfc(Handling*);
float readFloat_08830d0c(Handling*);
int hasFlag_08833f5c(Ped*);
float readFloat_08830ccc(Handling*);
void fn_0896d898(const char*, int, int, int);
void writeByte_08830a60(Contact*, int);
void writeByte_08830a68(Contact*, int);
float fn_08a91e18(Contact*);
float fn_088304e0(float);
float readFloat_08830d04(Handling*);
void fn_0884a620(Car*, int, int, Vec*, Vec*, float, float, float, float, int);
Model* fn_08830840(int);
int leaf_08b00e18(Car*);
int fn_0898ce74(PadState*);
int readByte_08b0d970(Damage*);
int isNeutralLook(Camera*);
Vec* fn_08830db4(Model*, int);
int readCondition_08b0d940(Damage*, int);
float fn_08830424(float, float);
unsigned leaf_08830898();
void fn_08affefc(Car*);
void fn_08b1096c(Car*);
float readFloat_08830e04(Car*);
int fn_08830cac(Handling*);
int fn_08830cbc(Handling*);
float fn_08830574(float, float);
float leaf_08830368(const float&, const float&);
int leaf_08b01e00(Car*);
void fn_08b4652c(Car*);
float fn_088307e8(Car*);
void clearRotation(Matrix*, float); // sets a rotation about Z; the published definition omits the angle
void leaf_08a666c0(Car*, const Vec&);
void withXYZ_08a66cd8(Car*, float, float, float);
void fn_0890043c(int, const Vec&, const Vec&, void*, float, const Rgba&, int, int, int, int);
int fn_0889acd0(Vec, float, Car*, int, int, int, int, int, int, int, int);
void fn_089e974c(Car*, int, int, const Vec&, int, int, int, int);
float fn_0883021c(float, float);
float fn_08830498(float);
float fn_088304bc(float);
float fn_08830d98(Model*, bool);
void fn_088455cc(Car*, int, int);
extern PadState records_08bde610;
extern Vec D_08baa8c0, D_08baa8d0;
extern float D_08baa8b4, D_08baa8ac, D_08baa89c, D_08baa970, D_08bb2440, D_08bb243c, D_08bb2448, D_08bb2444;
int fn_08a91e70(int);
int readByte_08830a70(Contact*);
float fn_0883053c(float);
float greaterValue_088303fc(const float&, const float&);
void applyXYZ_08830b44(Car*, const Vec&);
int readWord_08833764(Ped*);
void fn_08b00044(Car*, int);
void writeFloat_08830e0c(Car*, float);
void writeFloat_08830dfc(Car*, float);
void writeFloat_08830df4(Car*, float);
void fn_08b0ebdc(Car*);
void delegate_08a666dc(Car*);
void fn_08b41f6c(Car*, void*);
void fn_088dbbac(Handling*, float, unsigned char*);
float readFloat_08830d44(AutoPilot*);
float fn_08b00c34(int, const Vec&, const Vec&, float);
void fn_08830ee4(Car*);
void fn_08830ec8(Car*);
void fn_08b461ac(Car*);
int fn_08830e2c(Car*);
void fn_08a42004(Entity*);
int hasFlag_0883098c(Car*);
int fn_08830920(Car*);
float square_08830534(float);
float readFloat_08830c8c(Car*);
float readFloat_08830b34(Car*);
Entity* readWord_08830b3c(Car*);
int entityKind_0883090c(Entity*);
int constant_08b42144(float, float);
void fn_08a6669c(Car*, float, float, float);
int hasFlag_088309c4(void*);
void fn_088309d4(Car*, bool);
void fn_088485ec(Car*);
}
struct Ped { char pad[0x2a4]; void* p2a4; };
struct Pad { void shake_0898bb3c(short, unsigned char); };

void Car::update_08837b78()
{
    if (escapeStreamLock && p384 && keepPed(p384) && D_08bb2dcb) {
        Pad* pad = fn_08946b3c(playerState());
        if (pad)
            clearSceneInput(pad, 0);
    }
    if (p384)
        fn_08912a70(p384);
    for (int i = 0; i < ub235; i++) {
        if (fn_08afef7c(this, i))
            fn_08912a70(fn_08afef7c(this, i));
    }
    void* collision = fn_08b020d0(this);
    void* attached = p360;
    if (attached)
        fn_0893fa88(this, attached, fn_08830288(matrix(), v370), this, 0);
    if (p170)
        fn_08a0ba78(p170);
    if (p174)
        fn_08a0ba78(p174);
    if (sceneCamera.b804) {
        if (b265 & 2) {
            b265 &= ~2;
            D_08bb32ac--;
        }
        if (b265 & 4) {
            b265 &= ~4;
            D_08bb32b0--;
        }
    }
    if (b2ba >= 0) {
        if (--b2bb == 0)
            b2ba = -1;
    }
    ub750 = 0;
    float brake = 0.0f;
    ColModel* colModel;
    if (b267 & 0x80)
        colModel = &playerTable[currentPlayerIndex].colModel;
    else
        colModel = models[h56]->colModel;
    bool appliedDrag = false;
    b266 &= ~0x20;
    h67c = 0;
    f676_0 = 0;
    f269_5 = 0;
    bool special = false;
    if (D_08bb2455 && (w48 & 0x1f0) == 0 && (h56 == 0xe2 || h56 == 0xb7 || h56 == -0x3bf || h56 == -0x3a9))
        special = true;
    if (p160->has(0x2000000)) {
        if (((w48 & 0x1f0) >> 4 == 0 || (w48 & 0x1f0) >> 4 == 3) && f664[1] > 0.075f) {
            fn_089dd3c4(pos, 1, 0.0f);
        } else if (field_08830934(this) == 2) {
            fn_089dd3c4(*member_088307e0(this), 1, 0.0f);
        }
    }
    bool strongGrip2 = false;
    bool strongGrip1 = false;
    if (currentVehicle() && this != currentVehicle() && readWord_08833f54(playerState()) > 2
        && (readSignedbyte_08830d4c(&ap) == 2 || readSignedbyte_08830d4c(&ap) == 4
            || readSignedbyte_08830d4c(&ap) == 3 || readSignedbyte_08830d4c(&ap) == 5)
        && playerVelocity()->Magnitude() > 0.3f) {
        strongGrip1 = true;
        if (playerVelocity()->Magnitude() > 0.4f && member_08830b10(this)->Magnitude() < 0.3f)
            strongGrip2 = true;
        else if ((*member_088307e0(this) - activePlayerPosition()).Magnitude() > 50.0f)
            strongGrip2 = true;
    } else if (readShort_08830a20(this) == -0x3af && field_08830934(this) != 12) {
        strongGrip1 = true;
    }
    if (b266 & 2)
        fn_088479dc(this);
    fn_08b015f0(this);
    if (field_08830934(this) != 4 && field_08830934(this) != 5 && field_08830934(this) != 0
        && field_08830934(this) != 12 && field_08830934(this) != 13) {
        if (readShort_08830a20(this) == 0xc1 || readShort_08830a20(this) == 0xcf
            || readShort_08830a20(this) == 0xea || readShort_08830a20(this) == -0x3be
            || readShort_08830a20(this) == 0xf6 || readShort_08830a20(this) == 0xda)
            fn_088329ac(this);
    }
    if (fn_08830e14(this)) {
        if (!(b675 & 0x10) && (b675 & 7) == 5) {
            h29a = 1000;
            p29c = p678;
            if (p29c) {
                if (p29c)
                    addActorReference(p29c, &p29c);
            }
            actionSound(&service_08bb3bb8, p60, 0x5d, 1.0f, 1.0f);
        }
        b675 |= 0x10;
        if (fn_08b00d78(this) && fn_08b011c8(this) && !keepPed(fn_08830e14(this))
            && !(fn_08830e14(this)->p2a4 && isInVehicle(fn_08830e14(this)->p2a4))
            && readWord_08833f4c(fn_08830e14(this)) != 2)
            assignTask_08acd698(fn_08830e14(this), 0x10, this);
    } else {
        b675 &= ~0x10;
    }
    if (fn_08b021b0(this) > 0 && fn_08b00d78(this) && fn_08b011c8(this)) {
        for (int i = 0; i < ub235; i++) {
            if (fn_08afef7c(this, i)) {
                if (!keepPed(fn_08afef7c(this, i))
                    && !(fn_08afef7c(this, i)->p2a4 && isInVehicle(fn_08afef7c(this, i)->p2a4))
                    && readWord_08833f4c(fn_08afef7c(this, i)) != 2)
                    assignTask_08acd698(fn_08afef7c(this, i), 0x10, this);
            }
        }
    }
    fn_08a919a4(this);
    fn_08affa50(this);
    fn_08830d54(&ap, 0);
    fn_08830d74(&ap, 0);
    if (strongGrip1 || feature_08bb2452) {
        vc0.z = f688[0] * 0.3f - f6a8;
    } else if (testFlags_08830cd4(p160, 4) && field_08830934(this) == 3) {
        vc0.z = member_08830d3c(p160)->z + (member_08830880(colModel)->z - member_08830d3c(p160)->z) * 0.4f;
    } else {
        vc0 = *member_08830d3c(p160);
        if (testFlags_08830cd4(p160, 0x800000))
            vc0.y += p16c->f8;
    }
    if ((f269_7) && !(f269_6) && ub264 != 2 && readSignedbyte_08830d4c(&ap) == 1
        && ((frameCounter + ((w4c & 0x3fc00000) >> 22)) & 0xf) == 0
        && readShort_08830a20(this) != 0xe2 && readShort_08830a20(this) != 0xb7
        && readShort_08830a20(this) != -0x3bf && readShort_08830a20(this) != -0x3a9) {
        const Vec& here = *member_088307e0(this);
        const Vec& ahead = *member_0883079c(this);
        const Vec& side = *identity_08830794(this);
        float reach = 10.0f;
        float offset = 3.0f;
        Vec target = here + ahead * reach + side * offset;
        ColPoint point;
        Entity* hit = 0;
        if (fn_0889786c(here, target, point, hit, 1, 1, 1, 0, 0, 0, 0, 0, 0)) {
            if (hit == this)
                fn_08b0dea0(this, target);
        } else {
            fn_08b0dea0(this, target);
        }
    }
    bool playerRemote = false;
    switch (field_08830934(this)) {
    case 12:
        if (leaf_0898cfb8(controllerForPlayer(0)) && !D_08bb245a) {
            vf41(playerState(), 0);
            fn_0897fd10(1);
        }
        if (readShort_08830a20(this) == -0x3af && !D_08bb245b) {
            Vec here(*member_088307e0(this));
            Vec player = activePlayerPosition();
            if (fn_08831070(this) || (wec & 0x100)) {
                fn_0897fd10(1);
                vf41(playerState(), 0);
            }
        }
        if (playerTable[currentPlayerIndex].remote == this)
            playerRemote = true;
    case 0:
        if (playerRemote || fn_08830e14(this) && *member_08833d04(fn_08830e14(this)) != 0x3f
            && *member_08833d04(fn_08830e14(this)) != 0x3c && *member_08833d04(fn_08830e14(this)) != 0x41
            && *member_08833d04(fn_08830e14(this)) != 0x43) {
            if (playerRemote || readWord_08833d0c(fn_08830e14(this)) == 0)
                vf30(0);
            pruneReferences(this);
            if (field_08830934(this) == 0 && D_08bb3c34 != 1)
                fn_08a51e10(this);
            if (playerTable[currentPlayerIndex].airTime > 500 && !testFlags_08830ce4(p160, 0x2000000)
                && !testFlags_08830ce4(p160, 0x4000000)) {
                float tweak = fn_08830470(playerTable[currentPlayerIndex].airTime - 500, 1000) / 500.0f;
                if (member_088307a4(this)->z > 0.0f) {
                    if (identity_08830794(this)->z > 0.0f)
                        tweak *= 1.0f;
                    else
                        tweak *= -1.0f;
                    vc0.z = member_08830d3c(p160)->z
                        + D_08baa8bc * tweak * (fn_0898f36c(controllerForPlayer(0)) / 128.0f) * member_08830888(colModel)->z;
                }
            } else {
                vc0.z = member_08830d3c(p160)->z;
            }
            if (ub75c == 0 && leaf_08b01e00(this) != 5 && leaf_08b01e00(this) != 3) {
                float torque = D_08baa8f0;
                float spin;
                if (readWord_08830e24(this) != 9 && !(wec & 0x100)) {
                    torque = fd4 * fn_088305bc(1.0f, 3000.0f / fd4) * torque;
                    if (fn_0898d050(controllerForPlayer(0))) {
                        spin = Dot(v70, *member_088307a4(identity_088307d8(this)));
                        if (spin < D_08baa8f4 && fn_0898f36c(controllerForPlayer(0)) < 0.0f
                            || spin > -D_08baa8f4 && fn_0898f36c(controllerForPlayer(0)) > 0.0f) {
                            fn_08830b68(this, fn_0898f36c(controllerForPlayer(0)) / 128.0f * readFloat_08830904() * torque * *identity_08830794(identity_088307d8(this)),
                                        vc0 + *member_0883079c(identity_088307d8(this)));
                        }
                    } else if (!fn_0898d2d8(controllerForPlayer(0))) {
                        spin = Dot(v70, *member_0883079c(identity_088307d8(this)));
                        if (spin < D_08baa8f4 && fn_0898f36c(controllerForPlayer(0)) < 0.0f
                            || spin > -D_08baa8f4 && fn_0898f36c(controllerForPlayer(0)) > 0.0f) {
                            fn_08830b68(this, fn_0898f36c(controllerForPlayer(0)) / 128.0f * readFloat_08830904() * torque * *identity_08830794(identity_088307d8(this)),
                                        vc0 + *member_088307a4(identity_088307d8(this)));
                        }
                    }
                    if (!fn_0898d2d8(controllerForPlayer(0))) {
                        spin = Dot(v70, *identity_08830794(identity_088307d8(this)));
                        if (spin < D_08baa8f4 && fn_0898c1c8(controllerForPlayer(0)) < 0.0f
                            || spin > -D_08baa8f4 && fn_0898c1c8(controllerForPlayer(0)) > 0.0f) {
                            fn_08830b68(this, fn_0898c1c8(controllerForPlayer(0)) / 128.0f * readFloat_08830904() * torque * *member_088307a4(identity_088307d8(this)),
                                        vc0 + *member_0883079c(identity_088307d8(this)));
                        }
                    }
                } else if (!(wec & 0x100)) {
                    if (!fn_0898d2d8(controllerForPlayer(0))) {
                        spin = Dot(v70, *identity_08830794(identity_088307d8(this)));
                        if (spin < D_08baa8f4 && fn_0898c1c8(controllerForPlayer(0)) < 0.0f
                            || spin > -D_08baa8f4 && fn_0898c1c8(controllerForPlayer(0)) > 0.0f) {
                            fn_08830b68(this, fn_0898c1c8(controllerForPlayer(0)) / 64.0f * readFloat_08830904() * torque * *member_088307a4(identity_088307d8(this)),
                                        vc0 + *member_0883079c(identity_088307d8(this)));
                        }
                    }
                }
            }
            if ((f5f0[0] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[0])) == 4
                 || f5f0[1] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[1])) == 4
                 || f5f0[2] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[2])) == 4
                 || f5f0[3] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[3])) == 4)
                && readShort_08830a20(this) != -0x3af && readShort_08830a20(this) != 0xf6) {
                Vec flat = *member_08830b10(this)
                    - Dot(*member_08830b10(this), *member_088307a4(this)) * *member_088307a4(this);
                float speedSq = flat.MagnitudeSqr();
                float drag;
                if (speedSq > D_08baa8e8 * D_08baa8e8) {
                    float speed = fn_0883053c(speedSq);
                    flat = D_08baa8e8 * flat / speed;
                    drag = D_08baa8e4 * greaterValue_088303fc(0.2f, 1.0f - speed * 2.0f);
                } else {
                    f676_0 = 1;
                    drag = D_08baa8e4;
                }
                if (testFlags_08830cd4(p160, 0x200000))
                    drag = D_08baa8a0 * drag;
                else if (testFlags_08830cd4(p160, 0x100000))
                    drag = D_08baa8a8 * drag;
                if (D_08bb3c30 > 0.2f)
                    drag = drag * (1.2f - D_08bb3c30);
                applyXYZ_08830b44(this, -(drag * fd0 * readFloat_08830904()) * flat);
                appliedDrag = true;
            }
        } else if (fn_08830e14(this) && keepPed(fn_08830e14(this))
                   && (*member_08833d04(fn_08830e14(this)) == 0x41 || *member_08833d04(fn_08830e14(this)) == 0x3c
                       || (*member_08833d04(fn_08830e14(this)) == 0x3f || readWord_08833764(fn_08830e14(this)) == 0x10)
                          && !vf51())) {
            fn_08b00044(this, 1);
            writeFloat_08830e0c(this, 1.0f);
            writeFloat_08830dfc(this, 0.0f);
        }
        break;
    case 1:
        break;
    case 2:
        fn_08b0ebdc(this);
        delegate_08a666dc(this);
        fn_08b41f6c(this, collision);
        ub75c = 4;
        ub75e = ub75d;
        ub75d = 4;
        fn_088dbbac(p160, readFloat_08830d44(&ap) / 50.0f, &b284);
        {
            float turn = fn_08b00c34(0, *member_0883079c(this), *member_08830b10(this), 0.35f);
            f644[0] += turn;
            f644[1] += turn;
            f644[2] += turn;
            f644[3] += turn;
        }
        fn_08830ee4(this);
        fn_08830ec8(this);
        b268 &= ~0x10;
        f269_1 = 0;
        return;
    case 3:
        fn_08b0ebdc(this);
        fn_08b461ac(this);
        fn_08830ee4(this);
        if (b267 & 0x10) {
            writeFloat_08830dfc(this, 0.0f);
            writeFloat_08830e0c(this, 1.0f);
            fn_08b00044(this, 1);
        }
        if ((f5f0[0] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[0])) == 4
             || f5f0[1] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[1])) == 4
             || f5f0[2] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[2])) == 4
             || f5f0[3] < D_08baa890 && fn_08a91e70(readByte_08830a70(&c570[3])) == 4)
            && readShort_08830a20(this) != -0x3af && readShort_08830a20(this) != 0xf5
            && readShort_08830a20(this) != -0x3c7) {
            f676_0 = 1;
            if (D_08bb3c30 > 0.0f) {
                applyXYZ_08830b44(this, -(D_08baa8e4 * (1.0f - D_08bb3c30) * fd0 * readFloat_08830904())
                    * *member_08830b10(this));
            } else {
                applyXYZ_08830b44(this, -(D_08baa8e4 * fd0 * readFloat_08830904()) * *member_08830b10(this));
            }
        }
        break;
    case 4:
        if (member_08830b10(this)->MagnitudeSqr() < 0.01f)
            writeFloat_08830e0c(this, 0.2f);
        else
            writeFloat_08830e0c(this, 0.0f);
        fn_08b00044(this, 0);
        writeFloat_08830df4(this, 0.0f);
        writeFloat_08830dfc(this, 0.0f);
        if (!fn_08830e2c(this))
            w2bc = 0;
        if (b267 & 0x10) {
            writeFloat_08830dfc(this, 0.0f);
            fn_08b00044(this, 1);
            writeFloat_08830e0c(this, 1.0f);
        }
        break;
    case 13:
        if (member_08830b10(this)->MagnitudeSqr() < 0.01f
            || fn_08830e14(this) && keepPed(fn_08830e14(this))
               && (*member_08833d04(fn_08830e14(this)) == 0x41 || *member_08833d04(fn_08830e14(this)) == 0x3c
                   || (*member_08833d04(fn_08830e14(this)) == 0x3f || readWord_08833764(fn_08830e14(this)) == 0x10)
                      && !vf51())) {
            fn_08b00044(this, 1);
            writeFloat_08830e0c(this, 1.0f);
            writeFloat_08830dfc(this, 0.0f);
        } else {
            writeFloat_08830e0c(this, 0.0f);
            fn_08b00044(this, 0);
        }
        writeFloat_08830df4(this, 0.0f);
        writeFloat_08830dfc(this, 0.0f);
        if (!fn_08830e2c(this))
            w2bc = 0;
        break;
    case 5:
        writeFloat_08830e0c(this, 0.05f);
        fn_08b00044(this, 1);
        writeFloat_08830df4(this, 0.0f);
        writeFloat_08830dfc(this, 0.0f);
        if (!fn_08830e2c(this))
            w2bc = 0;
        fn_08a42004(p678);
        p678 = 0;
        break;
    default:
        break;
    }
    Entity* blocker = 0;
    if (vf46(&blocker, collision))
        return;
    bool skipPhysics = false;
    if (!hasFlag_0883098c(this) && (field_08830934(this) == 4 || field_08830934(this) == 5)
        && !testFlags_08830cd4(p160, 0x800000)) {
        bool makeStatic = false;
        if (!(b268 & 0x10) && member_08830b10(this)->x == 0.0f && member_08830b10(this)->y == 0.0f
            && member_08830b10(this)->z == 0.0f && f600[3] != 1.0f)
            makeStatic = true;
        float moveLimit, turnLimit, distanceLimit;
        if (field_08830934(this) == 5) {
            moveLimit = 0.006f;
            turnLimit = 0.0015f;
            distanceLimit = 0.015f;
        } else {
            moveLimit = 0.003f;
            turnLimit = 0.3f * 0.003f;
            distanceLimit = 0.005f;
        }
        va0 = (va0 + *member_08830b10(this)) / 2.0f;
        vb0 = (vb0 + v70) / 2.0f;
        if (!fn_08830920(this) && !(b26b & 0x20)) {
            if (va0.MagnitudeSqr() <= square_08830534(moveLimit * readFloat_08830904())
                && vb0.MagnitudeSqr() <= square_08830534(turnLimit * readFloat_08830904())
                && readFloat_08830c8c(this) < distanceLimit
                && !(readFloat_08830b34(this) > 0.0f && readWord_08830b3c(this)
                     && entityKind_0883090c(readWord_08830b3c(this)))
                || makeStatic) {
                ub135++;
                if (ub135 > 10 || makeStatic) {
                    if (!constant_08b42144(member_088307e0(this)->x, member_088307e0(this)->y)) {
                        if (!makeStatic || ub135 > 10)
                            ub135 = 10;
                        skipPhysics = true;
                        fn_08a6669c(this, 0.0f, 0.0f, 0.0f);
                        v70 = Vec(0.0f, 0.0f, 0.0f);
                    }
                }
            } else {
                ub135 = 0;
            }
        } else {
            ub135 = 0;
        }
        if (testFlags_08830ce4(p160, 0x2000000) && f664[1] > 0.0f) {
            skipPhysics = false;
            ub135 = 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (p6dc[i]) {
            f269_5 = 1;
            if (!D_08bb3c35 && hasFlag_088309c4(p6dc[i])) {
                fn_088309d4(this, 1);
                return;
            }
        }
    }
    if (f269_5) {
        skipPhysics = false;
        ub135 = 0;
    }
    vf52(0.0f, 0, 0, 0, 0, 0x2a);
    if (readShort_08830a20(this) == 0xfb)
        fn_088485ec(this);
    if (readShort_08830a20(this) == 0xf6) {
        fn_08847c68(this);
        bool run = true;
        if (escapeStreamLock)
            run = false;
        if (run)
            fn_08832b18(this);
    } else if (readShort_08830a20(this) == -0x3e2) {
        fn_08835560(this);
    } else if ((feature_08bb2452 || special) && field_08830934(this) == 0
               && member_08830b10(this)->MagnitudeSqr() > 0.2f * 0.2f && f5f0[0] < D_08baa890
               && fn_0898cf00(controllerForPlayer(0))) {
        actionSound(&service_08bb3bb8, p60, 0x14, 0.0f, 1.0f);
        actionSound(&service_08bb3bb8, p60, 0xd, 1.0f, 1.0f);
        fn_088ff060(0x21, *identity_08830a50(&c570[0]) + 0.5f * *member_088307a4(this),
                    1.3f * *member_08830b10(this), 0, 2.5f, 0, 0, 0, 0);
        fn_088ff060(0x37, *identity_08830a50(&c570[0]) + 0.5f * *member_088307a4(this),
                    1.2f * *member_08830b10(this), 0, 2.0f, 0, 0, 0, 0);
        fn_088ff060(0x21, *identity_08830a50(&c570[2]) + 0.5f * *member_088307a4(this),
                    1.3f * *member_08830b10(this), 0, 2.5f, 0, 0, 0, 0);
        fn_088ff060(0x37, *identity_08830a50(&c570[2]) + 0.5f * *member_088307a4(this),
                    1.2f * *member_08830b10(this), 0, 2.0f, 0, 0, 0, 0);
        fn_088ff060(0x21, *identity_08830a50(&c570[0]) + 0.5f * *member_088307a4(this) - *member_0883079c(this),
                    1.3f * *member_08830b10(this), 0, 2.5f, 0, 0, 0, 0);
        fn_088ff060(0x37, *identity_08830a50(&c570[0]) + 0.5f * *member_088307a4(this) - *member_0883079c(this),
                    1.2f * *member_08830b10(this), 0, 2.0f, 0, 0, 0, 0);
        fn_088ff060(0x21, *identity_08830a50(&c570[2]) + 0.5f * *member_088307a4(this) - *member_0883079c(this),
                    1.3f * *member_08830b10(this), 0, 2.5f, 0, 0, 0, 0);
        fn_088ff060(0x37, *identity_08830a50(&c570[2]) + 0.5f * *member_088307a4(this) - *member_0883079c(this),
                    1.2f * *member_08830b10(this), 0, 2.0f, 0, 0, 0, 0);
        applyXYZ_08830b44(this, fd0 * 0.25f * Vec(0.0f, 0.0f, 1.0f));
        fn_08830b68(this, fd4 * 0.01f * *member_088307a4(this), 1.0f * *member_0883079c(this));
    }
    if ((field_08830934(this) == 3 || field_08830934(this) == 2)
        && (readSignedbyte_08830d4c(&ap) == 0x14 || readSignedbyte_08830d4c(&ap) == 0x16))
        skipPhysics = true;
    if (fn_08830920(this)) {
        if (hasFlag_08830c94(this))
            skipPhysics = true;
        b130 |= 2;
    } else {
        if (b130 & 2)
            skipPhysics = false;
        b130 &= ~2;
    }
    if (skipPhysics) {
        fn_08830944(this, 0);
        fn_0883099c(this, 0);
        fn_088309d4(this, 0);
        fn_088309fc(this, 0);
        clearByte_08830b18(this);
        w48 &= ~0x100000;
        b268 &= ~0x10;
        f269_1 = 0;
        leaf_08830b20(this);
        v90 = Vec(0.0f, 0.0f, 0.0f);
        v80 = Vec(0.0f, 0.0f, 0.0f);
        f6b0 = 1.0f;
    } else {
        if (!(b268 & 0x10)) {
            Matrix saved(matrix());
            fn_08830968(this, 0);
            fn_08830944(this, 0);
            fn_0883099c(this, 0);
            fn_088309d4(this, 0);
            fn_088309fc(this, 0);
            f108 = 0.0f;
            wec &= ~0x4000;
            wec &= ~0x1000;
            vf24();
            vf25();
            unsigned short tries = 0;
            while (fn_08a67b3c(this) && tries++ < 5) {
                fn_08860358(this, saved);
                vf24();
                vf25();
            }
            fn_08860314(this);
            fn_0883099c(this, 1);
            fn_08830968(this, 0);
        }
        delegate_08a666dc(this);
        fn_08836a24(this);
        if (readShort_08830a20(this) == -0x3d8)
            vf54();
        int i;
        float wheelPos;
        for (i = 0; i < 4; i++) {
            wheelPos = 1.0f - f688[i] / f698[i];
            f5f0[i] = (f5f0[i] - wheelPos) / (1.0f - wheelPos);
        }
        Vec springDirections[4];
        Vec contactSpeeds[4];
        Vec contactPoints[4];
        float springLoad[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float fwdSpeed;
        float absSpeed = fn_088305b0(Dot(*member_08830b10(this), *member_0883079c(this)));
        for (i = 0; i < 4; i++) {
            if (fn_08b0d8f8(&damage, i) == 2) {
                f5f0[i] = D_08baa890;
            } else if (fn_08b0d8f8(&damage, i) == 1) {
                if (fn_08830a98(0, (unsigned short)(40.0f * absSpeed) + 98) < 100) {
                    f5f0[i] += (f698[i] - f688[i]) * 0.3f / f688[i];
                    if (f5f0[i] > D_08baa890)
                        f5f0[i] = D_08baa890;
                }
            } else if (fn_08a91e70(readByte_08830a70(&c570[i])) == 4 && readShort_08830a20(this) != 0xf6) {
                float bump = D_08baa8b4;
                if (testFlags_08830cd4(p160, 0x200000))
                    bump = D_08baa8ac;
                else if (testFlags_08830cd4(p160, 0x100000))
                    bump = D_08baa89c;
                f5f0[i] += bump * greaterValue_088303fc(0.4f, 1.0f - absSpeed * 0.7f / D_08baa8e8 - D_08bb3c30 * 0.7f)
                    * (f698[i] - f688[i]) / f688[i];
                if (f5f0[i] > D_08baa890)
                    f5f0[i] = D_08baa890;
            }
            springDirections[i] = -1.0f * *member_088307a4(identity_088307d8(this));
            if (f5f0[i] < D_08baa890)
                contactPoints[i] = Vec(*identity_08830a50(&c570[i])) - *member_088307e0(this);
            else
                contactPoints[i] = Vec(0.0f, 0.0f, 0.0f);
        }
        int j;
        for (j = 0; j < 4; j++) {
            if (f5f0[j] < D_08baa890) {
                float bias = readFloat_08830d24(p160);
                if (j == 1 || j == 3)
                    bias = 1.0f - bias;
                fn_08a68118(this, readFloat_08830d14(p160), springDirections[j], contactPoints[j], f5f0[j], bias,
                            *member_08830a58(&c570[j]), &springLoad[j]);
                ub640[j] = 0;
                switch (readByte_08830a70(&c570[j])) {
                case 18:
                case 33:
                    w62c[j] = 2;
                    ub640[j] = 1;
                    break;
                case 2:
                case 4:
                    w62c[j] = 1;
                    break;
                default:
                    w62c[j] = 0;
                    break;
                }
            }
        }
        unsigned short w;
        for (w = 0; w < 4; w++) {
            contactSpeeds[w] = speedAt_08830c0c(contactPoints[w]);
            if (p6dc[w]) {
                contactSpeeds[w] -= p6dc[w]->speedAt_08830c0c(v6f0[w]);
                p6dc[w] = 0;
            }
            if (f5f0[w] < D_08baa890 && member_08830a58(&c570[w])->z > 0.35f)
                springDirections[w] = -Vec(*member_08830a58(&c570[w]));
        }
        for (w = 0; w < 4; w++) {
            if (f5f0[w] < 0.99999f)
                fn_08a6828c(this, readFloat_08830d1c(p160), springLoad[w], springDirections[w], contactPoints[w],
                            contactSpeeds[w]);
        }
        int k;
        for (k = 0; k < 4; k++) {
            contactSpeeds[k] = speedAt_08830c0c(contactPoints[k]);
            if (p6dc[k]) {
                contactSpeeds[k] -= p6dc[k]->speedAt_08830c0c(v6f0[k]);
                p6dc[k] = 0;
            }
        }
        fwdSpeed = Dot(*member_08830b10(this), *member_0883079c(this));
        ub75c = 0;
        ub75e = ub75d;
        ub75d = 0;
        int m;
        for (m = 0; m < 4; m++) {
            if (f5f0[m] < D_08baa890)
                f610[m] = 4.0f;
            else
                f610[m] = greaterValue_088303fc(f610[m] - readFloat_08830904(), 0.0f);
            if (f610[m] > 0.0f) {
                ub75c++;
                switch (readSignedbyte_08830ca4(p160)) {
                case '4':
                    ub75d++;
                    break;
                case 'R':
                    if (m == 1 || m == 3)
                        ub75d++;
                    break;
                case 'F':
                    if (m == 0 || m == 2)
                        ub75d++;
                    break;
                }
            }
        }
        float acceleration = fn_088dbc28(p160, &f25c, &b284, &f288, &fwdSpeed, &f624, &f628, ub75d,
                                         strongGrip1 || feature_08bb2452) / fd8;
        if (testFlags_08830ce4(p160, 0x2000000) || testFlags_08830ce4(p160, 0x4000000))
            acceleration = 0.0f;
        if (fn_088305b0(acceleration) > 0.0f) {
            COMPILED_OUT();
            f280 = f280 + fn_088305b0(acceleration);
        } else {
            f280 = 0.0f;
        }
        brake = f260 * readFloat_08830cf4(p160) * readFloat_08830904();
        if (fn_08830dc4(fn_08830e6c(this), 0x40) && (fn_08830de4(this) || field_08830934(this) == 4))
            brake = 2000.0f;
        bool loose = field_08830934(this) != 0 && field_08830934(this) != 12 && testFlags_08830cd4(p160, 8);
        float brakeBiasFront = loose ? 1.0f : 2.0f * readFloat_08830cfc(p160);
        float brakeBiasRear = loose ? 1.0f : 2.0f * (1.0f - readFloat_08830cfc(p160));
        float tractionBiasFront = loose ? 1.0f : 2.0f * readFloat_08830d0c(p160);
        bool playerDriving = false;
        if (escapeStreamLock && fn_08830e14(this) == playerState() && hasFlag_08833f5c(playerState()))
            playerDriving = true;
        float traction;
        if (field_08830934(this) == 3 || playerDriving)
            traction = f6ac * (0.04f / 10.0f) * readFloat_08830ccc(p160) * 0.25f;
        else
            traction = readFloat_08830ccc(p160) * (0.04f / 10.0f) * 0.25f;
        traction /= mass();
        if (feature_08bb2452 || fn_08830dc4(fn_08830e6c(this), 0x40))
            traction *= 4.0f;
        if (currentVehicle() && currentVehicle() == this) {
            if (leaf_0898cfb8(controllerForPlayer(0))) {
                if ((b675 & 7) == 1) {
                    b675 = (b675 & ~7) | 4;
                    h29a = 7000;
                    p29c = (Entity*)playerState();
                    fn_0896d898("GA_12", -1, 3000, -1);
                    actionSound(&service_08bb3bb8, p60, 0x5a, 1.0f, 1.0f);
                } else if ((b675 & 7) == 2) {
                    b675 = (b675 & ~7) | 5;
                    fn_0896d898("GA_12", -1, 3000, -1);
                    actionSound(&service_08bb3bb8, p60, 0x5c, 1.0f, 1.0f);
                }
            }
        } else if (strongGrip1 || feature_08bb2452) {
            traction *= 1.2f;
            acceleration *= 1.4f;
            if (strongGrip2 || feature_08bb2452) {
                traction *= 1.3f;
                acceleration *= 1.4f;
            }
        }
        if (D_08baa970 > 0.0f) {
            float limit;
            if (fwdSpeed > 0.01f && (f610[0] > 0.0f || f610[1] > 0.0f) && field_08830934(this) == 0) {
                float side = Dot(*member_08830b10(this), *identity_08830794(identity_088307d8(this)));
                Contact probe;
                writeByte_08830a60(&probe, 0x1d);
                writeByte_08830a68(&probe, 1);
                limit = fn_088304e0(fn_088305bc(1.0f, D_08baa970 * 4.0f * traction * fn_08a91e18(&probe)
                                                              / (fwdSpeed * fwdSpeed)));
                limit = limit / (readFloat_08830d04(p160) * 3.14159274f / 180.0f);
                if (f258 < 0.0f && side > 0.05f || f258 > 0.0f && side < -0.05f || fn_08830de4(this))
                    limit = 1.0f;
                limit = fn_088305bc(1.0f, limit);
            } else {
                limit = 1.0f;
            }
            f258 = f258 * limit;
        }
        int rearFirst = testFlags_08830cd4(p160, 0x20000000);
        float steer;
        if (!rearFirst) {
            if (testFlags_08830cd4(p160, 0x20)) {
                COMPILED_OUT();
                steer = -999.0f;
            } else {
                steer = f258;
            }
            fn_0884a620(this, 0, 2, contactSpeeds, contactPoints, steer, traction, acceleration, brake, 1);
        }
        if (testFlags_08830cd4(p160, 0x20)) {
            COMPILED_OUT();
            steer = -f258;
        } else {
            steer = -999.0f;
        }
        fn_0884a620(this, 1, 3, contactSpeeds, contactPoints, steer, traction, acceleration, brake, 0);
        if (rearFirst) {
            if (testFlags_08830cd4(p160, 0x20)) {
                COMPILED_OUT();
                steer = -999.0f;
            } else {
                steer = f258;
            }
            fn_0884a620(this, 0, 2, contactSpeeds, contactPoints, steer, traction, acceleration, brake, 1);
        }
        fn_08830840(h56);
        int n;
        for (n = 0; n < 4; n++) {
            wheelPos = colModel->lines[n].p0.z;
            if (f5f0[n] > 0.0f)
                wheelPos -= f5f0[n] * f688[n];
            if (h56 == -0x3e2 && (b267 & 0x80)) {
                COMPILED_OUT();
                f654[n] = wheelPos;
            } else {
                f654[n] += (wheelPos - f654[n]) * 0.75f;
            }
        }
        if (field_08830934(this) == 0) {
            if (leaf_08b00e18(this)) {
                if (!records_08bde610.horn[records_08bde610.current]) {
                    if (records_08bde610.horn[(records_08bde610.current + 7) % 8]
                        && !records_08bde610.horn[(records_08bde610.current + 1) % 8]) {
                        w2bc = 0;
                        f26a_5 ? (f26a_5 = 0) : (f26a_5 = 1);
                    } else {
                        w2bc = 0;
                    }
                } else {
                    (records_08bde610.horn[(records_08bde610.current + 7) % 8]
                        && records_08bde610.horn[(records_08bde610.current + 1) % 8])
                        ? (w2bc = 1) : (w2bc = 0);
                }
            } else if (h56 != -0x3e2 && !feature_08bb2452 && !special) {
                if (!fn_08830e2c(this)) {
                    fn_0898ce74(&records_08bde610) ? (w2bc = 1) : (w2bc = 0);
                }
            }
        } else if (!fn_08830e2c(this)) {
            fn_08830ec8(this);
        }
        if (readShort_08830a20(this) != -0x3d8)
            vf54();
    }
    unsigned char engineStatus = readByte_08b0d970(&damage);
    Vec firePos;
    if (readWord_08830e24(this) == 4 && !isNeutralLook(&sceneCamera))
        firePos = Vec(0.0f, -0.5f, 1.0f);
    else if (readShort_08830a20(this) == 0xde && !isNeutralLook(&sceneCamera))
        firePos = Vec(0.0f, 2.7f, 1.0f);
    else
        firePos = *fn_08830db4(fn_08830840(readShort_08830a20(this)), 0);
    switch (readCondition_08b0d940(&damage, 0)) {
    case 0:
    case 1:
        firePos += D_08baa8d0;
        break;
    case 2:
    case 3:
        firePos += D_08baa8c0;
        break;
    }
    if (this == currentVehicle() && isNeutralLook(&sceneCamera)) {
        if (f27c < 250.0f && field_08830934(this) != 5) {
            if (readShort_08830a20(this) == 0xc2)
                firePos += Vec(0.0f, 3.0f, -0.2f);
            else if (readShort_08830a20(this) == 0xc6)
                firePos += Vec(0.0f, 2.0f, 0.0f);
            else
                firePos += Vec(0.0f, 1.2f, -0.8f);
        }
    } else if (readShort_08830a20(this) == 0xc6) {
        firePos += Vec(0.0f, -1.0f, 0.0f);
    }
    firePos = fn_08830288(matrix(), firePos);
    firePos.z += 0.15f;
    if (f27c < 250.0f && field_08830934(this) != 5) {
        Vec smokePos(firePos);
        float size = 0.9f;
        Vec smokeDir;
        smokeDir.x = 0.0f;
        smokeDir.y = 0.0f;
        smokeDir.z = fn_08830424(0.0125f * size, 0.1f * size);
        fn_088ff060(0x1b, smokePos, smokeDir, 0, 0.7f * size, 0, 0, 0, 0);
        Vec flamePos(smokePos);
        flamePos.x += fn_08830424(-0.625f * size, 0.625f * size);
        flamePos.y += fn_08830424(-0.625f * size, 0.625f * size);
        flamePos.z += fn_08830424(0.625f * size, 2.5f * size);
        fn_088ff060(0x39, flamePos, Vec(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
        fn_088ff060(0x38, firePos, Vec(0.0f, 0.0f, 0.0f), 0, 0.5f, 0, 0, 0, 0);
        f6d8 += leaf_08830898();
        if (f6d8 > 5000.0f)
            vf41(p730, 0);
    } else {
        f6d8 = 0.0f;
    }
    if (engineStatus >= 226 && f27c > 250.0f)
        f27c -= 2.0f;
    fn_08affefc(this);
    if (f26a_5 && (frameCounter & 7) == 5 && leaf_08b00e18(this) && readShort_08830a20(this) != 0xf4)
        fn_08b1096c(this);
    float suspShake = 0.0f;
    float surfShake = 0.0f;
    float speedSq = member_08830b10(this)->MagnitudeSqr();
    float skid = 0.0f;
    int i;
    for (i = 0; i < 4; i++) {
        float suspTravel = f600[i] - f5f0[i];
        if (suspTravel > 0.1f && !appliedDrag && speedSq > 0.2f * 0.2f) {
            if (fn_08b0d8f8(&damage, i) == 1)
                actionSound(&service_08bb3bb8, p60, 0xe, suspTravel, 1.0f);
            else
                actionSound(&service_08bb3bb8, p60, 0xd, suspTravel, 1.0f);
            if (suspTravel > suspShake)
                suspShake = suspTravel;
        }
        if (readByte_08830a70(&c570[i]) == 3 || readByte_08830a70(&c570[i]) == 0x13
            || readByte_08830a70(&c570[i]) == 0x19) {
            if (surfShake < 0.2f)
                surfShake = 0.3f;
        } else if (readByte_08830a70(&c570[i]) == 4) {
            if (surfShake < 0.1f)
                surfShake = 0.2f;
        } else if (readByte_08830a70(&c570[i]) == 2) {
            if (surfShake < 0.05f)
                surfShake = 0.1f;
        }
        if (f610[i] <= 0.0f && (readFloat_08830e04(this) > 0.5f || readFloat_08830e04(this) < -0.5f)
            && ((i == 0 || i == 2) && fn_08830cac(p160) || (i == 1 || i == 3) && fn_08830cbc(p160)))
            skid = D_08bb2440 + skid;
        else if (w764[i] == 1)
            skid = D_08bb243c + skid;
        f600[i] = f5f0[i];
        f5f0[i] = D_08baa890;
    }
    if (readSignedbyte_08830ca4(p160) == '4')
        skid *= 0.25f;
    else
        skid *= 0.5f;
    if (skid < f274) {
        float keep = fn_08830574(D_08bb2448, readFloat_08830904());
        skid = keep * f274 + (1.0f - keep) * skid;
    } else {
        float keep = fn_08830574(D_08bb2444, readFloat_08830904());
        skid = keep * f274 + (1.0f - keep) * skid;
    }
    f274 = skid;
    if (!appliedDrag && (suspShake > 0.0f || surfShake > 0.0f) && field_08830934(this) == 0) {
        speedSq = member_08830b10(this)->MagnitudeSqr();
        if (speedSq > 0.1f * 0.1f) {
            speedSq = fn_0883053c(speedSq);
            if (suspShake > 0.0f) {
                unsigned char freq = leaf_08830368(250.0f, 200.0f * suspShake * speedSq * 2000.0f / fd0 + 100.0f);
                unsigned short time = 20000.0f * readFloat_08830904() / freq;
                controllerForPlayer(0)->shake_0898bb3c(time, freq);
            } else {
                unsigned char freq = leaf_08830368(150.0f, 200.0f * surfShake * speedSq * 2000.0f / fd0 + 40.0f);
                unsigned short time = 5000.0f * readFloat_08830904() / freq;
                controllerForPlayer(0)->shake_0898bb3c(time, freq);
            }
        }
    }
    b268 &= ~0x10;
    f269_1 = 0;
    if (!(b266 & 0x20) && leaf_08b01e00(this) != 3 && leaf_08b01e00(this) != 5)
        fn_08b4652c(this);
    Vec speed(*member_08830b10(this));
    Vec spare[4];
    Vec wheelSpeeds[4];
    Vec wheelOffsets[4];
    float heading;
    if (pos.x > 1550.0f) {
        if (speed.x > 0.0f)
            speed.x = -speed.x;
        heading = fn_088307e8(this);
        if (heading < 0.0f)
            clearRotation(&matrix(), -heading);
    } else if (pos.x < -2100.0f) {
        if (speed.x < 0.0f)
            speed.x = -speed.x;
        heading = fn_088307e8(this);
        if (heading > 0.0f)
            clearRotation(&matrix(), -heading);
    }
    if (pos.y > 1900.0f) {
        if (speed.y > 0.0f)
            speed.y = -speed.y;
        heading = fn_088307e8(this);
        if (heading < 1.57079637f && heading > 0.0f)
            clearRotation(&matrix(), 3.14159274f - heading);
        else if (heading < -1.57079637f && heading < 0.0f)
            clearRotation(&matrix(), -3.14159274f - heading);
    } else if (pos.y < -1900.0f) {
        if (speed.y < 0.0f)
            speed.y = -speed.y;
        heading = fn_088307e8(this);
        if (heading > 1.57079637f)
            clearRotation(&matrix(), 3.14159274f - heading);
        else if (heading < -1.57079637f)
            clearRotation(&matrix(), -3.14159274f - heading);
    }
    leaf_08a666c0(this, speed);
    if (wec & 4) {
        fn_08a6669c(this, 0.0f, 0.0f, 0.0f);
        v70 = Vec(0.0f, 0.0f, 0.0f);
        v80 = Vec(0.0f, 0.0f, 0.0f);
        v90 = Vec(0.0f, 0.0f, 0.0f);
    } else if (!skipPhysics && (readFloat_08830e04(this) == 0.0f && brake == 0.0f || field_08830934(this) == 5)) {
        if (fn_088305b0(speed.x) < 0.005f && fn_088305b0(speed.y) < 0.005f
            && fn_088305b0(member_08830b10(this)->z) < 0.005f
            && !(readFloat_08830b34(this) > 0.0f && readWord_08830b3c(this) == (Entity*)playerState())) {
            if (f600[0] < D_08baa890 || f600[1] < D_08baa890 || f600[2] < D_08baa890 || f600[3] < D_08baa890) {
                fn_08a6669c(this, 0.0f, 0.0f, 0.0f);
                v70.z = 0.0f;
            }
        }
    }
    if (testFlags_08830ce4(p160, 0x2000000) && f676_1 && !(w48 & 0x200000)) {
        withXYZ_08a66cd8(this, 0.0f, 0.0f, readFloat_08830904() * -2.0f);
        v70.z += readFloat_08830904() * -0.002f;
        v70.x += readFloat_08830904() * -0.0002f;
        Rgba dust = { 0x54, 0x54, 0x54, 0xff };
        fn_0890043c(0x37, fn_08830288(matrix(), Vec(0.0f, -10.0f, 0.0f)), Vec(0.0f, 0.0f, 0.0f), 0, 0.7f, dust, 0, 0, 0,
                    3000);
        if ((fn_0889acd0(*member_088307e0(this), 10.0f, this, 1, 0, 0, 0, 0, 0, 0, 0)
             || member_088307e0(this)->z < 6.0f)
            && !(w48 & 0x200000)) {
            fn_089e974c(this, 0, 3, *member_088307e0(this), 0, 1, 1, 0);
            w48 |= 0x200000;
        }
    }
    bool rotor = false;
    if (testFlags_08830ce4(p160, 0x2000000)) {
        f644[1] += f664[1] * readFloat_08830904();
        f644[1] = fn_0883021c(f644[1], 6.28318548f);
        f644[3] += f664[1] * -2.3f * readFloat_08830904();
        f644[3] = fn_0883021c(f644[3], 6.28318548f);
        rotor = true;
    }
    Model* info = fn_08830840(h56);
    float steerSin = fn_08830498(f258);
    float steerCos = fn_088304bc(f258);
    Vec steerFwd = fn_08830268(matrix(), Vec(-steerSin, steerCos, 0.0f));
    Vec plainFwd(*member_0883079c(this));
    if (testFlags_08830cd4(p160, 0x20)) {
        steerFwd = *member_0883079c(identity_088307d8(this));
        plainFwd = fn_08830268(*(Matrix*)identity_088307d8(this), Vec(fn_08830498(f258), fn_088304bc(f258), 0.0f));
    }
    for (unsigned short w = 0; w < 4; w++) {
        if (f610[w] > 0.0f && (!rotor || w == 0 || w == 2)) {
            wheelOffsets[w] = *identity_08830a50(&c570[w]) - *member_088307e0(this);
            wheelSpeeds[w] = speedAt_08830c0c(wheelOffsets[w]);
            if (w == 0 || w == 2) {
                COMPILED_OUT();
                f664[w] = fn_08b00c34(w764[w], steerFwd, wheelSpeeds[w], fn_08830d98(info, 1) * 0.5f);
            } else
                f664[w] = fn_08b00c34(w764[w], plainFwd, wheelSpeeds[w], fn_08830d98(info, 1) * 0.5f);
            f644[w] += f664[w];
        }
    }
    if (h56 == -0x3b6) {
        fn_088455cc(this, 10, 2);
        fn_088455cc(this, 8, 3);
    } else if (h56 != 0xf6 && !testFlags_08830ce4(p160, 0x2000000)) {
        fn_088455cc(this, 10, 2);
        fn_088455cc(this, 8, 3);
        fn_088455cc(this, 11, 4);
        fn_088455cc(this, 9, 5);
        fn_088455cc(this, 18, 0);
        fn_088455cc(this, 19, 1);
    }
}
