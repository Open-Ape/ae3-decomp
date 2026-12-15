#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    char pad[0x50];
    int *list;
    int count;
} Table;
typedef struct {
    void *vt;
    char *actor;
    State state;
    char pad[0x10];
    Table *table;
} Action;

extern const State D_007082F8;
extern char D_00698E48[];
void func_003168C4(void *, int);
int func_0036F508(void *, int, int);
int func_00316174(void *, int);

int func_005782AC(Action *p, int arg)
{
    Table *t;
    State copy, next;
    func_003168C4(*(void **)(p->actor + 0x20), 0);
    t = p->table;
    if (t->count) {
        p->table = (Table *)t->list[func_0036F508(D_00698E48, 0, t->count)];
    } else {
        p->table = 0;
    }
    next = D_007082F8;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return func_00316174(p, arg);
}
