#include "common.h"

typedef struct {
    void *vt;
    void *actor;
    u8 pad8[0x40];
    f32 f48;
} T;

void monkeyBody_findTriangle(void *, int);
void monkey_FlyingMoveProcess_choosePoint(T *);
s32 monkey_FlyingMoveProcess_glide(T *);

static inline int Bit(int v, int n)
{
    return (u8)((v >> n) & 1);
}

/* Chooses a point in the first frame and then glides there; stops at once if it is told to. */
s32 monkey_FlyingMoveProcess_update(T *p, int arg)
{
    s32 state;

    if (Bit(arg, 1)) {
        monkeyBody_findTriangle(p->actor, 0);
        state = 1;
    } else {
        if (p->f48 == 0.0f)
            monkey_FlyingMoveProcess_choosePoint(p);
        state = monkey_FlyingMoveProcess_glide(p);
    }
    return state;
}
