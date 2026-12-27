#include "common.h"
#include "m2c_macros.h"
void screen_darken(f32);
void screen_ignoreDelay();
void **AimTarget_getEntity(void *);
void AimList_preDraw(void *);

/* Refreshes the places of the targets before drawing and darkens the screen if the chosen target exists and is not in
 * its state 1. */
void CatchAction_preDraw(void *arg0) {
    f32 temp_f20;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_t6;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    AimList_preDraw(M2C_FIELD(temp_s0, void **, 0x40C));
    temp_t6 = M2C_FIELD(temp_s0, void **, 0x40C);
    if (M2C_FIELD(temp_t6, s32 *, 8) != 0) {
        temp_f20 = M2C_FIELD(arg0, f32 *, 0x134);
        temp_s0_2 = *(void **)((M2C_FIELD(temp_t6, s32 *, 0x1C) * 4) + M2C_FIELD(temp_t6, s32 *, 4));
        if (AimTarget_getEntity(temp_s0_2) != NULL) {
            if (M2C_FIELD(temp_s0_2, s32 *, 0x70) != 1) {
                screen_darken(temp_f20);
            }
        }
        screen_ignoreDelay();
    }
}
