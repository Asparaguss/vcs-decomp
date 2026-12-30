#ifndef VCS_ARCHIVE_PRIORITY_HPP
#define VCS_ARCHIVE_PRIORITY_HPP
#include "../pressure/pressure.hpp"
namespace clean_priority {
using vcs::archive::Manager;
using vcs::archive::Entry;
using vcs::archive::U;
using vcs::archive::Byte;
using vcs::archive::Link;
using vcs::archive::Pending;
using vcs::archive::entryAt;
using vcs::archive::imageReady;
using vcs::archive::releaseArchiveImage;
using vcs::archive::textureStreamId;
using vcs::archive::textureIndex;
using clean_pressure::modelCount;
using clean_pressure::Model;
using clean_pressure::dictionaryReferences;
using clean_pressure::collisionHeap;
using clean_pressure::collectSpace;
using clean_heap::largestSpace;
}
#endif
