#include "cinema_state.h"

extern void *D_006A5AA8;
extern f32 D_00731134, D_00731138;
extern void CinemaClock_draw(void *, f32, f32, f32);
extern void soundScreen_showFrame(int);
extern int studioKeeper_hasNoSounds(void *);
extern void studioKeeper_clearSounds(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void soundScreen_showTimePrompt(void);
extern void soundScreen_askClearSounds(void);

/* Slides the time bar into the picture; afterwards the player is asked first if the film has sound effects already. */
void soundScreen_slideClockIn(void)
{
    if (start(cinema())) {
        D_00731134 = 0;
        D_00731138 = 0.08f;
    }
    /* matching device: retain the saved camera register */
    preserve_camera_register();
    /* matching device: split the state address lifetime */
    release_state_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_00731134 >= 1.0f) {
            D_00731134 = 1.0f;
        } else {
            D_00731134 += D_00731138;
            D_00731138 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0, -((1.0f - D_00731134) * 0.3f), 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(0);
        if (D_00731134 >= 1.0f) {
            if (studioKeeper_hasNoSounds(D_006A5AA8)) {
                studioKeeper_clearSounds(D_006A5AA8);
                CinemaState_setNext(cinema(), soundScreen_showTimePrompt);
            } else {
                CinemaState_setNext(cinema(), soundScreen_askClearSounds);
            }
        }
    }
}
