#include "../camera_project/projection.hpp"
namespace clean_projection {
extern "C" {
typedef unsigned long long Wide;
Wide sceKernelGetSystemTimeWide();
int sceKernelSysClock2USecWide(Wide,Word*,Word*);
void swapViewBuffer();
extern int viewFrameCount;
extern Wide previousCameraTime;
extern Word cameraFrameSample,frameCounter,activeViewBuffer;
extern float viewFrameTime;

Camera* showCameraBuffer(Camera* camera)
{
    if(viewFrameCount==100){
        Word seconds,microseconds;
        Wide now=sceKernelGetSystemTimeWide();
        Wide elapsed=now-previousCameraTime;
        cameraFrameSample=frameCounter;
        previousCameraTime=now;
        sceKernelSysClock2USecWide(elapsed,&seconds,&microseconds);
        viewFrameTime=0.0f;
        viewFrameCount=0;
    }else ++viewFrameCount;
    swapViewBuffer();
    activeViewBuffer^=1;
    return camera;
}
}
}
