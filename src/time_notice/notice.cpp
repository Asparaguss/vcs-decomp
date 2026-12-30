namespace clean_time {
typedef unsigned char Byte;
extern "C" {
    extern Byte D_08bb3b40,D_08bb3b41;
    extern char timeNotice[];
// 0895c9a8. Only the four decimal digits of the message are changed.
char* formatTimeNotice()
{
    int hour=D_08bb3b40;
    int tens=hour/10;
    int minute=D_08bb3b41;
    char* message=timeNotice;
    message[12]='0'+tens;
    message[13]='0'+hour%10;
    message[15]='0'+minute/10;
    message[16]='0'+minute%10;
    return message;
}
}
}
