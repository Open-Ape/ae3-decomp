#include "common.h"
#include "m2c_macros.h"

s32 GalleryItemEntity_getMatrix(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s128 *, 0) = (s128) M2C_FIELD(arg0, s128 *, 0x60);
    M2C_FIELD(arg2, s128 *, 0x10) = (s128) M2C_FIELD(arg0, s128 *, 0x70);
    M2C_FIELD(arg2, s128 *, 0x20) = (s128) M2C_FIELD(arg0, s128 *, 0x80);
    M2C_FIELD(arg2, s128 *, 0x30) = (s128) M2C_FIELD(arg0, s128 *, 0x90);
    return 1;
}
