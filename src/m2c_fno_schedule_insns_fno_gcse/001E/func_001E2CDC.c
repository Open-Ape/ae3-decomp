#include "common.h"
#include "m2c_macros.h"
unsigned long func_003B11D0(s32, s32, s32, s32, f32);

/* matching device: disable instruction scheduling before allocation and global common subexpression elimination. */
#ifdef VERSION_SCPS_15096
void func_001E2CDC(void *arg0, s32 arg1) {
    s32 red;
    s32 green;
    s32 blue;
    f32 q;

    switch (arg1) {
    case 0x65:
        green = 0;
        M2C_FIELD(arg0, s16 *, 0x54) = 2;
        blue = 0;
        red = 0xC8;
        q = 1.0f;
pack:
        M2C_FIELD(arg0, u64 *, 0x40) = func_003B11D0(red, green, blue, 0x80, q);
        M2C_FIELD(arg0, s8 *, 0x56) = 1;
        break;
    case 0x66:
        green = 0x14;
        M2C_FIELD(arg0, s16 *, 0x54) = 2;
        q = 1.0f;
        red = 0x14;
blue128:
        blue = 0x80;
        goto pack;
    case 0x67:
        M2C_FIELD(arg0, s8 *, 0x56) = 1;
        M2C_FIELD(arg0, s16 *, 0x54) = 2;
        break;
    case 0x68:
        green = 0x80;
        M2C_FIELD(arg0, s16 *, 0x54) = 2;
        q = 1.0f;
        red = 0x80;
        goto blue128;
    case 0x69:
        M2C_FIELD(arg0, s16 *, 0x54) = 3;
        M2C_FIELD(arg0, u64 *, 0x40) = func_003B11D0(0x80, 0x80, 0x80, 0x80, 1.0f);
        M2C_FIELD(arg0, s8 *, 0x56) = 0;
        break;
    }
}
#else
void func_001E2CDC(void *arg0, s32 arg1) {
    s32 red;
    s32 green;
    s32 blue;
    f32 q;
    /* matching device: keep color in v0 across its uses. */
    register u64 color asm("v0");

    switch (arg1) {
    case 0x65:
        green = 0x28;
        M2C_FIELD(arg0, s16 *, 0x50) = 2;
        blue = 0x28;
        red = 0xE6;
        q = 1.0f;
pack:
        color = func_003B11D0(red, green, blue, 0x80, q) << 0x20;
        /* matching device: retain the high word across the flag store. */
        __asm__("" : "+r"(color));
        M2C_FIELD(arg0, s8 *, 0x52) = 1;
store:
        M2C_FIELD(arg0, s32 *, 0x40) = (s32) ((s64)color >> 0x20);
        break;
    case 0x66:
        green = 0x14;
        M2C_FIELD(arg0, s16 *, 0x50) = 2;
        q = 1.0f;
        red = 0x14;
blue128:
        blue = 0x80;
        goto pack;
    case 0x67:
        M2C_FIELD(arg0, s8 *, 0x52) = 1;
        M2C_FIELD(arg0, s16 *, 0x50) = 2;
        break;
    case 0x68:
        green = 0x80;
        M2C_FIELD(arg0, s16 *, 0x50) = 2;
        q = 1.0f;
        red = 0x80;
        goto blue128;
    case 0x69:
        M2C_FIELD(arg0, s16 *, 0x50) = 3;
        color = func_003B11D0(0x80, 0x80, 0x80, 0x80, 1.0f) << 0x20;
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("" ::: "memory");
        M2C_FIELD(arg0, s8 *, 0x52) = 0;
        goto store;
    }
}
#endif
