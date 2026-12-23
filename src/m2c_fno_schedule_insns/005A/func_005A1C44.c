/* matching device: -fno-schedule-insns keeps the clears and the load of the offset in order. */
#include "common.h"
#include "m2c_macros.h"
s32 func_00351218();
typedef struct { s32 a, b; } State;
extern State D_0070F7D8;

s32 func_005A1C44(void *arg0) {
    f32 var_f0;
    u8 *temp_t6;

    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    M2C_FIELD(arg0, u8 *, 0x3E) = 0;
    temp_t6 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(arg0, u8 *, 0x40) = 0;
    M2C_FIELD(temp_t6, s32 *, 0x48C) = 0x1870;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
    M2C_FIELD(temp_t6, s32 *, 0x840) = 8;
    M2C_FIELD(arg0, u8 *, 0x3F) = 1;
    /* matching device: save the receiver in t5 for the final state update. */
    register void *self asm("t5") = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x3C) != 0) {
        M2C_FIELD(temp_t6, s32 *, 0x240) = 0;
        M2C_FIELD(temp_t6, s32 *, 0x244) = 0;
        var_f0 = -60.0f;
        M2C_FIELD(temp_t6, f32 *, 0x250) = -60.0f;
        M2C_FIELD(arg0, s32 *, 0xB8) = 6;
    } else {
        f32 offset = M2C_FIELD(temp_t6, f32 *, 0x5C);

        var_f0 = ((M2C_FIELD(temp_t6, f32 *, 0x344) - 6.0f) - 12.0f) - offset;
        M2C_FIELD(temp_t6, s32 *, 0x240) = 0;
        M2C_FIELD(temp_t6, s32 *, 0x244) = 0;
        M2C_FIELD(temp_t6, f32 *, 0x250) = var_f0;
    }
    M2C_FIELD(temp_t6, f32 *, 0x24C) = var_f0;

    M2C_FIELD(temp_t6, f32 *, 0x254) = var_f0;

    s32 first = D_0070F7D8.a;
    s32 second = D_0070F7D8.b;
    M2C_FIELD(self, s32 *, 0x30) = first;
    M2C_FIELD(self, s32 *, 0x34) = second;
    return func_00351218(self);
}
