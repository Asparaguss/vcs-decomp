#include "parts.hpp"
namespace clean_frame {
typedef RenderFrame* (*FrameVisitor)(RenderFrame*,void*);
extern "C" {
unsigned readWord_089452fc(const unsigned*);
RenderFrame* visitChildren(RenderFrame*,FrameVisitor,void*);
void applyModel(EntityBase*,int);
int selectKind(int);
extern ColorSelection* modelColors;
void applyVehicleModel(EntityBase* self,int id){
    applyModel(self,id);
    self->first=modelColors->first;
    self->second=modelColors->second;
    self->kind=selectKind(id);
}
RenderFrame* indexChild(RenderFrame* frame,void* context){
    int id=int(readWord_089452fc(reinterpret_cast<unsigned*>(frame)));
    if(id>0)static_cast<RenderFrame**>(context)[id]=frame;
    visitChildren(frame,indexChild,context);
    return frame;
}
void collectFrameParts(ModelRoot* model,RenderFrame** parts){
    visitChildren(model->frame,indexChild,parts);
}
}
}
