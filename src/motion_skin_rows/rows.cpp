#include "../motion_list/list.hpp"
#include "../clump_list/clump.hpp"
namespace clean_cycle_action {
using clean_atomic::Level;
using clean_atomic::readWord_08968f88;
struct Position {float x,y,z;};
struct FrameRow {
    signed char flags;
    Byte extra[3];
    Position translation;
    void* pose;
    int joint;
};
struct MotionPose {Byte data[36];};
typedef char validFrameRow[sizeof(FrameRow)==sizeof(MotionFrame) ? 1 : -1];
extern "C" {
unsigned readWord_08968f9c(const unsigned*);
void resizeClumpTracks(MotionList*,int);
void visitMotionFrames(MotionList*,FrameTest,unsigned);
Level* firstModelLevel(Object*);
FrameTree* firstLevelTree(Object*);
void prepareSkinRow(MotionFrame*,unsigned);
void skinOffsets(Object*,Position*);
void allocateMotionList(Object*);

void mapSkinnedMotion(Object* clump){
    allocateMotionList(clump);
    MotionList* list=listOf(clump);
    Level* level=firstModelLevel(clump);
    const unsigned* skin=reinterpret_cast<const unsigned*>(readWord_08968f88(reinterpret_cast<const unsigned*>(level->geometry)));
    int count=int(readWord_08968f9c(skin));
    resizeClumpTracks(list,count);
    FrameTree* tree=firstLevelTree(clump);
    Position positions[64]={0};
    skinOffsets(clump,positions);
    FrameRow* rows=reinterpret_cast<FrameRow*>(list->rows);
    for(int i=0;i<count;++i){
        int joint=tree->rows[i].id;
        rows[i].pose=&reinterpret_cast<MotionPose*>(tree+1)[i];
        rows[i].joint=joint;
        rows[i].translation=positions[i];
    }
    visitMotionFrames(list,prepareSkinRow,0);
    reinterpret_cast<FrameRow*>(list->rows)->flags|=8;
}
}
}
