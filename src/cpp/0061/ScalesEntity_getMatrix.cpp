#include "game/entity/ScalesEntity.h"
#include "name_compare.h"

extern s128 D_0071C8E0;

extern "C" s32 ScalesEntity_getMatrix(ScalesEntity *self, s128 point, simd::Vector *out) {
    if (sameName(point, D_0071C8E0)) {
        out[0] = self->movement[0];
        out[1] = self->movement[1];
        out[2] = self->movement[2];
        out[3] = self->movement[3];
        return 1;
    }
    return 0;
}
