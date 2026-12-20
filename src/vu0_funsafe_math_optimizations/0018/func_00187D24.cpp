/* matching device: -funsafe-math-optimizations selects the EE rsqrt.s for distance over square root. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the four control points and the callback slots. */
struct Path;
struct Source {
    virtual void reset(Path *);
    virtual s128 next(Path *);
    virtual s32 advance(Path *);
    virtual s32 begin(Path *);
    virtual s32 end(Path *);
    virtual void finish(Path *);
};

struct Path {
    s128 position;
    s128 points[4];
    s128 unk50;
    f32 t;
    f32 length;
    Source *source;
    bool last;
};

static inline f32 lengthSquared(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 x;
    /* matching device: extract the low word of the packed sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sum));
    return x;
}

extern "C" s32 func_00187C0C(Path *, f32);

extern "C" s32 func_00187D24(Path *path, f32 distance)
{
    if (distance == 0.0f)
        return 1;
    if (!path->source)
        return 0;
    f32 step = distance / path->length;
    path->source->begin(path);
    Path trial = *path;
    func_00187C0C(&trial, step);
    Vec to = (Vec)trial.position;
    Vec delta = __builtin_mips5900_vsub(15, to, (Vec)path->position, to);
    step *= distance / __builtin_sqrtf(lengthSquared(delta));
    path->source->end(path);
    return func_00187C0C(path, step);
}
