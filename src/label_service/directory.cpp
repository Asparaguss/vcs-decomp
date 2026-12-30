#include "bank.hpp"
namespace clean_labels {
extern "C" {
extern const Half labelCharacterPairs[37][2];
extern char CurrentDirectory[];
extern const char RootPath[24],separator[2];
char* copyTextureName(char*,const char*);
char* appendDirectory(char* out,const char* text)
{
    char* start=out;
    while(*out)++out;
    while((*out++=*text++)!=0){}
    return start;
}
U stringBytes(const char*);
void setFileDirectory(const char*);
int seekFilePosition(Stream*,U,int);

Language* initLabelLanguage(Language* p)
{
    p->state=0;
    p->code=0;
    return p;
}
void changeLabelDirectory(const char* path)
{
    copyTextureName(CurrentDirectory,RootPath);
    if(*path){
        appendDirectory(CurrentDirectory,path);
        if(path[stringBytes(path)-1]!='\\')
            appendDirectory(CurrentDirectory,separator);
    }
    setFileDirectory(CurrentDirectory);
}
bool seekLabelFile(Stream* file,U offset,int origin)
{
    return seekFilePosition(file,offset,origin)!=0;
}
Half mapLabelCharacter(Half code,Byte reverse)
{
    if(code<0x80)return code;
    int i;
    for(i=0;i<37;++i)
        if(code==labelCharacterPairs[i][reverse])return labelCharacterPairs[i][!reverse];
    return code;
}
}
}
