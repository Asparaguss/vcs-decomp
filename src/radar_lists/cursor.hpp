#ifndef VCS_GE_CURSOR_HPP
#define VCS_GE_CURSOR_HPP
#include "../radar_mesh/grid.hpp"
namespace clean_mesh {
struct Cursor {
    Word* current;
    Word* first;
    Word* limit;
    Word* top;
    float centerZ;
    Word base;
};
extern "C" Cursor geDisplay;
}
#endif
