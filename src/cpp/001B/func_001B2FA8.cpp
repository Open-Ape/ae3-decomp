// func_001B2FA8: state setup for step 3 (the third argument is the state; the first two are unused), table pointer
// initialised once behind guard D_007350A0, as func_001B092C.
#include "common.h"

extern "C" {
extern s8 D_007350A0;
extern void *D_007351C8;
extern char D_006ACD48[];
extern f32 D_00635488;
int func_0018B5E8(void *, int);
}

struct State {
    u8 pad[0x64C];
    f32 x, y;
    int mode;
    u8 pad658[8];
    void **table;
    u8 data[0x98];
    f32 speed;
};

extern "C" void func_001B2FA8(void *, void *, State *self)
{
    if (!D_007350A0) {
        D_007350A0 = 1;
        D_007351C8 = D_006ACD48;
    }
    self->x = self->y = 0.25f;
    self->mode = 1;
    self->table = &D_007351C8;
    self->speed = D_00635488 * 40.0f;
    func_0018B5E8(self->data, 3);
}
