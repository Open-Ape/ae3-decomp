#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    u8 flag;
} Action;

extern const State D_00705560;
extern const State D_00705568;
extern u8 D_00696D04;
void func_003103A8(void *, int);
void func_00318054(void *);
int func_00316174(void *, int);

int func_00560D34(Action *p, int arg)
{
    char *actor = p->actor;
    State next, copy;
    func_003103A8(actor, 1);
    if (p->flag || D_00696D04) {
        next = D_00705560;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
    } else {
        func_00318054(actor);
        copy = D_00705568;
        p->state.first = copy.first;
        next.first = copy.first;
        p->state.second = copy.second;
        next.second = copy.second;
    }
    return func_00316174(p, arg);
}
