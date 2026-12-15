#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
} Action;

extern const State D_007067F8;
void func_00310614(void *);
void func_00310650(void *);
void func_003103A8(void *, int);
void func_003167E0(void *, int);
void func_003167A4(void *);
int func_00316174(void *, int);

int func_00565858(Action *p, int arg)
{
    char *actor = p->actor;
    void *sub = *(void **)(actor + 0x20);
    State copy, next;
    func_00310614(actor);
    func_00310650(actor);
    func_003103A8(actor, 0);
    func_003167E0(sub, 0);
    func_003167A4(sub);
    next = D_007067F8;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return func_00316174(p, arg);
}
