#include "common.h"

static inline int EQ128(u128 a, u128 b)
{
    int r;
    /* matching device: select the EE pceqw instruction sequence. */
    __asm__("pceqw %0, %1, %2\n\t"
            "ppach %0, $0, %0\n\t"
            "nor %0, $0, %0\n\t"
            "sltiu %0, %0, 1"
            : "=r"(r)
            : "r"(a), "r"(b));
    return r;
}

/* Inferred from the task pointer, packed keys and state offsets. */
typedef struct Task Task;
struct Task { void (**vt)(Task *); };
typedef struct {
    void *vt;
    s32 owner;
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
} Action;
void *func_0030C520(s32, s128, u8);
s32 func_003161B8(void *, s32, u8, u8);

s32 func_0057C48C(Action *p, s32 arg)
{
    s32 owner = p->owner;

    if (!p->task) {
        Task *next = func_0030C520(owner, p->target, p->flag);
        Task *prev = p->task;
        if (prev)
            prev->vt[1](prev);
        p->task = next;
    }
    s32 result;
    if (!func_003161B8(&p->task, arg, 0, 0)) {
        result = 0;
        goto out;
    }
    s32 ok = 0;
    if (!p->active || EQ128(p->target, p->key))
        ok = 1;
    if ((u8)ok)
        return p->next;
    return 1;
out:
    return result;
}
