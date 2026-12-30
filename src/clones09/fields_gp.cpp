#include "../frame_index/parts.hpp"
using clean_frame::collectFrameParts;
using clean_frame::ModelRoot;
typedef unsigned U;
extern "C" {


struct Record_088a2e18 {
    Byte prefix[0x50];
    ModelRoot* model;
    Byte rest[956-0x54];
    RenderFrame* parts[11];
};
void indexModelParts_088a2e18(Record_088a2e18* self){
    for(int i=0;i<11;i++)self->parts[i]=0;
    collectFrameParts(self->model,self->parts);
}

struct Record_08a59744 {
    Byte prefix[0x50];
    ModelRoot* model;
    Byte rest[1536-0x54];
    RenderFrame* parts[10];
};
void indexModelParts_08a59744(Record_08a59744* self){
    for(int i=0;i<10;i++)self->parts[i]=0;
    collectFrameParts(self->model,self->parts);
}

struct Record_0895d3a0 {
    U prefix[64];
    U rows[16][1];
};
void clearRowHeads_0895d3a0(Record_0895d3a0* self){
    for(int i=0;i<16;i++)self->rows[i][0]=0;
}
}
