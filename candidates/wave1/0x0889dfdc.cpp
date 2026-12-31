typedef unsigned U;
struct State;
struct File {
    int fd;
    U length;
};
struct Chunk {
    File* file;
    char buffer[1024];
};
extern "C" {
long long seekArchive(int, long long, int);
int readArchiveRaw(int, void*, U);
U readArchiveCooked(int, void*, U);
extern long long archivePosition;
const char* readArchiveChunk(State* state, Chunk* chunk, U* out)
{
    File* file = chunk->file;
    if((unsigned char)((U)seekArchive(file->fd, archivePosition, 1) >=
                       (file->length & 0x7fffffff)))
        return 0;
    U bytes;
    if(chunk->file->length & 0x80000000){
        bytes = readArchiveRaw(chunk->file->fd, chunk->buffer, 1024) == 0;
    }else{
        bytes = readArchiveCooked(chunk->file->fd, chunk->buffer, 1024);
    }
    *out = bytes;
    return bytes ? chunk->buffer : 0;
}
}
