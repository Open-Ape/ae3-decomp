/* matching device: -Os -G0 -fno-delete-null-pointer-checks preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025D738();
void func_00267658();
void *** func_00281870();
void func_002819B0();
M2C_UNK func_002F2DBC();
typedef struct { u128 a, b; } Name;
extern Name D_00702050;

void func_002F2EAC(void *arg0, s32 arg1) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_s1;
    void *var_s0;

    if (((M2C_FIELD(arg0, s32 *, 0xD3C) ^ M2C_FIELD(arg0, s32 *, 0xD40)) | ~arg1) != 0) {
        var_s0 = arg0;
        func_002F2DBC(arg0, 0);
        /* matching device: extend the lifetime of var_s0 across adjacent operations. */
        __asm__ volatile("" : : "r"(var_s0));
        var_s1 = 1;
        do {
            if (M2C_FIELD(var_s0, s32 *, 0xCA8) != 0) {
                func_0025D738(M2C_FIELD(arg0, s32 *, 0xCC0), M2C_FIELD(var_s0, s32 *, 0xCA0));
                M2C_FIELD(var_s0, s32 *, 0xCA8) = 0;
            }
            var_s1 -= 1;
            var_s0 += 4;
        } while (var_s1 >= 0);
        if (arg1 != -1) {
            M2C_FIELD(arg0, s32 *, 0xD3C) = arg1;
        }
        func_00267658();
        *(Name *)sp = D_00702050;
        func_002819B0(func_00281870(), sp);
    }
}
