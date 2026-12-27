/* matching device: -fno-optimize-sibling-calls keeps the final call in the frame. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/BulletEntity_Cannon.h"

void shadow_addBelow(s128, M2C_UNK, f32, f32);
void drawDebugSphere(s128, s128, f32);
void EntityTransform_drawBox(void *, s128, u8);
s32 isDebugDisplayOn(void);

/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
/* Draws the shadow of the ball on the ground, and a box around it if the debug display is on. */
void BulletEntity_Cannon_draw(BulletEntity_Cannon *self) {
    s128 temp_s0;
    /* matching device: pin temp_s0_2 to its original register. */
    register s128 temp_s0_2 asm("s0");

    if (isDebugDisplayOn() != 0) {
        f32 one = 1.0f;
        temp_s0 = EE_ppacw(one, 0.0f);
        drawDebugSphere(self->position, EE_ppacw(temp_s0, temp_s0), 30.0f);
        s128 pair = EE_ppacw(one, one);
        /* matching device: issue the pair pack before materializing the bits of 10.0f. */
        __asm__ volatile("" : : "r"(pair));
        s32 ten = 0x41200000;
        temp_s0_2 = EE_ppacw(temp_s0, pair);

        self->transform.scale = EE_ppacw(EE_ppacw(one, ten), EE_ppacw(ten, ten));
        EntityTransform_drawBox(&self->transform.position, temp_s0_2, 0);
    }
    shadow_addBelow(self->position, 0, 20.0f, 500.0f);
}
