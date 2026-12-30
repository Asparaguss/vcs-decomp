#ifndef CLEAN_GE_PROJECTION_COLUMNS_HPP
#define CLEAN_GE_PROJECTION_COLUMNS_HPP
#include "../radar_lists/cursor.hpp"

namespace clean_display_matrix {
using clean_mesh::Cursor;
using clean_mesh::Word;
enum Command {ProjectionStart=62,ProjectionValue=63};
static inline void emit(Cursor* list,Word command,Word value)
{
    *list->current=(command<<24)|value;
    ++list->current;
}
static inline Word float24(float value)
{
    union {float f;Word bits;} word;
    word.f=value;
    return word.bits>>8;
}
template<unsigned First>
static inline void emitColumn(Cursor* list,const float* matrix)
{
    emit(list,ProjectionValue,float24(matrix[First+0]));
    emit(list,ProjectionValue,float24(matrix[First+1]));
    emit(list,ProjectionValue,float24(matrix[First+2]));
    emit(list,ProjectionValue,float24(matrix[First+3]));
}
static inline void emitProjection(Cursor* list,const float* matrix)
{
    emit(list,ProjectionStart,0);
    emitColumn<0>(list,matrix);
    emitColumn<4>(list,matrix);
    emitColumn<8>(list,matrix);
    emitColumn<12>(list,matrix);
}
}
#endif
