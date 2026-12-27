/* matching device: -mvu0-use-vf1-vf31 */
#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
int getGenie();
/* Name constructor with explicit destination storage. */
void Octaword_fromText(void *, const void *);
void EntityState_construct_base(void *, const void *);
void EntityState_changeTo();
void Timer_set(void *, f32);
f32 Timer_get();
void Timer_advance(void *, f32);
f32 TrapConfig_getNumber();
f32 Vector_dot();
extern s32 D_00699A00;
extern M2C_UNK State_waiting_for_inrange_vtable;
extern M2C_UNK D_0071B1A8;
extern M2C_UNK D_0071B998;

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
/* matching device: EE square root latency */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
void State_warpout_onUpdate(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    f32 temp_f20;
    s128 temp_vf1;
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = arg0 + 0x40;
    Timer_advance(temp_s0, 1.0f);
    Timer_advance(arg0 + 0x44, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x48) == 0) {
        if (getGenie() != NULL) {
            temp_vf1 = EE_vsub_xyzw((s128) M2C_FIELD(getGenie(), s128 *, 0x30), (s128) M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), s128 *, 0x30));
            temp_f20 = EE_sqrtt(Vector_dot(EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(temp_vf1)));
            /* matching device: preserve the control-flow boundary after sqrt.s. */
            while (0) {}
            if (TrapConfig_getNumber(D_00699A00, &D_0071B998) < temp_f20) {
                M2C_FIELD(arg0, u8 *, 0x48) = 1U;
            }
        }
    }
    if ((4.0f) < Timer_get(temp_s0)) {
        if (M2C_FIELD(arg0, u8 *, 0x48) != 0) {
            temp_s0_2 = _Znwj(0x50);
            Octaword_fromText(sp, &D_0071B1A8);
            EntityState_construct_base(temp_s0_2, sp);
            M2C_FIELD(temp_s0_2, M2C_UNK **, 0) = &State_waiting_for_inrange_vtable;
            Timer_set(temp_s0_2 + 0x44, 0.0f);
            M2C_FIELD(temp_s0_2, s8 *, 0x40) = 0;
            EntityState_changeTo(arg0, temp_s0_2);
        }
    }
}
