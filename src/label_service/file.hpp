#pragma once
#include "bank.hpp"
namespace clean_labels {
struct Stream {
    U channel;
    int position,base,valid;
    Byte* buffer;
};
typedef char validStream[sizeof(Stream)==20?1:-1];
}
