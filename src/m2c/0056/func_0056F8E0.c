#include "common.h"

typedef struct { int first, second; } State;
typedef struct Obj Obj;
typedef struct {
    void *f0;
    void (*f4)(Obj *, char *, char *);
    Obj *(*f8)(Obj *, u128);
} ObjVt;
struct Obj { ObjVt *vt; };
typedef struct {
    void *vt;
    char *actor;
    char pad[0xC];
    int f14;
    char pad2[0x18];
    State state;
} Action;

extern const State D_00707CE8;
extern u128 D_00707D00;
Obj *func_00312ADC(u128, int);
int func_00316174(void *, int);

int func_0056F8E0(Action *p, int arg)
{
    char *actor = p->actor;
    Obj *o = func_00312ADC(*(u128 *)(*(char **)(actor + 0x14) + 0x40), p->f14);
    if (o) {
        Obj *r = o->vt->f8(o, D_00707D00);
        r->vt->f4(r, *(char **)(actor + 4) + 0x10, *(char **)(actor + 8) + 0x20);
        return 2;
    } else {
        State copy, next;
        next = D_00707CE8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
}
