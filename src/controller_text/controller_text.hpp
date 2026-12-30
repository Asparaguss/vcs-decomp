#pragma once
typedef unsigned short Half;
typedef const char* NarrowKey;
extern "C" {
extern char controllerLabelScratch[256];
NarrowKey narrowControllerLabel(const Half*);
}
