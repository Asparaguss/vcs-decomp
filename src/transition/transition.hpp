#ifndef VCS_ARCHIVE_TRANSITION_HPP
#define VCS_ARCHIVE_TRANSITION_HPP
#include "../district/district.hpp"
namespace clean_transition {
using namespace clean_district;
using vcs::clean_collision::drainStreaming;
struct Control {U opaque;};
extern "C" {
extern Control service_08bb3bb8;
extern Byte D_08bad07f;
extern const char* areaNames[4];
void pauseStreaming();
void resumeStreaming();
void setTransitionMode(Control*,int);
void setTransitionLevel(Control*,int);
void empty_0898b4f0();
U callWithObject_08a05efc(void*);
void displayArea(const char*);
U currentTransition();
void refreshTransition(U);
void streamArea(World*,int,int);
void requestVehicleSet(Manager*);
}
}
#endif
