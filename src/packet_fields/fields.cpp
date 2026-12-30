#include "../script_memory/packet.hpp"
namespace clean_text {
extern "C" void resizeText(Text*,U,char);
}
namespace clean_channels {
extern "C" {
void writeVec3(Packet* out,const Vec3* point)
{
    putFloat(out,point->x);
    putFloat(out,point->y);
    putFloat(out,point->z);
}
void writeVec2(Packet* out,const Vec2* point)
{
    putFloat(out,point->x);
    putFloat(out,point->y);
}
void writeTextField(Packet* out,const Text* in)
{
    putByte(out,Byte(in->count));
    for(const char* p=in->data;p!=in->data+in->count;++p)
        putByte(out,Byte(*p));
}
void writeFourBytes(Packet* out,const FourBytes* in)
{
    putByte(out,in->a);
    putByte(out,in->b);
    putByte(out,in->c);
    putByte(out,in->d);
}
void readVec3(Stream* in,Vec3* point)
{
    const Byte*& p=in->at;
    point->x=getFloat(p);
    point->y=getFloat(p);
    point->z=getFloat(p);
}
void readVec2(Stream* in,Vec2* point)
{
    const Byte*& p=in->at;
    point->x=getFloat(p);
    point->y=getFloat(p);
}
void readTextField(Stream* in,Text* out)
{
    clean_text::resizeText(out,fromStream(in),' ');
    for(char* q=out->data;q!=out->data+out->count;++q)
        *q=fromStream(in);
}
void readFourBytes(Stream* in,FourBytes* out)
{
    const Byte*& p=in->at;
    out->a=getByte(p);
    out->b=getByte(p);
    out->c=getByte(p);
    out->d=getByte(p);
}
}
}
