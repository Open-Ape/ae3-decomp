#include "common.h"

typedef struct {
    s32 id;
    f32 value;
    s32 count;
} Action;

s32 func_0033F41C(void *, Action *);

void func_005AA774(void *self)
{
    Action action;
    action.id = 0x3D;
    action.value = 25.0f;
    action.count = 4;
    func_0033F41C(*(void **)((u8 *)self + 0x20), &action);
}
