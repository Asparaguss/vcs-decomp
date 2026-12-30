#ifndef VCS_MENU_ROWS_HPP
#define VCS_MENU_ROWS_HPP
#include "../menu_actions/widget.hpp"
namespace clean_rows {
using clean_heap::U;
using clean_heap::Byte;
template<class T> struct List { T *begin,*end,*limit; };
using clean_radar::Tint;
using clean_radar::Box;
typedef unsigned short Half;
using clean_menu_actions::Color;
struct Menu : clean_menu_actions::Widget {
    int direction,kind;
    float offset;
    float speed,step;
    int gap;
    U count;
    List<float> positions;
    List<U> scratch;
    Byte line;
    List<int> extraLines;
};
typedef char validLayout[sizeof(Menu)==0xfc?1:-1];
 }
#endif
