#include "grid_checks.hpp"
extern "C" int gridNeighbour(const Grid* grid,short index,int direction,short* target){
    int row,col;
    splitCell(grid,index,row,col);
    int d=direction*2;
    row=neighbourDelta[d]+row;
    col=neighbourDelta[d+1]+col;
    // The projected index is stored even for a rejected edge.
    *target=row*grid->side+col;
    if(row>=0&&row<grid->side&&col>=0&&col<grid->side)return 1;
    return 0;
}

extern "C" int gridStepAllowed(const Grid* grid,short index,int direction,short* target){
    if(!gridNeighbour(grid,index,direction,target))return 0;
    // The packed ten-bit cell contributes only the low eight directional flags.
    return (Byte(cellFlags(grid,index))&(1<<direction))!=0;
}

extern "C" int compareScriptLabels(ScriptThread* t){
    const char* a=readLabelKey(t);
    const char* b=readLabelKey(t);
    combineTest(t,compareLabelKey(a,b)==0);
    return 0;
}
