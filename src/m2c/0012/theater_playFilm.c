#include "cinema_state.h"

typedef struct { s128 low, high; } CinemaName;

extern void *D_006A5AAC;
s32 FilmList_getCurrentFilm(void *);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void FilmList_loadMusic(void *, int);
void FilmList_playMusic(void *);
void CinemaState_showScene(CinemaState *, int);
void CinemaState_setNext(CinemaState *, void (*)(void));
s32 *getGameValues(void);
s32 Variables_getNumber(void *, const CinemaName *);
s32 FilmList_countShownFilms(void *);
void theater_unlockStudio(void);
void theater_listFilms(void);

extern int D_0072F218;
extern u8 D_0072F21C;
extern char menuKeys[];
extern CinemaName D_006C6900, D_006C6920;
void FilmList_beginPlayback(void *);
int FilmList_stepPlayback(void *);
void FilmList_endPlayback(void *);
s32 **buttonHelp_getInstance(int);
s32 ButtonHelp_isActionOrShoulderPressed(void *);
void *MenuKeys_get(void *, int);
s32 sound_play(const CinemaName *);
void theater_showCredits(void);

/* Plays the film; at its end the credits follow, and a skipped film leads back to the list. */
void theater_playFilm(void)
{
    CinemaName key;

    if (start(cinema())) {
        FilmList_beginPlayback(D_006A5AAC);
        screenFade_fromBlack(0.3f);
        D_0072F218 = -1;
        FilmList_loadMusic(D_006A5AAC, ((s8 *)FilmList_getCurrentFilm(D_006A5AAC))[0x71]);
        FilmList_playMusic(D_006A5AAC);
        CinemaState_showScene(cinema(), 1);
        D_0072F21C = 0;
    }
    cinema();
    if (in_phase(cinema(), 1) && D_0072F218 == -1) {
        /* matching device: separate pad addressing from saving the pressed state. */
        int pressed = ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0));
        char *pad = menuKeys;
        while (0) {}
        __asm__("" : "+r"(pad) : "r"(pressed));
        if (MenuKeys_get(pad, 0) == (void *)9 || pressed) {
            f32 fade = 0.3f;
            D_0072F218 = 0;
            /* matching device: make the fade available before setting the skip flag */
            __asm__("" : "+f"(fade) : : "memory");
            D_0072F21C = 1;
            screenFade_toBlack(fade);
            key.low = D_006C6900.low;
            key.high = D_006C6900.high;
            sound_play(&key);
        }
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        if (D_0072F218 == -1) {
            if (FilmList_stepPlayback(D_006A5AAC)) {
                screenFade_toBlack(0.3f);
                D_0072F218 = 0;
            }
        } else if (D_0072F21C) {
            FilmList_stepPlayback(D_006A5AAC);
            if (!screenFade_isBusy()) {
                s32 *table;
                FilmList_endPlayback(D_006A5AAC);
                table = getGameValues();
                key.low = D_006C6920.low;
                key.high = D_006C6920.high;
                if ((!Variables_getNumber(table, &key)) & (FilmList_countShownFilms(D_006A5AAC) >= 20))
                    CinemaState_setNext(cinema(), theater_unlockStudio);
                else
                    CinemaState_setNext(cinema(), theater_listFilms);
                CinemaState_showScene(cinema(), 1);
                FilmList_loadMusic(D_006A5AAC, 99);
                FilmList_playMusic(D_006A5AAC);
            }
        } else {
            FilmList_stepPlayback(D_006A5AAC);
            if (!screenFade_isBusy()) {
                FilmList_endPlayback(D_006A5AAC);
                CinemaState_setNext(cinema(), theater_showCredits);
            }
        }
    }
}
