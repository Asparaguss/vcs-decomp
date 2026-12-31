#include "../../src/district/district.hpp"
#include "../../src/handles/pool.hpp"
namespace clean_fallback {
using vcs::archive::Manager;
using vcs::archive::U;
using vcs::archive::Byte;
using vcs::archive::entryAt;
using vcs::archive::imageReady;
using vcs::archive::evictPedestrian;
using vcs::archive::rotateVehicle;
using vcs::archive::releasePriority;
using vcs::archive::releaseTexturePriority;
using clean_pressure::Entity;
using clean_pressure::Model;
using clean_pressure::collectSpace;
using clean_pressure::evictUnused;
using clean_pressure::scanAroundPlayer;
using clean_pressure::scanOutsideView;
using clean_pressure::collisionHeap;
using clean_pressure::modelCount;
using clean_heap::largestSpace;
using clean_district::Cell;
using clean_district::entityGrid;
using vcs::archive::Vec;

// Pool elements. Only the shared entity prefix is used here.
struct PedObject : Entity { Byte rest[0xd10-0x60]; };
struct VehicleObject : Entity { Byte rest[0x820-0x60]; };
typedef char validObjects[sizeof(PedObject)==0xd10 && sizeof(VehicleObject)==0x820 ? 1 : -1];

// Small helpers kept as class members so no out-of-line copies are emitted.
// larger/smaller take references and return by value, like the originals.
struct Pick {
    template<class T> static T larger(const T& a,const T& b){return a>b?a:b;}
    template<class T> static T smaller(const T& a,const T& b){return a<b?a:b;}
    template<class T> static void fill(T* first,T* end,const T& key){
        for(;first!=end;++first)*first=key;
    }
    static Model* model(int id){
        return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
    }
    static Cell* cell(int x,int y){return &entityGrid[x+y*50];}
};

// Camera matrix rows followed by its position, as in the published camera units.
struct Camera {Vec right,forward,up,position;};

extern "C" {
extern Camera sceneCamera;
int trimTextures(Manager*,U);
int check_0890c798(PedObject*);
int inView_08ad0530(Entity*);
void discard_089c7804(PedObject*);
int check_08aff508(VehicleObject*);
void removeObject(Entity*,int);

// Last resort when the collision heap cannot supply `bytes`: release world
// entities sector by sector around the camera, then pedestrians and
// vehicles by model, until the largest free block is big enough.
void spatialFallback(Manager* m,U bytes)
{
    collectSpace(bytes,0);
    if(largestSpace(&collisionHeap)>=bytes)return;

    const Vec& position=sceneCamera.position;
    int ix=Pick::larger(0,Pick::smaller(49,int(position.x/80.f+30.f)));
    int iy=Pick::larger(0,Pick::smaller(49,int(position.y/80.f+25.f)));

    int x,y,xmin,xmax,ymin,ymax,inc;
    float fx=sceneCamera.forward.x;
    float fy=sceneCamera.forward.y;
    if(__builtin_allegrex_abs_s(fx)>__builtin_allegrex_abs_s(fy)){
        ymin=Pick::larger(iy-10,0);
        ymax=Pick::smaller(iy+10,49);
        if(fx>0.f){
            xmin=Pick::larger(ix-10,0);
            xmax=Pick::larger(ix-2,0);
            inc=1;
        }else{
            xmax=Pick::smaller(ix+2,49);
            xmin=Pick::smaller(ix+10,49);
            inc=-1;
        }
        for(x=xmin;x!=xmax;x+=inc){
            for(y=ymin;y<=ymax;y++){
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[0],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[12],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[3],bytes))return;
            }
        }
        while(evictPedestrian(m)){
            collectSpace(bytes,0);
            if(largestSpace(&collisionHeap)>=bytes)return;
        }
        if(fx>0.f){
            xmax=Pick::larger(ix-2,0);
            xmin=Pick::smaller(ix+10,49);
            inc=1;
        }else{
            xmax=Pick::smaller(ix+2,49);
            xmin=Pick::larger(ix-10,0);
            inc=-1;
        }
        for(x=xmin;x!=xmax;x-=inc){
            for(y=ymin;y<=ymax;y++){
                if(scanOutsideView(m,&Pick::cell(x,y)->heads[0],bytes))return;
                if(scanOutsideView(m,&Pick::cell(x,y)->heads[12],bytes))return;
                if(scanOutsideView(m,&Pick::cell(x,y)->heads[3],bytes))return;
            }
        }
        if(trimTextures(m,bytes))return;
        for(x=xmin;x!=xmax;x-=inc){
            for(y=ymin;y<=ymax;y++){
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[0],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[12],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[3],bytes))return;
            }
        }
    }else{
        xmin=Pick::larger(ix-10,0);
        xmax=Pick::smaller(ix+10,49);
        if(fy>0.f){
            ymin=Pick::larger(iy-10,0);
            ymax=Pick::larger(iy-2,0);
            inc=1;
        }else{
            ymax=Pick::smaller(iy+2,49);
            ymin=Pick::smaller(iy+10,49);
            inc=-1;
        }
        for(y=ymin;y!=ymax;y+=inc){
            for(x=xmin;x<=xmax;x++){
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[0],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[12],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[3],bytes))return;
            }
        }
        while(evictPedestrian(m)){
            collectSpace(bytes,0);
            if(largestSpace(&collisionHeap)>=bytes)return;
        }
        if(fy>0.f){
            ymax=Pick::larger(iy-2,0);
            ymin=Pick::smaller(iy+10,49);
            inc=1;
        }else{
            ymax=Pick::smaller(iy+2,49);
            ymin=Pick::larger(iy-10,0);
            inc=-1;
        }
        for(y=ymin;y!=ymax;y-=inc){
            for(x=xmin;x<=xmax;x++){
                if(scanOutsideView(m,&Pick::cell(x,y)->heads[0],bytes))return;
                if(scanOutsideView(m,&Pick::cell(x,y)->heads[12],bytes))return;
                if(scanOutsideView(m,&Pick::cell(x,y)->heads[3],bytes))return;
            }
        }
        if(trimTextures(m,bytes))return;
        for(y=ymin;y!=ymax;y-=inc){
            for(x=xmin;x<=xmax;x++){
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[0],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[12],bytes))return;
                if(scanAroundPlayer(m,&Pick::cell(x,y)->heads[3],bytes))return;
            }
        }
    }

    while(largestSpace(&collisionHeap)<bytes){
        if(!evictUnused(m,0x83))break;
        collectSpace(bytes,0);
    }
    collectSpace(bytes,1);
    while(largestSpace(&collisionHeap)<bytes){
        if(!evictUnused(m,0x83))break;
        collectSpace(bytes,0);
    }

    if(largestSpace(&collisionHeap)<bytes){
        // Score each pedestrian model in use: visible pedestrians count five.
        ObjectPool* peds=objectPool_08badef8;
        int ids[32];
        int scores[32];
        int i,j;
        int used=0;
        for(i=0;i<peds->count && used<32;i++){
            PedObject* ped=peds->at<PedObject>(i);
            if(!ped || !check_0890c798(ped))continue;
            int id=ped->model;
            if(!(entryAt(m,id)->flags&0x83)){
                for(j=0;j<used;j++){
                    if(ids[j]==id)break;
                }
                if(j==used){
                    ids[j]=id;
                    scores[j]=0;
                    used++;
                }
                // Two separate updates, as the original stores in each arm.
                inView_08ad0530(ped) ? (scores[j]+=5) : (scores[j]+=1);
            }
        }
        while(largestSpace(&collisionHeap)<bytes){
            int bestScore=10000;
            int best=-1;
            for(int j=0;j<used;j++){
                if(ids[j]==-1)continue;
                if(scores[j]<bestScore){
                    bestScore=scores[j];
                    best=j;
                }
            }
            if(best==-1)break;
            int id=ids[best];
            releasePriority(m,id);
            releaseTexturePriority(m,id);
            for(int i=0;i<peds->count;i++){
                PedObject* ped=peds->at<PedObject>(i);
                if(ped && check_0890c798(ped) && ped->model==id)discard_089c7804(ped);
            }
            ids[best]=-1;
            if(evictPedestrian(m) || evictUnused(m,0x83))collectSpace(bytes,1);
        }
    }

    bool done=false;
    while(largestSpace(&collisionHeap)<bytes && !done){
        ObjectPool* vehicles=objectPool_08badefc;
        int tried[20];
        int k;
        Pick::fill(tried,tried+20,0);
        for(;;){
            int best=-1;
            int bestScore=10000;
            for(k=0;k<20;k++){
                int id=m->slots[k];
                if(id==-1)continue;
                if(tried[k])continue;
                if(imageReady(m,id) && !(entryAt(m,id)->flags&0x83)){
                    int score=Pick::model(id)->references;
                    for(int i=0;i<vehicles->count;i++){
                        VehicleObject* vehicle=vehicles->at<VehicleObject>(i);
                        if(vehicle && vehicle->model==id && inView_08ad0530(vehicle))score+=5;
                    }
                    if(score<bestScore){
                        bestScore=score;
                        best=k;
                    }
                }
            }
            if(best==-1){
                done=true;
                break;
            }
            int id=m->slots[best];
            for(int i=0;i<vehicles->count;i++){
                VehicleObject* vehicle=vehicles->at<VehicleObject>(i);
                if(vehicle && vehicle->model==id && check_08aff508(vehicle)){
                    removeObject(vehicle,1);
                    delete vehicle;
                }
            }
            if(rotateVehicle(m) || evictUnused(m,0x83)){
                collectSpace(bytes,1);
                break;
            }else tried[best]=1;
        }
    }
}
}
}
