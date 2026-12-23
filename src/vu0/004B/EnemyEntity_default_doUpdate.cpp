#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector distance. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: pack the four word comparisons into one doubleword. */
static inline u64 packedEqual(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
    u128 full = (u128)packed;
    return full;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    s32 same;
    /* matching device: all four words match when the inverted mask is zero. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(packedEqual(a, b)));
    return same;
}

struct Name { u128 lo, hi; };

struct Model {
    u8 pad[0x40];
    Vec position;
    u8 gap[0x84];
    s32 state;
};
struct Target {
    u8 pad[0x30];
    Vec position;
};
struct Part { void (**vt)(Part *, s32); };
struct Handler { s32 (**vt)(Handler *, Handler **); };
struct Motion {
    u8 pad[0x50];
    f32 rate;
    u8 gap[2];
    bool active;
};

struct EnemyEntity_default {
    u8 pad[0x10];
    Name name;
    u8 gap30[0x38];
    Part part;
    u8 gap6C[0x78];
    Model *model;
    u8 gapE8[0x48];
    bool enabled;
    u8 gap131[0x13];
    Handler *handler;
    u8 gap148[0x30];
    f32 timer;
    u8 gap17C[12];
    f32 delay;
    u8 gap18C[0x1BC];
    Motion first, second;
    u8 gap3F8[0x394];
    f32 rate;
    u8 gap790[0x370];
    bool reset;
};

extern "C" {
extern const Name D_006CFA80;
extern f32 D_00635488;
/* matching device: the result is used as a pointer; the definition returns a word. */
Target *getPlayer();
/* matching device: a word result keeps the test unmasked; the definition returns a byte. */
s32 func_00275ED4(Model *, s32);
void func_0017D074(Motion *);
}

/* Copies the wanted name and compares it with the actor's. */
static inline bool hasName(const EnemyEntity_default *p, const Name &wanted, Name &copy)
{
    bool same = false;
    u128 lo = wanted.lo, hi = wanted.hi;
    copy.lo = lo;
    s32 first;
    /* matching device: the memory input keeps the upper store behind this test, in the branch delay slot. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(first) : "r"(packedEqual(p->name.lo, lo)), "m"(copy.hi));
    copy.hi = hi;
    if (first)
        same = equalHalf(p->name.hi, hi);
    return same;
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 square;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(d));
    return __builtin_sqrtf(square);
}

extern "C" void EnemyEntity_default_doUpdate(EnemyEntity_default *p)
{
    Name name;
    if (hasName(p, D_006CFA80, name)) {
        Vec target = getPlayer()->position;
        Vec delta = __builtin_mips5900_vsub(15, target, p->model->position, target);
        if (length(delta) > 300.0f && !func_00275ED4(p->model, 1)) {
            p->delay -= D_00635488;
            if (p->delay < 0.0f)
                p->part.vt[8](&p->part, 1);
        } else {
            p->delay = 3.0f;
        }
    }
    if (p->timer <= 0.0f || p->model->state) {
        Motion *motion = &p->second;
        if (p->second.active) {
            p->second.rate = p->rate;
            func_0017D074(motion);
        }
        motion = &p->first;
        if (p->first.active)
            func_0017D074(motion);
        p->handler->vt[72](p->handler, &p->handler);
    } else if (p->enabled) {
        p->handler->vt[72](p->handler, &p->handler);
    }
    p->reset = false;
}
