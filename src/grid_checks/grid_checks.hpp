#pragma once
#include "../script_labels/script_labels.hpp"
struct Grid {
    U links[97];
    Byte pad[3];
    Byte side;
    Byte tail[0x1a0-0x188];
};
typedef char validGrid[sizeof(Grid)==0x1a0?1:-1];
extern "C" {
extern const int neighbourDelta[16];
int compareLabelKey(const char*,const char*);
int gridNeighbour(const Grid*,short,int,short*);
}
static inline void combineTest(ScriptThread* t,bool ok){
    bool result=ok!=bool(t->inverted);
    if(!t->remaining)t->accepted=result;
    else if(t->remaining--<=8)t->accepted=result&bool(t->accepted);
    else{
        t->accepted=result|bool(t->accepted);
        if(t->remaining<21)t->remaining=0;
    }
}
static inline void splitCell(const Grid* grid,short index,int& row,int& col){
    int side=grid->side;
    row=index/side;
    col=index%side;
}
static inline int cellFlags(const Grid* grid,short index){
    int row=index/3;
    int col=index%3;
    return (grid->links[row]>>(col*10))&1023;
}
