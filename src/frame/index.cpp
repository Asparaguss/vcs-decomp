#include "frame.hpp"
extern "C" int frameIndex(FrameTree* tree,int id)
{
    for(AttachmentRow* item=tree->rows;item!=tree->rows+tree->count;++item){
        if(item->id==id)return item-tree->rows;
    }
    return 0;
}
