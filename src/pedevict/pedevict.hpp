#ifndef VCS_ARCHIVE_PEDEVICT_HPP
#define VCS_ARCHIVE_PEDEVICT_HPP
#include "../vehicles/vehicles.hpp"
namespace clean_pedevict {
using clean_pressure::Model;
using clean_admission::Manager;
using clean_admission::zonePeds;
using clean_admission::entryAt;
using clean_admission::releaseArchiveImage;
using clean_admission::imageReady;
using clean_admission::modelCount;
extern "C" int evictPedestrian(Manager*);
}
#endif
