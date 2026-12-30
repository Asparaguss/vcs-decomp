#pragma once
#include "../screen_labels/screen_labels.hpp"
#include "../display_users/display_users.hpp"
#include "../clients/clients.hpp"
namespace clean_clients {
struct Timer {
    U offset;
    char label[10],text[42];
    Byte active,countdown;
    Half pad;
    Colour colour;
    Byte flash;
};
struct Counter {
    U offset,maximum;
    char label[10],extra[10];
    Half extraType,type;
    char text[42];
    Byte active,pad;
    Colour colour,shade;
    Byte money;
};
struct Client { Timer timers[1]; Counter counters[3]; Byte active,paused; };
typedef char validTimerSize[sizeof(Timer)==68 && sizeof(Counter)==88 && sizeof(Client)==336 ? 1 : -1];
extern "C" {
extern Byte escapeStreamLock;
extern Byte timerRed,timerGreen,timerBlue,timerAlpha;
extern Byte shadeRed,shadeGreen,shadeBlue,shadeAlpha;
extern const char timerFormat[8];
void copyPath(char*,const char*,U);
int formatPath(char*,const char*,...);
Byte readByte_089babac(const Byte*);
void displayTimer(Timer*);
void displayCounter(Counter*);
void advanceTimer(Timer*);
}
}
