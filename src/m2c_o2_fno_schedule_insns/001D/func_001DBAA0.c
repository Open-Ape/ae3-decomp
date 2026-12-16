/* matching device: compile with -fno-schedule-insns to retain retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

s32 func_001DBAA0(void *arg0, u32 arg1) {
    void *temp_t5;

    temp_t5 = arg0 + (arg1 * 0x10);
    if (arg1 < 0x10U) {
        M2C_FIELD(temp_t5, s32 *, 0x34) = 0;
        M2C_FIELD(temp_t5, s32 *, 0x38) = 0;
        M2C_FIELD(temp_t5, s32 *, 0x3C) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x3C) & 0xFE000000);
        M2C_FIELD(temp_t5, u8 *, 0x3F) = (u8) (M2C_FIELD(temp_t5, u8 *, 0x3F) & 0x81);
        /* matching device: constrain the lifetime of arg0. */
        __asm__("" : "+r"(arg0) : : "memory");
        M2C_FIELD(temp_t5, u8 *, 0x3F) = (u8) (M2C_FIELD(temp_t5, u8 *, 0x3F) & 0x7F);
        /* matching device: finish updating both bit fields before the next word. */
        asm("" : "+r"(temp_t5) : : "memory");
        M2C_FIELD(temp_t5, s32 *, 0x40) = 0;
        M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) - 1);
        return 1;
    }
    return 0;
}
