typedef unsigned U;
struct TextChunk { const char* text; U bytes; };
extern "C" const char* readTextChunk(void* state, void* data, U* bytes)
{
    TextChunk* chunk = (TextChunk*)data;
    if (chunk->bytes == 0) return 0;
    *bytes = chunk->bytes;
    const char* text = chunk->text;
    chunk->bytes = 0;
    return text;
}
