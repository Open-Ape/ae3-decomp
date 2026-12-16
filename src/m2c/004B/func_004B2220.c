#include "common.h"
#include "m2c_macros.h"

s32 func_002564AC();
void * func_00268AA4();
void func_00441F40();
typedef struct { s128 lo, hi; } Key;
extern const Key D_006CF9C0;

void func_004B2220(void *arg0, void *arg1) {
    u8 sp[0x60] __attribute__((aligned(16)));
    void *temp_s0;
    s32 temp_t7;
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    temp_t7 = M2C_FIELD(temp_t6, s32 *, 0x22C);
    if (temp_t7 != 0) {
        temp_s0 = func_00268AA4(temp_t7);
        M2C_FIELD(sp, Key *, 0x40) = D_006CF9C0;
        func_00441F40((sp + 0x0));
        func_002564AC(temp_s0, (sp + 0x40), (sp + 0x0));
        M2C_FIELD(arg1, s128 *, 0) = M2C_FIELD(sp, s128 *, 0x0);
        M2C_FIELD(arg1, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x10);
        M2C_FIELD(arg1, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x20);
        M2C_FIELD(arg1, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x30);
    } else {
        M2C_FIELD(arg1, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x2D0);
        M2C_FIELD(arg1, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x2E0);
        M2C_FIELD(arg1, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x2F0);
        M2C_FIELD(arg1, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x300);
    }
}
