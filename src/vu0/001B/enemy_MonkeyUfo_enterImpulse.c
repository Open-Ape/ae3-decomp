#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyUfo.h"
void enemy_LookAt_begin(void *, s128 *, f32);
int enemy_ActionMachine_dispatch(void *, s32);
s32 enemy_MonkeyUfo_chooseAttack(void *);
s128 enemy_MonkeyUfo_getHoverPosition(void *, s128 *);
s128 cameras_getEye(void);
s128 cameras_getTarget(void);
s128 entity_getNearestTargetPoint(s32, s128);
extern M2C_UNK enemy_MonkeyUfo_ImpulseLookAtContinuation_vtable;
extern s8 D_00735110;
extern M2C_UNK *D_00735118;

typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register v4sf vz asm("vf0");
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
static inline s128 EE_vmulq_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulf(15, x, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, y, 1)), x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
/* Chooses an attack, requests a turn and cancels movement, leaving the turn direction unset when calculating the laser
 * destination. */
s32 enemy_MonkeyUfo_enterImpulse(enemy_MonkeyUfo *self) {
    s128 sp[1];
    s128 sp10;
    s128 temp_s0;
    s128 temp_s0_2;
    /* matching device: pin temp_t5 to its original register. */
    register s128 temp_t5 asm("t5");
    /* matching device: pin temp_t6 to its original register. */
    register s128 temp_t6 asm("t6");
    s128 temp_t7;
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf1_3;
    s128 temp_vf2;
    s32 temp_v0;

    if (D_00735110 == 0) {
        D_00735118 = &enemy_MonkeyUfo_ImpulseLookAtContinuation_vtable;
        D_00735110 = 1;
    }
    temp_v0 = enemy_MonkeyUfo_chooseAttack(self);
    self->unknown_6F0 = temp_v0;
    if (temp_v0 == 3) {
        temp_s0 = cameras_getTarget();
        temp_s0_2 = EE_qmfc2_ni(EE_vsub_xyzw(EE_qmtc2_ni(temp_s0), EE_qmtc2_ni(cameras_getEye())));
        *sp = EE_vadd_xyzw(EE_qmtc2_ni(cameras_getTarget()), EE_qmtc2_ni(temp_s0_2));
        self->unknown_6D0 = enemy_MonkeyUfo_getHoverPosition(self, sp);
    } else {
        temp_vf1 = EE_vsub_xyzw(EE_qmtc2_ni(entity_getNearestTargetPoint((s32)self->target, M2C_FIELD(self->model, s128 *, 0x40))), (s128) M2C_FIELD(self->model, s128 *, 0x40));
        /* matching device: keep a scalar zero in t6 for the low-word interleave. */
        register s32 zero asm("t6") = 0;
        asm("" : "+r"(zero));
        temp_t7 = EE_qmfc2_ni(temp_vf1);
        /* matching device: pextlw uses only the low half of the zero operand. */
        asm("pextlw %0,%1,%2" : "=r"(temp_t5) : "r"(zero), "r"(temp_t7));
        temp_t6 = EE_pcpyud(temp_t7, temp_t7);
        /* matching device: finish both shuffles before the vector spill. */
        asm("" : "+r"(temp_t6) : "r"(temp_t5) : "memory");
        sp10 = temp_vf1;
        /* matching device: retain the unnormalized vector store. */
        asm volatile("" : : "m"(sp10));
        temp_vf2 = EE_qmtc2_ni(EE_pcpyld(temp_t6, temp_t5));
        temp_vf1_2 = EE_vmul_xyzw(temp_vf2, temp_vf2);
        temp_vf1_3 = EE_vaddy_xyw(temp_vf1_2, temp_vf1_2);
        sp10 = EE_vmulq_xyzw(temp_vf2, EE_vaddz_xyzw(temp_vf1_3, temp_vf1_3));
    }
    /* The mode 3 branch leaves the stack vector at sp + 0x10 untouched. */
    enemy_LookAt_begin(&self->child3, &sp10, 10.0f);
    self->handler5A8 = &D_00735118;
    enemy_ActionMachine_dispatch(&self->turnSteps, 3);
    self->port450_value = 0;

    enemy_ActionMachine_dispatch(&self->link464, 1);
    return 0;
}
