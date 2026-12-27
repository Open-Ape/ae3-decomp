#include "cinema_state.h"

extern u8 D_0073114C;
extern f32 D_00731150;
extern void *D_00731128;
extern int D_0073112C;
extern void CinemaClock_draw(void *, f32, f32, f32);
extern void SoundMenu_draw(void *, f32);
extern void soundScreen_showFrame(int);
extern void SoundMenu_showPage(void *, int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void soundScreen_chooseSound(void);

/* Slides the list of sound effects into the picture from the left. */
void soundScreen_slideMenuIn(void)
{
    if (start(cinema())) {
        D_00731150 = 1.0f;
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        SoundMenu_showPage(D_00731128, 0);
        D_0073114C = 0;
    }
    /* matching device: split the state address lifetime */
    release_state_register();
    /* matching device: retain the saved camera register */
    preserve_camera_register();
    if (in_phase(cinema(), 0)) {
        if (D_00731150 <= 0.001f) {
            D_00731150 = 0.0f;
            D_0073114C = 1;
        } else {
            D_00731150 *= 0.82f;
        }
    }
    if (in_phase(cinema(), 2)) {
        /* matching device: split the state address lifetime */
        release_state_register();
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        SoundMenu_draw(D_00731128, D_00731150);
        soundScreen_showFrame(D_0073112C);
        /* matching device: end this phase before the next state test. */
        int done = 0;
        do {} while (done);
    }
    if (in_phase(cinema(), 3)) {
        if (D_0073114C) {
            CinemaState_setNext(cinema(), soundScreen_chooseSound);
        }
    }
}
