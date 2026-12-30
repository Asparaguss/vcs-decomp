#include "../radar_lists/cursor.hpp"
namespace clean_buffers {
using clean_mesh::Cursor;
using clean_mesh::Word;
struct ViewState {Word prefix[16];void* owner;Word reserved,flags;};
extern "C" {
extern ViewState viewState;
extern Word viewCleanup;
extern Word viewSetupCommands[],viewCommands[];
extern Cursor viewCursor,projectionCursor;
void registerCleanup(Word*);
Cursor* openCursor(Cursor*,Word*,int);

void startViewLists()
{
    viewState.owner=0;
    viewState.flags&=~1u;
    registerCleanup(&viewCleanup);
    openCursor(&viewCursor,viewSetupCommands,128);
    openCursor(&projectionCursor,viewCommands,128);
}
}
}
