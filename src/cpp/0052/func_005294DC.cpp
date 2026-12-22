#include "common.h"

/* Layouts follow the menu constructor in func_00528524.cpp; field names are inferred. */
struct Wobble {
    bool active[8];
    f32 speed[8], speedStep[8];
    f32 scale[8], scaleStep[8];
    f32 angle[8][2];
};
/* The tables are addressed eight bytes into the menu. */
struct Tables {
    u8 pad[0x90];
    f32 speed[8], speedStep[8];
    f32 scale[8], scaleStep[8];
};
struct Menu {
    u8 pad[0x90];
    Wobble wobble;
    /* matching device: a stepped menu pointer puts the base first in the address sum */
    void setSpeedStep(s32 i, f32 step) { Menu *entry = (Menu *)((f32 *)this + i); entry->wobble.speedStep[0] = step; }
    void setScaleStep(s32 i, f32 step) { Menu *entry = (Menu *)((f32 *)this + i); entry->wobble.scaleStep[0] = step; }
    Tables *tables() { return (Tables *)((u8 *)this + 8); }
};

extern "C" const s32 D_006AFCF8[];

extern "C" void func_005294DC(Menu *self, s32 row, bool on)
{
    s32 i = D_006AFCF8[row];
    if (self->wobble.active[i] != on) {
        /* The game tests the address of the embedded object before each store. */
        if (&self->wobble)
            self->setSpeedStep(i, 0.12f);
        else
            self->setSpeedStep(i, 0.18f);
        if (&self->wobble)
            self->setScaleStep(i, 0.32f);
        else
            self->setScaleStep(i, 0.18f);
    }
    self->wobble.active[i] = on;
    f32 target = on ? 1.4f : 1.0f;
    if (self->tables()->speed[i] > target)
        self->tables()->speed[i] -= self->tables()->speedStep[i];
    else if (self->tables()->speed[i] < target)
        self->tables()->speed[i] += self->tables()->speedStep[i];
    if (on)
        self->tables()->speedStep[i] *= 0.74f;
    else
        self->tables()->speedStep[i] *= 0.64f;
    if (self->tables()->scale[i] > target)
        self->tables()->scale[i] -= self->tables()->scaleStep[i];
    else if (self->tables()->scale[i] < target)
        self->tables()->scale[i] += self->tables()->scaleStep[i];
    if (on)
        self->tables()->scaleStep[i] *= 0.74f;
    else
        self->tables()->scaleStep[i] *= 0.56f;
}
