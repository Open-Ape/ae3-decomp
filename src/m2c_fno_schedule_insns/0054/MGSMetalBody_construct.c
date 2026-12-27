/* matching device: -fno-schedule-insns */
#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK boss_ColorFlash_vtable;

/* Constructor of the part of the big robot that holds its state; it only sets up the color flash, the entity fills in
 * the rest. */
void MGSMetalBody_construct(void *arg0) {
    s32 var_t6;
    s32 var_t6_2;
    s32 var_t6_3;
    s32 var_t6_4;
    s32 var_t6_5;
    s32 var_t6_6;
    s32 var_t6_7;
    s32 var_t6_8;

    /* matching device: retain the eight countdown loops for empty member initializers. */
    var_t6 = 1;
    do {
        var_t6 -= 1;
    } while (var_t6 != -1);
    var_t6_2 = 3;
    do {
        var_t6_2 -= 1;
    } while (var_t6_2 != -1);
    var_t6_3 = 2;
    do {
        var_t6_3 -= 1;
    } while (var_t6_3 != -1);
    var_t6_4 = 2;
    do {
        var_t6_4 -= 1;
    } while (var_t6_4 != -1);
    var_t6_5 = 2;
    do {
        var_t6_5 -= 1;
    } while (var_t6_5 != -1);
    var_t6_6 = 2;
    do {
        var_t6_6 -= 1;
    } while (var_t6_6 != -1);
    var_t6_7 = 2;
    do {
        var_t6_7 -= 1;
    } while (var_t6_7 != -1);
    var_t6_8 = 2;
    do {
        var_t6_8 -= 1;
    } while (var_t6_8 != -1);
    M2C_FIELD(arg0, s32 *, 0x2D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x29C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C0) = 0;
    M2C_FIELD(arg0, f32 *, 0x2CC) = 1.0f;
    M2C_FIELD(arg0, s32 *, 0x2C4) = 1;
    M2C_FIELD(arg0, f32 *, 0x2C8) = 1.0f;
    M2C_FIELD(arg0, s32 *, 0x2D0) = 0;
    M2C_FIELD(arg0, s128 *, 0x2B0) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x2A0) = &boss_ColorFlash_vtable;
}
