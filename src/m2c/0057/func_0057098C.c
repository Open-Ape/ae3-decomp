#include "common.h"

/* Inferred from the 40-byte copy and the fields read by the timer check. */
typedef struct { void *obj; int w[9]; } Timer;
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0x14]; void *model; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    Timer timer;
    int idx;
} Action;

extern const char *D_006B1478[];
Name Octaword_fromText(const char *);
Timer func_003138C4(void *, Name *, f32);
s32 func_00313A88(void **);
void func_002EB0E8(int);
void func_002C38D8(int);
s32 func_00316174(void **, int);

static inline int Bit(int v, int n)
{
    return (u8)((v >> n) & 1);
}

int func_0057098C(Action *p, int arg)
{
    Timer *timer;
    if ((arg & 1) || Bit(arg, 1))
        return 1;

    timer = &p->timer;
    if (!p->timer.obj) {
        Timer t;
        void *model = p->actor->model;
        Name n = Octaword_fromText(D_006B1478[p->idx]);
        t = func_003138C4(model, &n, 1.0f);
        *timer = t;
        if (!D_006B1478[p->idx + 1])
            func_002EB0E8(2);
        if (p->idx == 1) {
            func_002C38D8(2);
            return 0;
        }
waiting:
        return 0;
    }
    if (!func_00313A88(&timer->obj))
        goto waiting;

    p->idx++;
    if (!D_006B1478[p->idx])
        return 2;
    p->timer.obj = 0;
    return func_00316174(&p->vt, arg);
}
