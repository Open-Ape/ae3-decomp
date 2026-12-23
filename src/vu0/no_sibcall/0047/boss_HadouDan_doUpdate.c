/* matching device: -fno-optimize-sibling-calls for the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

f32 func_001044B8(void *, s32);
s128 func_001063BC(s128);
s128 func_0010694C(s128, s128, f32);
f32 func_00107000(s128, s128);
void func_0010D080(void *, s128);
void Entity_kill(void *);
typedef float Vec __attribute__((vector_size(16)));
float func_004748AC(Vec, Vec);

typedef Vec v4sf;
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
/* matching device: EE square root latency */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
static inline s128 EE_vmulx_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }
/* matching device: transfer the low scalar bits through a general register. */
#define ScalarLane(x) __extension__ ({ s128 q; __asm__("" : "=r"(q) : "0"(x)); q; })
void boss_HadouDan_doUpdate(void *arg0) {
    /* matching device: retain the initial scheduling boundary. */
    while (0) {}
    s128 temp_a0;
    s128 temp_a0_2;
    s128 temp_vf2;

    temp_vf2 = EE_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0xF0), EE_vmulx_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x100), EE_qmtc2_ni(ScalarLane(M2C_FIELD(arg0, f32 *, 0x124)))));
    temp_a0 = EE_qmfc2_ni(temp_vf2);
    M2C_FIELD(arg0, s128 *, 0xF0) = temp_vf2;

    if (M2C_FIELD(arg0, u8 *, 0x12A) == 1) {
        M2C_FIELD(arg0, s128 *, 0x100) = func_0010694C(M2C_FIELD(arg0, s128 *, 0x100), func_001063BC(temp_a0), M2C_FIELD(arg0, f32 *, 0x134));
        if (func_00107000(func_001063BC(M2C_FIELD(arg0, s128 *, 0xF0)), M2C_FIELD(arg0, s128 *, 0x100)) < 0.8f) {
            M2C_FIELD(arg0, _Bool *, 0x12A) = 0U;
        }
    }
    if (func_001044B8(arg0, 1) > 10.0f) {
        M2C_FIELD(arg0, _Bool *, 0x129) = 1;
        Entity_kill(arg0);
    }
    temp_a0_2 = M2C_FIELD(arg0, s128 *, 0xF0);
    f32 root = EE_sqrtt(func_004748AC((Vec)temp_a0_2, (Vec)temp_a0_2));
    /* matching device: finish the square root before loading the threshold. */
    __asm__ volatile("" ::: "memory");
    if (root >= 200.0f) {
        M2C_FIELD(arg0, _Bool *, 0x129) = 1;
        Entity_kill(arg0);
    }
    func_0010D080(arg0 + 0x140, M2C_FIELD(arg0, s128 *, 0xF0));
}
