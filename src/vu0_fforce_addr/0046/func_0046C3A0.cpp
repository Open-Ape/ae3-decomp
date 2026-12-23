// Applies the per-channel weights to every item of the object: an item whose channel weight is 0 is switched on or
// off, then both of its vectors are scaled by the weight (w kept) and passed on.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector scale; -fforce-addr keeps the item address. */
typedef float Vec __attribute__((vector_size(16)));

struct Vec4;
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f) const;
    void operator=(const ElemRef &o) const { *this = (f32)o; }
};
struct Vec4 {
    s128 q;
    ElemRef operator[](s32 i) const { return ElemRef((Vec4 *)this, i); }
};

struct Name { s128 lo, hi; };
struct Item {
    s32 channel;
    u8 pad4[4];
    s32 id;
    u8 padC[4];
    Vec4 a, b;
};
/* The item count is inferred from the offset of the weights. */
struct Object {
    u8 pad[0x130];
    Item items[16];
    f32 weights[2];
    f32 count;
};

extern "C" {
extern const char D_006BD448[];
f32 func_0044BD5C(s128, s32);
s128 func_0044BD80(s128, s32, f32);
Name Octaword_fromText(const char *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
void func_0027D0D4(void *, s32, bool);
void func_0027CFBC(void *, s32, s128);
void func_0027D014(void *, s32, s128);
void func_0046C3A0(Object *self);
}

inline ElemRef::operator f32() const
{
    /* matching device: read the quadword as a vector, so it shares the load of the scale below. */
    return func_0044BD5C((s128)*(const Vec *)&p->q, i);
}
inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

static inline void scale(Vec4 &out, const Vec4 &in, f32 weight)
{
    out.q = (s128)__builtin_mips5900_vmulf(15, (Vec)in.q, weight, (Vec)in.q);
    out[3] = in[3];
}

void func_0046C3A0(Object *self)
{
    void *set = func_0028197C(func_00281870(), Octaword_fromText(D_006BD448));
    Vec4 v;
    for (s32 i = 0; (f32)i < self->count; ++i) {
        const Item &item = self->items[i];
        if (self->weights[item.channel] == 0.0f)
            func_0027D0D4(set, item.id, true);
        else
            func_0027D0D4(set, item.id, false);
        scale(v, item.a, self->weights[item.channel]);
        func_0027CFBC(set, item.id, v.q);
        scale(v, item.b, self->weights[item.channel]);
        func_0027D014(set, item.id, v.q);
    }
}
