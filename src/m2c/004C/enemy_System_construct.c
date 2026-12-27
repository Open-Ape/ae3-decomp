#include "common.h"
#include "m2c_macros.h"
/* Name constructor with explicit destination storage. */
void Octaword_fromText(void *, const void *);

/* Initializes the enemy system's shared caches and spawn registry at startup. */
void enemy_System_construct(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_s1;
    s32 var_t5;
    s32 var_t6;
    s32 var_t6_2;
    s32 var_t6_3;
    /* matching device: pin temp_s0 to its original register. */
    register void *temp_s0 asm("s0");
    void *temp_t7;
    void *var_t7;
    void *var_t7_2;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x218) = 0;
    M2C_FIELD(arg0, s32 *, 0x41C) = 0;
    /* matching device: retain the empty 64-element initialization loop. */
    var_t6 = 0x3F;
    do {
        var_t6 -= 1;
    } while (var_t6 != -1);
    M2C_FIELD(arg0, s32 *, 0x1020) = 0;
    var_t7 = arg0;
    M2C_FIELD(arg0, s32 *, 0x1324) = 0;
    var_t6_2 = 0x3F;
    do {
        M2C_FIELD(var_t7, s32 *, 0x18) = 0;
        var_t6_2 -= 1;
        M2C_FIELD(var_t7, s32 *, 0x1C) = 0;
        var_t7 += 8;
    } while (var_t6_2 >= 0);
    var_t7_2 = arg0;
    var_t6_3 = 0x3F;
    do {
        M2C_FIELD(var_t7_2, s32 *, 0x21C) = 0;
        var_t6_3 -= 1;
        M2C_FIELD(var_t7_2, s32 *, 0x220) = 0;
        var_t7_2 += 8;
    } while (var_t6_3 >= 0);
    var_s1 = 0;
    do {
        Octaword_fromText(sp, NULL);
        temp_s0 = (void *)((var_s1 * 0x30) + (u32)arg0);
        var_s1 += 1;
        M2C_FIELD(temp_s0, s128 *, 0x420) = M2C_FIELD(sp, s128 *, 0x0);
        M2C_FIELD(temp_s0, s32 *, 0x440) = 0;
        M2C_FIELD(temp_s0, s128 *, 0x430) = M2C_FIELD(sp, s128 *, 0x10);
    } while (var_s1 < 0x40);
    var_t5 = 0;
    do {
        temp_t7 = (void *)((var_t5 * 0xC) + (u32)arg0);
        var_t5 += 1;
        M2C_FIELD(temp_t7, s32 *, 0x1024) = 0;
        M2C_FIELD(temp_t7, s32 *, 0x1028) = 0;
        M2C_FIELD(temp_t7, s32 *, 0x102C) = 0;
    } while (var_t5 < 0x40);
}
