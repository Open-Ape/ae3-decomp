#include "common.h"

extern const void *D_006AD468;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AD468) {}
};

struct Sub {
    u8 pad[0xA2];
    bool flag;
    u8 padA3;
    s32 count;
};

struct Self {
    u8 pad[0x38];
    Sub *sub;
    u8 pad3C[0x634 - 0x3C];
    f32 a;
    f32 b;
    s32 mode;
    u8 pad640[0x648 - 0x640];
    Handler *handler;
    u8 steps[1];
};

extern "C" int func_0018B5E8(void *, int);

extern "C" void func_001BAB08(void *, void *, Self *self)
{
    static Handler handler;
    f32 k;
    self->sub->count = 0;
    self->sub->flag = 0;
    k = 0.2f;
    self->b = k;
    self->a = k;
    self->mode = 5;
    func_0018B5E8(self->steps, 3);
    func_0018B5E8(self->steps, 1);
    self->handler = &handler;
    func_0018B5E8(self->steps, 3);
}
