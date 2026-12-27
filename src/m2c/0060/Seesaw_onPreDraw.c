#include "common.h"
#include "m2c_macros.h"
#include "game/objects/Seesaw.h"

M2C_UNK EntityStateMachine_preDraw();

void Seesaw_onPreDraw(Seesaw *self) {
    self->sample = (s128) self->unknown_110;
    self->rows = (s128) self->unknown_120;
    self->unknown_C0 = (s128) self->unknown_130;
    self->unknown_D0 = (s128) self->unknown_140;
    self->unknown_E0 = (s128) self->unknown_150;
    self->unknown_F0 = (s128) self->unknown_160;
    self->unknown_100 = (s128) self->unknown_170;
    EntityStateMachine_preDraw((s32)self->member);
}
