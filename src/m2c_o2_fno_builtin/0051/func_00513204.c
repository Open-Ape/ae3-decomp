/* matching device: -O2 -G0 -fno-builtin preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void func_00512334();
void func_005123FC();
void func_00513A9C();
s32 strcmp(void *, M2C_UNK *);
s32 strncmp(void *, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_006ECCC8;
extern M2C_UNK D_006ECCD0;
extern M2C_UNK D_006ECCE0;
extern M2C_UNK D_006ECCE8;
extern M2C_UNK D_006ECCF8;

void func_00513204(void *arg0, void *arg1) {
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 var_t7;

    M2C_FIELD(sp, _Bool *, 0x20) = 0;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    /* matching device: preserve the repeated quadword load. */
    register s128 copy asm("t7") = M2C_FIELD(arg1, s128 *, 0);
    __asm__("" : "+r"(copy));
    M2C_FIELD(arg0, s128 *, 0x20) = copy;
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    func_00512334(arg0 + 0x40, (sp + 0x20));
    func_00513A9C(arg0 + 0x50, sp);
    func_005123FC(arg0 + 0x54, (sp + 0x10));
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    if ((strncmp(arg1, &D_006ECCC8, 4) == 0) || (strcmp(arg1, &D_006ECCD0) == 0)) {
        var_t7 = 1;
        goto block_3;
    }
    if ((strncmp(arg1, &D_006ECCE0, 4) == 0) || (strcmp(arg1, &D_006ECCE8) == 0)) {
        var_t7 = 2;
        goto block_3;
    }
    if (strcmp(arg1, &D_006ECCF8) == 0) {
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("" ::: "memory");
        var_t7 = 3;
block_3:
        M2C_FIELD(arg0, s32 *, 0x58) = var_t7;
    }
}
