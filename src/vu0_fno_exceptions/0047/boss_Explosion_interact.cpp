#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the vector operations; -fno-exceptions because the results have a
   destructor and retail has no unwind path. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Target;
struct Params;
struct VTable {
    u8 pad[0x18];
    s32 (*notify)(Target *, void *, s32, const Params &);
};
struct Target { VTable *vt; u8 pad[0x2C]; s128 position; };
struct Hit { Target *target; s32 id; };
struct Results;

extern "C" {
void func_0044BE94(Results *);
void func_0028552C(Results *, s128, f32, void *, u8);
s32 isPlayer(Target *);
f32 func_004748AC(s128, s128);
void *_Znwj(u32);
void boss_Drag_construct(void *, Target *, s32, f32);
extern const s128 D_006C0F80;
}

/* The query fills the hit list; the destructor frees it. */
struct Results {
    Hit *items;
    s32 count;
    u8 valid;
    Results(s128 center, void *owner, u8 flags, f32 radius) { func_0028552C(this, center, radius, owner, flags); }
    ~Results() { func_0044BE94(this); }
};

/* One word of a vector, picked by index. */
struct Lane {
    const s128 *const vector;
    const s32 index;
    Lane(const s128 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        s128 t;
        /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the padding
           the lane helper carries before the shift amount is set. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*vector));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pair the scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* Replaces the Y word and keeps the others. */
static inline s128 withY(s128 v, f32 y)
{
    Pair low;
    /* matching device: interleave X and the new Y. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), low);
}

static inline s128 normalized(s128 q)
{
    /* matching device: vf0.w supplies one for the reciprocal square root. */
    register Vec unit asm("vf0");
    Vec d = (Vec)q;
    Vec v = (Vec)q;
    /* matching device: keep the squared length and the result in their own vector registers. */
    asm("" : "+j"(d), "+j"(v));
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return (s128)v;
}

/* Parameters of the hit callback; D_006C0F80 is the 16-byte hit name "bash". */
struct Params {
    s128 direction, position;
    f32 amount;
    s128 name;
    s64 serial;
    Params(s128 d, s128 p, f32 a, s128 n, s64 s) : direction(d), position(p), amount(a), name(n), serial(s) {}
};

struct Effect {
    u8 pad[0x70];
    s128 velocity;
    u8 gap80[0x10];
};

/* Inferred from the query, the lane read and the callback parameters. */
struct boss_Explosion {
    u8 pad[0xF0];
    s128 position, direction, size;
    u8 gap[0x120];
    s64 serial;
};

extern "C" void boss_Explosion_interact(boss_Explosion *p)
{
    Results hits(p->position, p, 4, Lane(&p->size, 0) * 5.0f);
    for (s32 i = 0; i < hits.count; ++i) {
        Target *target = hits.items[i].target;
        if (isPlayer(target)) {
            f32 distance = __builtin_sqrtf(func_004748AC(target->position, target->position));
            s128 direction = normalized(withY(target->position, 0.0f));
            s32 id = hits.items[i].id;
            Params params(direction, 0, 20.0f, D_006C0F80, p->serial);
            s32 result = target->vt->notify(target, p, id, params) ^ 1;
            /* matching device: keep the exclusive-or test separate from the branch. */
            asm("" : "+r"(result));
            if (!result && distance < 100.0f) {
                Effect *effect = (Effect *)_Znwj(sizeof(Effect));
                boss_Drag_construct(effect, target, 0, 0.5f);
                Vec v = __builtin_mips5900_vadd(15, (Vec)direction, (Vec)pack(0, 0, 0, 0), (Vec)direction);
                effect->velocity = (s128)__builtin_mips5900_vmulf(15, v, 120.0f - distance, v);
            }
        }
    }
}
