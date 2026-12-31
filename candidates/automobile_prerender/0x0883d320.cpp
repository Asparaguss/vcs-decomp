// 0x0883d320: automobile pre-render pass
typedef unsigned Word;
typedef unsigned char Byte;
typedef int Quad __attribute__((mode(V4SF)));
struct Vec3 { float x, y, z; };
struct Frame;
struct RwMatrix;
struct Vehicle;
struct Vector;
Vector operator*(const Vector&, float);
Vector operator*(float, const Vector&);
struct Vector {
    union { struct { float x, y, z, w; }; Quad q; };
    Vector() {}
    Vector(float, float, float);
    Vector(const Vector&);
    Vector(const Vec3&);
    Vector& operator=(const Vector&);
    Vector& operator+=(const Vector&);
    Vector& operator-=(const Vector&);
};
Vector operator+(const Vector&, const Vector&);
Vector operator-(const Vector&, const Vector&);
Vector operator*(const Vehicle&, const Vector&);
struct Matrix {
    Vector rows[4];
    RwMatrix* attachment;
    unsigned reserved;
    unsigned flags;
    Matrix();
    ~Matrix();
    void attach(RwMatrix*, bool);
};
struct Damage { int words; };
struct Color { Byte r, g, b, a; };
struct ColourState;
struct Cam;
#include "layout.hpp"
extern "C" {
extern Model** models;
extern int modelCount;
extern float D_08bb3b5c;
extern float D_08baa890;
extern float speedSquared_08bb34c4;
extern ColourState* colourState;
void fn_08a86d04(Vehicle*);
void empty_08afef74(Vehicle*);
Vector activePlayerPosition();
void fn_08b09d30(Vehicle*, float, float, int);
void fn_089cf3b0(Vehicle*, Vector, Vector, float);
Vector& member_08830b10(Vehicle*);
Vector& member_0883079c(Vehicle*);
Vector& identity_08830794(Vehicle*);
float fn_088302b0(const Vector&, const Vector&);
float fn_08830650(const Vector&);
Model* fn_08830e6c(Vehicle*);
Word fn_08830dc4(Model*, Word);
Vec3& identity_08830a50(ColPoint*);
Vec3& member_08830a58(ColPoint*);
Byte readByte_08830a70(ColPoint*);
void fn_088ff060(int, const Vector&, const Vector&, void*, float, int, int, int, int);
Word field_08830934(Vehicle*);
RwMatrix* member_08830238(Frame*);
Vector& member_088307ac(Matrix*);
void fn_08830a28(ColPoint*, const Vector&);
void writeByte_08830a68(ColPoint*, Word);
float fn_08830240(const float&);
float fn_088305b0(float);
Word fn_08833f7c(Vehicle*, ColPoint*, int);
void fn_08b205bc(Word, Vector, float, float, int, bool*);
int fn_08b0d8f8(Damage*, int);
Word testFlags_08830cd4(Handling*, Word);
Color fn_088ddfd8(ColourState*, float, float, int, int);
void fn_08b0b7f4(Vehicle*, Color*, Color*, float);
Word cameraZoneBit8();
Word playerZoneBit8();
extern Byte escapeStreamLock;
extern float rain_08bb3c38;
extern float D_08baa97c;
extern float D_08baa980;
short readShort_08830a20(Vehicle*);
Model* fn_08830840(int);
ColModel* fn_08830868(int);
void getCorners(Triangle*, void*, Vector*, Vector*, Vector*);
float fn_08830424(float, float);
Word fn_08830a78();
void fn_0884477c(Vehicle*);
Word testFlags_08830ce4(Handling*, Word);
Vector& fn_08830db4(Model*, int);
Word differentCoordinates(const Vector&, const Vector&);
float fn_08830498(float);
float fn_088304bc(float);
Vector fn_08830268(const Vehicle&, const Vector&);
float readFloat_08830e04(Vehicle*);
Word readWord_08830890();
Vector& member_088307e0(const void*);
Vector& member_088307a4(Vehicle*);
void fn_08b25c64(Byte, Vector, Vector, float, float, float, float, Byte, bool);
void fn_08981324(Word, Byte, Byte, Byte, Byte, const Vector&, float, float, Byte, Byte, Byte, Byte, Byte, float, bool, float);
void fn_08981398(Word, const Vector&, float, float);
extern Camera sceneCamera;
extern PlayerInfo playerTable[];
extern Byte currentPlayerIndex;
extern float foggyness_08bb3c3c;
extern float wetRoads_08bb3c30;
int leaf_08b01e00(Vehicle*);
Byte readByte_08833f6c();
Byte readByte_08833f74();
bool fn_08830e2c(Vehicle*);
Vehicle* currentVehicle();
float fn_08830634(const Vector&);
Vector& fn_08830678(Vector&, float);
float fn_08830508(float);
Word fn_08b0d88c(Damage*, int);
Byte readByte_08830d2c(Handling*);
Byte readByte_08830d34(Handling*);
void fn_088ab01c(Vector, Vector, Vector, Vector, Byte, Byte, Byte, Byte);
float fn_08830548(float);
void fn_0883060c(Vector&);
struct Texture;
extern Texture* texture_headlight_single;
void fn_08a979d4(Vehicle*, int);
float fn_08893460(float, float, float, bool*);
bool fn_08af8668(float, float, float, float*, int);
float readFloat_08830904();
float greaterValue_088303fc(const float&, const float&);
float leaf_08830368(const float&, const float&);
float fn_088305a0(float);
void identityMatrix(Matrix*, float);
void applyXYZ_088307b4(Matrix*, const Vector&);
void applyMatrix(Matrix*);
void setRotation(Matrix*, float, float, float);
void fn_0885f9b0(Matrix*, float);
void fn_0885f9d8(Matrix*, float);
void fn_0885fc3c(Matrix*, float);
void fn_0886004c(Matrix*, float, float, float);
void fn_0886001c(Matrix*, float);
void fn_088600c4(Matrix*, float, float, float);
extern Byte cheat_08bb2456;
extern int frameCounter;
void fn_0890043c(int, const Vector&, const Vector&, void*, float, const Color&, int, int, int, int);
float fn_08830d98(Model*, bool);
float fn_088304e0(float);
int readCondition_08b0d940(Damage*, int);
void fn_08a96364(Vehicle*, Word, Texture*, Vector*, float, float, float, float, Byte, Byte, Byte, float, float, float, bool);
}
// Build with -O2 -g -G8 -Xcheck=divide -Xsinllev=4. The original inlines these three helpers
// at their first call sites only (+0x60, +0xa8) and calls the out-of-line copies everywhere
// else; -Xsinllev=4 (or -Xinllev=5) reproduces that with no attribute.
struct Math {
    static float max(const float& a, const float& b) { return a > b ? a : b; }
};
struct Models {
    static Model* get(int id) { return id < modelCount ? models[id] : 0; }
};
struct Checks {
    static bool flag40(Vehicle* v) { return (Models::get(v->model)->flags & 0x40) != 0; }
};

extern "C" void preRenderAutomobile_0883d320(Vehicle* v)
{
    int i;
    Vector pos1, pos2, pos;
    if (v->model == 0xc2) fn_08a86d04(v);
    empty_08afef74(v);
    if (Checks::flag40(v)) {
        fn_08b09d30(v, 1.0f, activePlayerPosition().z, (int)Math::max(2.0f, 16.0f - D_08bb3b5c * 4.0f));
    }
    if (v->model == -943) {
        fn_089cf3b0(v, v->up, *v * Vector(0.218f, -0.3f, 0.0f), 1.0f);
    }
    {
    float fwdSpeed = fn_088302b0(member_08830b10(v), member_0883079c(v)) / 0.00555556f;
    if (!fn_08830dc4(fn_08830e6c(v), 2)) {
        if (v->model == -943) {
            for (int i = 0; i < 4; i++) {
                switch (v->wheelState[i]) {
                case 1:
                    fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[i]) + Vector(0.0f, 0.0f, 0.05f), Vector(0.0f, 0.0f, 0.0f), 0, 0.1f, 0, 0, 0, 0);
                    break;
                case 2:
                    fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[i]) + Vector(0.0f, 0.0f, 0.05f), Vector(0.0f, 0.0f, 0.0f), 0, 0.1f, 0, 0, 0, 0);
                    break;
                case 3:
                    fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[i]) + Vector(0.0f, 0.0f, 0.05f), Vector(0.0f, 0.0f, 0.0f), 0, 0.1f, 0, 0, 0, 0);
                    break;
                }
            }
        } else {
            if (field_08830934(v) == 2) {
                float scale = 1.5f;
                Matrix m;
                Vector pos;
                Vector world;
                m.attach(member_08830238(v->nodes[4]), false);
                pos = member_088307ac(&m);
                pos.z = scale * v->wheelOffset[3];
                world = *v * pos;
                fn_08830a28(&v->wheelPoints[3], world);
                writeByte_08830a68(&v->wheelPoints[3], 0);
                m.attach(member_08830238(v->nodes[7]), false);
                pos = member_088307ac(&m);
                pos.z = scale * v->wheelOffset[1];
                world = *v * pos;
                fn_08830a28(&v->wheelPoints[1], world);
                writeByte_08830a68(&v->wheelPoints[1], 0);
                m.attach(member_08830238(v->nodes[2]), false);
                pos = member_088307ac(&m);
                pos.z = scale * v->wheelOffset[2];
                world = *v * pos;
                fn_08830a28(&v->wheelPoints[2], world);
                writeByte_08830a68(&v->wheelPoints[2], 0);
                m.attach(member_08830238(v->nodes[5]), false);
                pos = member_088307ac(&m);
                pos.z = scale * v->wheelOffset[0];
                world = *v * pos;
                fn_08830a28(&v->wheelPoints[0], world);
                writeByte_08830a68(&v->wheelPoints[0], 0);
            }
            int drawParticles = fn_08830240(fwdSpeed) < 90.0f;
            if (field_08830934(v) == 3 || field_08830934(v) == 0 || field_08830934(v) == 1 || field_08830934(v) == 2) {
                bool rearSkidding = false;
                if (v->wheelState[1] == 2 || v->wheelState[3] == 2) rearSkidding = true;
                for (int wheel = 0; wheel < 4; wheel++) {
                    if (v->springRatioPrev[wheel] < D_08baa890 && readByte_08830a70(&v->wheelPoints[wheel]) != 0x13) {
                        switch (v->wheelState[wheel]) {
                        case 1:
                            if (fn_08833f7c(v, &v->wheelPoints[wheel], drawParticles)) {
                                fn_088ff060(0x43, identity_08830a50(&v->wheelPoints[wheel]) + Vector(0.0f, 0.0f, 0.25f), Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                                fn_088ff060(0x43, identity_08830a50(&v->wheelPoints[wheel]) + Vector(0.0f, 0.0f, 0.25f), Vector(0.0f, 0.0f, 0.05f), 0, 0.0f, 0, 0, 0, 0);
                            }
                            fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[wheel]) + Vector(0.0f, 0.0f, 0.25f), Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                            if (v->wheelTimer[wheel] > 0.0f)
                                fn_08b205bc((Word)v + wheel, identity_08830a50(&v->wheelPoints[wheel]), member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[wheel], &v->skidmarkBloody[wheel]);
                            break;
                        case 2:
                            if (wheel == 1 || wheel == 3 || rearSkidding) {
                                if (fn_088305b0(fwdSpeed) > 5.0f) {
                                    fn_08833f7c(v, &v->wheelPoints[wheel], drawParticles);
                                    fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[wheel]) + Vector(0.0f, 0.0f, 0.25f), Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                                }
                                if (v->wheelTimer[wheel] > 0.0f)
                                    fn_08b205bc((Word)v + wheel, identity_08830a50(&v->wheelPoints[wheel]), member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[wheel], &v->skidmarkBloody[wheel]);
                            }
                            break;
                        case 3:
                            if (fn_088305b0(fwdSpeed) > 5.0f) {
                                fn_08833f7c(v, &v->wheelPoints[wheel], drawParticles);
                                fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[wheel]) + Vector(0.0f, 0.0f, 0.25f), Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                            }
                            if (v->wheelTimer[wheel] > 0.0f)
                                fn_08b205bc((Word)v + wheel, identity_08830a50(&v->wheelPoints[wheel]), member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[wheel], &v->skidmarkBloody[wheel]);
                            break;
                        default:
                            if (fn_08830240(fwdSpeed) > 5.0f)
                                fn_08833f7c(v, &v->wheelPoints[wheel], drawParticles);
                            if (v->skidmarkBloody[wheel] || v->skidmarkMuddy[wheel])
                                if (v->wheelTimer[wheel] > 0.0f)
                                    fn_08b205bc((Word)v + wheel, identity_08830a50(&v->wheelPoints[wheel]), member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[wheel], &v->skidmarkBloody[wheel]);
                            break;
                        }
                    }
                    if (fn_08b0d8f8(&v->damage, wheel) == 1 && v->springRatioPrev[wheel] < D_08baa890) {
                        if ((speedSquared_08bb34c4 = fn_08830650(member_08830b10(v))) > 0.01f
                            && readByte_08830a70(&v->wheelPoints[wheel]) != 2
                            && readByte_08830a70(&v->wheelPoints[wheel]) != 4
                            && readByte_08830a70(&v->wheelPoints[wheel]) != 0x12
                            && readByte_08830a70(&v->wheelPoints[wheel]) != 0x21
                            && readByte_08830a70(&v->wheelPoints[wheel]) != 0x13) {
                            float along = fn_088302b0(member_08830a58(&v->wheelPoints[wheel]), member_08830b10(v));
                            Vector friction = member_08830b10(v) - along * member_08830a58(&v->wheelPoints[wheel]);
                            Vector point(identity_08830a50(&v->wheelPoints[wheel]));
                            if (wheel == 0 || wheel == 1) {
                                friction -= 0.05f * identity_08830794(v);
                                point -= 0.15f * identity_08830794(v);
                            } else {
                                friction += 0.05f * identity_08830794(v);
                                point += 0.15f * identity_08830794(v);
                            }
                            fn_088ff060(1, identity_08830a50(&v->wheelPoints[wheel]), 0.25f * friction, 0, 0.0f, 0, 0, 0, 0);
                            if (speedSquared_08bb34c4 > 0.04f)
                                fn_088ff060(1, identity_08830a50(&v->wheelPoints[wheel]), 0.25f * friction, 0, 0.0f, 0, 0, 0, 0);
                            if (speedSquared_08bb34c4 > 0.16f) {
                                fn_088ff060(1, identity_08830a50(&v->wheelPoints[wheel]), 0.25f * friction, 0, 0.0f, 0, 0, 0, 0);
                                fn_088ff060(1, identity_08830a50(&v->wheelPoints[wheel]), 0.25f * friction, 0, 0.0f, 0, 0, 0, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    if (testFlags_08830cd4(v->handling, 0x800000)) {
        Color low = fn_088ddfd8(colourState, 0.5f, 0.5f, 0xa0, 0xc4);
        Color high = fn_088ddfd8(colourState, 0.9f, 0.85f, 0xc4, 0xe4);
        fn_08b0b7f4(v, &high, &low, 0.05f);
    }
    if (v->nodes[3]) {
        Vector offset;
        offset = member_0883079c(v) * 2.0f;
        if (v->springRatioPrev[1] < D_08baa890 && readByte_08830a70(&v->wheelPoints[1]) != 0x13) {
            switch (v->wheelState[1]) {
            case 1:
                fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[1]) + Vector(0.0f, 0.0f, 0.25f) + offset, Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                if (v->wheelTimer[1] > 0.0f)
                    fn_08b205bc((Word)v + 5, identity_08830a50(&v->wheelPoints[1]) + offset, member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[1], &v->skidmarkBloody[1]);
                break;
            case 2:
                fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[1]) + Vector(0.0f, 0.0f, 0.25f) + offset, Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                if (v->wheelTimer[1] > 0.0f)
                    fn_08b205bc((Word)v + 5, identity_08830a50(&v->wheelPoints[1]) + offset, member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[1], &v->skidmarkBloody[1]);
                break;
            case 3:
                fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[1]) + Vector(0.0f, 0.0f, 0.25f) + offset, Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                if (v->wheelTimer[1] > 0.0f)
                    fn_08b205bc((Word)v + 5, identity_08830a50(&v->wheelPoints[1]) + offset, member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[1], &v->skidmarkBloody[1]);
                break;
            }
        }
        if (v->springRatioPrev[3] < D_08baa890 && readByte_08830a70(&v->wheelPoints[3]) != 0x13) {
            switch (v->wheelState[3]) {
            case 1:
                fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[3]) + Vector(0.0f, 0.0f, 0.25f) + offset, Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                if (v->wheelTimer[3] > 0.0f)
                    fn_08b205bc((Word)v + 6, identity_08830a50(&v->wheelPoints[3]) + offset, member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[3], &v->skidmarkBloody[3]);
                break;
            case 2:
                fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[3]) + Vector(0.0f, 0.0f, 0.25f) + offset, Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                if (v->wheelTimer[3] > 0.0f)
                    fn_08b205bc((Word)v + 6, identity_08830a50(&v->wheelPoints[3]) + offset, member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[3], &v->skidmarkBloody[3]);
                break;
            case 3:
                fn_088ff060(0x42, identity_08830a50(&v->wheelPoints[3]) + Vector(0.0f, 0.0f, 0.25f) + offset, Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
                if (v->wheelTimer[3] > 0.0f)
                    fn_08b205bc((Word)v + 6, identity_08830a50(&v->wheelPoints[3]) + offset, member_0883079c(v).x, member_0883079c(v).y, v->skidmarkType[3], &v->skidmarkBloody[3]);
                break;
            }
        }
    }
    if (!cameraZoneBit8() && !playerZoneBit8() && !escapeStreamLock && fn_088305b0(fwdSpeed) < 20.0f && rain_08bb3c38 > 0.02f) {
        fn_08830840(readShort_08830a20(v));
        ColModel* col = fn_08830868(readShort_08830a20(v));
        int count = col->numTriangles;
        for (int tri = 0; tri < count; tri++) {
            Vector p1, p2, p3;
            getCorners(&col->triangles[tri], col->vertices, &p1, &p2, &p3);
            Vector w1 = *v * p1;
            Vector w2 = *v * p2;
            Vector w3 = *v * p3;
            Vector c = (w1 + w2 + w3) * 0.3333f;
            float spread = 0.4f;
            int drops = (int)(rain_08bb3c38 * 4.5f) + 1;
            for (int j = 0; j < drops; j++) {
                Vector pos = c;
                pos.x += fn_08830424(-spread, spread);
                pos.y += fn_08830424(-spread, spread);
                fn_088ff060(0x26, pos, Vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 0, 0, fn_08830a78() & 1, 0);
            }
        }
    }
    fn_0884477c(v);
    if (v->engineOn && !testFlags_08830ce4(v->handling, 0x1000)) {
        // A named local keeps the constant on the left of the compare (a literal is moved to the
        // right), and only while its name sorts before the other operand's.
        float exhaustLimit = 130.0f;
        if (exhaustLimit > fwdSpeed) {
        Model* mi = fn_08830840(readShort_08830a20(v));
        Vector exhaustPos = fn_08830db4(mi, 6);
        if (differentCoordinates(exhaustPos, Vector(0.0f, 0.0f, 0.0f))) {
            Vector dir1, dir2, pos1, pos2;
            dir2.z = 0.0f;
            dir1.z = 0.0f;
            if (fwdSpeed < 10.0f) {
                float s = fn_08830498(v->steerAngle);
                float c = fn_088304bc(v->steerAngle);
                Vector world = fn_08830268(*v, Vector(-s, c, 0.0f));
                float r = fn_08830424(-0.06f, -0.03f);
                dir1.x = r * world.x;
                dir1.y = r * world.y;
            } else {
                dir1.x = member_08830b10(v).x;
                dir1.y = member_08830b10(v).y;
            }
            pos1 = *v * exhaustPos;
            if (testFlags_08830ce4(v->handling, 0x2000)) {
                Vector mirrored = exhaustPos;
                mirrored.x = -mirrored.x;
                pos2 = *v * mirrored;
                dir2 = dir1;
            }
            float fumes = fn_08830424(1.0f, 3.0f);
            if ((readFloat_08830e04(v) + 1.1f) * fumes > D_08baa97c) {
                i = 0;
                do {
                    fn_088ff060(0x41, pos1, dir1, 0, 0.0f, 0, 0, 0, 0);
                    if (testFlags_08830ce4(v->handling, 0x2000))
                        fn_088ff060(0x41, pos2, dir2, 0, 0.0f, 0, 0, 0, 0);
                    if (readFloat_08830e04(v) > D_08baa980 && v->currentGear < 3) {
                        if (fn_08830a78() & 1)
                            fn_088ff060(0x41, pos1, dir1, 0, 0.0f, 0, 0, 0, 0);
                        else if (testFlags_08830ce4(v->handling, 0x2000))
                            fn_088ff060(0x41, pos2, dir2, 0, 0.0f, 0, 0, 0, 0);
                    }
                    i = 99;
                } while (i < 4);
            }
        }
    }
    }
    switch (readShort_08830a20(v)) {
    case 0xc2:
    case 0xcf:
    case 0xe3:
    case 0xea:
        if (v->sirenOrAlarm) {
            // Both colours are always set here. The outer switch admits only 0xc2, 0xcf, 0xe3 and 0xea, the inner
            // switch reads the same field (0x08830a20 is `lh v0, 0x56(a0)`) with no store or other call in between,
            // and each of those four cases sets all six values. The default is unreachable, but the compiler
            // cannot see that and warns. The original has no code that would set them in the default.
            Byte r1, g1, b1, r2, g2, b2, r, g, b;
            switch (readShort_08830a20(v)) {
            case 0xc2:
                pos1 = Vector(0.91f, 1.7f, 1.86f);
                pos2 = Vector(-0.91f, 1.7f, 1.86f);
                r1 = 255; g1 = 0; b1 = 0; r2 = 255; g2 = 255; b2 = 0;
                break;
            case 0xcf:
                pos1 = Vector(0.47f, -0.4f, 1.0f);
                pos2 = Vector(-0.47f, -0.4f, 1.0f);
                r1 = 255; g1 = 0; b1 = 0; r2 = 0; g2 = 0; b2 = 255;
                break;
            case 0xea:
                pos1 = Vector(0.7f, 0.98f, 1.55f);
                pos2 = Vector(-0.7f, 0.98f, 1.55f);
                r1 = 255; g1 = 0; b1 = 0; r2 = 0; g2 = 0; b2 = 255;
                break;
            case 0xe3:
                pos1 = Vector(0.95f, 0.64f, 1.6f);
                pos2 = Vector(-0.95f, 0.64f, 1.6f);
                r1 = 255; g1 = 0; b1 = 0; r2 = 255; g2 = 255; b2 = 255;
                break;
            default:
                break;
            }
            Word t = readWord_08830890() & 0x3ff;
            if (t < 0x200) {
                r = r1 / 6;
                g = g1 / 6;
                b = b1 / 6;
            } else {
                r = r2 / 6;
                g = g2 / 6;
                b = b2 / 6;
            }
            t &= 0x1ff;
            if (t < 100) {
                r *= t / 100.0f;
                g *= t / 100.0f;
                b *= t / 100.0f;
            } else if (t > 412) {
                r *= (0x200 - t) / 100.0f;
                g *= (0x200 - t) / 100.0f;
                b *= (0x200 - t) / 100.0f;
            }
            Vector centre = member_088307e0(v);
            float angle = (readWord_08830890() & 0x3ff) * (6.28f / 1024.0f);
            fn_08830498(angle);
            fn_088304bc(angle);
            fn_08b25c64(0, centre + 2.0f * member_088307a4(v), Vector(0.0f, 0.0f, 0.0f), 12.0f, r / 50.0f, g / 50.0f, b / 50.0f, 0, true);
            {
                pos1 = *v * pos1;
                pos2 = *v * pos2;
            }
            for (Byte k = 0; k < 4; k++) {
                Byte sirenTimer = ((readWord_08830890() + (k << 6)) >> 8) & 3;
                pos = (pos1 * (float)k + pos2 * (3.0f - k)) * (1.0f / 3.0f);
                switch (sirenTimer) {
                case 0:
                    fn_08981324((Word)v + k + 0x15, r1, g1, b1, 0xff, pos, 0.4f, 50.0f, 0, k == 1 ? 2 : 0, 0, 0, 0, 0.0f, false, 1.5f);
                    break;
                case 2:
                    fn_08981324((Word)v + k + 0x15, r2, g2, b2, 0xff, pos, 0.4f, 50.0f, 0, 0, 0, 0, 0, 0.0f, false, 1.5f);
                    break;
                default:
                    fn_08981398((Word)v + k + 0x15, pos, 50.0f, 0.0f);
                    break;
                }
            }
        }
        break;
    case 0xe2:
        if (v->beaconOn) {
            Vector lamp = member_088307e0(v) + 0.9f * member_088307a4(v) + -0.3f * member_0883079c(v);
            fn_08981324((Word)v + 0x11, 0x80, 0x80, 0, 0xff, lamp, 0.8f, 50.0f, 1, 0, 1, 0, 0, 0.0f, false, 1.5f);
            fn_08b25c64(0, lamp, Vector(0.0f, 0.0f, 0.0f), 10.0f, 1.0f, 1.0f, 0.5f, 0, true);
        }
        break;
    case 0xb7:
        if (v->beaconOn) {
            Vector lamp = member_088307e0(v) + 0.9f * member_088307a4(v) + 0.0f * member_0883079c(v);
            fn_08981324((Word)v + 0x11, 0x80, 0x80, 0, 0xff, lamp, 0.8f, 50.0f, 1, 0, 1, 0, 0, 0.0f, false, 1.5f);
            fn_08b25c64(0, lamp, Vector(0.0f, 0.0f, 0.0f), 10.0f, 1.0f, 1.0f, 0.5f, 0, true);
        }
        break;
    case -0x3a9:
    case -0x3bf:
        if (v->beaconOn) {
            Vector lamp = member_088307e0(v) + 0.85f * member_088307a4(v) + -0.3f * member_0883079c(v);
            fn_08981324((Word)v + 0x11, 0x80, 0x80, 0, 0xff, lamp, 0.8f, 50.0f, 1, 0, 1, 0, 0, 0.0f, false, 1.5f);
            fn_08b25c64(0, lamp, Vector(0.0f, 0.0f, 0.0f), 10.0f, 1.0f, 1.0f, 0.5f, 0, true);
        }
        break;
    case 0xcc:
    case 0xc1:
        if (v->sirenOrAlarm) {
            pos = *v * Vector(0.4f, 0.6f, 0.3f);
            if ((readWord_08830890() & 0x100) && fn_088302b0(member_0883079c(v), member_088307e0(v) - member_088307e0(&sceneCamera)) < 0.0f) {
                if (readShort_08830a20(v) == 0xcc)
                    fn_08981324((Word)v + 0x15, 0xff, 0x46, 0x46, 0xff, pos, 0.4f, 50.0f, 0, 0, 0, 0, 0, 0.0f, false, 1.5f);
                else
                    fn_08981324((Word)v + 0x15, 0xff, 0, 0, 0xff, pos, 0.4f, 50.0f, 0, 0, 0, 0, 0, 0.0f, false, 1.5f);
            } else {
                fn_08981398((Word)v + 0x15, pos, 50.0f, 0.0f);
            }
        }
        break;
    case 0x10c:
        if (v->sirenOrAlarm) {
            pos = *v * Vector(0.45f, 1.0f, 0.55f);
            if ((readWord_08830890() & 0x100) && fn_088302b0(member_0883079c(v), member_088307e0(v) - member_088307e0(&sceneCamera)) < 0.0f) {
                fn_08981324((Word)v + 0x15, 0xff, 0, 0, 0xff, pos, 0.4f, 50.0f, 0, 0, 0, 0, 0, 0.0f, false, 1.5f);
            } else {
                fn_08981398((Word)v + 0x15, pos, 50.0f, 0.0f);
            }
        }
        break;
    }
    if (readShort_08830a20(v) != -0x3af && readShort_08830a20(v) != -0x3b6 && readShort_08830a20(v) != 0xf6
        && readShort_08830a20(v) != -0x3d8 && leaf_08b01e00(v) != 3) {
        bool shouldLightsBeOn = readByte_08833f6c() > 20
            || readByte_08833f6c() > 19 && (v->randomSeed & 0x3f) < readByte_08833f74()
            || readByte_08833f6c() < 6
            || readByte_08833f6c() < 7 && readByte_08833f74() < (v->randomSeed & 0x3f)
            || foggyness_08bb3c3c > v->randomSeed / 50000.0f
            || wetRoads_08bb3c30 > v->randomSeed / 50000.0f;
        if (shouldLightsBeOn != v->lightsOn && field_08830934(v) != 5) {
            if (field_08830934(v) != 4) {
                v->lightsOn = shouldLightsBeOn;
            } else {
                if (v->lightsOn
                    && fn_08830240(member_088307e0(&sceneCamera).x - member_088307e0(v).x)
                       + fn_08830240(member_088307e0(&sceneCamera).y - member_088307e0(v).y) > 100.0f)
                    v->lightsOn = false;
            }
        }
        bool alarmOn, alarmOff;
        alarmOn = alarmOff = false;
        if (fn_08830e2c(v)) {
            if (readWord_08830890() & 0x100)
                alarmOn = true;
            else
                alarmOff = true;
        }
        bool playerHidden = false;
        if (currentVehicle() == v && playerTable[currentPlayerIndex].hidden)
            playerHidden = true;
        if ((v->engineOn && v->lightsOn && !v->lightsDisabled || alarmOn || alarmOff) && !playerHidden) {
            Vector lightL, lightR, shadowPos, lookVector, headLightPos, tailLightPos;
            lookVector = member_088307e0(v) - member_088307e0(&sceneCamera);
            float camDist = fn_08830634(lookVector);
            if (camDist != 0.0f)
                fn_08830678(lookVector, 1.0f / camDist);
            else
                lookVector = Vector(1.0f, 0.0f, 0.0f);
            float behindness = fn_088302b0(lookVector, member_0883079c(v));
            if (behindness > 1.0f)
                behindness = 1.0f;
            else if (behindness < -1.0f)
                behindness = -1.0f;
            float angle = fn_088305b0(fn_08830508(behindness));
            float ahead, intensity, size;
            headLightPos = fn_08830db4(fn_08830840(readShort_08830a20(v)), 0);
            lightR = *v * headLightPos;
            lightL = lightR;
            lightL -= identity_08830794(v) * (headLightPos.x * 2.0f);
            if (fn_088302b0(lightR - member_088307e0(&sceneCamera), member_0883079c(v)) < 0.0f
                && (sceneCamera.cams[sceneCamera.activeCam].mode != 0x10 || v != currentVehicle())) {
                ahead = -behindness;
                intensity = ahead * 0.5f + 0.3f;
                size = (ahead + 1.0f) * 0.5f;
                if (behindness < -0.97f && camDist < 50.0f) {
                    if (testFlags_08830cd4(v->handling, 0x400000)) {
                    if (!fn_08b0d88c(&v->damage, 0))
                        fn_08981324((Word)v + 6, 150, 150, 195, 0xff, lightL, 0.3f, sceneCamera.lodMultiplier * 45.0f, 4, 0, 1, 0, 0, angle, false, 1.5f);
                    if (!fn_08b0d88c(&v->damage, 1))
                        fn_08981324((Word)v + 7, 150, 150, 195, 0xff, lightR, 0.3f, sceneCamera.lodMultiplier * 45.0f, 4, 0, 1, 0, 0, angle, false, 1.5f);
                    } else {
                    if (!fn_08b0d88c(&v->damage, 0))
                        fn_08981324((Word)v + 6, 160, 160, 140, 0xff, lightL, 0.3f, sceneCamera.lodMultiplier * 45.0f, 4, 0, 1, 0, 0, angle, false, 1.5f);
                    if (!fn_08b0d88c(&v->damage, 1))
                        fn_08981324((Word)v + 7, 160, 160, 140, 0xff, lightR, 0.3f, sceneCamera.lodMultiplier * 45.0f, 4, 0, 1, 0, 0, angle, false, 1.5f);
                    }
                }
                if (!alarmOff) {
                    if (testFlags_08830cd4(v->handling, 0x400000)) {
                        if (!fn_08b0d88c(&v->damage, 0))
                            fn_08981324((Word)v, intensity * 190.0f, intensity * 190.0f, intensity * 255.0f, 0xff, lightL, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 1))
                            fn_08981324((Word)v + 1, intensity * 190.0f, intensity * 190.0f, intensity * 255.0f, 0xff, lightR, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                    } else {
                        if (!fn_08b0d88c(&v->damage, 0))
                            fn_08981324((Word)v, intensity * 210.0f, intensity * 210.0f, intensity * 195.0f, 0xff, lightL, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 1))
                            fn_08981324((Word)v + 1, intensity * 210.0f, intensity * 210.0f, intensity * 195.0f, 0xff, lightR, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                    }
                } else {
                    if (!fn_08b0d88c(&v->damage, 0))
                        fn_08981324((Word)v, 0, 0, 0, 0, lightL, size, 0.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                    if (!fn_08b0d88c(&v->damage, 1))
                        fn_08981324((Word)v + 1, 0, 0, 0, 0, lightR, size, 0.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                }
            } else {
                if (!fn_08b0d88c(&v->damage, 0))
                    fn_08981398((Word)v, lightL, sceneCamera.lodMultiplier * 50.0f, angle);
                if (!fn_08b0d88c(&v->damage, 1))
                    fn_08981398((Word)v + 1, lightR, sceneCamera.lodMultiplier * 50.0f, angle);
            }
            if (!fn_08b0d88c(&v->damage, 0) && !v->flag4c_5)
                fn_088ab01c(lightL, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d2c(v->handling) + 4, 0, 0, 0);
            if (!fn_08b0d88c(&v->damage, 1) && !v->flag4c_5)
                fn_088ab01c(lightR, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d2c(v->handling) + 4, 0, 0, 0);
            tailLightPos = fn_08830db4(fn_08830840(readShort_08830a20(v)), 1);
            lightR = *v * tailLightPos;
            lightL = lightR;
            lightL -= identity_08830794(v) * (tailLightPos.x * 2.0f);
            if (fn_088302b0(lightR - member_088307e0(&sceneCamera), member_0883079c(v)) > 0.0f) {
                intensity = behindness * 0.4f + 0.4f;
                size = (behindness + 1.0f) * 0.5f;
                if (v->gasPedal < 0.0f) {
                    intensity += 0.4f;
                    size += 0.3f;
                    if (!fn_08b0d88c(&v->damage, 2))
                        fn_08981324((Word)v + 14, intensity * 128.0f, intensity * 128.0f, intensity * 128.0f, 0xff, lightL, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                    if (!fn_08b0d88c(&v->damage, 3))
                        fn_08981324((Word)v + 15, intensity * 128.0f, intensity * 128.0f, intensity * 128.0f, 0xff, lightR, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                } else {
                    if (v->brakePedal > 0.0f) {
                        intensity += 0.4f;
                        size += 0.3f;
                    }
                    if (!alarmOff) {
                        if (!fn_08b0d88c(&v->damage, 2))
                            fn_08981324((Word)v + 14, intensity * 128.0f, 0, 0, 0xff, lightL, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 3))
                            fn_08981324((Word)v + 15, intensity * 128.0f, 0, 0, 0xff, lightR, size, sceneCamera.lodMultiplier * 50.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                    } else {
                        if (!fn_08b0d88c(&v->damage, 2))
                            fn_08981324((Word)v + 14, 0, 0, 0, 0, lightL, size, 0.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 3))
                            fn_08981324((Word)v + 15, 0, 0, 0, 0, lightR, size, 0.0f, 8, 0, 1, 0, 1, angle, false, 1.5f);
                    }
                }
            } else {
                if (!fn_08b0d88c(&v->damage, 2))
                    fn_08981398((Word)v + 14, lightL, 50.0f, angle);
                if (!fn_08b0d88c(&v->damage, 3))
                    fn_08981398((Word)v + 15, lightR, 50.0f, angle);
            }
            if (!fn_08b0d88c(&v->damage, 2))
                fn_088ab01c(lightL, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d34(v->handling) + 8, 0, 0, 0);
            if (!fn_08b0d88c(&v->damage, 3))
                fn_088ab01c(lightR, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d34(v->handling) + 8, 0, 0, 0);
            if (!alarmOff) {
                shadowPos = member_088307e0(v);
                float fwdX = member_0883079c(v).x;
                float fwdY = member_0883079c(v).y;
                float scale = fwdX * fwdX + fwdY * fwdY;
                if (scale != 0.0f)
                    scale = fn_08830548(scale);
                fwdX *= scale;
                fwdY *= scale;
                shadowPos.x += (headLightPos.y + 7.0f) * fwdX;
                shadowPos.y += (headLightPos.y + 7.0f) * fwdY;
                shadowPos.z += 2.0f;
                if (!fn_08b0d88c(&v->damage, 1) && !fn_08b0d88c(&v->damage, 0))
                    fn_08a96364(v, (Word)v + 0x16, texture_headlight_single, &shadowPos, fwdX * 7.0f, fwdY * 7.0f, fwdY * -3.5f, fwdX * 3.5f, 0x91, 0x91, 0x91, 7.0f, -0.4f, 1.4f, true);
                else if (!fn_08b0d88c(&v->damage, 1))
                    fn_08a96364(v, (Word)v + 0x16, texture_headlight_single, &shadowPos, fwdX * 7.0f, fwdY * 7.0f, fwdY * -3.5f, fwdX * 3.5f, 0x91, 0x91, 0x91, 7.0f, 9.9f, 1.4f, false);
                else if (!fn_08b0d88c(&v->damage, 0))
                    fn_08a96364(v, (Word)v + 0x16, texture_headlight_single, &shadowPos, fwdX * 7.0f, fwdY * 7.0f, fwdY * -3.5f, fwdX * 3.5f, 0x91, 0x91, 0x91, 7.0f, -0.4f, 1.4f, false);
                shadowPos.x -= (headLightPos.y + 9.1f - tailLightPos.y) * fwdX;
                shadowPos.y -= (headLightPos.y + 9.1f - tailLightPos.y) * fwdY;
                if (v->gasPedal < 0.0f) {
                    if (!fn_08b0d88c(&v->damage, 3) && !fn_08b0d88c(&v->damage, 2))
                        fn_08a96364(v, (Word)v + 0x19, texture_headlight_single, &shadowPos, fwdX * -2.0f, fwdY * -2.0f, fwdY * 1.5f, fwdX * -1.5f, 0x16, 0x16, 0x16, 4.0f, -0.5f, 1.5f, true);
                    else if (!fn_08b0d88c(&v->damage, 3))
                        fn_08a96364(v, (Word)v + 0x19, texture_headlight_single, &shadowPos, fwdX * -2.0f, fwdY * -2.0f, fwdY * 1.5f, fwdX * -1.5f, 0x16, 0x16, 0x16, 4.0f, 9.9f, 1.5f, false);
                    else if (!fn_08b0d88c(&v->damage, 2))
                        fn_08a96364(v, (Word)v + 0x19, texture_headlight_single, &shadowPos, fwdX * -2.0f, fwdY * -2.0f, fwdY * 1.5f, fwdX * -1.5f, 0x16, 0x16, 0x16, 4.0f, -0.5f, 1.5f, false);
                } else {
                    if (!fn_08b0d88c(&v->damage, 3) && !fn_08b0d88c(&v->damage, 2))
                        fn_08a96364(v, (Word)v + 0x19, texture_headlight_single, &shadowPos, fwdX * -2.0f, fwdY * -2.0f, fwdY * 1.5f, fwdX * -1.5f, 0x28, 0, 0, 4.0f, -0.5f, 1.5f, true);
                    else if (!fn_08b0d88c(&v->damage, 3))
                        fn_08a96364(v, (Word)v + 0x19, texture_headlight_single, &shadowPos, fwdX * -2.0f, fwdY * -2.0f, fwdY * 1.5f, fwdX * -1.5f, 0x28, 0, 0, 4.0f, 9.9f, 1.5f, false);
                    else if (!fn_08b0d88c(&v->damage, 2))
                        fn_08a96364(v, (Word)v + 0x19, texture_headlight_single, &shadowPos, fwdX * -2.0f, fwdY * -2.0f, fwdY * 1.5f, fwdX * -1.5f, 0x28, 0, 0, 4.0f, -0.5f, 1.5f, false);
                }
            }
            if (v == currentVehicle() && !alarmOff) {
                Vector tailPos;
                if (!fn_08b0d88c(&v->damage, 0) || !fn_08b0d88c(&v->damage, 1)) {
                    if (member_08830b10(currentVehicle()).x * member_08830b10(currentVehicle()).x
                        + member_08830b10(currentVehicle()).y * member_08830b10(currentVehicle()).y < 0.45f * 0.45f)
                        fn_08b25c64(1, member_088307e0(v), member_0883079c(v), 20.0f, 1.0f, 1.0f, 1.0f, 1, false);
                    else
                        fn_08b25c64(1, member_088307e0(v), member_0883079c(v), 20.0f, 1.0f, 1.0f, 1.0f, 0, false);
                }
                tailPos = member_088307e0(v) - member_0883079c(v) * 4.0f;
                if (!fn_08b0d88c(&v->damage, 2) || !fn_08b0d88c(&v->damage, 3)) {
                    if (v->brakePedal > 0.0f)
                        fn_08b25c64(0, tailPos, Vector(0.0f, 0.0f, 0.0f), 10.0f, 1.0f, 0.0f, 0.0f, 0, false);
                    else
                        fn_08b25c64(0, tailPos, Vector(0.0f, 0.0f, 0.0f), 7.0f, 0.6f, 0.0f, 0.0f, 0, false);
                }
            }
    // MARK_TAIL
        } else if (field_08830934(v) != 4 && field_08830934(v) != 5 && !v->lightsDisabled && !playerHidden) {
            Vector lightL, lightR, tailLightPos;
            tailLightPos = fn_08830db4(fn_08830840(readShort_08830a20(v)), 1);
            lightR = *v * tailLightPos;
            lightL = lightR;
            lightL -= identity_08830794(v) * (tailLightPos.x * 2.0f);
            if (v->brakePedal > 0.0f || v->gasPedal < 0.0f) {
                Vector lookVector;
                lookVector = member_088307e0(v) - member_088307e0(&sceneCamera);
                fn_0883060c(lookVector);
                if (fn_088302b0(lookVector, member_0883079c(v)) > 0.0f) {
                    if (v->gasPedal < 0.0f) {
                        if (!fn_08b0d88c(&v->damage, 2))
                            fn_08981324((Word)v + 14, 0x78, 0x78, 0x78, 0xff, lightL, 1.2f, sceneCamera.lodMultiplier * 50.0f, 0, 0, 1, 0, 1, 0.0f, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 3))
                            fn_08981324((Word)v + 15, 0x78, 0x78, 0x78, 0xff, lightR, 1.2f, sceneCamera.lodMultiplier * 50.0f, 0, 0, 1, 0, 1, 0.0f, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 2))
                            fn_088ab01c(lightL, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d34(v->handling) + 4, 0, 0, 0);
                        if (!fn_08b0d88c(&v->damage, 3))
                            fn_088ab01c(lightR, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d34(v->handling) + 4, 0, 0, 0);
                    } else {
                        if (!fn_08b0d88c(&v->damage, 2))
                            fn_08981324((Word)v + 14, 0x78, 0, 0, 0xff, lightL, 1.2f, sceneCamera.lodMultiplier * 50.0f, 0, 0, 1, 0, 1, 0.0f, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 3))
                            fn_08981324((Word)v + 15, 0x78, 0, 0, 0xff, lightR, 1.2f, sceneCamera.lodMultiplier * 50.0f, 0, 0, 1, 0, 1, 0.0f, false, 1.5f);
                        if (!fn_08b0d88c(&v->damage, 2))
                            fn_088ab01c(lightL, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d34(v->handling) + 8, 0, 0, 0);
                        if (!fn_08b0d88c(&v->damage, 3))
                            fn_088ab01c(lightR, member_088307a4(v), identity_08830794(v), member_0883079c(v), readByte_08830d34(v->handling) + 8, 0, 0, 0);
                    }
                } else {
                    if (!fn_08b0d88c(&v->damage, 2))
                        fn_08981398((Word)v + 14, lightL, sceneCamera.lodMultiplier * 50.0f, 0.0f);
                    if (!fn_08b0d88c(&v->damage, 3))
                        fn_08981398((Word)v + 15, lightR, sceneCamera.lodMultiplier * 50.0f, 0.0f);
                }
            } else {
                if (!fn_08b0d88c(&v->damage, 2))
                    fn_08981398((Word)v + 14, lightL, sceneCamera.lodMultiplier * 50.0f, 0.0f);
                if (!fn_08b0d88c(&v->damage, 3))
                    fn_08981398((Word)v + 15, lightR, sceneCamera.lodMultiplier * 50.0f, 0.0f);
            }
        }
    }
    if (testFlags_08830ce4(v->handling, 0x2000000))
        fn_08a979d4(v, 2);
    else if (readShort_08830a20(v) == -0x3d8)
        fn_08a979d4(v, 4);
    else
        fn_08a979d4(v, 0);
    if (testFlags_08830ce4(v->handling, 0x2000000) && v->rotorSpeed > (0.15f * 0.75f) && member_088307e0(v).z < 30.0f) {
        bool found = false;
        float waterZ = -1000.0f;
        float groundZ = fn_08893460(member_088307e0(v).x, member_088307e0(v).y, member_088307e0(v).z, &found);
        if (!fn_08af8668(member_088307e0(v).x, member_088307e0(v).y, member_088307e0(v).z, &waterZ, 0))
            waterZ = 0.0f;
        if (groundZ < waterZ)
            groundZ = waterZ;
        int amount = (int)fn_088305a0((int)greaterValue_088303fc(2.0f, 16.0f - readFloat_08830904() * 4.0f) * (v->rotorSpeed - (0.15f * 0.75f)) / (0.22f - 0.15f * 0.75f));
        float range = 10.0f;
        if (readShort_08830a20(v) == -0x3cb || readShort_08830a20(v) == -0x3cc)
            range = 3.0f;
        if (member_088307e0(v).z - groundZ < range)
            fn_08b09d30(v, range - (member_088307e0(v).z - groundZ), groundZ, amount);
    }
    }
    Matrix mat;
    Vector wheelPos;
    Model* mi = fn_08830840(v->model);
    if (readShort_08830a20(v) == 0xf6 && v->nodes[18]) {
        Matrix m;
        Vector p;
        m.attach(member_08830238(v->nodes[18]), false);
        p = member_088307ac(&m);
        identityMatrix(&m, v->rotorAngle);
        applyXYZ_088307b4(&m, p);
        applyMatrix(&m);
    }
    Color col = { 255, 255, 255, 32 };
    mat.attach(member_08830238(v->nodes[4]), false);
    wheelPos = member_088307ac(&mat);
    wheelPos.z = v->wheelOffset[3];
    if (fn_08b0d8f8(&v->damage, 3) == 1)
        setRotation(&mat, v->wheelRot[3], 0.0f, fn_08830498(v->wheelRot[3]) * 0.3f);
    else
        fn_0885f9b0(&mat, v->wheelRot[3]);
    if (field_08830934(v) == 0) {
        if (cheat_08bb2456 && v->springRatioPrev[3] < D_08baa890 && readByte_08830a70(&v->wheelPoints[3]) == 0x13) {
            fn_0885fc3c(&mat, -1.5707964f);
            if ((frameCounter + 3) & 1) {
                fn_0890043c(0x1f, identity_08830a50(&v->wheelPoints[3]), 0.5f * member_08830b10(v) + 0.1f * identity_08830794(v), 0, 0.4f, col, 0, 0, 0, 0);
            } else {
                fn_0890043c(0x2c, identity_08830a50(&v->wheelPoints[3]), 0.3f * member_08830b10(v) + 0.15f * identity_08830794(v) + Vector(0.0f, 0.0f, 0.1f), 0, 0.15f, col, (int)fn_08830424(0.0f, 10.0f), (int)fn_08830424(0.0f, 90.0f), 1, 0);
            }
        } else {
            float camber = wheelPos.z + v->suspensionOffset - fn_08830d98(mi, true) * 0.5f;
            if (readShort_08830a20(v) == -0x3e2)
                camber *= 0.6f;
            fn_0885fc3c(&mat, fn_088304e0(leaf_08830368(1.0f, greaterValue_088303fc(-1.0f, -camber))));
        }
    }
    if (testFlags_08830cd4(v->handling, 0x4000))
        fn_0886004c(&mat, fn_08830d98(mi, true) * 1.15f, fn_08830d98(mi, true), fn_08830d98(mi, true));
    else
        fn_0886001c(&mat, fn_08830d98(mi, true));
    applyXYZ_088307b4(&mat, wheelPos);
    applyMatrix(&mat);
    mat.attach(member_08830238(v->nodes[7]), false);
    wheelPos = member_088307ac(&mat);
    wheelPos.z = v->wheelOffset[1];
    if (fn_08b0d8f8(&v->damage, 1) == 1)
        setRotation(&mat, -v->wheelRot[1], 0.0f, fn_08830498(-v->wheelRot[1]) * 0.3f + 3.1415927f);
    else
        setRotation(&mat, -v->wheelRot[1], 0.0f, 3.1415927f);
    if (field_08830934(v) == 0) {
        if (cheat_08bb2456 && v->springRatioPrev[1] < D_08baa890 && readByte_08830a70(&v->wheelPoints[1]) == 0x13) {
            fn_0885fc3c(&mat, 1.5707964f);
            if ((frameCounter + 1) & 1) {
                fn_0890043c(0x1f, identity_08830a50(&v->wheelPoints[1]), 0.5f * member_08830b10(v) - 0.1f * identity_08830794(v), 0, 0.4f, col, 0, 0, 0, 0);
            } else {
                fn_0890043c(0x2c, identity_08830a50(&v->wheelPoints[1]), 0.3f * member_08830b10(v) - 0.15f * identity_08830794(v) + Vector(0.0f, 0.0f, 0.1f), 0, 0.15f, col, (int)fn_08830424(0.0f, 10.0f), (int)fn_08830424(0.0f, 90.0f), 1, 0);
            }
        } else {
            float camber = wheelPos.z + v->suspensionOffset - fn_08830d98(mi, true) * 0.5f;
            if (readShort_08830a20(v) == -0x3e2)
                camber *= 0.6f;
            fn_0885fc3c(&mat, fn_088304e0(leaf_08830368(1.0f, greaterValue_088303fc(-1.0f, +camber))));
        }
    }
    if (testFlags_08830cd4(v->handling, 0x4000))
        fn_0886004c(&mat, fn_08830d98(mi, true) * 1.15f, fn_08830d98(mi, true), fn_08830d98(mi, true));
    else
        fn_0886001c(&mat, fn_08830d98(mi, true));
    applyXYZ_088307b4(&mat, wheelPos);
    applyMatrix(&mat);
    if (v->nodes[3]) {
        mat.attach(member_08830238(v->nodes[3]), false);
        wheelPos = member_088307ac(&mat);
        wheelPos.z = v->wheelOffset[3];
        if (fn_08b0d8f8(&v->damage, 3) == 1)
            setRotation(&mat, v->wheelRot[3], 0.0f, fn_08830498(v->wheelRot[3]) * 0.3f);
        else
            fn_0885f9b0(&mat, v->wheelRot[3]);
        if (field_08830934(v) == 0) {
            if (cheat_08bb2456 && v->springRatioPrev[3] < D_08baa890 && readByte_08830a70(&v->wheelPoints[3]) == 0x13) {
                fn_0885fc3c(&mat, -1.5707964f);
            } else {
                float camber = wheelPos.z + v->suspensionOffset - fn_08830d98(mi, true) * 0.5f;
                if (readShort_08830a20(v) == -0x3e2)
                    camber *= 0.6f;
                fn_0885fc3c(&mat, fn_088304e0(leaf_08830368(1.0f, greaterValue_088303fc(-1.0f, -camber))));
            }
        }
        if (testFlags_08830cd4(v->handling, 0x4000))
            fn_0886004c(&mat, fn_08830d98(mi, true) * 1.15f, fn_08830d98(mi, true), fn_08830d98(mi, true));
        else
            fn_0886001c(&mat, fn_08830d98(mi, true));
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
    }
    if (v->nodes[6]) {
        mat.attach(member_08830238(v->nodes[6]), false);
        wheelPos = member_088307ac(&mat);
        wheelPos.z = v->wheelOffset[1];
        if (fn_08b0d8f8(&v->damage, 1) == 1)
            setRotation(&mat, -v->wheelRot[1], 0.0f, fn_08830498(-v->wheelRot[1]) * 0.3f + 3.1415927f);
        else
            setRotation(&mat, -v->wheelRot[1], 0.0f, 3.1415927f);
        if (field_08830934(v) == 0) {
            if (cheat_08bb2456 && v->springRatioPrev[1] < D_08baa890 && readByte_08830a70(&v->wheelPoints[1]) == 0x13) {
                fn_0885fc3c(&mat, 1.5707964f);
            } else {
                float camber = wheelPos.z + v->suspensionOffset - fn_08830d98(mi, true) * 0.5f;
                if (readShort_08830a20(v) == -0x3e2)
                    camber *= 0.6f;
                fn_0885fc3c(&mat, fn_088304e0(leaf_08830368(1.0f, greaterValue_088303fc(-1.0f, +camber))));
            }
        }
        if (testFlags_08830cd4(v->handling, 0x4000))
            fn_0886004c(&mat, fn_08830d98(mi, true) * 1.15f, fn_08830d98(mi, true), fn_08830d98(mi, true));
        else
            fn_0886001c(&mat, fn_08830d98(mi, true));
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
    }
    if (testFlags_08830ce4(v->handling, 0x4000000)) {
        mat.attach(member_08830238(v->nodes[2]), false);
        wheelPos = member_088307ac(&mat);
        wheelPos.z = v->wheelOffset[2];
        if (fn_08b0d8f8(&v->damage, 2) == 1)
            setRotation(&mat, v->wheelRot[2], 0.0f, v->steerAngle + fn_08830498(v->wheelRot[2]) * 0.3f);
        else
            setRotation(&mat, v->wheelRot[2], 0.0f, v->steerAngle);
        fn_0886001c(&mat, fn_08830d98(mi, true));
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
        if (v->nodes[20]) {
            mat.attach(member_08830238(v->nodes[20]), false);
            wheelPos = member_088307ac(&mat);
            fn_0885f9d8(&mat, v->rotorAngle2);
            applyXYZ_088307b4(&mat, wheelPos);
            applyMatrix(&mat);
            if (readFloat_08830e04(v) != 0.0f)
                v->rotorAngle2 += 6.28f / 13.0f;
            else
            {
                // Written apart from the += above: two identical arms would be merged into one store.
                float a = v->rotorAngle2;
                v->rotorAngle2 = a + 6.28f / 27.0f;
            }
            if (v->rotorAngle2 > 6.28f)
                v->rotorAngle2 -= 6.28f;
        }
        if (readCondition_08b0d940(&v->damage, 1) != 3 && v->nodes[19]) {
            float lean = fn_08830498(v->steerAngle) * (22.0f * 3.1415927f / 180.0f);
            mat.attach(member_08830238(v->nodes[19]), false);
            wheelPos = member_088307ac(&mat);
            setRotation(&mat, 0.0f, 0.0f, -v->steerAngle);
            fn_088600c4(&mat, 0.0f, lean, 0.0f);
            applyXYZ_088307b4(&mat, wheelPos);
            applyMatrix(&mat);
        }
    } else if (v->model == 0xf6) {
        mat.attach(member_08830238(v->nodes[2]), false);
        wheelPos = member_088307ac(&mat);
        wheelPos.z = v->wheelOffset[2];
        setRotation(&mat, v->wheelRot[2], 0.0f, 0.0f);
        fn_0886001c(&mat, fn_08830d98(mi, true));
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
        mat.attach(member_08830238(v->nodes[5]), false);
        wheelPos = member_088307ac(&mat);
        wheelPos.z = v->wheelOffset[0];
        setRotation(&mat, -v->wheelRot[0], 0.0f, 3.1415927f);
        fn_0886001c(&mat, fn_08830d98(mi, true));
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
    } else if (testFlags_08830ce4(v->handling, 0x2000000)) {
        if (v->nodes[18]) {
            mat.attach(member_08830238(v->nodes[18]), false);
            wheelPos = member_088307ac(&mat);
            identityMatrix(&mat, v->wheelRot[1]);
            applyXYZ_088307b4(&mat, wheelPos);
            applyMatrix(&mat);
        }
        if (v->nodes[20]) {
            mat.attach(member_08830238(v->nodes[20]), false);
            wheelPos = member_088307ac(&mat);
            identityMatrix(&mat, -v->wheelRot[1]);
            applyXYZ_088307b4(&mat, wheelPos);
            applyMatrix(&mat);
        }
        if (v->nodes[19]) {
            mat.attach(member_08830238(v->nodes[19]), false);
            wheelPos = member_088307ac(&mat);
            fn_0885f9b0(&mat, v->wheelRot[3]);
            applyXYZ_088307b4(&mat, wheelPos);
            applyMatrix(&mat);
        }
        if (v->nodes[13]) {
            mat.attach(member_08830238(v->nodes[13]), false);
            wheelPos = member_088307ac(&mat);
            fn_0885f9b0(&mat, -v->wheelRot[3]);
            applyXYZ_088307b4(&mat, wheelPos);
            applyMatrix(&mat);
        }
    } else {
        mat.attach(member_08830238(v->nodes[2]), false);
        wheelPos = member_088307ac(&mat);
        wheelPos.z = v->wheelOffset[2];
        float steer = v->steerAngle;
        if (steer > 0.0f)
            steer *= 0.6f;
        if (fn_08b0d8f8(&v->damage, 2) == 1)
            setRotation(&mat, v->wheelRot[2], 0.0f, steer + fn_08830498(v->wheelRot[2]) * 0.3f);
        else
            setRotation(&mat, v->wheelRot[2], 0.0f, steer);
        if (field_08830934(v) == 0) {
            if (cheat_08bb2456 && v->springRatioPrev[2] < D_08baa890 && readByte_08830a70(&v->wheelPoints[2]) == 0x13) {
                fn_0885fc3c(&mat, -1.5707964f);
                if ((frameCounter + 2) & 1) {
                    fn_0890043c(0x1f, identity_08830a50(&v->wheelPoints[2]), 0.5f * member_08830b10(v) + 0.1f * identity_08830794(v), 0, 0.4f, col, 0, 0, 0, 0);
                } else {
                    fn_0890043c(0x2c, identity_08830a50(&v->wheelPoints[2]), 0.3f * member_08830b10(v) + 0.15f * identity_08830794(v) + Vector(0.0f, 0.0f, 0.1f), 0, 0.15f, col, (int)fn_08830424(0.0f, 10.0f), (int)fn_08830424(0.0f, 90.0f), 1, 0);
                }
            } else {
                float camber = wheelPos.z + v->suspensionOffset - fn_08830d98(mi, true) * 0.5f;
                if (readShort_08830a20(v) == -0x3e2)
                    camber *= 0.6f;
                fn_0885fc3c(&mat, fn_088304e0(leaf_08830368(1.0f, greaterValue_088303fc(-1.0f, -camber))));
            }
        }
        if (testFlags_08830cd4(v->handling, 0x200))
            fn_0886004c(&mat, fn_08830d98(mi, true) * 0.7f, fn_08830d98(mi, true), fn_08830d98(mi, true));
        else
            fn_0886001c(&mat, fn_08830d98(mi, true));
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
        mat.attach(member_08830238(v->nodes[5]), false);
        wheelPos = member_088307ac(&mat);
        wheelPos.z = v->wheelOffset[0];
        if (v->steerAngle < 0.0f)
            steer *= 0.6f;
        if (fn_08b0d8f8(&v->damage, 0) == 1)
            setRotation(&mat, -v->wheelRot[0], 0.0f, steer + 3.1415927f + fn_08830498(-v->wheelRot[0]) * 0.3f);
        else
            setRotation(&mat, -v->wheelRot[0], 0.0f, steer + 3.1415927f);
        if (field_08830934(v) == 0) {
            if (cheat_08bb2456 && v->springRatioPrev[0] < D_08baa890 && readByte_08830a70(&v->wheelPoints[0]) == 0x13) {
                fn_0885fc3c(&mat, 1.5707964f);
                if (frameCounter & 1) {
                    fn_0890043c(0x1f, identity_08830a50(&v->wheelPoints[0]), 0.5f * member_08830b10(v) - 0.1f * identity_08830794(v), 0, 0.4f, col, 0, 0, 0, 0);
                } else {
                    fn_0890043c(0x2c, identity_08830a50(&v->wheelPoints[0]), 0.3f * member_08830b10(v) - 0.15f * identity_08830794(v) + Vector(0.0f, 0.0f, 0.1f), 0, 0.15f, col, (int)fn_08830424(0.0f, 10.0f), (int)fn_08830424(0.0f, 90.0f), 1, 0);
                }
            } else {
                float camber = wheelPos.z + v->suspensionOffset - fn_08830d98(mi, true) * 0.5f;
                if (readShort_08830a20(v) == -0x3e2)
                    camber *= 0.6f;
                fn_0885fc3c(&mat, fn_088304e0(leaf_08830368(1.0f, greaterValue_088303fc(-1.0f, +camber))));
            }
        }
        if (testFlags_08830cd4(v->handling, 0x200))
            fn_0886004c(&mat, fn_08830d98(mi, true) * 0.7f, fn_08830d98(mi, true), fn_08830d98(mi, true));
        else
            fn_0886001c(&mat, fn_08830d98(mi, true));
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
    }
    if ((readShort_08830a20(v) == -0x3df || readShort_08830a20(v) == -0x3c7) && field_08830934(v) == 0 && v->nodes[17]) {
        float angle = 0.0f;
        if (readShort_08830a20(v) == -0x3c7 && v->rotorAngle2 > 6.2831855f)
            v->rotorAngle2 -= 6.2831855f;
        if (fn_088305b0(readFloat_08830e04(v)) > 0.0f) {
            if (readShort_08830a20(v) == -0x3c7) {
                angle = v->rotorAngle2 += readFloat_08830904() * 0.2f;
            } else if (v->rotorAngle2 < 1.3f) {
                angle = v->rotorAngle2 = leaf_08830368(1.3f, v->rotorAngle2 + readFloat_08830904() * 0.1f);
            } else {
                angle = v->rotorAngle2 + fn_08830498((readWord_08830890() % 10000) / 70.0f) * 0.13f;
            }
        } else {
            if (readShort_08830a20(v) == -0x3c7) {
                angle = v->rotorAngle2 += readFloat_08830904() * 0.1f;
            } else if (v->rotorAngle2 > 0.0f) {
                angle = v->rotorAngle2 = greaterValue_088303fc(0.0f, v->rotorAngle2 - readFloat_08830904() * 0.05f);
            }
        }
        mat.attach(member_08830238(v->nodes[17]), false);
        wheelPos = member_088307ac(&mat);
        if (readShort_08830a20(v) == -0x3c7)
            fn_0885f9d8(&mat, angle);
        else
            fn_0885f9b0(&mat, angle);
        applyXYZ_088307b4(&mat, wheelPos);
        applyMatrix(&mat);
    }
}
