#ifndef VCS_MOTION_GROUP_HPP
#define VCS_MOTION_GROUP_HPP
#include "../motion_list/list.hpp"
namespace clean_images {
struct ModelManager;
extern "C" {
extern ModelManager* modelManager;
void initModelManager();
}
}
namespace clean_cycle_action {
using clean_images::initModelManager;
using clean_images::modelManager;
struct Jump;
typedef void (*EndAction)(Animation*,Jump*);
struct MotionValues {
    Byte links[12];
    float weight;
    Byte rest[28];
    float step;
};
struct MotionAsset {
    union {Animation clip; MotionValues values;};
    unsigned event;
    EndAction callback;
    Jump* data;
    unsigned tail;
};
struct MotionBank;
struct MotionGroup {
    MotionBank* bank;
    MotionAsset* entries;
    int count,kind;
    int id; // Owned by the caller. initMotionGroup writes only the first 16 bytes.
};
struct MotionRange {int first;Byte reserved[52];};
struct SetTable {Byte prefix[0x28a0];MotionRange ranges[1];};
struct SetManager {Byte prefix[8];SetTable* table;};
typedef char validGroup[sizeof(MotionValues)==48 && sizeof(MotionRange)==56 && sizeof(MotionAsset)==68 && sizeof(MotionGroup)==20 ? 1 : -1];
}
#endif
