#include "../radar_mesh/grid.hpp"
namespace clean_mesh {

inline int stripIndex(int base,int offset) {return base+offset;}

// 088176c8. Two 17 by 17 vertex buffers share a continuous triangle strip.
// Traverse alternate rows in opposite directions and extend the high edges
// by 0.015 units. Padding and unused vertex fields retain their input bytes.
extern "C" Grid* buildGrid(Grid* m) {
    m->active=0;
    m->commands[0]=0;
    m->commands[1]=0;
    m->bytes=0;
    m->tint=0xff0000ffu;
    Half cursor=0;
    for(Half i=0;i<8;++i) {
        for(Half j=i*34;j<stripIndex(i*34,17);++j) {
            m->indices[cursor++]=j;
            m->indices[cursor++]=j+17;
        }
        for(Half j=stripIndex(i*34,34)-1;j>stripIndex(i*34,16);--j) {
            m->indices[cursor++]=j;
            m->indices[cursor++]=j+17;
        }
    }
    for(int k=0;k<2;++k) {
        Vertex* p=m->points[k];
        for(int x=0;x<17;++x) {
            for(int y=0;y<17;++y) {
                p->u=Byte(int(x*8.f));
                p->v=Byte(int(y*8.f));
                p->x=float(x*2);
                p->y=float(y*2);
                if(x==16)p->x+=.015f;
                if(y==16)p->y+=.015f;
                p->z=0.f;
                ++p;
            }
        }
    }
    return m;
}
}
