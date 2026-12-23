#include "common.h"

void func_0020AD90(void *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
void func_0026CF50(f32);

typedef struct {
    u8 pad[0x34];
    s32 f34;
} Object;

void func_004EF6B8(Object *self)
{
    s32 handle[4];
    self->f34 = 0;
    func_0020AD90(handle, 1, 5, 0, 0);
    entities_setRunningKinds(handle[0]);
    func_0026CF50(0.2f);
}
