#include "../radar_lists/cursor.hpp"
namespace clean_buffers {
using clean_mesh::Word;
using clean_mesh::geDisplay;
typedef unsigned char Byte;
typedef unsigned long long Wide;
enum DisplayCommand {ColorBase=156,ColorWidth=157,DepthBase=158,DepthWidth=159,TextureFlush=204,ColorFormat=210};
extern "C" {
extern int showIndex;
extern int frameBufferIndex;
extern volatile Byte listBusy[2];
extern Byte displayPaused;
extern Byte* listBuffers[2];
extern Word presentNumber,depthBuffer,drawOffset[2];
extern int bufferStride,pixelFormat;
extern float frameElapsed;
void flushGraphics();
int sceDisplayWaitVblankStart();
int sceGeDrawSync(int);
void delayThread(Word);
Wide sceKernelGetSystemTimeWide();
int sceKernelSysClock2USecWide(Wide,Word*,Word*);
static inline float seconds()
{
    Word whole,micro;
    sceKernelSysClock2USecWide(sceKernelGetSystemTimeWide(),&whole,&micro);
    return int(micro)*0.000001f+int(whole);
}
static inline float waitForDisplay()
{
    float before=seconds();
    if(sceGeDrawSync(1))delayThread(500);
    else sceDisplayWaitVblankStart();
    return seconds()-before;
}
static inline void submit(Word packed)
{
    *geDisplay.current=packed;
    ++geDisplay.current;
}
static inline void depth(Word addr,Word stride)
{
    submit((Word(DepthBase)<<24)|(addr&0xffffff));
    submit((Word(DepthWidth)<<24)|stride|((addr>>8)&0xff0000));
}
static inline void color(Word addr,Word stride,Word format)
{
    submit((Word(ColorFormat)<<24)|format);
    submit((Word(ColorBase)<<24)|(addr&0xffffff));
    submit((Word(ColorWidth)<<24)|stride|((addr>>8)&0xff0000));
}

void beginViewBuffer()
{
    ++presentNumber;
    if(showIndex==-1){
        showIndex=presentNumber&1;
        if(!displayPaused)frameBufferIndex=showIndex;
        while(listBusy[showIndex])frameElapsed+=waitForDisplay();
        flushGraphics();
        listBusy[showIndex]=1;
        geDisplay.first=reinterpret_cast<Word*>(listBuffers[showIndex]);
        geDisplay.limit=geDisplay.first+0x44000/sizeof(Word);
        geDisplay.current=geDisplay.first;
        geDisplay.top=geDisplay.limit;
    }else{
        geDisplay.current=geDisplay.first;
        geDisplay.top=geDisplay.limit;
    }
    depth(depthBuffer,bufferStride);
    Word format=pixelFormat;
    color(drawOffset[frameBufferIndex],bufferStride,format);
    submit(Word(TextureFlush)<<24);
}
}
}
