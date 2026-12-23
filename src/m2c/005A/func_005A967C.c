#include "common.h"

typedef struct {
    s32 id;
    f32 value;
    s32 count;
} Action;

s32 func_0033F41C(void *, Action *);

s32 func_005A967C(void *self)
{
    Action action;
    action.id = 0x3D;
    action.value = 24.0f;
    action.count = 8;
    return func_0033F41C(*(void **)((u8 *)self + 0x20), &action);
}
