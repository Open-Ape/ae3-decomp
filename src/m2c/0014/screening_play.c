#include "cinema_state.h"

extern void *D_006A5AAC, *D_006A5AB4;
extern u8 menuKeys[];
extern int D_00731110;
extern u8 D_00731114;

extern void *MenuKeys_get(void *, int);
extern void CinemaClock_draw(void *, float, float, float);
extern int CinemaDebug_isScreeningTestOn(void *);
extern void screening_drawLoadTestInfo(void);
extern int FilmList_stepPlayback(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void screening_close(void);

/* Plays the film frame by frame; one button shows or hides the time bar, another ends the film early. */
void screening_play(void)
{
    if (start(cinema())) {
        D_00731110 = -1;
        D_00731114 = 0;
    }
    /* matching device: saved register lifetime */
    preserve_camera_register();
    /* matching device: saved register lifetime */
    release_state_register();
    if (in_phase(cinema(), 1)) {
        if (MenuKeys_get(menuKeys, 0) == (void *)5)
            D_00731114 = !D_00731114;
        else if (MenuKeys_get(menuKeys, 0) == (void *)9)
            CinemaState_setNext(cinema(), screening_close);
    }
    if (in_phase(cinema(), 2)) {
        if (D_00731114)
            CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        if (CinemaDebug_isScreeningTestOn(D_006A5AB4))
            screening_drawLoadTestInfo();
    }
    if (in_phase(cinema(), 3)) {
        if (D_00731110 == -1) {
            if (FilmList_stepPlayback(D_006A5AAC))
                D_00731110 = 30;
        } else {
            FilmList_stepPlayback(D_006A5AAC);
            if (D_00731110 == 0)
                CinemaState_setNext(cinema(), screening_close);
            D_00731110--;
        }
    }
}
