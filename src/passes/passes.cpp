#include "passes.hpp"
namespace clean_merge {
inline void emit(View* view,Command op,U data){
    *view->cursor=(U(op)<<24)|data;
    ++view->cursor;
}
inline void blend(Scene* scene,View* view,Byte enabled){
    scene->mode=enabled;
    emit(view,BlendEnable,enabled);
}
inline void sendBlend(View* view,Byte mode){
    emit(view,BlendEnable,mode);
}
inline void disable(Scene* scene,View* view){
    sendBlend(view,scene->mode=0);
}
inline void alpha(View* view,U threshold){
    emit(view,AlphaTest,(255u<<16)|(threshold<<8)|7);
}
inline void factors(View* view,U dest,U color){
    emit(view,BlendMode,(dest<<4)|2);
    emit(view,BlendSource,0);
    emit(view,BlendDestination,color);
}
inline void bias(Scene* scene,View* view,float value){
    scene->offset=value;
    float z=view->bias+scene->offset;
    emit(view,DepthOffset,*reinterpret_cast<U*>(&z)>>8);
}
extern "C" void beginPass(Scene* scene,View* view,U pass){
    switch(pass){
    case 0:
        blend(scene,view,1);
        bias(scene,view,-4.f);
        break;
    case 1:
        bias(scene,view,-4.f);
        break;
    case 2:
        bias(scene,view,-2.f);
        break;
    case 3:break;
    case 4:break;
    case 5:
        emit(view,DepthWriteMask,1);
        bias(scene,view,2.f);
        blend(scene,view,1);
        break;
    case 6:
        blend(scene,view,1);
        alpha(view,0);
        factors(view,10,0xffffff);
        bias(scene,view,2.f);
        emit(view,DepthWriteMask,1);
        break;
    case 7:
        factors(view,3,0);
        disable(scene,view);
        break;
    }
}
extern "C" void finishPass(Scene* scene,View* view,U pass){
    switch(pass){
    case 0:
        disable(scene,view);
        bias(scene,view,0.f);
        break;
    case 1:
        bias(scene,view,0.f);
        break;
    case 2:
        bias(scene,view,0.f);
        break;
    case 3:break;
    case 4:break;
    case 5:
        emit(view,DepthWriteMask,0);
        bias(scene,view,0.f);
        disable(scene,view);
        break;
    case 6:
        alpha(view,16);
        factors(view,3,0);
        disable(scene,view);
        bias(scene,view,0.f);
        emit(view,DepthWriteMask,0);
        break;
    case 7:
        alpha(view,16);
        break;
    }
}
}
