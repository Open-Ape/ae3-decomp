#include "common.h"

typedef struct {
    s32 id;
    f32 value;
    s32 count;
} Action;

s32 func_0033F41C(void *, Action *);
void func_00356708(void *, f32, f32);

s32 func_0058AA6C(void *self)
{
    Action action;
    void *body = *(void **)((u8 *)self + 0x20);
    func_00356708((u8 *)body + 0x10, 20.943947f, 0.0f);
    *(void **)((u8 *)body + 0x84C) = 0;
    action.id = 0x3D;
    action.value = 80.0f;
    action.count = 0x10;
    return func_0033F41C(body, &action);
}
