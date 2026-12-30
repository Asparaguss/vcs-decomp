namespace clean_world_lights {
typedef unsigned U;
typedef unsigned char Byte;
struct Colour {float r,g,b,a;};
struct Source {
    Byte type,kind,enabled,reserved[21];
    Colour colour;
    void assign(const Colour* c){colour=*c;}
};
typedef char validLayout[sizeof(Colour)==16 && sizeof(Source)==40?1:-1];
extern "C" {
extern Source *ambientLight,*directionalLight;
extern Colour worldAmbient,worldDirectional,modelAmbient,defaultAmbient;
extern Colour scaledAmbient,scaledDirectional;
extern float ambientScale;
extern U packedAmbient;
void packAmbient(const Colour*);

void packAmbient(const Colour* c){
    U r=U(c->r*255.0f*ambientScale);
    U g=U(c->g*255.0f*ambientScale);
    U b=U(c->b*255.0f*ambientScale);
    packedAmbient=(b<<16)+(g<<8)+r;
}

void restoreLighting(){
    ambientLight->assign(&worldAmbient);
    packAmbient(&worldAmbient);
    directionalLight->assign(&worldDirectional);
}

void disableDirectional(){directionalLight->enabled=0;}

void enableDirectional(){directionalLight->enabled=1;}

void setDefaultAmbient(){ambientLight->assign(&defaultAmbient);}

void restoreAmbient(){
    ambientLight->assign(&worldAmbient);
    packAmbient(&worldAmbient);
}

void applyModelAmbient(){ambientLight->assign(&modelAmbient);}

void uniformLighting(float v){
    modelAmbient.r=modelAmbient.g=modelAmbient.b=v;
    worldAmbient.r=worldAmbient.g=worldAmbient.b=v;
    worldDirectional.r=worldDirectional.g=worldDirectional.b=v;
    packAmbient(&worldAmbient);
    if(ambientLight)ambientLight->assign(&worldAmbient);
    if(directionalLight)directionalLight->assign(&worldDirectional);
}

void scaleLighting(float v){
    scaledAmbient.r=worldAmbient.r*v;
    scaledAmbient.g=worldAmbient.g*v;
    scaledAmbient.b=worldAmbient.b*v;
    scaledDirectional.r=worldDirectional.r*v;
    scaledDirectional.g=worldDirectional.g*v;
    scaledDirectional.b=worldDirectional.b*v;
    ambientLight->assign(&scaledAmbient);
    directionalLight->assign(&scaledDirectional);
}

void brightenLighting(){
    scaledAmbient.r=0.6f;
    scaledAmbient.g=0.6f;
    scaledAmbient.b=0.6f;
    scaledDirectional.r=worldDirectional.r+(1.0f-worldDirectional.r)*0.4f;
    scaledDirectional.g=worldDirectional.g+(1.0f-worldDirectional.g)*0.4f;
    scaledDirectional.b=worldDirectional.b+(1.0f-worldDirectional.b)*0.4f;
    ambientLight->assign(&scaledAmbient);
    directionalLight->assign(&scaledDirectional);
}
}
}
