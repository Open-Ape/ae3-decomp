// enemy_MonkeyUfo_ReturnBulletCloseAnimContinuation_run: state setup for step 3 (the third argument is the state; the first two are unused), table pointer
// initialised once behind guard D_007350A0, as enemy_MonkeyUfo_beginParalyzerDescent.
#include "common.h"

extern "C" {
extern s8 D_007350A0;
extern void *D_007351C8;
extern char enemy_MonkeyUfo_ReturnBulletAscentContinuation_vtable[];
extern f32 game_pictureTime;
int enemy_ActionMachine_dispatch(void *, int);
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

extern "C" void enemy_MonkeyUfo_ReturnBulletCloseAnimContinuation_run(void *, void *, State *self)
{
    if (!D_007350A0) {
        D_007350A0 = 1;
        D_007351C8 = enemy_MonkeyUfo_ReturnBulletAscentContinuation_vtable;
    }
    self->x = self->y = 0.25f;
    self->mode = 1;
    self->table = &D_007351C8;
    self->speed = game_pictureTime * 40.0f;
    enemy_ActionMachine_dispatch(self->data, 3);
}
