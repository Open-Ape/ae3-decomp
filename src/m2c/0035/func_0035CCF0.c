#include "common.h"
#include "m2c_macros.h"

f32 func_003679A4(s32, f32);
M2C_UNK func_004014F8();
extern s32 D_006981A8;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_0035CCF0(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    func_004014F8(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0xC), 2, (s32) EE_fminn(EE_fmaxx((f32) (M2C_FIELD(temp_s0, f32 *, 0x28) * func_003679A4(D_006981A8, (f32) M2C_FIELD(temp_s0, s32 *, 0x10) * 0.007874016f) * 127.0f), 0.0f), 127.0f), 0);
}
