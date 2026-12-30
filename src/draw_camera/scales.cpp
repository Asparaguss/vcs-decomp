#include "../level_draw/part_view.hpp"
#include "../rendering/model.hpp"
namespace clean_atomic {
using original::sceneCamera;
struct ModeWindow {Byte prefix[0x70];short mode;};
struct PartSlot {short mode;Byte rest[0x260-2];};
struct DrawScales {Byte base[0x50];Byte active,gap[31];PartSlot slots[3];Byte pad[16];float distanceScale,spare,lodScale;};
inline float square(float x){return x*x;}
inline const DrawScales& scales(){return reinterpret_cast<const DrawScales&>(original::sceneCamera);}
typedef char scalePrefix[sizeof(DrawScales)==sizeof(original::Camera)?1:-1];
extern "C" {
extern Header* drawCamera;
extern Vec* eyePoint;
extern float nearPartSq,midPartSq,widePartSq,closePartSq,farPartSq,alphaRangeSq,alphaFadeSq,testPartSq;
U readSecond(const U*);
void setDrawCamera(Header* projection)
{
    drawCamera=projection;
    Frame* frame=reinterpret_cast<Frame*>(readSecond(reinterpret_cast<U*>(projection)));
    eyePoint=&frame->local.position;
    // A 0x260-byte stride selects the active slot. Mode is 0x70 bytes past the moving base.
    int mode=reinterpret_cast<const ModeWindow*>(sceneCamera.prefix+sizeof(PartSlot)*scales().active)->mode;
    if(mode==1 || mode==37){testPartSq=1000000.0f;goto applyBands;}
    testPartSq=square(original::sceneCamera.scale*20.0f);
applyBands:
    nearPartSq=square(scales().distanceScale*50.0f);
    midPartSq=square(scales().distanceScale*70.0f);
    widePartSq=square(scales().distanceScale*90.0f);
    closePartSq=nearPartSq;
    farPartSq=square(scales().distanceScale*110.0f);
    alphaRangeSq=square(original::sceneCamera.scale*70.0f);
    alphaFadeSq=alphaRangeSq;
}
}
}
