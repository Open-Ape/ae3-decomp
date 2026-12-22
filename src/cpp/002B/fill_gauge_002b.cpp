#include "common.h"

/* Layout inferred from the four animated parts and the fill level. */
struct FillGauge {
    u8 pad0[20];
    s8 current;
    f32 scale[4], speed[4];
    u8 pad38[72];
    f32 shown, target, step;
    bool moving;
    f32 phase, wobble;
    u8 pad98[136];
    f32 power;
    s32 frames;
    f32 wave[4], ripple[4];
    s32 state;
    u8 pad14C[176];
    s32 mode;
};
struct Player { u8 pad0[12]; s32 mode; u8 pad10[108]; s32 current; };
struct Status { u8 pad[2]; bool enabled; };

extern "C" {
extern Player D_00649910;
void func_002B69B0(FillGauge *);
void func_002B69F8(FillGauge *);
void func_002B6AF8(FillGauge *);
void func_002B6CC4(FillGauge *);
f32 func_0038FE84();
Status *func_0029157C();
f32 sinf(f32) throw();
}

extern "C" void func_002B6D68(FillGauge *self)
{
    Player *player = &D_00649910;
    if (self->current != player->current)
        func_002B69B0(self);
    s32 current = player->current;
    self->current = current;
    switch (self->state) {
    case 1:
        func_002B69F8(self);
        break;
    case 2:
        func_002B6AF8(self);
        break;
    case 3:
        func_002B6CC4(self);
        break;
    }
    for (s32 i = 0; i < 4; i++) {
        if (self->scale[i] > 1.0f)
            self->scale[i] -= self->speed[i];
        else if (self->scale[i] < 1.0f)
            self->scale[i] += self->speed[i];
        self->speed[i] *= 0.88f;
    }
    for (s32 i = 0; i < 4; i++) {
        self->wave[i] -= 0.018f;
        if (self->wave[i] <= 0.0f)
            self->wave[i] += 6.28f;
        self->ripple[i] -= 0.036f;
        if (self->ripple[i] <= 0.0f)
            self->ripple[i] += 6.28f;
    }
    if (self->frames >= 4)
#ifdef VERSION_SCPS_15096
        self->power *= 0.64f;
#else
        self->power = self->power * (1.0f - (func_0038FE84() - 1.0f)) * 0.64f;
#endif
    else
        self->frames++;
    if (self->power <= 0.0f)
        self->power = 0.0f;
    self->phase -= 0.36f;
    if (self->phase <= 0.0f)
        self->phase += 3.14f;
    self->wobble = sinf(self->phase) * 0.2f;
    if (self->moving) {
        if ((s32)(self->target * 100.0f) == (s32)(self->shown * 100.0f)) {
            self->moving = false;
        } else if (self->target <= self->shown) {
            self->shown -= self->step;
            if (self->shown <= self->target)
                self->shown = self->target;
        } else {
            self->shown = self->target <? self->shown + self->step;
        }
    }
    if (func_0029157C()->enabled) {
        s32 mode = player->mode;
        if (self->mode != mode) {
            if (mode) {
                self->moving = true;
                self->target = 0.4f;
            } else {
                self->moving = true;
                self->target = 1.0f;
            }
        }
        self->mode = mode;
    }
}
