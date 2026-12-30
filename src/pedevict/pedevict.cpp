#include "pedevict.hpp"
namespace clean_pedevict {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
extern "C" int evictPedestrian(Manager* m){
    if(m->zone==-1)return 0;
    // The slot index is unsigned. The loop bound uses a signed comparison.
    for(unsigned i=0;int(i)<16;++i){
        int id=zonePeds[m->zone].ids[i];
        if(id==-1)continue;
        if(m->scheduled[i] && imageReady(m,id) && !(entryAt(m,id)->flags&0x83) && !model(id)->references){
            releaseArchiveImage(m,id);
            m->scheduled[i]=0;
            --m->pedCount;
            return 1;
        }
    }
    return 0;
}
}
