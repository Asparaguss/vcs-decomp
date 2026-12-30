#include "archive.hpp"
namespace vcs { namespace archive {
using clean_collision::collisionHeap;
extern "C" {

void startArchive(Manager* m){
    clean_collision::formatPath(archivePath,archiveFormat,platformName);
    m->file=openReadChannel(archivePath);
    m->processing=0;
}

Pending* makePending(Pending* p,int id,U bytes){
    p->link.next=0;
    p->id=id;
    p->image=bytes ? allocateImage(&collisionHeap,bytes) : 0;
    p->ticket=0;
    if(!p->image)return p;
    setMovable(&collisionHeap,p->image,1);
    clean_collision::retainField(&p->image,0,1);
    return p;
}

}

Pending::~Pending(){
    clean_collision::forgetField(&image,0);
    if(image)clean_collision::releaseImage(&collisionHeap,image);
}

extern "C" {
void loadAreaCollision(Manager* m,const Vec* position){
    clean_collision::focusCollisionBanks(position,0);
    processImages(m,1,0);
}
}
} }
