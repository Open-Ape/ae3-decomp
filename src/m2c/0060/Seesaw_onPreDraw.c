#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_preDraw();

void Seesaw_onPreDraw(void *arg0) {
    M2C_FIELD(arg0, s128 *, 0xA0) = (s128) M2C_FIELD(arg0, s128 *, 0x110);
    M2C_FIELD(arg0, s128 *, 0xB0) = (s128) M2C_FIELD(arg0, s128 *, 0x120);
    M2C_FIELD(arg0, s128 *, 0xC0) = (s128) M2C_FIELD(arg0, s128 *, 0x130);
    M2C_FIELD(arg0, s128 *, 0xD0) = (s128) M2C_FIELD(arg0, s128 *, 0x140);
    M2C_FIELD(arg0, s128 *, 0xE0) = (s128) M2C_FIELD(arg0, s128 *, 0x150);
    M2C_FIELD(arg0, s128 *, 0xF0) = (s128) M2C_FIELD(arg0, s128 *, 0x160);
    M2C_FIELD(arg0, s128 *, 0x100) = (s128) M2C_FIELD(arg0, s128 *, 0x170);
    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x180));
}
