#include "common.h"

/* Provisional task layout. The two state copies occupy separate EE stack slots. */
struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct C_006B1678 : Obj {
    char *actor;
    int first;
    unsigned second;
    int value;
    bool flag;
    ~C_006B1678();
    C_006B1678(struct Action *p);
};
struct Action { void *vt; char *actor; State state; Obj *task; int pad; bool flag; char pad2[7]; int value; };
extern "C" const State D_007085C8;
inline C_006B1678::C_006B1678(Action *p) { first = 0; actor = p->actor; value = p->value; flag = p->flag; second = 0; }
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_005780B0(Action *p, int arg)
{
    if (!p->task) {
        C_006B1678 *task = new C_006B1678(p);
        delete p->task;
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
