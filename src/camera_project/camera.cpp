#include "../camera_project/projection.hpp"
namespace clean_projection {
using clean_mesh::geDisplay;
extern "C" {
Word readSecond(const Word*);
RenderFrame* markFrame(RenderFrame*);
extern Word D_08bab988;
Camera* beginProjection(Camera*);
Camera* endProjection(Camera*);
void clearBuffers(Cursor*,bool,bool,bool,Word,Word);

Camera* endProjection(Camera* camera)
{
    D_08bab988=0;
    return camera;
}

Camera* attachCameraFrame(Camera* camera,RenderFrame* frame)
{
    camera->frame=frame;
    return camera;
}

Camera* setNearClip(Camera* camera,float d)
{
    camera->nearClip=d;
    RenderFrame* frame=reinterpret_cast<RenderFrame*>(readSecond(reinterpret_cast<Word*>(camera)));
    if(frame)markFrame(frame);
    return camera;
}

Camera* setFarClip(Camera* camera,float d)
{
    camera->farClip=d;
    RenderFrame* frame=reinterpret_cast<RenderFrame*>(readSecond(reinterpret_cast<Word*>(camera)));
    if(frame)markFrame(frame);
    return camera;
}

Camera* setFogDistance(Camera* camera,float d)
{
    camera->fogDistance=d;
    return camera;
}

Camera* setViewWindow(Camera* camera,const ViewPair* window)
{
    camera->window=*window;
    if(camera->window.x==0.0f)camera->window.x=1.0f;
    if(camera->window.y==0.0f)camera->window.y=1.0f;
    camera->reciprocal.y=1.0f/camera->window.y;
    camera->reciprocal.x=1.0f/camera->window.x;
    RenderFrame* frame=reinterpret_cast<RenderFrame*>(readSecond(reinterpret_cast<Word*>(camera)));
    if(frame)markFrame(frame);
    return camera;
}

Camera* clearCamera(Camera* camera,const Word* color,Word mask)
{
    int active=1;
    if(!D_08bab988){
        beginProjection(camera);
        active=0;
    }
    clearBuffers(&geDisplay,mask&1,mask&4,mask&2,*color,0);
    if(!active)endProjection(camera);
    return camera;
}
}
}
