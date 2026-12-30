// Initialises a text buffer: state pointer, write cursor and piece count.
typedef unsigned U;
struct State;
enum { PieceBytes=1024 };
struct TextBuffer {
    char* next;
    int pieces;
    State* state;
    char text[PieceBytes];
};
extern "C" void initTextBuffer_0889dfc8(State* state,TextBuffer* buffer){
    buffer->state=state;
    buffer->next=buffer->text;
    buffer->pieces=0;
}
