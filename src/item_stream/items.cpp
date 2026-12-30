namespace clean_player {struct Entity;}
namespace clean_pressure {struct Model;}
namespace vcs {namespace clean_collision {struct Model;}}
namespace clean_items {
typedef unsigned U;
typedef unsigned char Byte;
using clean_player::Entity;
using clean_pressure::Model;

// One full row. Scene restoration reads only the prefix through secondary.
struct ItemRecord {
    U key,category,opaque[3];
    int capacity;
    Byte toModels[0x60-0x18];
    int primary,secondary,slot;
    U tail;
};
struct Item {
    U field;
    int kind,state,clip,total;
    U timer;
    Byte tail[4];
};
struct Queue {U kinds[10],amounts[10];int count;};
// Pending and Inventory are alternative views of one aligned pre-existing actor.
// The pending fields overlap slot ten. Never access both views in one operation.
struct Pending {Byte prefix[0x690];int kind;U amount;};
struct Inventory {Byte prefix[0x574];Item slots[13];};
typedef char validLayout[sizeof(ItemRecord)==112 && sizeof(Item)==28 && sizeof(Queue)==84 &&
    sizeof(Pending)==0x698 && sizeof(Inventory)==0x6e0 ? 1 : -1];

extern "C" {
extern Queue savedItems;
extern const char pendingLabel[7];
extern int modelCount;
extern vcs::clean_collision::Model** models;
Entity* playerState();
ItemRecord* itemRecord(U);
U streamFlags(int);
void requestById(int,U,const char*);
bool streamReady(int);
void drainStreaming(int);
void releaseStreamId(int);
void restoreItem(Entity*,U,U,int);
void releaseDrawResource(Model*);
void requestPendingItem(Pending*);
void fillItemClip(Item*);

static inline Model* model(int id){
    // Non-sentinel IDs select populated model entries in the release domain.
    return id<modelCount ? reinterpret_cast<Model*>(models[id]):0;
}

void invoke_088635ac(U,U,U,U)
{
    // Queue count is signed and cannot exceed its ten saved entries.
    Entity* player=playerState();
    for(int i=0;i<savedItems.count;++i){
        int id=itemRecord(savedItems.kinds[i])->primary;
        U prior=streamFlags(id);
        requestById(id,1,0);
        drainStreaming(0);
        if(itemRecord(savedItems.kinds[i])->secondary!=-1){
            requestById(itemRecord(savedItems.kinds[i])->secondary,0,0);
            drainStreaming(0);
        }
        if(!(prior&1))releaseStreamId(id);
        restoreItem(player,savedItems.kinds[i],savedItems.amounts[i],1);
    }
    savedItems.count=0;
}

void setPendingItem(Pending* actor,int kind,U amount)
{
    actor->kind=kind;
    actor->amount=amount;
    requestPendingItem(actor);
}

void requestPendingItem(Pending* actor)
{
    if(actor->kind==48)return;
    int first=itemRecord(actor->kind)->primary;
    int second=itemRecord(actor->kind)->secondary;
    if(first!=-1)requestById(first,4,pendingLabel);
    if(second!=-1)requestById(second,4,pendingLabel);
    if((first==-1 || streamReady(first)) && (second==-1 || streamReady(second))){
        restoreItem(reinterpret_cast<Entity*>(actor),actor->kind,actor->amount,1);
        actor->kind=48;
    }
}

int itemSlot(Inventory*,int kind)
{
    return itemRecord(kind)->slot;
}

void releaseItem(Item* item)
{
    int first=itemRecord(item->kind)->primary;
    int second=itemRecord(item->kind)->secondary;
    if(first!=-1)releaseDrawResource(model(first));
    if(second!=-1)releaseDrawResource(model(second));
    item->kind=0;
    item->state=0;
    item->total=0;
    item->clip=0;
    item->timer=0;
}

bool isItemCategoryZero(Item* item)
{
    return itemRecord(item->kind)->category==0;
}

void fillItemClip(Item* item)
{
    if(!item->total)return;
    int capacity=itemRecord(item->kind)->capacity;
    if(item->total<capacity){
        item->clip=item->total;
        return;
    }
    item->clip=itemRecord(item->kind)->capacity;
}

}
}
