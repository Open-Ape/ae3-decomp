#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 a, b; } Name;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action;

extern const State D_00707D38;
extern char D_00707E08[];
extern char D_00707E18[];
int func_003167BC(void *);
void Octaword_fromText(Name *, const char *);
void *func_0030C15C(void *, Name *, f32, f32);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_005710F0(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Name name;
        void *task;
        Octaword_fromText(&name, func_003167BC(*(void **)(actor + 0x20)) ? D_00707E08 : D_00707E18);
        task = func_0030C15C(actor, &name, 2.0f, 0.0f);
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00707D38;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
