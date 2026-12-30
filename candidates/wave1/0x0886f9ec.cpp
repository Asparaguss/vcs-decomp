typedef unsigned char Byte;
typedef unsigned U;
typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x,y,z,w; };
union Vector { V4 v; Quad q; };
struct Choice { const char* name; const char* label; int group, slot, alternate; };
struct Entity { Vector axes[3]; Vector position; };
struct Preview {
    Entity* actor;
    float angle;
    Byte waiting;
    Byte pad[3];
    int model;
    int next;
    int pending;
    int selected;
    float since;
    float other;
    void* owner;
};
extern "C" {
void writeFloat(float);
void* allocActor(U);
void initActor(void*, U);
void setRotation(Entity*, float, float, float);
void setTranslation(Entity*, float, float, float);
void selectPreview(Preview*, int);
extern Choice previewChoices[82];
extern int previewSelection;
extern int previewSlotTable[10];
}
extern "C" void initializePreview(Preview* p) {
    if (p->actor) return;
    writeFloat(70.0f);
    p->other = 0.0f;
    Entity* a = 0;
    Entity* b = (Entity*)allocActor(0x8f0);
    if (!b) { p->actor = a; }
    else { initActor(b, 4); a = b; p->actor = a; }
    Entity* e0 = a;
    Vector origin;
    Quad location = static_cast<const volatile Vector*>(&e0->position)->q;
    Vector* destination = &origin;
    destination->q = location;

    setRotation(a, 0.0f, 0.0f, 3.1415927f);
    setTranslation(a, origin.v.x, origin.v.y, origin.v.z);
    Entity* e = p->actor;
    e->position.v.x = 0.0f;
    e->position.v.y = 0.0f;
    e->position.v.z = 0.0f;
    p->next = 0;
    p->since = 0.0f;
    selectPreview(p, previewSelection);
    for (int i = 0; i < 10; ++i) {
        previewSlotTable[i] = 0;
        for (int j = 0; j < 82; ++j) {
            if (previewChoices[j].slot == i) { previewSlotTable[i] = j; break; }
        }
    }
}
