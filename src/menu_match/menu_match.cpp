#include "../buckets/types.hpp"
#include "../stream_index/index.hpp"
namespace clean_text {
extern "C" clean_heap::U stringBytes(const char*);
}
namespace clean_menu {
using clean_heap::U;
using clean_buckets::Buffer;
using clean_text::stringBytes;
using clean_index::comparePathPrefix;
static inline bool matches(const Buffer* name,const char* text)
{
    U n=stringBytes(text);
    return U(name->end-name->first)==n && comparePathPrefix(reinterpret_cast<const char*>(name->first),text,n)==0;
}
extern "C" {
extern const char key_TRIGGER_LEFT_PRESSED[21];
extern const char key_TRIGGER_RIGHT_PRESSED[22];
extern const char key_TRIGGER_UP_PRESSED[19];
extern const char key_TRIGGER_DOWN_PRESSED[21];
extern const char key_TRIGGER_OK_PRESSED[19];
extern const char key_TRIGGER_CANCEL_PRESSED[23];
extern const char key_TRIGGER_ON_HIGHLIGHT[21];

int triggerForName(const Buffer* name)
{
    if(matches(name,key_TRIGGER_LEFT_PRESSED))return 0;
    if(matches(name,key_TRIGGER_RIGHT_PRESSED))return 1;
    if(matches(name,key_TRIGGER_UP_PRESSED))return 2;
    if(matches(name,key_TRIGGER_DOWN_PRESSED))return 3;
    if(matches(name,key_TRIGGER_OK_PRESSED))return 4;
    if(matches(name,key_TRIGGER_CANCEL_PRESSED))return 5;
    if(matches(name,key_TRIGGER_ON_HIGHLIGHT))return 6;
    return 7;
}

extern const char key_ACTION_HIGHLIGHT_ELEMENT_BY_NAME[33];
extern const char key_ACTION_NEXT_MENU_STATE[23];
extern const char key_ACTION_PREV_MENU_STATE[23];
extern const char key_ACTION_SET_ACTIVE_PAGE[23];
extern const char key_ACTION_CLEAR_ACTIVE_PAGE[25];
extern const char key_ACTION_FOCUS_TO_ACTIVE_PAGE[28];
extern const char key_ACTION_FOCUS_TO_MASTER_PAGE[28];
extern const char key_ACTION_RESET_SCROLLING_TEXT[28];
extern const char key_ACTION_LOAD_GAME[17];
extern const char key_ACTION_NEW_GAME[16];
extern const char key_ACTION_DELETE_GAME[19];
extern const char key_ACTION_REFRESH_PAGE[20];
extern const char key_ACTION_UNLOAD_MULTIPLAYER_MODULES[34];
extern const char key_ACTION_SET_NAMED_ELEMENT_VISIBLE[33];
extern const char key_ACTION_RETURN_TO_GAME[22];
extern const char key_ACTION_SAVE_GAME[17];
extern const char key_ACTION_LOAD_GAME_CONFIRM_YES[29];
extern const char key_ACTION_LOAD_GAME_CONFIRM_NO[28];
extern const char key_ACTION_SET_BUTTON_CONFIG[25];
extern const char key_ACTION_RESET_GAME_OPTIONS[26];

int actionForName(const Buffer* name)
{
    if(matches(name,key_ACTION_HIGHLIGHT_ELEMENT_BY_NAME))return 0;
    if(matches(name,key_ACTION_NEXT_MENU_STATE))return 1;
    if(matches(name,key_ACTION_PREV_MENU_STATE))return 2;
    if(matches(name,key_ACTION_SET_ACTIVE_PAGE))return 3;
    if(matches(name,key_ACTION_CLEAR_ACTIVE_PAGE))return 4;
    if(matches(name,key_ACTION_FOCUS_TO_ACTIVE_PAGE))return 5;
    if(matches(name,key_ACTION_FOCUS_TO_MASTER_PAGE))return 6;
    if(matches(name,key_ACTION_RESET_SCROLLING_TEXT))return 7;
    if(matches(name,key_ACTION_LOAD_GAME))return 8;
    if(matches(name,key_ACTION_NEW_GAME))return 9;
    if(matches(name,key_ACTION_DELETE_GAME))return 10;
    if(matches(name,key_ACTION_REFRESH_PAGE))return 11;
    if(matches(name,key_ACTION_UNLOAD_MULTIPLAYER_MODULES))return 12;
    if(matches(name,key_ACTION_SET_NAMED_ELEMENT_VISIBLE))return 13;
    if(matches(name,key_ACTION_RETURN_TO_GAME))return 14;
    if(matches(name,key_ACTION_SAVE_GAME))return 15;
    if(matches(name,key_ACTION_LOAD_GAME_CONFIRM_YES))return 16;
    if(matches(name,key_ACTION_LOAD_GAME_CONFIRM_NO))return 17;
    if(matches(name,key_ACTION_SET_BUTTON_CONFIG))return 18;
    if(matches(name,key_ACTION_RESET_GAME_OPTIONS))return 19;
    return 20;
}

}
}
