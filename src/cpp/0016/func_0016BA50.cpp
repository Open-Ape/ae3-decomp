#include "common.h"

struct Ctx_16BA50 {
    u8 pad[0x3F4];
    u8 flag;
};
struct Arg_16BA50 {
    s32 p0;
    Ctx_16BA50 *ctx;
};
struct Obj_16BA50 {
    u8 pad0[4];
    f32 f4;
    u8 pad8[0x168];
    s32 count;
    u8 limit;
    u8 index;
    u8 reload;
    u8 timer;
    u8 tick;
    u8 pad179[3];
    s32 active;
};

extern "C" void func_0016BAF0(Obj_16BA50 *, Arg_16BA50 *, bool, f32);

extern "C" void func_0016BA50(Obj_16BA50 *self, Arg_16BA50 *arg, f32 time)
{
    if (self->active == 0)
        return;
    if (self->f4 == 0.0f)
        return;
    if (self->limit == 0)
        return;
    if (self->tick) {
        self->tick = 0;
        s32 t = self->timer;
        if (t == 0) {
            self->count++;
            self->index++;
            if (self->limit < self->index)
                self->index = 0;
            t = self->reload;
        } else {
            t--;
        }
        self->timer = t;
    }
    func_0016BAF0(self, arg, arg->ctx->flag != 0, time);
}
