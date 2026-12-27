/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector scheduling. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0.w supplies the numerator for the reciprocal square root. */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Inferred from the position load and the guarded table assignment. */
struct Body_001B2194 {
    u8 pad[0x40];
    v4sf pos;
};

struct Handler_001B2194 {
    const void *table;
};

extern "C" {
extern const void *enemy_MonkeyUfo_LaserLookAtContinuation_vtable;
extern s8 D_007350F8;
extern Handler_001B2194 D_00735170;
int enemy_ActionMachine_dispatch(void *, int);
v4sf entity_getNearestTargetPoint(void *, v4sf);
void enemy_LookAt_begin(void *, v4sf *, f32);

/* Only the third argument is read. The first two types are placeholders. */
void enemy_MonkeyUfo_LaserMoveContinuation_run(void *, void *, u8 *p)
{
    if (!D_007350F8) {
        D_00735170.table = &enemy_MonkeyUfo_LaserLookAtContinuation_vtable;
        /* matching device: order the guard update before the table address. */
        *(volatile s8 *)&D_007350F8 = 1;
    }

    Body_001B2194 **body = (Body_001B2194 **)(p + 0x34);
    /* matching device: keep the returned point in vf2 and subtract into vf1. */
    register v4sf point asm("vf2") = entity_getNearestTargetPoint(*(void **)(p + 0x6CC), (*body)->pos);
    v4sf dir;
    v4sf pos = (*body)->pos;
    register v4sf delta asm("vf1") = __builtin_mips5900_vsub(15, point, pos, point);

    /* matching device: transfer the difference once and keep Z and W in t6 while clearing Y. */
    v4si input, xy;
    register v2di zw asm("t6");
    asm("qmfc2 %0,%1" : "=r"(input) : "j"(delta));
    asm("pextlw %0,%2,%3\n\tpcpyud %1,%3,%3"
        : "=&r"(xy), "=r"(zw) : "r"(0.0f), "r"(input));

    /* matching device: store the original difference between splitting and rejoining the lanes. */
    asm("" : "+j"(delta) : "r"(zw), "r"(xy));
    dir = delta;
    u128 packed;
    asm("pcpyld %0,%1,%2" : "=r"(packed) : "r"(zw), "r"(xy), "m"(dir));
    /* matching device: reuse vf2 for the horizontal direction and vf1 for its normalized value. */
    register v4sf flat asm("vf2") = (v4sf)packed;
    asm("" : "+j"(flat));
    dir = normalized(flat);
    enemy_LookAt_begin(p + 0x570, &dir, 10.0f);
    *(Handler_001B2194 **)(p + 0x5B8) = &D_00735170;
    enemy_ActionMachine_dispatch(p + 0x5BC, 3);
}
}
