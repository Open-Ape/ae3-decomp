/* matching device: -fno-optimize-sibling-calls preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_00515FE0(void *);
void func_00516010(s32, s32);
void func_00516044(s32, s32, s32);
void func_00516054(void *);

void func_0026BB98(void *arg0) {
    s32 temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x64);
    if (temp_s0 != NULL) {
        func_00516054(temp_s0 + 0xC);
        s32 start = M2C_FIELD(temp_s0, s32 *, 0);
        /* matching device: load the first pointer before the end pointer. */
        __asm__("" : "+r"(start) : : "memory");
        func_00516044(start, M2C_FIELD(temp_s0, s32 *, 4), 0);
        func_00515FE0(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_00516044(M2C_FIELD(arg0, s32 *, 0x50), M2C_FIELD(arg0, s32 *, 0x54), 0);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x50);
    func_00516010(temp_a0, (s32) (M2C_FIELD(arg0, s32 *, 0x58) - temp_a0) >> 4);
}
