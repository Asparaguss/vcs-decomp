#ifndef VCS_ARCHIVE_DEPENDENCIES_HPP
#define VCS_ARCHIVE_DEPENDENCIES_HPP
#include "../pressure/pressure.hpp"
namespace clean_deps {
using clean_pressure::Model;
using clean_pressure::U;
using clean_pressure::Byte;
using clean_pressure::Manager;
using clean_pressure::Entry;
using clean_pressure::Link;
using vcs::clean_collision::modelCount;
extern "C" {
extern const char missionFormat[],ambientFormat[];
void archiveLog(const char*,...);
void requestTexture(int,U);
void requestAnimation(int,U);
bool imageReady(Manager*,int);
void releaseArchiveImage(Manager*,int);
Entry* entryAt(Manager*,int);
int textureId(Manager*,int);
void requestDependencies(Manager*,int);
bool dependenciesReady(Manager*,int);
void endMissionUse(Manager*,int);
void endAmbientUse(Manager*,int);
}
}
#endif
