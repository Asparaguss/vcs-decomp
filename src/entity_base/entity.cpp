// Aligned, initialized 96-byte entity storage. Layout for this entry only.
// The matrix initializer owns word 16 and bit 0 of word 18.
namespace clean_vehicle { struct Matrix; }
namespace base_entity {
typedef unsigned U;
struct Entity {
    float matrix[4][4];
    void* attachment;
    void* references;
    U owns:1, category:3, state:5;
    U primary9:1, primary10:1, primary11:1, primary12:1, primary13:1, primary14:1;
    U primary15:1, primary16:1, primary17:1, primary18:1, primary19:1, primary20:1;
    U primary21:1, primary22:1, primary23:1, primary24:1, primary25:1, primary26:1;
    U primary27:1, primary28:1, primary29:1, primary30:1, primary31:1;
    U secondary0:1, secondary1:1, secondary2:1, secondary3:1, secondary4:1, secondary5:1;
    U secondary6:1, secondary7:1, secondary8:1, secondary9:1, secondary10:1, secondary11:1;
    U secondary12:1, secondary13:1, secondary14:1, secondary15:1, secondary16:1, secondary17:1;
    U secondary18:1, secondary19:1, secondary20:1, secondary21:1;
    U randomTag:8, spare:2;
    void* instance;
    short index, model;
    unsigned short reserved;
    signed char low:3, upperBits:5;
    unsigned char tail;
    const unsigned* methods;
};
typedef char validBase[sizeof(Entity) == 96 ? 1 : -1];
extern "C" {
clean_vehicle::Matrix* initMatrix(clean_vehicle::Matrix*);
extern const U entityMethods[];
U randomWord();

// The external matrix initializer uses the same address for the matrix
// rows and attachment, and preserves all bits except owns in the flag word.
Entity* initializeEntityBase(Entity* self) {
    initMatrix(reinterpret_cast<clean_vehicle::Matrix*>(self));
    self->methods = entityMethods;
    self->category = 0;
    self->state = 4;
    self->primary9 = 0;
    self->primary10 = 0;
    self->primary11 = 0;
    self->primary12 = 0;
    self->primary13 = 0;
    self->primary14 = 0;
    self->primary15 = 0;
    self->primary16 = 0;
    self->primary17 = 0;
    self->primary18 = 0;
    self->primary19 = 1;
    self->primary20 = 0;
    self->primary21 = 0;
    self->primary22 = 0;
    self->primary23 = 0;
    self->primary24 = 0;
    self->primary25 = 0;
    self->primary26 = 0;
    self->primary27 = 0;
    self->primary28 = 0;
    self->primary29 = 0;
    self->primary30 = 0;
    self->primary31 = 0;
    self->secondary0 = 0;
    self->secondary1 = 0;
    self->secondary3 = 0;
    self->secondary4 = 0;
    self->secondary5 = 0;
    self->secondary6 = 0;
    self->secondary2 = 0;
    self->secondary7 = 0;
    self->secondary8 = 0;
    self->secondary9 = 0;
    self->secondary10 = 0;
    self->secondary11 = 0;
    self->secondary12 = 0;
    self->secondary13 = 0;
    self->secondary14 = 0;
    self->secondary20 = 0;
    self->secondary15 = 0;
    self->index = 0;
    self->model = -1;
    self->instance = 0;
    self->upperBits = 0;
    self->secondary16 = 0;
    self->secondary17 = 0;
    self->secondary18 = 0;
    self->secondary19 = 0;
    self->secondary21 = 0;
    self->randomTag = static_cast<unsigned short>(randomWord());
    self->references = 0;
    return self;
}
}
}
