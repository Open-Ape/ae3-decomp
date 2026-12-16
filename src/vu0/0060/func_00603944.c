/* matching device: -mvu0-use-vf1-vf31 */
#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
int func_0032D214();
/* Name constructor with explicit destination storage. */
void func_0035AB88(void *, const void *);
void func_00378100(void *, const void *);
void func_003781D0();
void func_0037A6DC(void *, f32);
f32 func_0037A6E4();
void func_0037A738(void *, f32);
f32 func_003843F8();
f32 func_004748AC();
extern s32 D_00699A00;
extern M2C_UNK D_006B6408;
extern M2C_UNK D_0071B1A8;
extern M2C_UNK D_0071B998;

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
/* matching device: EE square root latency */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
void func_00603944(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    f32 temp_f20;
    s128 temp_vf1;
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = arg0 + 0x40;
    func_0037A738(temp_s0, 1.0f);
    func_0037A738(arg0 + 0x44, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x48) == 0) {
        if (func_0032D214() != NULL) {
            temp_vf1 = EE_vsub_xyzw((s128) M2C_FIELD(func_0032D214(), s128 *, 0x30), (s128) M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), s128 *, 0x30));
            temp_f20 = EE_sqrtt(func_004748AC(EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(temp_vf1)));
            /* matching device: preserve the control-flow boundary after sqrt.s. */
            while (0) {}
            if (func_003843F8(D_00699A00, &D_0071B998) < temp_f20) {
                M2C_FIELD(arg0, u8 *, 0x48) = 1U;
            }
        }
    }
    if ((4.0f) < func_0037A6E4(temp_s0)) {
        if (M2C_FIELD(arg0, u8 *, 0x48) != 0) {
            temp_s0_2 = _Znwj(0x50);
            func_0035AB88(sp, &D_0071B1A8);
            func_00378100(temp_s0_2, sp);
            M2C_FIELD(temp_s0_2, M2C_UNK **, 0) = &D_006B6408;
            func_0037A6DC(temp_s0_2 + 0x44, 0.0f);
            M2C_FIELD(temp_s0_2, s8 *, 0x40) = 0;
            func_003781D0(arg0, temp_s0_2);
        }
    }
}
