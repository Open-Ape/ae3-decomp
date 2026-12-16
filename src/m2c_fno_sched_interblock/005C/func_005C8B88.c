/* matching device: -fno-sched-interblock for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_0037A450(void *, f32, f32);
extern f32 D_00635488;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_005C8B88(void *arg0) {
    f32 temp_f0;
    s32 var_t4;

    temp_f0 = EE_fmaxx((f32) (M2C_FIELD(arg0, f32 *, 0x2C0) - D_00635488), 0.0f);
    M2C_FIELD(arg0, f32 *, 0x2C0) = temp_f0;
    if (temp_f0 == 0.0f) {
        var_t4 = 0;
        if (M2C_FIELD(arg0, u8 *, 0x128) == 1) {
            if (M2C_FIELD(arg0, s32 *, 0x2C4) == 0) {
                goto block_3;
            }
        } else {
block_3:
            var_t4 = 1;
        }
        if (var_t4 != 0) {
            M2C_FIELD(arg0, s32 *, 0x2BC) = 3;
            M2C_FIELD(arg0, s32 *, 0x2C4) = (s32) (M2C_FIELD(arg0, s32 *, 0x2C4) + 1);
        }
    }
    func_0037A450(arg0 + 0x340, M2C_FIELD(arg0, f32 *, 0x3B4), 0.0f);
}
