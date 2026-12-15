#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Action {
    void *vt;
    char *actor;
    State state;
    Obj *task;
    int pad14;
    int mode;
    int pad1C;
    int a20;
    int a24;
    char pad28[0x48];
    u8 sub[4];
    bool flag;
};
extern "C" const State D_007081C0;
extern "C" Obj *func_0030CACC(void *, int, int, int, int);
extern "C" bool func_00314B14(void *);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0057451C(Action *p, int arg)
{
    if (!p->task) {
        Obj *n = func_0030CACC(p->actor, 0, p->a20, p->a24, 0);
        delete p->task;
        p->task = n;
    }
    if (p->mode == 1)
        p->flag = func_00314B14(p->sub);
    int r = func_003161B8(&p->task, arg, 0, p->flag);
    if (p->flag) {
        if (!r) {
            delete p->task;
            p->task = 0;
        }
        State copy, next;
        next = D_007081C0;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
