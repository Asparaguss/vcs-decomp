#include "bank.hpp"
namespace clean_labels {
extern "C" {
// Both GXT loaders pass the read mode. The local stream opener uses the path.
Stream* openGameStream(const char*,const char*);
int closeGameStream(Stream*);
Stream* openLabelStream(const char* path,const char* mode){
    return openGameStream(path,mode);
}
int closeLabelStream(Stream* stream){
    return closeGameStream(stream);
}
}
}
