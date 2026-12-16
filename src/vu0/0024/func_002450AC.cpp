/* matching device: enable VU0 registers for the normal calculation. */
#include "common.h"

/* Query fields are inferred from the neighboring swept query and the virtual call. */
struct Query {
    u128 start;
    u128 end;
    f32 radius;
    void *ignore;
    u8 include, exclude;
};

/* Earlier virtual slots are placeholders. The query call selects the slot by offset. */
struct Item {
    virtual bool prior0(void *) = 0;
    virtual bool prior1(void *) = 0;
    virtual bool prior2(void *) = 0;
    virtual int prior3(Query *) = 0;
    virtual int prior4(Query *) = 0;
    virtual void test(Query *, f32 *, u128 *, u128 *, void *, void *, void *) = 0;
    void *owner;

    bool visible(void *other) const
    {
        return !other || other != owner;
    }
};

struct Hits { Item *items[128]; };

/* matching device: taking the lane address preserves the temporary stack slots. */
struct Ref { u128 *p; int i; };

extern "C" u128 func_0044BD80(u128, int, float);
extern "C" s32 func_00239ACC(void *, u128, u128, Item **, int, f32);
extern "C" u8 D_006490D0;

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant w component for the reciprocal square root. */
register Vec unit asm("vf0");

static inline Vec SumXYZ(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec Normalize(Vec v, Vec lengthSquared)
{
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, lengthSquared, 1));
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

extern "C" s32 func_002450AC(u8 *self, u128 start, u128 end, f32 radius, u128 *point, u128 *normal,
                           void *arg5, void *arg6, void *arg7, u8 exclude, void *ignore, u8 mode)
{
    Hits hits;
    int n = func_00239ACC(self + 12, start, end, hits.items, 128, radius);
    f32 fraction = 2.0f;
    Ref a = { &start, 3 };
    start = func_0044BD80(start, 3, 1.0f);
    Ref b = { &end, 3 };
    end = func_0044BD80(end, 3, 1.0f);
    Query q;
    q.start = start;
    q.end = end;
    q.radius = radius;
    q.ignore = ignore;
    q.include = 0;
    q.exclude = exclude;
    D_006490D0 = mode;

    for (int i = 0; i < n; ++i) {
        Item *item = hits.items[i];
        if (item->visible(q.ignore))
            item->test(&q, &fraction, point, normal, arg5, arg6, arg7);
    }
    if (fraction <= 1.0f) {
        Ref c = { point, 3 };
        *point = func_0044BD80(*point, 3, fraction);
        Vec v = (Vec)*normal;
        Vec lengthSquared = SumXYZ(__builtin_mips5900_vmul(15, v, v, v));
        Vec direction = Normalize(v, lengthSquared);
        *normal = (u128)direction;
        Ref d = { normal, 3 };
        *normal = func_0044BD80(*normal, 3, 0.0f);
        return 1;
    }
    return 0;
}
