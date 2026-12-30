namespace clean_cycle_action {
typedef unsigned char Byte;
extern "C" const char characterFlags[];
inline int motionLower(int x){
    if((characterFlags+1)[x]&1)return x+32;
    return x;
}
extern "C" {

int compareMotionText(const char* x,const char* y){
    while(*x && motionLower(*x)==motionLower(*y)){
        ++x;
        ++y;
    }
    return motionLower(*reinterpret_cast<const Byte*>(x))-motionLower(*reinterpret_cast<const Byte*>(y));
}
}
}
