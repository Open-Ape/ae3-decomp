#include "common.h"

u128 func_0019DB3C(u128 *, s32, f32);
void func_00276234(void *, u128 *);

typedef struct {
    u8 pad[0xC];
    s32 fC;
    u8 pad10[0x30];
    u128 q40;
} Object;

void func_0019DBC4(Object *self)
{
    u128 v = self->q40;
    u128 r = func_0019DB3C(&v, self->fC, 10.0f);
    func_00276234(self, &r);
}
