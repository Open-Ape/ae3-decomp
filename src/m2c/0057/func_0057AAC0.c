#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
    int pad;
    int arg;
    char pad2[0x14];
    f32 value;
    u8 flag;
} Action;

extern const State D_00708820;
extern const State D_00708828;
void func_003167E0(void *, int);
void *func_0030D124(void *, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0057AAC0(Action *p, int arg)
{
    char *actor = p->actor;
    int r;
    func_003167E0(*(void **)(actor + 0x20), 0);
    if (!p->task) {
        void *task = func_0030D124(actor, 0);
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = D_00708828;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00708820;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
