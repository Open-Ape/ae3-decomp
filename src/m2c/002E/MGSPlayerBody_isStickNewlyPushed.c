#include "common.h"
#include "game/entity/MGSPlayerEntity.h"

/* Tells whether a stick (0 left, 1 right) has been pushed all the way in this frame; the right one starts an attack. */
s32 MGSPlayerBody_isStickNewlyPushed(MGSPlayerEntity *self, s32 arg1) {
    return ((u32) *(u32 *)((u8 *)&self->body.knockKind + 4) >> arg1) & 1;
}
