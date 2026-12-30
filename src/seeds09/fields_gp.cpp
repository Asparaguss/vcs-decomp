#include "../frame_index/parts.hpp"
using clean_frame::collectFrameParts;
using clean_frame::ModelRoot;
typedef unsigned U;
extern "C" {


struct Record_088336f4 {
    Byte prefix[0x50];
    ModelRoot* model;
    Byte rest[1264-0x54];
    RenderFrame* parts[29];
};
void indexModelParts_088336f4(Record_088336f4* self){
    for(int i=0;i<29;i++)self->parts[i]=0;
    collectFrameParts(self->model,self->parts);
}

struct Record_08ab4198 {
    U prefix[12];
    U rows[16][12];
};
void clearRowHeads_08ab4198(Record_08ab4198* self){
    for(int i=0;i<16;i++)self->rows[i][0]=0;
}
}
