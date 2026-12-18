#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 -fforce-addr for the point and model loads. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: reduce all four comparison lanes to a single equality flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

/* Layout inferred from the point stride, index bound and state stores. */
struct State { int first, second; };
struct Model { u8 pad[0x40]; Vec pos; Vec f50; };
struct Actor { u8 pad[0x14]; Model *model; u8 pad18[0x18]; int f30; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[0x40];
    Vec pts[18];
    int idx;
};
extern "C" const State D_007065A0;
extern "C" Vec func_00565288(Action *, Vec, Vec, int, int *);
extern "C" Vec func_00359D08(void);
extern "C" int func_00316174(void *, int);

extern "C" int func_00564000(Action *p, int arg)
{
    int w[16];
    int *wp = &w[1];
    Actor *actor = p->actor;
    Model *model = actor->model;
    /* matching device: pass the initial value in a3 and save it for the next point. */
    register int value asm("a3") = actor->f30;
    /* matching device: keep the model position in vf2 through the first subtraction. */
    register Vec pos asm("vf2") = model->pos;
    w[0] = value;
    p->pts[2] = pos;
    /* matching device: store the position before copying it to the argument register. */
    asm("" : "+j"(pos) : "m"(p->pts[2]));
    Vec nextPoint = func_00565288(p, __builtin_mips5900_vsub(15, pos, model->f50, pos), pos, w[0], wp);
    p->pts[3] = nextPoint;
    while (Eq128((v4si)p->pts[2], (v4si)nextPoint)) {
        u128 a = (u128)p->pts[2];
        Vec v = func_00359D08();
        nextPoint = func_00565288(p, __builtin_mips5900_vsub(15, (Vec)a, v, v), p->pts[2], w[0], wp);
        p->pts[3] = nextPoint;
    }

    p->idx = 2;
    do {
        int i = p->idx;
        p->pts[i + 2] = func_00565288(p, p->pts[i], p->pts[i + 1], w[i - 1], &w[i]);
        Vec *q = p->pts + p->idx;
        if (Eq128((v4si)q[2], (v4si)q[1]))
            break;
    } while (++p->idx < 16);

    /* matching device: retain the two stack copies of the state transition. */
    State copy;
    State next = D_007065A0;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return func_00316174(p, arg);
}
