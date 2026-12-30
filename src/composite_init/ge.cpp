#include "../radar_lists/cursor.hpp"

namespace clean_mesh {
typedef char compositeCursorSize[sizeof(Cursor)==24 && sizeof(Word)==4 ? 1 : -1];
extern "C" {
Cursor* resetCursor(Cursor*);
Cursor* openCursor(Cursor*,Word*,int);
extern Cursor compositeA;
extern Word firstCommands[512];
extern Cursor compositeB;
extern Word secondCommands[512];

void startComposites()
{
    resetCursor(&geDisplay);
    openCursor(&compositeA,firstCommands,sizeof(firstCommands));
    openCursor(&compositeB,secondCommands,sizeof(secondCommands));
}
}
}
