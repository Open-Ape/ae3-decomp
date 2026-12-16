#include "common.h"
#include "m2c_macros.h"
M2C_UNK func_0025F5DC();

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

extern const f32 D_00709270;

void func_0031B090(s32 arg0, void *arg1) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 var_t7;
    void *var_s0;
    void *var_s1;

    var_s0 = arg1;
    var_s1 = arg1 + 0x20;
    var_t7 = 1;
    if (M2C_FIELD(arg1, f32 *, 0x24) != D_00709270) {
        var_t7 = 0;
    }
    if (var_t7 & 0xFF) {
        func_0025F5DC(sp, M2C_FIELD(var_s0, s32 *, 0x2C));
        M2C_FIELD(var_s0, f32 *, 0x24) = M2C_FIELD(*M2C_FIELD(sp, void ***, 0x0), f32 (**)(void **), 0x18)(M2C_FIELD(sp, void ***, 0x0));
        if (M2C_FIELD(sp, void ***, 0x0) != NULL) {
            M2C_FIELD(*M2C_FIELD(sp, void ***, 0x0), void (**)(void **), 4)(M2C_FIELD(sp, void ***, 0x0));
        }
    }
    M2C_FIELD(var_s0, f32 *, 0x30) = EE_fminn(EE_fmaxx((f32) M2C_FIELD(var_s0, f32 *, 0x30), (f32) M2C_FIELD(var_s1, f32 *, 0)), (f32) M2C_FIELD(var_s1, f32 *, 4));
}
