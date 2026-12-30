#include "widget.hpp"
namespace clean_menu_actions {
extern "C" {
extern const U vtable_08ba6e78[];
Text* initMenuText(Text*,const Text*);
void freeObject(Byte*);
int runCommand(Command*);
void applyRowFont(Widget*);
void drawWidgetCaption(Widget*);
}
static inline void dropCommands(Commands* self)
{
    if(self && self->begin)self->release(self->begin);
}
extern "C" {
Command* initCommand(Command* self,U code,const Text* first,const Text* second)
{
    self->methods=vtable_08ba6e78;
    self->code=code;
    initMenuText(&self->a,first);
    initMenuText(&self->b,second);
    return self;
}
void destroyCommandList(Commands* self,U flags)
{
    if(self){
        Commands::finish(self->begin,self->end);
        dropCommands(self);
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
void drawCaption(Widget* self)
{
    if(self->visible){
        applyRowFont(self);
        drawWidgetCaption(self);
    }
}
void runCommands(Widget* self,U index)
{
    for(U i=0;i<self->lists[index].size();++i)
        runCommand(self->lists[index][i]);
}
}
}
