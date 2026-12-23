/* matching device: -Os -G0 -fno-cprop-registers -fno-schedule-insns for instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
M2C_UNK Entity_construct_base(void *, void *, s32, s32, s32);
s32 *func_0028A31C(void);
s32 func_0028A508(s32 *, const char *);
void func_00441F40(void *);
extern const char *D_00692728[];
extern void *D_006931C8;
extern M2C_UNK MGSBikkuriManEntity_vtable;
extern M2C_UNK D_006F94E8;

void MGSBikkuriManEntity_construct(void *arg0, s32 arg1) {
    const char *temp_a1;
    s32 *temp_s3_2;
    s32 temp_t6;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_t6;
    void *temp_s0;
    void *temp_s3;
    void *var_s0;
    /* matching device: keep the object cursor in t5. */
    register void *var_t5 asm("t5");

    /* matching device: preserve the receiver across calls in s2. */
    register void *self asm("s2") = arg0;
    temp_s3 = self + 0x60;
    var_s1 = 0xF;

    Entity_construct_base(arg0, &D_006F94E8, 0xC80, arg1, 8);
    var_s0 = temp_s3;
    M2C_FIELD(self, M2C_UNK **, 0) = &MGSBikkuriManEntity_vtable;
    do {
        var_s1 -= 1;
        func_00441F40(var_s0 + 0x20);
        var_s0 += 0xC0;
    } while (var_s1 != -1);
    M2C_FIELD(self, s32 *, 0xC60) = 0;
    var_t5 = temp_s3;
    var_t6 = 0xF;
    do {
        var_t6 -= 1;
        M2C_FIELD(var_t5, s16 *, 0x62) = -1;
        var_t5 += 0xC0;
    } while (var_t6 >= 0);
    M2C_FIELD(self, s32 *, 0xC6C) = 0;
    D_006931C8 = self;
    var_s1_2 = 0;
    temp_s3_2 = func_0028A31C();

    do {
        temp_t6 = var_s1_2 * 4;

        temp_s0 = (void *)(temp_t6 + (u32)self);
        temp_a1 = *(const char **)(temp_t6 + (u32)D_00692728);
        var_s1_2 += 1;
        M2C_FIELD(temp_s0, s32 *, 0xC70) = func_0028A508(temp_s3_2, temp_a1);
    } while (var_s1_2 < 2);
}
