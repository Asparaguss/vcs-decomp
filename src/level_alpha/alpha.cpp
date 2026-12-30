#include "../atomic_level/level.hpp"
#include "../radar_lists/cursor.hpp"
namespace clean_atomic {
using clean_mesh::geDisplay;
inline void setAmbientAlpha(U alpha)
{
    *geDisplay.current=(93u<<24)|alpha;
    ++geDisplay.current;
}
extern "C" {
void drawAlphaLevel(Level* level,U alpha)
{
    setAmbientAlpha(alpha);
    drawDefaultLevel(level);
    setAmbientAlpha(255);
}
}
}
