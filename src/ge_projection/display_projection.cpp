#include "../ge_projection/columns.hpp"
namespace clean_display_matrix {
extern "C" {

void writeDisplayProjection(Cursor* list,const float* matrix)
{
    emit(list,ProjectionStart,0);
    emitColumn<0>(list,matrix);
    emitColumn<4>(list,matrix);
    emitColumn<8>(list,matrix);
    emitColumn<12>(list,matrix);
}
}
}
