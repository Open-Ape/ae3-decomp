#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void LineHit_constructAnyRadius(void *, s128, s128, s32, s32, s32, f32);
f32 Vector_dot(s128, s128);
void MGSMonicaCamera_sweep(void *);
void MGSMonicaCamera_sweepFast(void *);
void MGSMonicaCamera_followPlayer(void *);

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
/* matching device: EE square root latency */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }

/* Measures in each frame how far a security camera can see, and lets it follow the player in an alert, turn fast or
 * turn normally. */
void MGSMonicaCamera_update(void *arg0, s32 arg1) {
    u8 hit[0x30] __attribute__((aligned(16)));
    s128 start;
    s128 delta;
    s32 flags;

    start = M2C_FIELD(arg0, s128 *, 0xA0);
    LineHit_constructAnyRadius(hit, EE_qmfc2_ni(start),
        EE_qmfc2_ni(EE_vadd_xyzw(start, (s128)__builtin_mips5900_vmulf(
            15, M2C_FIELD(arg0, v4sf *, 0x90), 100.0f, M2C_FIELD(arg0, v4sf *, 0x90)))),
        0, 0, 0, 0.1f);
    /* matching device: separate the two operations for scheduling. */
    __asm__ volatile("");
    if (M2C_FIELD(hit, u8 *, 0x2C) != 0) {
        delta = EE_vsub_xyzw((s128) M2C_FIELD(arg0, s128 *, 0xA0),
            EE_qmtc2_ni(EE_pcpyld(EE_prot3w(EE_ppacw(0x3F800000, M2C_FIELD(hit, s128 *, 0))), M2C_FIELD(hit, s128 *, 0))));
        M2C_FIELD(arg0, f32 *, 0xDC) = EE_sqrtt(Vector_dot(EE_qmfc2_ni(delta), EE_qmfc2_ni(delta)));
    }
    flags = M2C_FIELD(arg0, s32 *, 0xE8);
    if (!(flags & 0x8000)) {
        if ((_Bool)(flags & 1) || arg1 == 2) {
            MGSMonicaCamera_followPlayer(arg0);
        } else if (arg1 == 3) {
            MGSMonicaCamera_sweepFast(arg0);
        } else {
            MGSMonicaCamera_sweep(arg0);
        }
    }
}
