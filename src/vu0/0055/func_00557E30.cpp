#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU normalization and dot products. */
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the curve evaluators and motion callbacks. */
struct Curve {
    Vec basis[8];
    s128 point, tangent;
    void *coeff;
    f32 t;
    s32 flags, closed;
};
struct Body {
    u8 pad00[0x50];
    Vec direction;
};
struct Owner {
    u8 pad00[0x14];
    Body *body;
    u8 pad18[4];
    void *events;
    u8 pad20[0x50];
    f32 dt;
};
struct Action {
    u8 pad00[4];
    Owner *owner;
    u8 testDirection, mode;
    u8 pad0A[6];
    Curve curve;
    u8 started;
};

extern "C" {
s32 func_0036F954(Curve *, f32);
f32 func_0036FB18(Curve *, f32);
s128 func_0036F83C(Curve *);
s128 func_0036F8C8(Curve *);
void func_0036FC28(Curve *);
const void *func_00317B9C(Owner *, u8);
s32 func_00276B68(Body *, const void *, s32, s32, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, s32, s32);
f32 func_00317B34(Owner *, u8);
void *func_0030C0A0(Owner *, s128);
void func_00276538(Body *, s128);
void func_00314C44(void *, void *, s32);
extern bool D_006354E7, D_006354E0;
}

static inline bool debugShown()
{
    return D_006354E7 && !D_006354E0;
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    /* matching device: vf0.w supplies one for the reciprocal square root. */
    register Vec unit asm("vf0");
    /* matching device: accumulate the length in vf2 while vf1 holds the tangent. */
    register Vec d asm("vf2") = dot3(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline f32 low(Vec v)
{
    f32 x;
    /* matching device: extract the low lane without conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

extern "C" s32 func_00557E30(Action *p, s32 flags)
{
    Owner *owner = p->owner;
    Body *body = owner->body;
    if ((flags & 1) == 1 || bool((flags >> 1) & 1))
        return 1;

    if (!p->started) {
        if (func_0036F954(&p->curve, 2.0f))
            return 2;
        f32 zero = 0.0f;
        /* matching device: share the floating-point zero across the name lookup. */
        asm("" : "+f"(zero));
        p->curve.t = zero;
        p->curve.flags = 0;
        if (func_00276B68(body, func_00317B9C(owner, p->mode), 0, 0, zero))
            func_002767F4(body);
        func_002773D4(body, 0, 0);
        p->started = 1;
    }

    f32 speed = func_00317B34(owner, p->mode);
    Curve *c = &p->curve;
    f32 remaining = func_0036FB18(c, speed * owner->dt);
    s128 tangent = (p->curve.flags & 2) ? p->curve.tangent : func_0036F8C8(c);
    /* matching device: preserve the normalized direction in s3 across the position update. */
    register Vec direction asm("s3") = normalized((Vec)tangent);
    if (p->testDirection && low(dot3(body->direction, direction)) < 0.95f)
        return 1;
    s32 cached = p->curve.flags & 1;
    /* matching device: preserve the byte conversion of the cache flag. */
    asm("" : "+r"(cached));
    s128 point = (u8)cached ? p->curve.point : func_0036F83C(c);
    void *effect = func_0030C0A0(owner, point);
    func_00276538(body, (s128)direction);
    if (debugShown())
        func_0036FC28(c);
    s32 complete = 1;
    if (!(p->curve.t >= 1.0f))
        complete = 0;
    if ((u8)complete) {
        owner->dt = remaining / speed;
        return 2;
    }
    void *events = owner->events;
    func_00314C44(events, effect, p->mode);
    return 0;
}
