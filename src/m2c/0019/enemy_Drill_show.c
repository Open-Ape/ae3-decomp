#include "common.h"

typedef struct {
    u8 pad[8];
    u8 kind;
    f32 scale;
} Obj;

/* Sets drill visibility and optionally resets the scale to one. */
void enemy_Drill_show(Obj *self, s32 kind, u8 reset) {
    self->kind = kind;
    if (reset)
        self->scale = 1.0f;
}
