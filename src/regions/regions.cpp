namespace original { struct Camera; extern "C" Camera sceneCamera; }
namespace clean_regions {
typedef unsigned char Byte;
struct Levels {
    Byte base[12];
    void* image;
    Byte rest[24];
    void** levels;
    float distances[3];
    Byte count,pad;
    unsigned short flags;
};
struct View {Byte data[48];float position[4];};
extern "C" {
    void retainField(void*,int,int);
    void prepareModel(void*);
    void* retainGeometry(void*,int);
    extern Byte insideCameraQuad;
}

extern "C" void attachModelLevels(Levels* m,void** levels,void* image) {
    m->image=image;
    m->levels=levels;
    retainField(&m->image,2,1);
    retainField(&m->levels,2,1);
    for(unsigned i=0;i<m->count;++i) {
        prepareModel(m->levels[i]);
        retainGeometry(m->levels[i],0);
    }
}

extern "C" int withinQuad(float x,float y,float x1,float y1,float x2,float y2,
                          float x3,float y3,float x4,float y4) {
    if((x-x1)*(y2-y1)-(y-y1)*(x2-x1)<0.f)return 0;
    if((x-x2)*(y3-y2)-(y-y2)*(x3-x2)<0.f)return 0;
    if((x-x3)*(y4-y3)-(y-y3)*(x4-x3)<0.f)return 0;
    if((x-x4)*(y1-y4)-(y-y4)*(x1-x4)<0.f)return 0;
    return 1;
}

extern "C" void updateCameraQuad() {
    float* p=reinterpret_cast<View*>(&original::sceneCamera)->position;
    insideCameraQuad=withinQuad(p[0],p[1],400.f,-1644.4f,751.9f,1267.8f,
                               971.9f,1216.2f,840.f,-1744.f);
}
}
