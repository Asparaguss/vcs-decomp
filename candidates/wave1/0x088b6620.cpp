extern "C" {
void* call_08b266c(void*);
unsigned strlen_0354974(const char*);
char* strchr_0354294(const char*, int);
}
extern "C" int f_088b6620(void* x)
{
    char* s = *(char**)((char*)call_08b266c(x) + 4);
    char* p = s + strlen_0354974("MS0:PSP/SAVEDATA/");
    char* q = strchr_0354294(p, '/');
    return strlen_0354974(q + 1) - 3;
}
