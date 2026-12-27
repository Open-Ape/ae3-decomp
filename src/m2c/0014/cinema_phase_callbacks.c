#include "cinema_state.h"

void CinemaState_setNext(CinemaState *, void (*)(void));
void screening_setUpLoadTest(void);
void screening_clearTestCast(void);

extern void *D_006A5AAC, *D_006A5AB4;
void screenFade_toBlack(float);
void FilmList_stepPlayback(void *);
int screenFade_isBusy(void);
void FilmList_loadMusic(void *, int);
void FilmList_playMusic(void *);
void FilmList_endPlayback(void *);
int CinemaDebug_isScreeningTestOn(void *);
void screening_open(void);
void cinemaMenu_open(void);
void spriteLayers_delete(int);

signed char *FilmList_getCurrentFilm(void *);
void FilmList_beginPlayback(void *);
void screenFade_fromBlack(float);
void screening_rewind(void);
void screening_play(void);

/* Loads music and monkeys of the freshly built test film and fades in before it is played. */
void screening_loadTestFilm(void)
{
    if (start(cinema())) {
        FilmList_loadMusic(D_006A5AAC, FilmList_getCurrentFilm(D_006A5AAC)[0x71]);
        FilmList_playMusic(D_006A5AAC);
        FilmList_beginPlayback(D_006A5AAC);
        FilmList_stepPlayback(D_006A5AAC);
        screenFade_fromBlack(0.3f);
    }
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), screening_rewind);
}

/* Removes the monkeys that were loaded while the test film was built, so that the film can be loaded cleanly. */
void screening_clearTestCast(void)
{
    if (start(cinema()))
        FilmList_endPlayback(D_006A5AAC);
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), screening_loadTestFilm);
}

/* Step of the load test that builds the next test film. */
void screening_makeTestFilm(void)
{
    if (start(cinema()))
        screening_setUpLoadTest();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), screening_clearTestCast);
}

/* Removes the monkeys of the film shown before, as the first step of each round of the load test. */
void screening_clearLastCast(void)
{
    if (start(cinema()))
        FilmList_endPlayback(D_006A5AAC);
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), screening_makeTestFilm);
}

/* Fades to black at the end of a film and returns to the studio menu, or begins the next round of the load test. */
void screening_close(void)
{
    if (start(cinema())) {
        screenFade_toBlack(1.0f);
    }
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 3)) {
        FilmList_stepPlayback(D_006A5AAC);
        if (screenFade_isBusy()) return;
        FilmList_loadMusic(D_006A5AAC, 99);
        FilmList_playMusic(D_006A5AAC);
        FilmList_endPlayback(D_006A5AAC);
        if (CinemaDebug_isScreeningTestOn(D_006A5AB4))
            CinemaState_setNext(cinema(), screening_open);
        else
            CinemaState_setNext(cinema(), cinemaMenu_open);
        spriteLayers_delete(15);
    }
}

/* Sets the film clock back to frame 0 just before the film is played. */
void screening_rewind(void)
{
    if (start(cinema())) {
        set_clock(0);
    }
    /* Each lazy lookup can initialize the shared state. */
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), screening_play);
}

extern void *D_006A5AA8;
extern int D_00731124;
void studioKeeper_playSound(void *, int);
void soundScreen_askUseSound(void);

/* Plays the chosen sound effect once before the player is asked whether to use it. */
void soundScreen_playChosenSound(void)
{
    if (start(cinema()))
        studioKeeper_playSound(D_006A5AA8, D_00731124);
    cinema();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), soundScreen_askUseSound);
}
