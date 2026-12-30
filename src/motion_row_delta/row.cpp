namespace clean_motion_compare {
struct Row {
    float x,y,position,speed;
    short first,second;
    unsigned flags;
};
typedef char validRow[sizeof(Row)==24 ? 1 : -1];

static inline bool nearValue(float left,float right,float tolerance)
{
    float delta=left-right;
    return delta > -tolerance && delta <= tolerance;
}

// The original comparison updates a live row when a difference is inside
// the tolerance interval. The previous row is a separate immutable record.
extern "C" unsigned compareMotionRow(void*,Row* current,const Row* previous,int gap)
{
    unsigned fields=0;
    if(!nearValue(previous->x,current->x,0.000001f))fields|=1;
    else current->x=previous->x;
    if(!nearValue(previous->y,current->y,0.000001f))fields|=2;
    else current->y=previous->y;
    float predicted=previous->position;
    if(previous->flags&1)predicted+=float(gap)*(1.0f/60.0f)*previous->speed;
    if(!nearValue(predicted,current->position,0.01f))fields|=4;
    else current->position=predicted;
    if(!nearValue(previous->speed,current->speed,0.000001f))fields|=8;
    else current->speed=previous->speed;
    if(previous->first!=current->first){
        fields|=16;
        fields|=32;
    }
    if(previous->second!=current->second){
        fields|=32;
        fields|=16;
    }
    if((previous->flags&65535u)!=(current->flags&65535u))fields|=64;
    if((previous->flags&~65535u)!=(current->flags&~65535u))fields|=128;
    return fields;
}
}
