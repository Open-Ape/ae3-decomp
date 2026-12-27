#include "cinema_state.h"

void CinemaState_setNext(CinemaState *, void (*)(void));
void CinemaState_showScene(CinemaState *, int);
void spriteLayers_create(int, int, int);
void studioKeeper_showAuditionRoom(void *, int);
signed char *FilmList_getCurrentFilm(void *);
void FilmList_loadMusic(void *, int);
void FilmList_playMusic(void *);
void FilmList_beginPlayback(void *);
void FilmList_stepPlayback(void *);
void screenFade_fromBlack(float);
void screenFade_toBlack(float);
int CinemaDebug_isScreeningTestOn(void *);
void screening_clearLastCast(void);
void screening_rewind(void);

extern void *D_006A5AA8, *D_006A5AAC, *D_006A5AB4;

/* First step of showing the player's film; if the load test is switched on in the debug menu, a test film is built
 * instead. */
void screening_open(void)
{
    if (start(cinema())) {
        spriteLayers_create(15, 16, 0);
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        FilmList_loadMusic(D_006A5AAC, FilmList_getCurrentFilm(D_006A5AAC)[0x71]);
        FilmList_playMusic(D_006A5AAC);
        FilmList_beginPlayback(D_006A5AAC);
        FilmList_stepPlayback(D_006A5AAC);
        screenFade_fromBlack(0.3f);
    }
    preserve_camera_register();
    release_state_register();
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        if (CinemaDebug_isScreeningTestOn(D_006A5AB4)) {
            screenFade_toBlack(0.0f);
            CinemaState_setNext(cinema(), screening_clearLastCast);
        } else {
            CinemaState_setNext(cinema(), screening_rewind);
        }
    }
}
