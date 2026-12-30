namespace vcs { namespace clean_collision {
struct NameEntry { unsigned key,offset,length; };
struct NameIndex { int count; NameEntry* items; };
typedef char CheckIndex[(sizeof(NameEntry)==12 && sizeof(NameIndex)==8)?1:-1];
extern "C" {
extern NameIndex* activeIndex;
extern NameIndex fallbackIndex;
extern NameEntry discEntries[];
extern unsigned (*pathKey)(const char*);
extern void (*releaseIndex)(NameIndex*);
extern const char lbnFormat[];
extern char plainPath[64],streamingPath[64];
int countPathEntries(const char*,int);
NameEntry* indexPathEntries(const char*,NameEntry*,int);
void sortNameIndex(NameIndex*);
void* fillBytes(void*,int,unsigned);
int formatPath(char*,const char*,...);
int sceIoOpen(const char*,int,int);
int sceIoOpenAsync(const char*,int,int);
// 088b5310. Only the fallback index is sized and cleared by this function.
NameIndex* buildNameIndex(const char* root,NameIndex* index,int recurse)
{
    if(!index){
        index=&fallbackIndex;
        index->count=countPathEntries(root,recurse);
        index->items=discEntries;
        unsigned bytes=index->count*sizeof(NameEntry);
        if(!index->items){
            releaseIndex(index);
            return 0;
        }
        fillBytes(index->items,0,bytes);
    }
    NameEntry* table=index->items;
    activeIndex=index;
    indexPathEntries(root,table,recurse);
    sortNameIndex(index);
    return index;
}

// 088b53c4. The caller supplies a sorted index. Equal keys stop the search.
NameEntry* findPathEntry(const char* path)
{
    if(activeIndex && activeIndex->items){
        NameEntry* entries=activeIndex->items;
        int low=0,high=activeIndex->count;
        unsigned key=pathKey(path);
        while(low<high){
            int mid=high;
            mid+=low;
            mid/=2;
            if(entries[mid].key==key)
                return &entries[mid];
            if(key<entries[mid].key) high=mid;
            else low=mid+1;
        }
    }
    return 0;
}

// 088b5490. Format the LBN and size only on a hit.
NameEntry* resolveDiscPath(const char* path,char* output)
{
    NameEntry* entry=findPathEntry(path);
    if(entry)
        formatPath(output,lbnFormat,entry->offset,entry->length);
    return entry;
}

// 088b54e4 and 088b5564 have separate scratch buffers and PSP imports.
int openPlainFile(const char* path,int flags,int mode)
{
    if(resolveDiscPath(path,plainPath))
        return sceIoOpen(plainPath,flags,mode);
    return sceIoOpen(path,flags,mode);
}
int openStreamingFile(const char* path,int flags,int mode)
{
    if(resolveDiscPath(path,streamingPath))
        return sceIoOpenAsync(streamingPath,flags,mode);
    return sceIoOpenAsync(path,flags,mode);
}
}
}}

