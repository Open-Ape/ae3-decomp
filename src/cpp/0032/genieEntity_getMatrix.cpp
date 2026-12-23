#include "game/entity/genieEntity.h"
#include "mmi.h"

extern s128 D_0070C780;

extern "C" s32 genieEntity_getMatrix(genieEntity *self, s128 point, simd::Vector *out) {
    if (EQ128(point, D_0070C780)) {
        out[0] = self->joint[0];
        out[1] = self->joint[1];
        out[2] = self->joint[2];
        out[3] = self->joint[3];
        return 1;
    }
    return 0;
}
