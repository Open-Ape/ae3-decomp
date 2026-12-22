#include "common.h"
#include "m2c_macros.h"

s32 func_004D9EB4();                 /* extern */
extern s8 D_0072D3D8;
typedef struct { s32 a; s32 b; s32 c; } S772110;
extern S772110 D_00772110;

s32 func_00208CE8(void *arg0, void *arg1) {
    void *var_s0;

    var_s0 = arg0;
    if (D_0072D3D8 == 0) {
        D_0072D3D8 = 1;
        D_00772110.a = 0;
        D_00772110.c = 0;
    }
    return M2C_FIELD(var_s0, s32 *, 0x10) + (func_004D9EB4(&D_00772110, M2C_FIELD(arg1, s128 *, 0x30)) * 0x10);
}
