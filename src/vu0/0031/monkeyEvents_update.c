#include "common.h"
#include "m2c_macros.h"
void monkeyEvent_passTime(void *, s32, f32);
s32 player_isAlive();

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
/* matching device: EE square root latency */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
void monkeyEvents_update(void *arg0, s128 arg1, s128 arg2, s32 arg3) {
    f32 temp_f20;
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf1_3;
    s128 temp_vf2;
    s32 temp_a0;
    s32 temp_t7;
    s32 var_s0;
    s32 var_t5;
    void *temp_t7_2;

    temp_vf2 = EE_qmtc2_ni(arg2);
    if (player_isAlive() != 0) {
        var_s0 = 0;
        temp_vf1 = EE_vsub_xyzw(temp_vf2, EE_qmtc2_ni(arg1));
        temp_vf1_2 = EE_vmul_xyzw(temp_vf1, temp_vf1);
        temp_vf1_3 = EE_vaddy_xyw(temp_vf1_2, temp_vf1_2);
        temp_f20 = EE_sqrtt(WordFloat(EE_wordx(EE_qmfc2_ni(EE_vaddz_xyzw(temp_vf1_3, temp_vf1_3)))));
        if (M2C_FIELD(arg0, s32 *, 4) > 0) {
            do {
                temp_a0 = M2C_FIELD(arg0, s32 *, 0) + (var_s0 * 0x1C);
                var_s0 += 1;
                monkeyEvent_passTime((void *)temp_a0, arg3, temp_f20);
            } while (var_s0 < M2C_FIELD(arg0, s32 *, 4));
        }
    } else {
        temp_t7 = M2C_FIELD(arg0, s32 *, 4);
        var_t5 = 0;
        if (temp_t7 > 0) {

            do {
                temp_t7_2 = (void *)M2C_FIELD(arg0, s32 *, 0) + (var_t5 * 0x1C);
                var_t5 += 1;
                M2C_FIELD(temp_t7_2, f32 *, 0x10) = -1.0f;
                M2C_FIELD(temp_t7_2, _Bool *, 0x18) = 0;
            } while (var_t5 < temp_t7);
        }
    }
}
