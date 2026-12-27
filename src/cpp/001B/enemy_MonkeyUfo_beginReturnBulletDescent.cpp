#include "common.h"

extern "C" {
extern s8 D_007350C0;
extern void *D_007350C8;
extern char enemy_MonkeyUfo_ReturnBulletDescentContinuation_vtable[];
extern f32 game_pictureTime;
int enemy_ActionMachine_dispatch(void *, int);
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

/* Sets the hit reaction guard and starts a quarter-second descent at 40 units per second before the return bullet
 * animation. */
extern "C" void enemy_MonkeyUfo_beginReturnBulletDescent(State *self)
{
    if (!D_007350C0) {
        D_007350C0 = 1;
        D_007350C8 = enemy_MonkeyUfo_ReturnBulletDescentContinuation_vtable;
    }
    self->x = self->y = 0.25f;
    self->active = 1;
    self->mode = 1;
    self->table = &D_007350C8;
    enemy_ActionMachine_dispatch(self->data, 3);
    self->speed = game_pictureTime * -40.0f;
}
