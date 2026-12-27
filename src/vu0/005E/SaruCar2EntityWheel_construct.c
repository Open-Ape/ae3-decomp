#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

/* Sets the start values of a wheel of a monkey car: no movement, no smoke puffs, contact counter at 100. */
void SaruCar2EntityWheel_construct(void *arg0) {
    register Vec temp_vf0 asm("vf0"); /* matching device: store the VU0 unit vector directly */
    s32 var_t5;
    s32 var_t5_2;
    void *var_t6;
    void *var_t6_2;

    var_t5 = 8;
    var_t6 = arg0 + 0x34;
    do {
        var_t5 -= 1;
        M2C_FIELD(var_t6, s16 *, 0) = -1;
        M2C_FIELD(var_t6, s16 *, 2) = -1;
        var_t6 += 4;
    } while (var_t5 != -1);
    var_t6_2 = arg0 + 0x60;
    var_t5_2 = 8;
    do {
        M2C_FIELD(var_t6_2, _Bool *, 0) = 0;
        var_t5_2 -= 1;
        M2C_FIELD(var_t6_2, Vec *, 0x10) = temp_vf0;
        M2C_FIELD(var_t6_2, Vec *, 0x20) = temp_vf0;
        var_t6_2 += 0x30;
    } while (var_t5_2 != -1);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x64;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    /* matching device: preserve the neighboring load and store order. */
    while (0) {}
    M2C_FIELD(arg0, Vec *, 0) = temp_vf0;
    M2C_FIELD(arg0, Vec *, 0x10) = temp_vf0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
}
