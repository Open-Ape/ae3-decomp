#include "common.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: read VU0 constant */
register v4sf unit asm("vf0");

/* matching device: subtract the XYZ dot product from the scalar part */
static inline v4sf wPart(v4sf xyz, v4sf ab)
{
    __asm__("vsubax.xyzw ACC,%1,%1x\n\tvmsubay.xyzw ACC, vf0,%1y\n\tvmsubz.w %0, vf0,%1z"
            : "+j"(xyz) : "j"(ab));
    return xyz;
}

static inline v4sf compose(v4sf a, v4sf b)
{
    /* matching device: retain a second copy for the W broadcast */
    register v4sf spin asm("vf3") = a;
    __asm__("" : "+j"(spin));
    v4sf cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    v4sf products = a;
    /* matching device: evaluate the four lane products while the VU accumulator holds the weighted sum */
    __asm__("vmulaw.xyzw ACC,%2,%3w\n\tvmaddaw.xyzw ACC,%3,%2w\n\t"
            "vmul.xyzw %1,%1,%2\n\tvmaddw.xyzw %0,%0, vf0w"
            : "+j"(cross), "+j"(products) : "j"(b), "j"(spin));
    return wPart(cross, products);
}

/* matching device: reduce four squares into the W lane using the VU accumulator */
static inline v4sf normalizeAndStore(v4sf a, v4sf *dst)
{
    v4sf sq = __builtin_mips5900_vmul(15, a, a, a);
    /* matching device: store the intermediate rotation after squaring, before the reduction. */
    __asm__("sqc2 %1,%0" : "=m"(*dst), "+j"(a), "+j"(sq));

    __asm__("vmulax.xyzw ACC, vf0,%0x\n\tvmadday.xyzw ACC, vf0,%0y\n\t"
            "vmaddaz.xyzw ACC, vf0,%0z\n\tvmaddw.xyzw %0, vf0,%0w" : "+j"(sq));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 8));
    return __builtin_mips5900_vmulf(15, a, inv, a);
}

typedef struct {
    v4sf rotation, position;
    u8 pad[0x90];
    v4sf velocity, other, spin;
} Body;

/* matching device: pack 1.0 into the last lane */
static inline v4sf setUnitW(v4sf v)
{
    s128 p;
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(1.0f), "r"(v));
    return (v4sf)m2c_ee_pcpyld(m2c_ee_prot3w(p), (s128)v);
}

/* Moves and turns the body by its speed and spin for a time step in seconds; last physics step of each vehicle update. */
void RigidBody_move(Body *p, f32 dt)
{
    v4sf spin = __builtin_mips5900_vmulf(15, p->spin, dt, p->spin);
    v4sf step = __builtin_mips5900_vmulf(15, p->velocity, dt, p->velocity);
    v4sf base = p->rotation;
    p->position = __builtin_mips5900_vadd(15, p->position, step, step);
    v4sf inc = setUnitW(__builtin_mips5900_vmulf(15, spin, 0.5f, spin));
    v4sf result = compose(inc, base);
    p->rotation = normalizeAndStore(result, &p->rotation);
}
