#include "common.h"
#include "name_compare.h"

/* matching device: -mvu0-use-vf1-vf31 -fforce-addr for the point and model loads. */
typedef float Vec __attribute__((vector_size(16)));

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
extern "C" Vec monkey_HoverProcess_chooseNextPoint(Action *, Vec, Vec, int, int *);
extern "C" Vec randomDirectionInSpace(void);
extern "C" int monkeyProcess_update(void *, int);

/* First step of the attack in flight: chooses up to 16 points through which the monkey will fly. */
extern "C" int monkey_HoverProcess_choosePath(Action *p, int arg)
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
    Vec nextPoint = monkey_HoverProcess_chooseNextPoint(p, __builtin_mips5900_vsub(15, pos, model->f50, pos), pos, w[0], wp);
    p->pts[3] = nextPoint;
    while (sameNameAsm3((u128)p->pts[2], (u128)nextPoint)) {
        u128 a = (u128)p->pts[2];
        Vec v = randomDirectionInSpace();
        nextPoint = monkey_HoverProcess_chooseNextPoint(p, __builtin_mips5900_vsub(15, (Vec)a, v, v), p->pts[2], w[0], wp);
        p->pts[3] = nextPoint;
    }

    p->idx = 2;
    do {
        int i = p->idx;
        p->pts[i + 2] = monkey_HoverProcess_chooseNextPoint(p, p->pts[i], p->pts[i + 1], w[i - 1], &w[i]);
        Vec *q = p->pts + p->idx;
        if (sameName((u128)q[2], (u128)q[1]))
            break;
    } while (++p->idx < 16);

    /* matching device: retain the two stack copies of the state transition. */
    State copy;
    State next = D_007065A0;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return monkeyProcess_update(p, arg);
}
