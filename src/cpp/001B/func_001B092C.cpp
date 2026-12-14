#include "common.h"

extern "C" {
extern s8 D_00735090;
extern void *D_00735098;
extern char D_006AC958[];
extern f32 D_00635488;
int func_0018B5E8(void *, int);
}

struct State {
    u8 pad[0x63C];
    f32 x, y;
    int mode;
    u8 pad648[8];
    void **table;
    u8 data[0x98];
    f32 speed;
    u8 pad6F0[0x13];
    bool active;
};

extern "C" void func_001B092C(State *self)
{
    if (!D_00735090) {
        D_00735090 = 1;
        D_00735098 = D_006AC958;
    }
    self->x = self->y = 0.25f;
    self->active = 1;
    self->mode = 1;
    self->table = &D_00735098;
    func_0018B5E8(self->data, 3);
    self->speed = D_00635488 * -40.0f;
}
