#include "common.h"
#include "m2c_macros.h"
typedef struct { s32 id; f32 value; s32 count; } Action;
s32 func_0033F41C(void *, Action *);
void *func_00344D90();
s32 func_005AC120();
#ifdef VERSION_SCPS_15096
extern f32 D_00697000, D_0069700C;
#else
extern f32 D_00697004;
#endif

s32 func_005AC050(void *arg0) {
    Action action;
    s32 temp_s1;
    s32 temp_t7;
    /* matching device: keep temp_v0 in v0 across its uses. */
    register s32 temp_v0 asm("v0");
    s32 var_t7;

    temp_s1 = M2C_FIELD(arg0, s32 *, 0x20);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x60) - 1;
    M2C_FIELD(arg0, s32 *, 0x60) = temp_t7;
    if (temp_t7 == 0) {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s1), void **, 8), void **, 0x148), f32 *, 0x34) = 1.0f;
#ifdef VERSION_SCPS_15096
        M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s1), void **, 8), void **, 0x148), f32 *, 0x30) = D_00697000 * 3.0f / D_0069700C;
#else
        M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s1), void **, 8), void **, 0x148), f32 *, 0x30) = (f32) (D_00697004 * 3.0f);
#endif
    }
    temp_v0 = func_005AC120(arg0);
    __asm__("" : "+r"(temp_v0));
    var_t7 = temp_v0;
    if (temp_v0 == 0) {
        action.id = 0x3D;
        action.value = 20.0f;
        action.count = 8;
        var_t7 = func_0033F41C(M2C_FIELD(arg0, void **, 0x20), &action);
    }
    return var_t7;
}
