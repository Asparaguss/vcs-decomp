#include "../draw_queue/queues.hpp"
namespace clean_atomic {
extern "C" {
Level* fadeDistantPart(Level*);
Level* drawNearPart(Level*);
Level* queueNearPart(Level*);
Level* drawFarPart(Level*);
Level* queueFarPart(Level*);
Level* drawModelLevel(Level*);
Level* queueBlade(Level*);
Level* queueTail(Level*);
Level* drawDistantPart(Level*);
Level* drawMidPart(Level*);
Level* drawClosePart(Level*);
Level* queueMidPart(Level*);
Level* queueClosePart(Level*);
Level* drawNearWhole(Level*);
Level* fadeNearWhole(Level*);
Level* drawFarWhole(Level*);
Level* fadeFarWhole(Level*);
Level* fadeRoot(Level*);
void startDrawQueues()
{
    createDrawQueue(&object_08c72220,20);
    object_08c72220.start.key.depth=0.0f;
    object_08c72220.finish.key.depth=100000000.0f;
    createSavedQueue(&object_08c72268,6);
    object_08c72268.start.key.depth=0.0f;
    object_08c72268.finish.key.depth=100000000.0f;
    createDrawQueue(&object_08be4420,200);
    object_08be4420.start.key.depth=0.0f;
    object_08be4420.finish.key.depth=100000000.0f;
    createDrawQueue(&object_08c722c0,30);
    object_08c722c0.start.key.depth=0.0f;
    object_08c722c0.finish.key.depth=100000000.0f;

    registerLevelDraw(drawDefaultLevel);
    registerLevelDraw(fadeDistantPart);
    registerLevelDraw(drawNearPart);
    registerLevelDraw(queueNearPart);
    registerLevelDraw(drawFarPart);
    registerLevelDraw(queueFarPart);
    registerLevelDraw(drawModelLevel);
    registerLevelDraw(queueBlade);
    registerLevelDraw(queueTail);
    registerLevelDraw(drawDistantPart);
    registerLevelDraw(drawMidPart);
    registerLevelDraw(drawClosePart);
    registerLevelDraw(queueMidPart);
    registerLevelDraw(queueClosePart);
    registerLevelDraw(drawNearWhole);
    registerLevelDraw(fadeNearWhole);
    registerLevelDraw(drawFarWhole);
    registerLevelDraw(fadeFarWhole);
    registerLevelDraw(fadeRoot);
}
}
}
