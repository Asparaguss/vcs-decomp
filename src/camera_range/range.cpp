#include "../camera_core/view.hpp"
namespace clean_view {
extern "C" {
extern volatile const float lowViewRange[5],middleViewRange[5],highViewRange[5];
U leaf_08b01e00(Byte*);
void setHeight(Camera*,short);
bool viewIndex(Camera*,int,int*);

// The first slot supplies the subject even when a different slot is active.
// Preserve the observed single loads of its flags and of the selected range.
// Unrecognized presets retain the previous value while enabling the override.
void selectViewRange(Camera* camera,short height)
{
    Entity* subject=view(camera)->slots[0].subject;
    const volatile TypeFlags* type=reinterpret_cast<const volatile TypeFlags*>(subject);
    if(!Byte((type->flags&14)==4)){
        setHeight(camera,height);
        return;
    }
    int mode=leaf_08b01e00(reinterpret_cast<Byte*>(subject));
    int index=0;
    viewIndex(camera,mode,&index);
    if(height==0)view(camera)->range=lowViewRange[index];
    else if(height==1)view(camera)->range=middleViewRange[index];
    else if(height==2)view(camera)->range=highViewRange[index];
    view(camera)->secondary=1;
}
}
}
