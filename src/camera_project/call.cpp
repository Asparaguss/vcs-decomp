#include "../camera_project/projection.hpp"
namespace clean_projection {
using clean_mesh::geDisplay;
enum ViewCommand {Call=10,Base=16};
static inline void emit(Cursor* list,Word command,Word value)
{
    *list->current=(command<<24)|value;
    ++list->current;
}
extern "C" {
extern Word viewCommands[];
extern Byte viewListDirty;

void callViewList()
{
    if(viewListDirty){
        Word address=Word(viewCommands);
        geDisplay.base=(address>>8)&0xf0000;
        emit(&geDisplay,Base,geDisplay.base);
        emit(&geDisplay,Call,address&0xffffff);
        geDisplay.base=255;
        viewListDirty=0;
    }
}
}
}
