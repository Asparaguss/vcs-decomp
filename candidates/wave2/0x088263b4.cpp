typedef unsigned char Byte;
typedef unsigned U;
struct ModelRoot;
struct RenderFrame;
extern "C" void collectFrameParts(ModelRoot*,RenderFrame**);
struct Inner { Byte prefix[80]; ModelRoot* model; };
struct Record { Byte prefix[112]; Inner* owner; Byte rest[60]; RenderFrame* parts[10]; };
extern "C" void resetAndProcess_088263b4(Record* self){
    Inner* owner=self->owner;
    (void)owner;
    for(int i=0;i<10;i++)self->parts[i]=0;
    collectFrameParts(self->owner->model,self->parts);
}
