/* matching device: -Os -G0 -fno-expensive-optimizations for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void *func_0044E280(s32);
void func_004A0244();
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00626FB0(void *, const void *);
void *malloc(u32);

void func_005B3320(void *arg0, const void *value)
{
    u8 sp[0x20] __attribute__((aligned(16)));
    u8 *temp_t5;
    void *var_v0;
    void *temp_s1;
    void *temp_t6;
    void *temp_t7;

    func_00626FB0(sp, value);
    if (((s32) (M2C_FIELD(arg0, void **, 0x14) - M2C_FIELD(arg0, void **, 0)) >> 2) == 0) {
        func_004A0244(arg0, 1, 1);
    }
    temp_s1 = M2C_FIELD(arg0, void **, 0x14);
    var_v0 = malloc(0x200);
    if (var_v0 == 0) {
        var_v0 = func_0044E280(0x200);
    }
    temp_t7 = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(temp_s1, u8 **, -4) = var_v0;
    {
        /* matching device: stage the value before releasing t5. */
        register u8 *staged asm("t5") = M2C_FIELD(temp_t7, u8 **, -4);
        temp_t5 = staged;
    }
    M2C_FIELD(arg0, void **, 0x14) = (void *) (temp_t7 - 4);
    M2C_FIELD(arg0, u8 **, 0xC) = temp_t5;
    M2C_FIELD(arg0, u8 **, 0x10) = temp_t5 + 0x200;
    temp_t6 = (void *)(temp_t5 + 0x1FC);
    M2C_FIELD(arg0, void **, 8) = temp_t6;
    if (temp_t6 != NULL) {
        func_00626FB0(temp_t6, sp);
    }
    func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x10));
    func_00626C70((sp + 0x10));
    func_00626C68(sp);
}
