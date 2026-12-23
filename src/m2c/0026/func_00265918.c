#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 *arr;
} Mgr_00265918;

extern Mgr_00265918 *D_006496D8;

void *func_00263154(void *, s32);

/* matching device: an inlined accessor that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline void *item(s32 owner, s32 index)
{
    void *found = func_00263154(owner, index);
    return found;
}

void *func_00265918(s32 i, s32 arg1)
{
    s32 *arr = D_006496D8->arr;
    void *found;
    arr += i;
    found = item(*arr, arg1);
    return found;
}
