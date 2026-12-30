#include "../radar_lists/cursor.hpp"

namespace clean_display {
using clean_mesh::Cursor;
using clean_mesh::Word;
enum LightCommand {LightType=95,LightPosition=99,LightDiffuse=144};
struct Vector {float x,y,z;};
static inline void emit(Cursor* list,Word command,Word value)
{
    *list->current=(command<<24)|value;
    ++list->current;
}
static inline Word float24(float value){return reinterpret_cast<Word&>(value)>>8;}
static inline void send(Cursor* list,Word packed){*list->current=packed;++list->current;}
extern "C" {

void setDisplayLight(Cursor* list,int slot,Word type,Word components,const Vector* pos)
{
    switch(slot){
    default: // Slots outside 1..3 select the first light.
        send(list,((Word(LightType+0)<<24)|components)|(type<<8));
        emit(list,LightPosition+0,float24(pos->x));
        emit(list,LightPosition+1,float24(pos->y));
        emit(list,LightPosition+2,float24(pos->z));
        break;
    case 1:
        send(list,((Word(LightType+1)<<24)|components)|(type<<8));
        emit(list,LightPosition+3,float24(pos->x));
        emit(list,LightPosition+4,float24(pos->y));
        emit(list,LightPosition+5,float24(pos->z));
        break;
    case 2:
        send(list,((Word(LightType+2)<<24)|components)|(type<<8));
        emit(list,LightPosition+6,float24(pos->x));
        emit(list,LightPosition+7,float24(pos->y));
        emit(list,LightPosition+8,float24(pos->z));
        break;
    case 3:
        send(list,((Word(LightType+3)<<24)|components)|(type<<8));
        emit(list,LightPosition+9,float24(pos->x));
        emit(list,LightPosition+10,float24(pos->y));
        emit(list,LightPosition+11,float24(pos->z));
        break;
    }
}

void setDisplayLightColor(Cursor* list,int slot,Word color)
{
    switch(slot){
    default:emit(list,LightDiffuse+0,color&0xffffff);break;
    case 1:emit(list,LightDiffuse+3,color&0xffffff);break;
    case 2:emit(list,LightDiffuse+6,color&0xffffff);break;
    case 3:emit(list,LightDiffuse+9,color&0xffffff);break;
    }
}
}
}
