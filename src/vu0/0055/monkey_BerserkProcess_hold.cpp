#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector interpolation. */
typedef float Vec __attribute__((vector_size(16)));
/* Layouts inferred from the position, owner and timing offsets. */
struct Model {
    u8 pad[0x40];
    Vec pos;
};
struct Owner {
    u8 pad[0x14];
    Model *model;
    u8 pad18[0x39];
    bool done;
};

extern "C" {
extern f32 game_pictureTime;
void Puppet_setPosition(Model *, Vec *);
}

/* matching device: inline the two VU products to share the interpolation weight. */
static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

typedef int Words __attribute__((vector_size(16)));
struct Action {
    void *vt;
    Owner *owner;
    u8 pad08[0x1C];
    f32 begin, end;
    u8 pad2C[0x14];
    f32 elapsed, total;
    /* matching device: read the endpoint as a saved quadword after the VU load. */
    volatile u128 target;
    Vec start;
};
extern "C" {
f32 fastSin(f32);
Vec Vector_withHeight(Vec, f32);
struct Result { Vec point; void *object; };
Words MonkeyGround_findSmoothly(Result *, Words);

/* Last step of a berserk attack that caught the player: plays on the attack motion while he is held, and moves the
 * monkey in the part marked for it. */
s32 monkey_BerserkProcess_hold(Action *p)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    p->elapsed += game_pictureTime;
    if (p->elapsed < p->begin)
        return 0;
    if (p->elapsed < p->end) {
        /* matching device: materialize the start before the scalar division. */
        Vec start;
        asm("lqc2 %0,%1" : "=j"(start) : "m"(p->start));
        u128 target = p->target;
        f32 t = fastSin((p->elapsed - p->begin) / (p->end - p->begin) * 1.5707964f);
        Vec v = blend(start, (Vec)target, t);
        f32 y;
        /* matching device: select the Y coordinate through the low word. */
        asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)model->pos)));
        Result result;
        Vec point = (Vec)MonkeyGround_findSmoothly(&result, (Words)Vector_withHeight(v, y));
        Puppet_setPosition(model, &point);
        return 0;
    }
    if (p->elapsed < p->total)
        return 0;
    owner->done = true;
    return 2;
}
}
