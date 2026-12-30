#ifndef VCS_FRAME_GEOMETRY_HPP
#define VCS_FRAME_GEOMETRY_HPP
// The link in a frame is the sentinel for attached objects.
typedef unsigned char Byte;
struct FrameLink { FrameLink *next,*previous; };
struct RenderFrame;
struct AttachmentRow { Byte id,index,flags,reserved; RenderFrame* frame; };
struct FrameMatrix { float m[16]; };
struct FrameTree;
extern "C" int frameIndex(FrameTree*,int);
struct FrameTree {
    unsigned flags;
    int count;
    Byte extra[0x28-8];
    void* transforms;
    unsigned reserved;
    AttachmentRow* rows;
    RenderFrame* owner;
};
struct RenderFrame {
    Byte type,subtype,flags,changes;
    RenderFrame* parent;
    FrameLink attached;
    FrameMatrix matrices[2];
    RenderFrame *child,*sibling,*root;
    unsigned tag;
    int id;
    FrameTree* tree;
    unsigned extra[2];
};
struct AttachedObject { Byte header[4]; RenderFrame* parent; FrameLink link; };
typedef char validFrameLayout[sizeof(FrameMatrix)==64 && sizeof(AttachmentRow)==8 && sizeof(FrameTree)==56 && sizeof(RenderFrame)==176 && sizeof(AttachedObject)==16 ? 1 : -1];

#endif
