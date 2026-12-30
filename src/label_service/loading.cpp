#include "bank.hpp"
namespace clean_labels {
extern "C" {
struct Header {char type[4]; U bytes;};
extern const char labelDirectory[8],emptyLabel[1],binaryRead[3];
extern const char englishFile[12],frenchFile[11],germanFile[11],italianFile[12],spanishFile[12];
extern const char tableTag[5],indexTag[5],stringsTag[5];
extern const char missingMission[],wrongMission[];
extern Language labelLanguage;
// Stock GP addresses refer to the second word of labelLanguage and
// the next guard word respectively. The code symbol aliases Language::code.
extern U labelLanguageCode,labelLanguageReady;
typedef char checkLanguage[sizeof(Language)==8 && sizeof(Header)==8?1:-1];
void clearLabels(LabelService*);
void changeLabelDirectory(const char*);
Language* initLabelLanguage(Language*);
int formatPath(char*,const char*,...);
Stream* openLabelStream(const char*,const char*);
void readBankName(LabelService*,char*,Stream*,U*);
int compareLabelPrefix(const char*,const char*,U);
void readLabelIndex(Index*,U,Stream*,U*);
void readLabelStrings(Strings*,U,Stream*,U*);
void bindIndex(Index*,Byte*);
int closeLabelStream(Stream*);
void resetMessageQueue();
void releaseLabelIndex(Index*);
void releaseStrings(Strings*);
int compareLabelKey(const char*,const char*);
void pauseStreaming();
bool seekLabelFile(Stream*,U,int);
void resumeStreaming();
char* copyTextureName(char*,const char*);

static inline U languageCode()
{
    U ready=labelLanguageReady;
    if(!ready){
        ready=1;
        labelLanguageReady=ready;
        initLabelLanguage(&labelLanguage);
    }
    return labelLanguageCode;
}
void loadPrimaryLabels(LabelService* self)
{
    Header chunk;
    char path[20]; // Five stock language names, each at most 12 bytes including the NUL.
    U position;
    char discard;
    Half i;
    bool keys=false,strings=false;
    self->loaded=0;
    self->allowSecondary=0;
    clearLabels(self);
    changeLabelDirectory(labelDirectory);
    switch(languageCode()){
        case 0: formatPath(path,englishFile);break;
        case 1: formatPath(path,frenchFile);break;
        case 2: formatPath(path,germanFile);break;
        case 3: formatPath(path,italianFile);break;
        case 4: formatPath(path,spanishFile);break;
        default: break;
    }
    Stream* file=openLabelStream(path,binaryRead);
    position=0;
    while(!keys||!strings){
        readBankName(self,reinterpret_cast<char*>(&chunk),file,&position);
        if(chunk.bytes){
            if(compareLabelPrefix(chunk.type,tableTag,4)==0){
                readLabelLocations(&self->locations,chunk.bytes,file,&position,0x58000);
                self->allowSecondary=1;
            }else if(compareLabelPrefix(chunk.type,indexTag,4)==0){
                readLabelIndex(&self->primary.index,chunk.bytes,file,&position);
                keys=true;
            }else if(compareLabelPrefix(chunk.type,stringsTag,4)==0){
                readLabelStrings(&self->primary.strings,chunk.bytes,file,&position);
                strings=true;
            }else{
                for(i=0;i<chunk.bytes;++i){
                    readLabelBytes(file,&discard,1);
                    ++position;
                }
            }
        }
    }
    bindIndex(&self->primary.index,reinterpret_cast<Byte*>(self->primary.strings.data));
    closeLabelStream(file);
    changeLabelDirectory(emptyLabel);
    self->active=1;
}
void loadMissionLabels(LabelService* self,const char* name)
{
    Header chunk;
    char debug[100];
    char path[20]; // Five stock language names, each at most 12 bytes including the NUL.
    U position;
    char discard;
    char actual[9]; // Eight bytes are read. The frame leaves one extra word before spills.
    Half i;
    resetMessageQueue();
    releaseLabelIndex(&self->secondary.index);
    releaseStrings(&self->secondary.strings);
    self->loaded=0;
    bool keys=false,strings=false;
    for(i=0;i<8;++i)self->bankName[i]=0;
    i=0;
    bool found=false;
    while(i<self->locations.count && !found){
        if(!compareLabelKey(self->locations.rows[i].name,name))found=true;
        else ++i;
    }
    formatPath(debug,missingMission,name);
    if(found){
        changeLabelDirectory(labelDirectory);
        switch(languageCode()){
            case 0: formatPath(path,englishFile);break;
            case 1: formatPath(path,frenchFile);break;
            case 2: formatPath(path,germanFile);break;
            case 3: formatPath(path,italianFile);break;
            case 4: formatPath(path,spanishFile);break;
            default: break;
        }
        pauseStreaming();
        U offset=self->locations.rows[static_cast<short>(i)].offset;
        Stream* file=openLabelStream(path,binaryRead);
        seekLabelFile(file,offset,0);
        position=0;
        for(i=0;i<8;++i){
            readLabelBytes(file,actual+i,1);
            ++position;
        }
        if(compareLabelPrefix(actual,name,8)!=0)formatPath(debug,wrongMission,name);
        while(!keys||!strings){
            readBankName(self,reinterpret_cast<char*>(&chunk),file,&position);
            if(chunk.bytes){
                if(compareLabelPrefix(chunk.type,indexTag,4)==0){
                    readLabelIndex(&self->secondary.index,chunk.bytes,file,&position);
                    keys=true;
                }else if(compareLabelPrefix(chunk.type,stringsTag,4)==0){
                    readLabelStrings(&self->secondary.strings,chunk.bytes,file,&position);
                    strings=true;
                }else{
                    for(i=0;i<chunk.bytes;++i){
                        readLabelBytes(file,&discard,1);
                        ++position;
                    }
                }
            }
        }
        bindIndex(&self->secondary.index,reinterpret_cast<Byte*>(self->secondary.strings.data));
        closeLabelStream(file);
        resumeStreaming();
        changeLabelDirectory(emptyLabel);
        copyTextureName(self->bankName,name);
        self->loaded=1;
    }
}
}
}
