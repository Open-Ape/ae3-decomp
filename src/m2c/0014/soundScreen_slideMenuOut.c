#include "cinema_state.h"

extern u8 D_00731154;
extern f32 D_00731158;
extern void *D_00731128;
extern int D_0073112C;
extern void CinemaClock_draw(void *, f32, f32, f32);
extern void SoundMenu_draw(void *, f32);
extern void soundScreen_showFrame(int);
extern void SoundMenu_showPage(void *, int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void soundScreen_playChosenSound(void);

/* Slides the list of sound effects out of the picture after a sound was chosen. */
void soundScreen_slideMenuOut(void)
{
    if (start(cinema())) {
        D_00731154 = 0;
        D_00731158 = 0.004f;
    }
    /* matching device: separate state address lifetimes */
    release_state_register();
    /* matching device: separate state address lifetimes */
    preserve_camera_register();
    if (in_phase(cinema(), 0)) {
        if (D_00731158 >= 0.999f) {
            D_00731158 = 1.0f;
            D_00731154 = 1;
        } else {
            D_00731158 *= 1.18f;
        }
    }
    if (in_phase(cinema(), 2)) {
        u32 x = 0;
        CinemaClock_draw(D_006A59F8, x, 0.0f, 1.0f);
        SoundMenu_draw(D_00731128, D_00731158);
    }
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(D_0073112C);
        if (D_00731154) {
            SoundMenu_showPage(D_00731128, 1);
            CinemaState_setNext(cinema(), soundScreen_playChosenSound);
        }
    }
}
