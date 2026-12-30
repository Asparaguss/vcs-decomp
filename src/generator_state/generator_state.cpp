#include "generator_state.hpp"
extern "C" Model* modelByKey(U key,int* index){
    for(int i=0;i<modelCount;++i){
        Model* m=models[i];
        if(m && m->key==key){
            if(index)*index=i;
            return m;
        }
    }
    return 0;
}
extern "C" U generatorDelay(Generator*){return D_08bb3b4c+4;}
extern "C" void initGenerator(Generator* g,float x,float y,float z,float heading,int modelId,
            int primary,int secondary,int force,int alarm,int door,int minWait,int maxWait){
    g->x=x;
    g->y=y;
    g->z=z;
    g->rotation=heading;
    g->model=modelId;
    g->primary=primary;
    g->secondary=secondary;
    g->force=force;
    g->alarm=alarm;
    g->door=door;
    g->minWait=minWait;
    g->maxWait=maxWait;
    g->handle=-1;
    g->next=D_08bb3b4c+1;
    g->uses=0;
    g->blocked=0;
}
extern "C" void disableGenerator(Generator* g){
    g->uses=0;
    --enabledGenerators;
}
extern "C" void enableGenerator(Generator* g){
    g->uses=65535;
    g->next=generatorDelay(g);
    ++enabledGenerators;
}
extern "C" void resetGenerators(){
    generatorCount=0;
    enabledGenerators=0;
    generatorPhase=0;
    forcedGeneratorFrames=0;
}
