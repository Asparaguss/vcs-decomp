// Destroys the radar service, its marker list and its 54 icon sprites.
#include "radar.hpp"
namespace clean_radar_destroy {
static inline void discardMarkers(MarkerList* list)
{
    if(list){
        clearMarkers(list);
        if(list->sentinel)releaseBytes(reinterpret_cast<Byte*>(list->sentinel));
    }
}
static inline void destroyMarkers(MarkerList* list)
{
    if(list)discardMarkers(list);
}
// The two base classes have their own destructors at 08804080 and 0880cbf0. Both are inlined here.
static inline void destroyService(Radar* self)
{
    if(self)self->methods=vtable_08ba8f9c;
}
static inline void destroyRadarBase(Radar* self)
{
    if(self){
        self->methods=vtable_08ba900c;
        service_08bb343c=0;
        destroyService(self);
    }
}

extern "C" void destroyRadar(Radar* self,U flags)
{
    if(self){
        self->methods=vtable_08ba901c;
        destroyMarkers(&self->markers);
        // Bit zero of the flags frees an object. Member sprites receive two and stay in place.
        destroyObject_08af42d0(&self->icons[53],2);
        destroyObject_08af42d0(&self->icons[52],2);
        destroyObject_08af42d0(&self->icons[51],2);
        destroyObject_08af42d0(&self->icons[50],2);
        destroyObject_08af42d0(&self->icons[49],2);
        destroyObject_08af42d0(&self->icons[48],2);
        destroyObject_08af42d0(&self->icons[47],2);
        destroyObject_08af42d0(&self->icons[46],2);
        destroyObject_08af42d0(&self->icons[45],2);
        destroyObject_08af42d0(&self->icons[44],2);
        destroyObject_08af42d0(&self->icons[43],2);
        destroyObject_08af42d0(&self->icons[42],2);
        destroyObject_08af42d0(&self->icons[41],2);
        destroyObject_08af42d0(&self->icons[40],2);
        destroyObject_08af42d0(&self->icons[39],2);
        destroyObject_08af42d0(&self->icons[38],2);
        destroyObject_08af42d0(&self->icons[37],2);
        destroyObject_08af42d0(&self->icons[36],2);
        destroyObject_08af42d0(&self->icons[35],2);
        destroyObject_08af42d0(&self->icons[34],2);
        destroyObject_08af42d0(&self->icons[33],2);
        destroyObject_08af42d0(&self->icons[32],2);
        destroyObject_08af42d0(&self->icons[31],2);
        destroyObject_08af42d0(&self->icons[30],2);
        destroyObject_08af42d0(&self->icons[29],2);
        destroyObject_08af42d0(&self->icons[28],2);
        destroyObject_08af42d0(&self->icons[27],2);
        destroyObject_08af42d0(&self->icons[26],2);
        destroyObject_08af42d0(&self->icons[25],2);
        destroyObject_08af42d0(&self->icons[24],2);
        destroyObject_08af42d0(&self->icons[23],2);
        destroyObject_08af42d0(&self->icons[22],2);
        destroyObject_08af42d0(&self->icons[21],2);
        destroyObject_08af42d0(&self->icons[20],2);
        destroyObject_08af42d0(&self->icons[19],2);
        destroyObject_08af42d0(&self->icons[18],2);
        destroyObject_08af42d0(&self->icons[17],2);
        destroyObject_08af42d0(&self->icons[16],2);
        destroyObject_08af42d0(&self->icons[15],2);
        destroyObject_08af42d0(&self->icons[14],2);
        destroyObject_08af42d0(&self->icons[13],2);
        destroyObject_08af42d0(&self->icons[12],2);
        destroyObject_08af42d0(&self->icons[11],2);
        destroyObject_08af42d0(&self->icons[10],2);
        destroyObject_08af42d0(&self->icons[9],2);
        destroyObject_08af42d0(&self->icons[8],2);
        destroyObject_08af42d0(&self->icons[7],2);
        destroyObject_08af42d0(&self->icons[6],2);
        destroyObject_08af42d0(&self->icons[5],2);
        destroyObject_08af42d0(&self->icons[4],2);
        destroyObject_08af42d0(&self->icons[3],2);
        destroyObject_08af42d0(&self->icons[2],2);
        destroyObject_08af42d0(&self->icons[1],2);
        destroyObject_08af42d0(&self->icons[0],2);
        destroyRadarBase(self);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
