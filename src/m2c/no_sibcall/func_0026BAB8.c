/* matching device: folder flags -Os -G0 -fno-optimize-sibling-calls preserve the EE instruction order. */
#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void free(void *);
void func_00515FE0(void *);
void func_00516044();

void func_0026BAB8(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    /* matching device: pin var_t7 to its original register. */
    register s32 var_t7 asm("t7");
    s32 var_t7_2;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x64);
    if (temp_s0 != NULL) {
        s32 *v = temp_s0 + 0xC;
        var_t7 = M2C_FIELD(temp_s0, s32 *, 0xC);
        /* matching device: constrain the lifetime of var_t7. */
        __asm__("" : "+r"(var_t7));
        while (var_t7 != M2C_FIELD(temp_s0, s32 *, 0x10)) var_t7 += 4;
        temp_a0 = v[0];
        if (((s32) (v[2] - temp_a0) >> 2) != 0) {
            free((void *)temp_a0);
        }
        /* The call also clears a2. The current callee uses only a0 and a1. */
        func_00516044(M2C_FIELD(temp_s0, s32 *, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
        /* matching device: constrain scheduling at this use. */
        __asm__ volatile("" : : "r"(temp_s0));
        func_00515FE0(temp_s0);
        _ZdlPv(temp_s0);
    }
    s32 *w = arg0 + 0x50;
    {
        /* matching device: stage the value in t7 before assignment. */
        register s32 stage asm("t7") = M2C_FIELD(arg0, s32 *, 0x50);
        /* matching device: make the register binding visible to the compiler. */
        __asm__("" : "+r"(stage));
        var_t7_2 = stage;
    }
    /* matching device: separate adjacent operations. */
    __asm__ volatile("" : : : "memory");
    while (var_t7_2 != M2C_FIELD(arg0, s32 *, 0x54)) var_t7_2 += 0x10;
    temp_a0_2 = w[0];
    if (((s32) (w[2] - temp_a0_2) >> 4) != 0) {
        free((void *)temp_a0_2);
    }
}
