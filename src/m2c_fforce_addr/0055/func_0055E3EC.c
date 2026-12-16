/* matching device: -Os -G0 -fforce-addr preserves instruction ordering and register allocation. */
#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    char pad[0x60];
    u128 pos;
    u128 dir;
    char name[0x20];
    f32 limit;
    f32 time;
} Action;

extern const State D_007052D8;
extern f32 D_00635488;
int func_00276B68(void *, void *, int, int, f32);
void func_002767F4(void *);
f32 func_002773D4(void *, int, int);
void func_00276234(void *, u128 *);
void func_00276538(void *, u128);
int func_00316174(void *, int);

int func_0055E3EC(Action *p, int arg)
{
    p->time += D_00635488;
    if (p->time < p->limit) {
        void *obj = *(void **)(p->actor + 0x14);
        if (func_00276B68(obj, p->name, 0, 0, 0.0f))
            func_002767F4(obj);
        func_002773D4(obj, 0, 0);
        {
            u128 pos = p->pos;
            func_00276234(obj, &pos);
        }
        func_00276538(obj, p->dir);
        return 0;
    } else {
        State next, copy;
        next = D_007052D8;
        /* matching device: keep this store at the field update. */
        *(volatile __typeof__(p->state.first) *)&(p->state.first) = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
}
