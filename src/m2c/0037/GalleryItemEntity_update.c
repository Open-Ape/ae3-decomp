#include "common.h"
#include "m2c_macros.h"

void GalleryItemEntity_update(void *arg0) {
    s32 temp_t7;

    if (M2C_FIELD(arg0, u8 *, 0xAC) != 0) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0xB0) + 1;
        M2C_FIELD(arg0, s32 *, 0xB0) = temp_t7;
        if (temp_t7 >= 0x3D) {
            M2C_FIELD(arg0, s32 *, 0xB0) = 0;
        }
    }
}
