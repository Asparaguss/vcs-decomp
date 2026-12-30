#include "../history_init/history.hpp"
#include "../script_state/script_state.hpp"
namespace clean_text_sprites {
using clean_script_state::State;
using clean_channels::History;
using clean_channels::Vec2;
extern "C" {
History* checkTextSprite(State*,int);
int scriptArgumentCount(State*);
float scriptToNumber(State*,int);
float scriptCheckNumber(State*,int);
void pushScriptNumber(State*,float);
Vec2* textSpritePosition(History*);
void setTextSpritePosition(History*,float,float,float);
Vec2* textSpriteScale(History*);
void setTextSpriteScale(History*,float,float);
float spriteOrder(History*);
void setSpriteOrder(History*,float);

// The first VM slot identifies the sprite. A failed lookup returns no values.
// A read pushes one number for Order or two numbers for a vector.
int scriptSpriteOrder(State* state)
{
    History* sprite=checkTextSprite(state,1);
    if(!sprite)return 0;
    if(scriptArgumentCount(state)<2){
        pushScriptNumber(state,spriteOrder(sprite));
        return 1;
    }
    setSpriteOrder(sprite,scriptCheckNumber(state,2));
    return 0;
}

// Read the target coordinates, not the current interpolated position.
// A write checks x and y, then converts the optional duration separately.
int scriptSpritePos(State* state)
{
    History* sprite=checkTextSprite(state,1);
    if(!sprite)return 0;
    if(scriptArgumentCount(state)<2){
        pushScriptNumber(state,textSpritePosition(sprite)->x);
        pushScriptNumber(state,textSpritePosition(sprite)->y);
        return 2;
    }
    float x=scriptCheckNumber(state,2);
    float y=scriptCheckNumber(state,3);
    setTextSpritePosition(sprite,x,y,scriptToNumber(state,4));
    return 0;
}

// Missing y and either signed zero both select x as the second scale.
int scriptSpriteScale(State* state)
{
    History* sprite=checkTextSprite(state,1);
    if(!sprite)return 0;
    if(scriptArgumentCount(state)<2){
        pushScriptNumber(state,textSpriteScale(sprite)->x);
        pushScriptNumber(state,textSpriteScale(sprite)->y);
        return 2;
    }
    float x=scriptToNumber(state,2);
    float y=scriptToNumber(state,3);
    float height;
    if(y!=0.0f)height=y;
    else height=x;
    setTextSpriteScale(sprite,x,height);
    return 0;
}
}
}
