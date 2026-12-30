#pragma once
namespace clean_membership {
typedef unsigned U;
typedef unsigned char Byte;
struct Member;
struct Description {Byte pad[20]; Byte type,pad2[27],category;};
struct Members {
    Member **first,**last,**limit;
    int count()const{return last-first;}
};
struct Group {
    Description* description;
    Members waiting,active;
    Byte rest[0x70-28];
    // Explicit 32-bit SNC method table at +0x70. The +0x14 slot releases this group.
    const U* methods;
};
struct List {
    Group **first,**last,**limit;
    int count()const{return last-first;}
};
struct Registry {List lists[6];};
typedef char validLayout[sizeof(Members)==12 && sizeof(List)==12 && sizeof(Group)==0x74 ? 1 : -1];
}
