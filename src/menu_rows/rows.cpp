#include "menu.hpp"
#include "../message_queue/message_queue.hpp"
namespace clean_rows {
extern "C" {
extern Half lineLeft[],lineRight[256];
int selectStatistic(int);
const Half* rowLabel(Menu* self,Half index)
{
    switch(self->kind){
    case 0:
        break;
    case 1:
        selectStatistic(index);
        return lineLeft;
    case 2:
        selectStatistic(index);
        return lineRight;
    case 3:{
        int n=0;
        for(;n<20;++n)if(!messages[n].format)break;
        index=n-index-1;
        Message* line=messages+index;
        insertNumbers(line->format,line->a,line->b,line->c,line->d,line->e,line->f,lineRight);
        expandControls(lineRight);
        expandMessage(lineRight,line->text);
        return lineRight;
    }
    }
    return 0;
}
U rowCount(Menu* self)
{
    int n;
    switch(self->kind){
    case 0:return 0;
    case 1:
    case 2:return Half(selectStatistic(0x7fffffff));
    case 3:{
        n=0;
        for(;n<20;++n)if(!messages[n].format)break;
        return Half(n);
    }
    }
    return 0;
}
Box* makeRect(Box*,float,float,float,float);
int labelLength(const Half*,int,int,const Box*,Byte);
void placeRow(Menu* self,Half index,int* x,int* y,Half extra)
{
    Half px=0,py=0;
    if(self->direction==2){
        px=self->x;
        py=self->y+self->height-self->offset;
        py+=index*(self->line+self->gap)+extra*self->line;
    }else if(self->direction==3){
        px=self->x;
        py=self->y+self->offset;
        py-=index*(self->line+self->gap)+extra*self->line;
    }else if(self->direction==0){
        py=self->y;
        px=self->x+self->width-self->offset;
        px+=self->positions.begin[index];
    }else if(self->direction==1){
        py=self->y;
        px=self->x+self->offset;
        px-=self->positions.begin[index];
    }else if(self->direction==4){
        px=self->x;
        py=self->y;
        py+=index*(self->line+self->gap)+extra*self->line;
        py+=self->offset;
    }
    *x=px;
    *y=py;
}
float rowWidth(Menu* self,Half index)
{
    const Half* text=rowLabel(self,index);
    Box rect;
    return float(labelLength(text,0,0,makeRect(&rect,0.0f,0.0f,478.0f,270.0f),1));
}
float rowOffset(Menu* self,Half index)
{
    float offset=0.0f;
    for(int i=0;i<index;++i){
        offset+=rowWidth(self,i);
        offset+=self->gap;
    }
    return offset;
}
}
}
