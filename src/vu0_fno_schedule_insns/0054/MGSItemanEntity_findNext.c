/* matching device: -fno-schedule-insns for scheduling and address calculation. */
#include "common.h"
#include "m2c_macros.h"

float Vector_dot();

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
/* matching device: EE square root latency */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__ volatile("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, y); }
/* Steps to the next item and gives its kind if it is within 5 units and neither hidden nor shaking, else 0; -1 at the
 * end. */
s32 MGSItemanEntity_findNext(void *arg0, s128 arg1) {
    s128 temp_vf1;
    s128 temp_vf2;
    /* matching device: keep var_v0 in v0 across its uses. */
    register s32 var_v0 asm("v0");
    u8 * temp_s0;
    void *temp_t7;
    u8 * var_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x60);
    temp_vf2 = EE_qmtc2_ni(arg1);
    if (temp_t7 == NULL) {
        var_t7 = M2C_FIELD(arg0, void **, 0x5C);
        M2C_FIELD(arg0, void **, 0x64) = NULL;
    } else {
        M2C_FIELD(arg0, void **, 0x64) = temp_t7;
        var_t7 = M2C_FIELD(temp_t7, void **, 0x20);
    }
    M2C_FIELD(arg0, void **, 0x60) = var_t7;
    /* matching device: reload the new list cursor after advancing. */
    __asm__ volatile("" : : : "memory");
    temp_s0 = M2C_FIELD(arg0, void **, 0x60);
    var_v0 = -1;
    if (temp_s0 != NULL) {
        var_v0 = 0;
        if (!(M2C_FIELD(temp_s0, s32 *, 0x34) & 0x8000)) {
            if (M2C_FIELD(temp_s0, s32 *, 0x2C) < 0) {
                temp_vf1 = EE_vsub_xyzw(temp_vf2, (s128) M2C_FIELD(temp_s0, s128 *, 0));
                f32 distance = EE_sqrtt(Vector_dot(EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(temp_vf1)));
                var_v0 = 0;

                if (distance < 5.0f) {
                    var_v0 = M2C_FIELD(temp_s0, s32 *, 0x28);
                }
            }
        }
    }
    return var_v0;
}
