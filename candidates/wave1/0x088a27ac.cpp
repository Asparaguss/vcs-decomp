typedef unsigned int U;
struct Vector3 { float x; float y; float z; };
extern "C" U storeVector3(Vector3* out,float x,float y,float z){
    out->x=x;
    out->y=y;
    out->z=z;
    return (U)out;
}
