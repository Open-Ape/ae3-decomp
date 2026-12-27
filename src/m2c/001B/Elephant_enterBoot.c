#include "common.h"
#include "game/enemies/Elephant.h"

typedef struct { s128 a, b; } Key;
extern s32 D_0063F570;
extern s32 Elephant_BootAnimContinuation_vtable;
extern Key D_006D5A50;
extern s8 D_007359A0;
extern s32 *D_007359A8;

int gunpod_Machine_dispatch(void *, int);
int enemy_ActionMachine_dispatch(void *, int);
s32 elephant_playSound(void *, s128, f32);
s32 ElephantIce_break(void *);
u8 stage_isSnakeGame(void);
void Camera_addRequest(void *, void *);
void Pulse_start(s32 *);
void **playerCamera_findInterface(void);
int playerCamera_find(void);

/* Starts the boot animation and sound, breaks any ice around the mammoth, activates both pulses and requests idle for
 * the gun. */
s32 Elephant_enterBoot(Elephant *self)
{
    Key key;
    s32 value;
    u8 *list;
    u8 *state;
    s32 limit;

    if (!D_007359A0) {
        D_007359A8 = &Elephant_BootAnimContinuation_vtable;
        D_007359A0 = 1;
    }
    limit = 5;
    if (!stage_isSnakeGame() && playerCamera_findInterface())
        Camera_addRequest((void *)playerCamera_find(), &D_0063F570);
    list = self->table;
    state = &self->state;
    if (*(s32 *)(list + 0x3C) > limit)
        value = *(s32 *)(*(u8 **)(list + 0x38) + 0x14);
    else
        value = 0;
    *(s32 *)(state + 0x24) = 0;
    *(_Bool *)(state + 0x28) = 0;
    *(s32 *)(state + 0x20) = value;
    state[0x2A] = 1;
    self->handler = &D_007359A8;

    enemy_ActionMachine_dispatch(&self->steps, 3);
    s128 pos = *(s128 *)((u8 *)self->body + 0x40);
    key = D_006D5A50;
    elephant_playSound(&key, pos, 1.0f);
    ElephantIce_break(&self->tail);
    Pulse_start((s32 *)(&self->components[160]));
    Pulse_start((s32 *)(&self->components[368]));
    gunpod_Machine_dispatch(&self->action, 4);
    return 0;
}
