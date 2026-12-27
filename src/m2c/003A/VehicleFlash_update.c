#include "common.h"
#include "m2c_macros.h"
typedef struct { s32 pad[4], tick, rest[3]; } Frame;
extern Frame D_0069A080[];

/* Moves the color flash on by one frame; the flash of a hit ends after nine colors, the red pulse goes on. */
void VehicleFlash_update(void *arg0, f32 fparg0) {
    s32 temp_t4;
    s32 temp_t5;
    s32 temp_t6;
    s32 temp_t7;

    temp_t6 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t6 != 0) {
        if (temp_t6 == 1) {
            temp_t5 = M2C_FIELD(arg0, s32 *, 0);
            temp_t4 = M2C_FIELD(arg0, s32 *, 0xC) + 1;
            M2C_FIELD(arg0, s32 *, 0xC) = temp_t4;
            M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + fparg0);
            if (temp_t5 != temp_t6) {
                if (temp_t5 == 2) {
                    temp_t7 = M2C_FIELD(arg0, s32 *, 0x10);
                    if (D_0069A080[temp_t7].tick < temp_t4) {
                        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (temp_t7 + 1);
                        M2C_FIELD(arg0, s32 *, 0xC) = 0;
                    }
                    if (M2C_FIELD(arg0, s32 *, 0x10) >= 9) {
                        M2C_FIELD(arg0, s32 *, 4) = 0;
                    }
                }
            }
        }
    }
}
