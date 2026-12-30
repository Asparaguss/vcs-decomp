#include "../actions_core/actions.hpp"
namespace clean_actions {
using original::sceneCamera;
using original::Camera;
typedef int Quad __attribute__((mode(V4SF)));
struct V4 {float x,y,z,w;};
union Point {V4 v;Quad q;};
static inline void registerObserver(Actor** slot)
{
    if(*slot)addActorReference(*slot,slot);
}
static inline void observe(Actor* who)
{
    if(actionTable->observed)removeActorReference(actionTable->observed,&actionTable->observed);
    actionTable->observed=who;
    if(actionTable->observed)registerObserver(&actionTable->observed);
}
extern "C" {
void findActionView(State*,Point*,Actor*,const Point*);
void positionActionView(Camera*,const Point*,const Point*);
void trackActionView(Camera*,Actor*,short,short,int);
void setCameraThree(State* self,Actor* who,const Point* focus)
{
    Point up;
    Point from;
    findActionView(self,&from,who,focus);
    up.v.x=0;up.v.y=0;up.v.z=1;
    positionActionView(&sceneCamera,&from,&up);
    trackActionView(&sceneCamera,self->target,15,2,2);
    observe(who);
}

void setCameraFour(State* self,Actor* who,const Point* focus)
{
    Point up;
    Point from;
    findActionView(self,&from,who,focus);
    up.v.x=0;up.v.y=0;up.v.z=1;
    positionActionView(&sceneCamera,&from,&up);
    trackActionView(&sceneCamera,who,15,2,2);
    observe(who);
}
}
}
