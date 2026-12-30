#include "scene_layout.hpp"
#include "../label_service/source.hpp"
#include "../stream_index/index.hpp"
#include "../area/area.hpp"
namespace clean_images {struct Image;struct ModelManager;}
namespace clean_player {struct Entity;}
namespace original {struct Camera;}
namespace clean_scene {
using namespace clean_heap;
using clean_labels::Source;
using clean_labels::Stream;
using clean_images::Image;
using clean_images::ModelManager;
using clean_slots::Record;
using clean_index::Archive;
using clean_slots::openArea;
using clean_index::findArchiveEntry;
using clean_labels::readLabelBytes;
extern "C" {
extern char archivePath[];
extern const char mocapFormat[],platformName[];
extern const char animSuffix[8],camSuffix[7],sceneBinary[3];
extern float sceneSpeedA,sceneSpeedB;
extern Heap collisionHeap;
extern original::Camera sceneCamera;
extern ModelManager* modelManager;
void initModelManager();
void dismissBig(int);
void unlockArchive();
int formatPath(char*,const char*,...);
Source* openSource(int,U,void*);
Source* skipSource(Source*,U);
U readSource(Source*,void*,U);
int closeSource(Source*,void*);
Stream* openLabelStream(const char*,const char*);
bool seekLabelFile(Stream*,U,int);
int closeLabelStream(Stream*);
void reserveStreaming(U);
void* allocateImage(Heap*,U);
int findAnimation(ModelManager*,const char*);
void installAnimations(ModelManager*,int,void*,Image*);
void setMovable(Heap*,void*,bool);
void bindActors(Bindings*,const char*,char*,char*,int);
void installCamera(original::Camera*,void*);
clean_player::Entity* playerState();
void clearRowHeads_08ab4198(void*);
void pauseStreaming();
void resumeStreaming();
void clearStreamingZone();
char* copyTextureName(char*,const char*);
void loadSceneData(Scene*);
}
static inline ModelManager* animations()
{
    if(!modelManager)initModelManager();
    return modelManager;
}
static inline void* unpack(Image* image,U tag)
{
    Record record;
    Byte mode=0;
    record.kind=tag;
    record.info=0;
    record.value=openArea(&record,image,mode);
    return record.value;
}
extern "C" void loadSceneAssets(Scene* self)
{
    // 08b3c0e8 reads the output even after a lookup miss. The stock
    // asset path assumes a populated animation directory entry.
    int sectors;
    Source* anim=0;
    U sector;
    dismissBig(0);
    sceneSpeedA=0;
    sceneSpeedB=0;
    unlockArchive();
    formatPath(archivePath,mocapFormat,platformName,platformName);
    anim=openSource(2,1,archivePath);
    formatPath(archivePath,animSuffix,self->name);
    if(findArchiveEntry(self->archive,archivePath,&sector,&sectors)>=0){
        reserveStreaming(sectors*2048);
        skipSource(anim,sector*2048);
    }
    // The animation source closes only on the nonempty branch.
    if(sectors){
        U bytes=sectors*2048;
        reserveStreaming(bytes);
        Image* image=static_cast<Image*>(allocateImage(&collisionHeap,bytes));
        readSource(anim,image,bytes);
        void* data=unpack(image,0x616e696d);
        int id=findAnimation(animations(),self->name);
        installAnimations(animations(),id,data,image);
        Byte loaded=1;
        setMovable(&collisionHeap,image,true);
        closeSource(anim,0);
        bindActors(&self->bindings,self->name,&self->definitions->clips[0][0],&self->definitions->names[0][0],32);
        self->animation=loaded;
    }else self->animation=0;
    formatPath(archivePath,mocapFormat,platformName,platformName);
    Stream* camera=openLabelStream(archivePath,sceneBinary);
    formatPath(archivePath,camSuffix,self->name);
    if(findArchiveEntry(self->archive,archivePath,&sector,&sectors)>=0){
        seekLabelFile(camera,sector*2048,0);
        U bytes=sectors*2048;
        reserveStreaming(bytes);
        Image* image=static_cast<Image*>(allocateImage(&collisionHeap,bytes));
        readLabelBytes(camera,image,bytes);
        void* data=unpack(image,0x63616d);
        installCamera(&sceneCamera,data);
        Byte loaded=1;
        setMovable(&collisionHeap,image,true);
        self->camera=loaded;
    }else self->camera=0;
    closeLabelStream(camera);
    self->stage=2;
    self->time=0;
    clearRowHeads_08ab4198(reinterpret_cast<Byte*>(playerState())+0x8f0);
}
extern "C" void beginScene(Scene* self,const char* name)
{
    pauseStreaming();
    self->active=1;
    self->flag16=0;
    if(!self->preserve)clearStreamingZone();
    copyTextureName(self->name,name);
    loadSceneData(self);
    resumeStreaming();
}
}
namespace clean_scene {
using namespace clean_heap;
struct SceneNames {const char* name; int id;};
extern "C" {
extern const char characterFlags[];
extern const SceneNames sceneNames[];
char* copyTextureName(char*,const char*);
int lowerFlag(int code)
{
    return (characterFlags+1)[code]&2;
}
}
static inline int sceneDiff(const char* a,const char* b)
{
    while(*a){
        char x,y;
        if(lowerFlag(*a))x=*a-32;else x=*a;
        if(lowerFlag(*b))y=*b-32;else y=*b;
        ++a;
        if(x!=y)return 1;
        ++b;
    }
    if(*b)return 1;
    return 0;
}
extern "C" {
int sceneId(const char* name)
{
    const SceneNames* item=sceneNames;
    while(item->name){
        if(!sceneDiff(name,item->name))return item->id;
        ++item;
    }
    return -1;
}
const char* sceneLine(const char* src,char* line,int)
{
    while(*src=='\n'||*src=='\r')++src;
    if(!*src)return 0;
    while(*src!='\n' && *src!='\r' && *src){
        *line=*src;
        ++src;
        ++line;
    }
    *line=0;
    return src;
}
void addUncompressed(Scene* self,const char* name)
{
    copyTextureName(self->definitions->uncompressed[self->uncompressed],name);
    ++self->uncompressed;
    self->definitions->uncompressed[self->uncompressed][0]=0;
}
}
}
