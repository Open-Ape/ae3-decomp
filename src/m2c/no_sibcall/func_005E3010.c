#include "common.h"

void func_00378640(void *);
void func_00285EEC(u128, s32, f32, f32);

typedef struct {
    u8 pad[0x30];
    u128 pos;
    u8 pad40[0xD0];
    void *f110;
} Object;

void func_005E3010(Object *self)
{
    func_00378640(self->f110);
    func_00285EEC(self->pos, 0, 20.0f, 500.0f);
}
