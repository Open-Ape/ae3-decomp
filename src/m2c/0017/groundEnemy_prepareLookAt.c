#include "common.h"
#include "m2c_macros.h"

void enemy_LookAt_begin(void *, const s128 *, f32);

/* Configures the puppet's look action using either the direction to the target or its current facing. */
void groundEnemy_prepareLookAt(void *arg0, s32 arg1, s32 arg2, f32 argf0) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    enemy_LookAt_begin(arg0, arg2, argf0);
}
