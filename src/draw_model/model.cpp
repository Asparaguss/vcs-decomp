#include "../atomic_level/level.hpp"
#include "../rendering/model.hpp"
namespace original {extern "C" U chooseModel(const Model*,float);}
namespace clean_atomic {
extern "C" {
float sqrtf(float);
extern float vehicleRangeSq;
original::Model* getLevelModel(Level*);
Level* drawModelLevel(Level* level)
{
    original::Model* model=getLevelModel(level);
    Level* chosen=reinterpret_cast<Level*>(original::chooseModel(model,sqrtf(vehicleRangeSq)));
    if(chosen){
        if(chosen->geometry!=level->geometry)setLevelGeometry(level,chosen->geometry,4);
        drawDefaultLevel(level);
    }
    return level;
}
}
}
