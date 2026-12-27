#include "common.h"
#include "m2c_macros.h"
#include "game/entity/GalleryItemEntity.h"

s32 GalleryItemEntity_getMatrix(GalleryItemEntity *self, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s128 *, 0) = (s128) self->matrix[0];
    M2C_FIELD(arg2, s128 *, 0x10) = (s128) self->matrix[1];
    M2C_FIELD(arg2, s128 *, 0x20) = (s128) self->matrix[2];
    M2C_FIELD(arg2, s128 *, 0x30) = (s128) self->matrix[3];
    return 1;
}
