extern "C" void copyPath(char*,const char*,int);
extern "C" int stringBytes(const char*);
extern "C" char* copyTextureName(char*,const char*);
extern "C" char* appendDirectory(char*,const char*);
extern "C" int findFirstOf(const char*,const char*);
extern "C" char* appendLimited(char*,const char*,int);
static const char emptyText[] __attribute__((section(".sdata"))) = "";
static const char ellipsis[] __attribute__((section(".sdata"))) = "...";
static const char newline[] __attribute__((section(".sdata"))) = "\n";
static const char stringPrefix[] __attribute__((section(".sdata"))) = "[string \"";
static const char stringSuffix[] __attribute__((section(".sdata"))) = "\"]";
extern "C" void formatScriptString(char* out,const char* text,int size)
{
    char c=*text;
    if(c=='='){
        copyPath(out,text+1,size);
        int n=size;
        out[n-1]=0;
    }else if(c=='@'){
        ++text;
        int limit=size-8;
        int length=stringBytes(text);
        copyTextureName(out,emptyText);
        if(limit<length){
            text+=length-limit;
            appendDirectory(out,ellipsis);
        }
        appendDirectory(out,text);
    }else{
        int limit=size;
        int length=findFirstOf(text,newline);
        int max=limit-17;
        if(max<length)length=max;
        copyTextureName(out,stringPrefix);
        if(text[length]!=0){
            appendLimited(out,text,length);
            appendDirectory(out,ellipsis);
        }else{
            appendDirectory(out,text);
        }
        appendDirectory(out,stringSuffix);
    }
}
