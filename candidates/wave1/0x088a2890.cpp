typedef unsigned int U;
struct Container { char pad[20]; U value; };
extern Container** containerTable;
extern "C" U lookupContainer(U index){ return containerTable[index]->value; }
