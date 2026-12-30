#include "level.hpp"
namespace clean_atomic {
extern "C" {
// 0895b3c8
// The native allocator constructs the header, then the creator resets it.
Level* createLevel()
{
    Level* level=0;
    Level* storage=static_cast<Level*>(reserveObject(sizeof(Level)));
    if(storage){
        storage->header.type=1;
        storage->header.flags=storage->header.changes=0;
        storage->header.frame=0;
        level=storage;
    }
    level->header.type=1;
    level->header.flags=level->header.changes=0;
    level->header.frame=0;
    setLevelModel(level,0);
    level->header.flags=4;
    initialize_0895b9c8(level,0);
    level->geometry=0;
    level->draw=drawDefaultLevel;
    level->state[0]=level->state[1]=level->state[2]=0;
    level->model=-1;
    level->flags=0;
    level->extra=0;
    return level;
}

// 0895b470
Level* setLevelGeometry(Level* level,Geometry* geometry,int)
{
    Level* object=level;
    Geometry* current=object->geometry;
    if(geometry!=current){
        // Retaining a new resource can invalidate the loaded geometry pointer.
        Geometry* old=geometry?(addLevelGeometryRef(geometry),object->geometry):current;
        if(old && --old->references<=0)destroyGeometry(old);
        object->geometry=geometry;
    }
    return object;
}

// 0895b4ec
Geometry* createLevelGeometry(const Packet* packet)
{
    U bytes=packet->bytes+sizeof(Geometry)-sizeof(Packet);
    Geometry* g=static_cast<Geometry*>(reserveArray(bytes));
    fillBytes(g,0,bytes);
    if(!startTable(&g->materials))return 0;
    g->header.start(8);
    g->references=1;
    return g;
}

// 0895b56c
Entry* copyLevelAttachment(Entry* dst,const Entry* src,int,int)
{
    if(src->attachment){
        dst->attachment=static_cast<Attachment*>(reserveObject(sizeof(Attachment)));
        *dst->attachment=*src->attachment;
        // The second word is treated as an owner pointer on this path.
        if(dst->attachment->flags)++reinterpret_cast<Owner*>(dst->attachment->flags)->references;
    }
    return dst;
}

// 0895b5f0
int startPalette(Skin* skin,U count,const PaletteRow* source)
{
    skin->count=count;
    skin->matrices=static_cast<PaletteRow*>(reserveArray(count*sizeof(PaletteRow)));
    if(source){
        for(U i=skin->count;i--;){
            // Keep the four loads together, followed by the four stores.
            volatile PaletteRow* out=&skin->matrices[i];
            const PaletteRow* in=&source[i];
            Quad a=in->rows[0],b=in->rows[1],c=in->rows[2],d=in->rows[3];
            out->rows[0]=a;
            out->rows[1]=b;
            out->rows[2]=c;
            out->rows[3]=d;
        }
    }
    return 1;
}

// 0895b708
void* cloneLevel(Level* source,int mode)
{
    Byte deep=Byte(mode);
    Level* out=createLevel();
    if(!out)return 0;
    Level::Link* dest=&out->link;
    Level::Link* original=&source->link;
    out->header.type=source->header.type;
    out->header.flags=source->header.flags;
    out->header.changes=source->header.changes;
    *dest=*original;
    out->sync=source->sync;
    out->header.flags=source->header.flags;
    initialize_0895b9c8(out,0);
    if(deep){
        Geometry* g=source->geometry;
        Packet* packet=&g->packet;
        U bytes=reinterpret_cast<Byte*>(packet)-reinterpret_cast<Byte*>(g)+packet->bytes;
        Geometry* copy=createLevelGeometry(packet);
        copyList(copy,source->geometry,bytes);
        startTable(&copy->materials);
        for(int i=0;i<source->geometry->materials.count;++i){
            Entry* old=source->geometry->materials.elements[i];
            Entry* entry=createEntry();
            copyList(entry,old,sizeof(Entry));
            copyLevelAttachment(entry,old,0,0);
            appendRetained(&copy->materials,entry);
        }
        Skin* skin=reinterpret_cast<Skin*>(readWord_08968f88(reinterpret_cast<const U*>(source->geometry)));
        if(skin){
            Skin* palette=createPalette(skin->count,0);
            // The caller replaces the allocated row pointer even after setup.
            palette->matrices=static_cast<PaletteRow*>(reserveArray(skin->count*sizeof(PaletteRow)));
            copyList(palette->matrices,skin->matrices,skin->count*sizeof(PaletteRow));
            setLevelSkin(copy,palette);
        }
        setLevelGeometry(out,copy,0);
        copy->references=1;
    }else{
        setLevelGeometry(out,source->geometry,0);
    }
    retainInstance(out,0);
    out->draw=source->draw;
    out->extra=source->extra;
    out->model=source->model;
    out->flags=source->flags;
    return out;
}

// 0895b97c
int releaseLevel(void* data)
{
    Level* level=static_cast<Level*>(data);
    dropInstance(level,0);
    setLevelGeometry(level,0,0);
    detachLevelFrame(level);
    freeObject(reinterpret_cast<Byte*>(level));
    return 1;
}

// 0895b9f0
Byte* levelData(Level* level)
{
    Packet* packet=&level->geometry->packet;
    return reinterpret_cast<Byte*>(packet+1);
}
}
}
