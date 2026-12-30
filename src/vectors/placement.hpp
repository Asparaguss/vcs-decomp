#ifndef VCS_PLACEMENT_NEW_HPP
#define VCS_PLACEMENT_NEW_HPP
inline void* operator new(unsigned,void* p){return p;}
#endif
