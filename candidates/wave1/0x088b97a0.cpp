extern "C" double strtod(const char*,char**);
extern "C" const char characterFlags[];
extern "C" int parseScriptNumber(const char* text,float* result)
{
    char* end;
    float value=(float)strtod(text,&end);
    if(end==text)return 0;
    while((characterFlags+1)[(unsigned char)*end]&8)end++;
    if(*end!=0)return 0;
    *result=value;
    return 1;
}
