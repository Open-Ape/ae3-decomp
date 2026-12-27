/* Belongs to model.cpp. Alone because of its build.flags: -fno-schedule-insns keeps the order of the fields. */
#include "game/player/player.h"

extern "C" {
void *_Znwj(u32 size);
extern void *const boss_ColorFlash_vtable[];        /* the methods of ModelColor */
}

/* Nothing is loaded yet. The object for the color is there from the beginning. */
ModelNode::ModelNode()
{
    model = 0;
    ModelNode *self = this;
    /* matching device: from here on the object is addressed by a copy of the pointer. */
    asm("" : "+r"(self));
    self->motion = 0;

    ModelColor *color = (ModelColor *)_Znwj(sizeof(ModelColor));
    color->unknown_30 = 0;
    color->unknown_34 = 0;
    color->unknown_24 = 1;
    color->unknown_2C = 1.0f;
    color->color = 0;
    color->unknown_28 = 1.0f;
    color->methods = boss_ColorFlash_vtable;
    self->color = color;
    self->wanted = true;
    *(s32 *)&self->poser = 0;
    *(s32 *)&self->shadowOwner = 0;
    self->material = -1;
    *(bool *)&self->blink.shown = true;
    *(s32 *)&self->blink.time = 0;
    *(s32 *)&self->shadowWidth = 0;
    color->unknown_20 = 0;
    self->shadowDepth = 100.0f;
    color->model = 0;
}
