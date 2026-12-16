/* matching device: folder uses -fforce-addr for instruction scheduling. */
#include "common.h"
#include "m2c_macros.h"
void func_00619D80(void *, s32, void *);
void func_00619E94(void *, s32, s32 *);

void func_003A4750(void *arg0, s32 arg1) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x50] __attribute__((aligned(16)));
    s32 *var_a0;
    s32 var_t6;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 **, 0x18) = NULL;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    func_00619D80(arg0 + 0xC, arg1, (sp + 0x20));
    M2C_FIELD(sp, s32 *, 0x40) = 0;
    func_00619E94(arg0 + 0x18, arg1, (s32 *)(sp + 0x40));
    if (arg1 > 0) {
        var_a0 = M2C_FIELD(arg0, s32 **, 0x18);
        var_t6 = 0;
        do {
            *var_a0 = 0;
            var_t6 += 1;
            var_a0++;
        } while (var_t6 < arg1);
    }
}
