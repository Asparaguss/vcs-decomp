#include "../radar/sprite.hpp"
namespace clean_slots { struct World; }
namespace clean_radar {
typedef unsigned Word;
struct Tile {Byte header[32],payload[8464];};
struct Dictionary;
using clean_slots::World;
struct Radar {
    Byte prefix[0x1ac0];
    Byte alpha;
    Byte gap[51];
    const unsigned* offsets;
    Byte id[4];
};
struct Request {Word type,flags;Dictionary* result;};
typedef char validLayout[sizeof(Tile)==0x2130 && sizeof(Radar)==0x1afc?1:-1];
extern "C" {
    extern Tile radarTiles[4];
    extern Byte flatRadar;
    extern World* sceneManager;
    extern int displayWidth,displayHeight;
    void radarCorners(int,int,Point*);
    Texture* firstRadarTexture(Dictionary*);
    void detachRaster(void*);
    void initSceneManager();
    void appendPending(World*,void*);
    void readRadarSlot(Tile*,unsigned,unsigned,void*);
    Dictionary* decodeRadarSlot(Request*,Tile*,Byte);
    void worldRadar(Radar*,Point*,Point*,float);
    void inverseRadar(Radar*,Point*,Point*,float);
    void tileCoordinates(Radar*,Point*,Point*,int,int);
    void radarScreen(Radar*,Point*,Point*);
    Tint* radarTint(Tint*,int,int,int,int);
}
inline World* worldInstance() {
    if(!sceneManager)initSceneManager();
    return sceneManager;
}

// Use the guest object's byte view so the lane is added to the radar base
// and the ID field offset is folded into the byte load and store.
#define TILE_ID(r,i) (*(reinterpret_cast<Byte*>(r)+(i)+Word(&((Radar*)0)->id[0])))

// 088167fc. Cache hits, stale raster removal, tile loading and draw submission.
extern "C" void drawRadarTile(Radar* r,int x,int y) {
    // The four array starts and scratch allocation follow the observed stack.
    // Only the first four values in each array are passed to these calls.
    Point world[8],uv[8],screen[8],local[12];
    Texture* texture=0;
    radarCorners(x,y,world);
    if(!flatRadar) {
        // Choose storage by parity before falling back to directory entry zero.
        int lane=(x&1)+2*(y&1);
        Tile* tile=radarTiles+lane;
        Dictionary* directory=reinterpret_cast<Dictionary*>(tile->payload);
        int index;
        if(x<0 || x>=8 || y<0 || y>=8){index=0;goto selected;}
        index=y*8+x;
selected:
        if(TILE_ID(r,lane)!=index || !firstRadarTexture(directory)
            || !firstRadarTexture(directory)->raster) {
            if(TILE_ID(r,lane)!=255) {
                texture=firstRadarTexture(directory);
                if(texture->raster && texture->raster->cached) {
                    detachRaster(texture->raster->cached);
                    appendPending(worldInstance(),texture->raster->cached);
                    texture->raster->cached=0;
                }
            }
            const unsigned* offsets=r->offsets;
            TILE_ID(r,lane)=index;
            readRadarSlot(tile,offsets[index],sizeof(Tile),0);
            Request request;
            Byte mode=0;
            request.type=('t'<<16)|('e'<<8)|'x';
            request.flags=0;
            request.result=decodeRadarSlot(&request,tile,mode);
        }
        if(directory)texture=firstRadarTexture(directory);
        if(!texture)return;
    }
    const float scale=127.0f/128.0f;
    int i;
    for(i=0;i<4;++i)
        worldRadar(r,&local[i],&world[i],scale);
    int count=4;
    float sx=displayWidth*(1.0f/480.0f),sy=displayHeight*(1.0f/272.0f);
    for(i=0;i<count;++i) {
        inverseRadar(r,&world[i],&local[i],scale);
        tileCoordinates(r,&uv[i],&world[i],x,y);
        radarScreen(r,&screen[i],&local[i]);
        // Truncate each scaled coordinate to sixteenths of a pixel.
        screen[i].x*=sx;
        screen[i].y*=sy;
        screen[i].x=int(screen[i].x*16.0f)*(1.0f/16.0f);
        screen[i].y=int(screen[i].y*16.0f)*(1.0f/16.0f);
    }
    if(flatRadar) {
        setRadarState(1,0);
        Tint gray;
        radarVertices(count,screen,uv,radarTint(&gray,204,204,204,r->alpha));
    } else {
        setRadarState(1,texture->raster);
        Tint white;
        radarVertices(count,screen,uv,radarTint(&white,255,255,255,r->alpha));
    }
    drawRadarPrimitive(5,radarVertexBuffer,count);
}
#undef TILE_ID
}
