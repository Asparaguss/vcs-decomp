#include "../scene/scene_objects.hpp"
namespace clean_scene {
// The owner views end at the observed slot. They do not describe the whole allocation.
static inline void registerPresent(RemovedEntity** slot)
{
    if(*slot)registerReference(*slot,slot);
}
struct ReferenceOwner_08910440 {
    Byte prefix[0x468];
    RemovedEntity* target;
};
extern "C" void swapReference_08910440(ReferenceOwner_08910440* self,RemovedEntity* replacement)
{
    if(self->target)restoreReference(self->target,&self->target);
    self->target=replacement;
    if(self->target)registerPresent(&self->target);
}

struct ReferenceOwner_08907db8 {
    Byte prefix[0x820];
    RemovedEntity* target;
};
extern "C" void swapReference_08907db8(ReferenceOwner_08907db8* self,RemovedEntity* replacement)
{
    if(self->target)restoreReference(self->target,&self->target);
    self->target=replacement;
    if(self->target)registerPresent(&self->target);
}

struct ReferenceOwner_08910498 {
    Byte prefix[0x3ac];
    RemovedEntity* target;
};
extern "C" void swapReference_08910498(ReferenceOwner_08910498* self,RemovedEntity* replacement)
{
    if(self->target)restoreReference(self->target,&self->target);
    self->target=replacement;
    if(replacement)registerPresent(&self->target);
}

struct ReferenceOwner_08910ad4 {
    Byte prefix[0x484];
    RemovedEntity* target;
};
extern "C" void swapReference_08910ad4(ReferenceOwner_08910ad4* self,RemovedEntity* replacement)
{
    if(self->target)restoreReference(self->target,&self->target);
    self->target=replacement;
    if(replacement)registerPresent(&self->target);
}

struct ReferenceOwner_08b00520 {
    Byte prefix[0x384];
    RemovedEntity* target;
};
extern "C" void swapReference_08b00520(ReferenceOwner_08b00520* self,RemovedEntity* replacement)
{
    if(self->target)restoreReference(self->target,&self->target);
    self->target=replacement;
    if(self->target)registerPresent(&self->target);
}

struct ReferenceOwner_089dd244 {
    Byte prefix[0x38];
    RemovedEntity* target;
};
// The second argument is the enclosing owner. Only its subobject is accessed.
extern "C" void swapReference_089dd244(ReferenceOwner_089dd244* self,void*,RemovedEntity* replacement)
{
    if(self->target)restoreReference(self->target,&self->target);
    self->target=replacement;
    if(self->target)registerPresent(&self->target);
}

struct ReferenceOwner_08887a0c {
    Byte prefix[0x4];
    RemovedEntity* target[1];
};
static inline void track_08887a0c(ReferenceOwner_08887a0c* self,int index)
{
    if(self->target[index])registerReference(self->target[index],&self->target[index]);
}
// The caller selects an initialized slot with 0 <= index < 1.
extern "C" void swapReference_08887a0c(ReferenceOwner_08887a0c* self,int index,RemovedEntity* replacement)
{
    if(self->target[index])restoreReference(self->target[index],&self->target[index]);
    self->target[index]=replacement;
    if(self->target[index])track_08887a0c(self,index);
}

struct ReferenceOwner_08afef90 {
    Byte prefix[0x388];
    RemovedEntity* target[8];
};
static inline void track_08afef90(ReferenceOwner_08afef90* self,int index)
{
    if(self->target[index])registerReference(self->target[index],&self->target[index]);
}
// The caller selects an initialized slot with 0 <= index < 8.
extern "C" void swapReference_08afef90(ReferenceOwner_08afef90* self,int index,RemovedEntity* replacement)
{
    if(self->target[index])restoreReference(self->target[index],&self->target[index]);
    self->target[index]=replacement;
    if(replacement)track_08afef90(self,index);
}
}
