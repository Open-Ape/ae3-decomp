#include "common.h"

typedef struct {
    s32 id;
    f32 value;
    s32 count;
} Action;

s32 func_0033F41C(void *, Action *);

s32 func_005A8108(void *self)
{
    Action action;
    Action *out = &action;
    void *owner = *(void **)((u8 *)self + 0x20);

    s32 id = *((u8 *)self + 0x34) == 0 ? 0x35 : 0x75;
    action.id = id;
    action.value = 36.0f;
    action.count = 6;
    return func_0033F41C(owner, out);
}
