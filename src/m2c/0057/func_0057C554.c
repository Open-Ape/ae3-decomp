#include "common.h"
#include "mmi.h"

typedef struct Task Task;
struct Task { void (**vt)(Task *); };
typedef struct {
    void *vt;
    void *owner;
    u8 pad[8];
    Task *task;
    s32 next;
    u8 pad18[5];
    u8 flag;
    u8 pad1E[2];
    s128 key;
    u8 active;
    u8 pad31[15];
    s128 target;
    s32 mode;
} Action;
void *func_0030C360(void *, s128, s32, u8);
s32 func_003161B8(void *, s32, u8, u8);

s32 func_0057C554(Action *p, s32 arg)
{
    void *owner = p->owner;
    if (!p->task) {
        Task *next = func_0030C360(owner, p->target, p->mode, p->flag);
        Task *prev = p->task;
        if (prev)
            prev->vt[1](prev);
        p->task = next;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        s32 ok = 0;
        /* matching device: compare the entire 128-bit task key with the EE helper. */
        if (!p->active || EQ128(p->target, p->key))
            ok = 1;
        if ((u8)ok)
            return p->next;
        return 1;
    }
    return 0;
}
