#include "../grid_checks/grid_checks.hpp"
#include "../pressure/pressure.hpp"
#include "../slots/slots.hpp"

using clean_pressure::sceneManager;
using clean_pressure::initSceneManager;

extern "C" int scriptReloadCell(ScriptThread* t){
    if(!sceneManager)initSceneManager();
    combineTest(t,clean_slots::reloadCell(sceneManager));
    return 0;
}

extern "C" int scriptCellIdle(ScriptThread* t){
    if(!sceneManager)initSceneManager();
    combineTest(t,clean_slots::cellIdle(sceneManager));
    return 0;
}
