#include "game/entity/DraggableEntity.h"
#include "name_compare.h"

struct Matrix { s128 row[4]; };

extern s128 D_00717EC0;

extern "C" s32 DraggableEntity_getMatrix(DraggableEntity *self, s128 point, Matrix *out) {
    if (sameName(point, D_00717EC0)) {
        *out = *(Matrix *)self->drag;
        return 1;
    }
    return 0;
}
