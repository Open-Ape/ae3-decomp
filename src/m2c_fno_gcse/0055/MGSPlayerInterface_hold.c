/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

/* A field that sits lower in the Japanese class; named after its offset in the other versions. */
#ifdef VERSION_SCPS_15096
enum { FIELD_770 = 0x768 };
#else
enum { FIELD_770 = 0x770 };
#endif

/* An enemy takes hold of the player or lets go; false while he is untouchable, stunned, already hit or held. */
s32 MGSPlayerInterface_hold(void *arg0, s32 arg1, u32 arg2, s32 arg3) {
    s32 var_t7;
    s32 var_v0;
    u8 temp_a1;
    void *temp_t5;
    void *temp_t6;

    temp_t5 = M2C_FIELD(arg0, void **, 4);
    temp_a1 = arg1 & 0xFF;
    if ((M2C_FIELD(temp_t5, f32 *, 0x6D0) > 0.0f) || (M2C_FIELD(temp_t5, f32 *, 0x728) > 0.0f) || (M2C_FIELD(temp_t5, s32 *, 0x6F4) & 0x210010) || (M2C_FIELD(temp_t5, s32 *, 0x6FC) & 0xC)) {
        return 0;
    }
    var_t7 = arg2 < 3U;
    if (temp_a1 != 0) {
        var_v0 = 0;
        if (M2C_FIELD(temp_t5, u8 *, 0x718) == 0) {
            M2C_FIELD(temp_t5, u8 *, 0x718) = temp_a1;
            /* matching device: keep arg2 live here. */
            __asm__ volatile("" : : "r"(arg2));
            var_t7 = arg2 < 3U;
            goto block_8;
        }
    } else {
block_8:
        var_v0 = 0;
        if (var_t7 != 0) {
            if ((temp_a1 != 0) && (M2C_FIELD(temp_t5, s32 *, FIELD_770) == 0)) {
                M2C_FIELD(temp_t5, s32 *, 0x714) = arg3;
                M2C_FIELD(temp_t5, s32 *, 0x74C) = 0;
                M2C_FIELD(temp_t5, s32 *, 0x6F4) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x6F4) | 0x200000);
            }
            temp_t6 = M2C_FIELD(arg0, void **, 4);
            M2C_FIELD(temp_t6, u8 *, 0x718) = temp_a1;
            var_v0 = 1;
            M2C_FIELD(temp_t6, s32 *, 0x700) = 0x1C;
        }
    }
    return var_v0;
}
