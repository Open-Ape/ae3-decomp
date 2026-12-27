#include "m2c_ee_packed.h"
#include "common.h"
#include "game/entity/BreakableEntity.h"

_Bool SceneCamera_isVisible();
u128 getPlayerPosition();
float Vector_dot();
extern s32 D_0064943C;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
/* matching device: keep both latency slots and issue the square root before the threshold load. */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__ volatile("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }

/* Decides whether the object is shown: seen by the camera and in an active region if the setting asks for it, always
 * within 50 units of the player. */
void BreakableEntity_updateInView(BreakableEntity *self) {
    s128 temp_s0;
    s128 temp_t7;
    s128 temp_vf1;

    f32 bits = 100.0f;

    temp_t7 = self->position;
    self->inView = SceneCamera_isVisible(D_0064943C, EE_pcpyld(EE_prot3w(EE_ppacw(bits, temp_t7)), temp_t7), &self->viewRadius);
    if (self->regionOnly != 0) {
        if (self->regionState == 0) {
            self->inView = 0;
        }
    }
    temp_s0 = self->position;
    temp_vf1 = EE_vsub_xyzw(EE_qmtc2_ni(temp_s0), EE_qmtc2_ni(getPlayerPosition()));
    f32 distance = EE_sqrtt(Vector_dot(EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(temp_vf1)));

    if (distance < 50.0f) {
        self->inView = 1;
    }
}
