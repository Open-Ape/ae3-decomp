#include "common.h"

typedef struct {
    s32 id;
    f32 value;
    s32 count;
} Action;

s32 func_0033F41C(void *, Action *);

s32 func_0058D7A0(void *self)
{
    Action action;
    action.id = 0x35;
    action.value = 74.0f;
    action.count = 0xA;
    return func_0033F41C(*(void **)((u8 *)self + 0x20), &action);
}
