/* Shows or hides the mover's model from its speed and from its distance to the followed actor. */
/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 length(Vec v)
{
    return __builtin_sqrtf(getX(dot3(v, v)));
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec vertical(f32 y)
{
    u128 hi = pack(0.0f, 0.0f);
    u128 lo = pack(0.0f, y);
    return (Vec)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

/* A name of up to 32 characters. */
struct Name {
    u128 lo, hi;
};

static inline s32 equal(u128 a, u128 b)
{
    s32 r;
    Words m = __builtin_mips5900_pceqw((Words)a, (Words)b);
    /* matching device: test the four lane masks at once. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(m));
    return r;
}

static inline bool same(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}

struct Model {
    s32 unk0;
    void *node;
};

/* Field names inferred from the visibility test. */
struct Mover {
    s32 unk0;
    void *group;
    u8 pad8[0x1B0 - 8];
    Vec velocity;
    u8 pad1C0[0x1EC - 0x1C0];
    f32 climb;
    u8 pad1F0[0x2E4 - 0x1F0];
    Model *model;
    u8 pad2E8[0x476 - 0x2E8];
    u8 pinned;
    u8 visible;
    u8 pad478[0x480 - 0x478];
    s32 idleFrames;
    u8 pad484[0x540 - 0x484];
    Vec head;
};

extern "C" {
Name *func_003216DC(void);
s32 func_0020BAE8(Name *);
Name *func_0020BAA0(void);
Vec func_0020BC18(void);
f32 func_0020BDBC(void);
void *func_0020BA94(void);
void *func_003216BC(void);
void func_00323938(void *, s32);
void func_0033A950(void *, s32);
}

extern "C" void func_003426A8(Mover *self)
{
    s32 changed = 0;
    s32 show = 0;
    Vec flat = setY(setY(self->velocity, self->climb), 0.0f);
    if (length(flat) < 0.0001f) {
        changed = 1;
    } else {
        bool attached = func_0020BAE8(func_003216DC()) != 0;
        bool own = same(*func_0020BAA0(), *func_003216DC());
        Vec eye = func_0020BC18();
        f32 distance = length(sub(eye, add(self->head, vertical(4.0f))));
        if (!self->pinned) {
            f32 depth = func_0020BDBC();
            if (depth > 0.0f) {
                if (attached) {
                    if (depth < 0.1f)
                        changed = 1;
                } else if (depth < 0.13f) {
                    changed = 1;
                    show = 1;
                } else if (distance >= 25.0f) {
                    changed = 1;
                    show = 1;
                }
            }
        }
        if (!self->pinned) {
            if (!self->visible && !attached && !own && func_0020BA94() == func_003216BC()) {
                if (++self->idleFrames >= 3) {
                    changed = 1;
                    show = 1;
                }
            } else {
                self->idleFrames = 0;
            }
        }
    }
    if (changed) {
        void *group = self->group;
        self->visible = show;
        func_00323938(group, show);
    }
    func_0033A950(self->model->node, self->visible != 0);
    /* matching device: keep the last call from becoming a tail jump. */
    asm("");
}
