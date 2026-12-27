#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

f32 getMonkeyScale();
void monkeyBody_ignoreDistance();
void TriggerWatch_construct();
void TriggerWatch_setName();
void **monkeyProcess_createRoute();
f32 logf(f32);
extern M2C_UNK monkey_MonsterProcess_vtable;

/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)

/* Constructor: makes the monkey 20 times as large, sends it along its path and takes the name of the trigger from the
 * path sequence. */
/* matching device: force addresses to registers for the member and object loads. */
void monkey_MonsterProcess_construct(void *arg0, void *arg1, void *arg2) {
    f32 temp_f0;
    void **temp_s0_3;
    void **temp_t7;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_MonsterProcess_vtable;
    temp_s0 = arg0 + 0x1C;
    M2C_FIELD(arg0, void ***, 8) = NULL;
    M2C_FIELD(arg0, void **, 4) = arg1;
    M2C_FIELD(arg0, void **, 0x10) = arg2;
    M2C_FIELD(arg0, _Bool *, 0x18) = (s8) (arg2 == NULL);
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    TriggerWatch_construct(temp_s0);
    M2C_FIELD(arg0, f32 *, 0x20) = 20.0f;
    M2C_FIELD(arg0, f32 *, 0x24) = logf(20.0f);
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    temp_t6 = M2C_FIELD(arg0, void **, 0x10);
    M2C_FIELD(arg0, f32 *, 0x28) = 3.0f;
    if (temp_t6 != NULL) {
        if (M2C_FIELD(temp_t6, s32 *, 0x4C) != 0) {
            TriggerWatch_setName(temp_s0, M2C_FIELD(temp_t6, s32 *, 0x48));
            temp_s0_2 = M2C_FIELD(arg1, void **, 0x14);

            temp_f0 = getMonkeyScale() * 20.0f;
            /* matching device: keep the upper pair in t6 before combining both pairs. */
            register s128 zw asm("t6") = EE_ppacw(0, temp_f0);

            s128 xy = EE_ppacw(temp_f0, temp_f0);
            M2C_FIELD(temp_s0_2, s128 *, 0x80) = EE_ppacw(zw, xy);
            temp_s0_3 = monkeyProcess_createRoute(arg1, arg0 + 0x10, 0);
            temp_t7 = M2C_FIELD(arg0, void ***, 8);
            if (temp_t7 != NULL) {
                M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
            }
            M2C_FIELD(arg0, void ***, 8) = temp_s0_3;
        }
    }
    monkeyBody_ignoreDistance(arg1);
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x14), _Bool *, 0x176) = 0;
}
