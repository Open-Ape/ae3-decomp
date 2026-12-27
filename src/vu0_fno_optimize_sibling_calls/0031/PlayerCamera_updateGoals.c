/* matching device: enable VU0 registers and retain the final call and epilogue with -fno-optimize-sibling-calls. */
#include "common.h"
#include "m2c_macros.h"
#include "game/movies/PlayerCamera.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

typedef s32 (*ReadMode)(void *);
typedef ReadMode **(*Lookup)(void **, s128);
typedef s128 (*ReadPosition)(void **);

M2C_UNK PlayerCamera_followTargetYaw();
M2C_UNK PlayerCamera_updateLookAt();
M2C_UNK PlayerCamera_setEyeGoal();
M2C_UNK PlayerCamera_drawTraces();
f32 Tween_update(f32 *);
f32 AngleTween_update(f32 *);
extern void **currentPlayer;
extern s128 D_00709420; /* Calculates where the camera wants to look and to be in this picture, before walls are considered. */
/* "player" */

void PlayerCamera_updateGoals(PlayerCamera *self)
{
    /* The projected y coordinate and the two track names are inferred from the field accesses. */
    f32 screenY;
    f32 lower;
    f32 upper;
    f32 value;
    ReadMode **entry;
    s32 mode;
    s32 hold;
    s32 reset;
    s32 firstDone;
    s32 secondDone;
    void **target;

    entry = M2C_FIELD(*currentPlayer, Lookup *, 8)(currentPlayer, D_00709420);
    mode = (**entry)(entry);
    target = self->target;
    Vec position = (Vec)M2C_FIELD(*target, ReadPosition *, 8)(target);
    Vec old = *(Vec *)&self->lastPosition;
    Vec diff = __builtin_mips5900_vsub(15, position, old, old);
    f32 height = GetX((Vec)__builtin_mips5900_prot3w((Words)diff));
    screenY = self->screenY;
    if (screenY > 1.2f) {
        if (height <= -1.5f) {
            self->lower = 0.0f;
            lower = 0.9f;
            goto set_lower;
        }
        if (height <= 0.0f) {
            self->lower = 0.0f;
            lower = 0.6f;
set_lower:
            self->upper = lower;
        }
    } else if (screenY < 0.3f) {
        if (height > 0.0f) {
            self->upper = 0.0f;
            upper = 0.75f;
            goto set_upper;
        }
        if (height == 0.0f) {
            self->upper = 0.0f;
            upper = 0.5f;
set_upper:
            self->lower = upper;
        }
    }

    PlayerCamera_updateLookAt(self);
    hold = 0;
    if ((mode == 0x22) || (mode == 0x24)) {
        hold = 1;
    }
    if (hold == 0) {
        self->lower = (f32) (self->lower * 0.98f);
        self->upper = (f32) (self->upper * 0.98f);
    }

    PlayerCamera_followTargetYaw(self);
    reset = 0;
    firstDone = 1;
    value = 0.0f;
    if (!(self->first_duration <= self->first)) {
        firstDone = 0;
    }
    if (!(firstDone & 0xFF)) {
        value = self->first_value;
        reset = 1;
    } else {
        secondDone = 1;
        if (!(self->second_duration <= self->second)) {
            secondDone = 0;
        }
        if (!(secondDone & 0xFF)) {
            value = self->second_value;
            reset = 1;
        }
    }
    if (reset != 0) {
        self->unknown_230 = value;
        *(f32 *)&self->unknown_238 = value;
        *(f32 *)&self->unknown_234 = value;
        self->unknown_224 = 0;
        self->unknown_220 = 0;
    }

    PlayerCamera_setEyeGoal(self);
    PlayerCamera_drawTraces(self);
    Tween_update((f32 *)(&self->side_time));
    Tween_update((f32 *)(&self->forward_time));
    AngleTween_update((f32 *)(&self->unknown_220));
    AngleTween_update((f32 *)((u8 *)self + 0x23C));
    AngleTween_update((f32 *)((u8 *)self + 0x258));
    Tween_update((f32 *)(&self->turnTime));
    Tween_update((f32 *)(&self->turnBias));
}
