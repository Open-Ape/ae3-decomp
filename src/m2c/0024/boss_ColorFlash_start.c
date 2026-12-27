#include "common.h"
#include "m2c_macros.h"

extern s128 *(*DebugPrimitive_BatchColor_vtable)(void *, s128 *);
extern s128 *(*DebugPrimitive_vtable)(void *, s128 *);

/* Starts a color flash once from its first color; strength scales how much the color covers the model, the last number
 * stretches the length of all steps. */
void boss_ColorFlash_start(void *arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s32 *, 0x24) = 1;
    M2C_FIELD(arg0, f32 *, 0x28) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x2C) = fparg1;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
}
