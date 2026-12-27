#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_close(MenuManager *, int);
extern void *buttonHelp_getInstance(int);
extern void *filmEffect_getInstance(int);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaState_showScene(CinemaState *, int);
extern void screenFade_fromBlack(f32);
extern void screenFade_toBlack(f32);
extern int screenFade_isBusy(void);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void *getGameValues(void);
extern void Variables_setNumber(void *, CinemaName *, int);
extern void FilmList_loadMusic(void *, int);
extern void FilmList_playMusic(void *);
extern void theater_listFilms(void);

extern void *D_006A5AAC;
extern CinemaName D_006C6A20, D_006C6A40, D_006C6A60, D_006C6A80;
extern char D_006C68F0[], D_006C6AA0[];
extern int D_0072F25C;
extern u8 D_0072F260;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Congratulates the player after 20 different ready-made films with the message cinema_theater_021 and opens the
 * studio in the title screen. */
void theater_unlockStudio(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_0072F25C = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006C6A20, sizeof(*key));
        WindowManager_showMessage(m, D_0072F25C, D_006C68F0, D_006C6AA0, key);
        D_0072F260 = 0;
        screenFade_fromBlack(0.1f);
        name = D_006C6A40;
        sound_play(&name);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
            screenFade_toBlack(0.2f);
            name = D_006C6A60;
            sound_play(&name);
            D_0072F260 = 1;
        }
    }
    if (in_phase(cinema(), 2)) {
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        if (D_0072F260) {
            if (!screenFade_isBusy()) {
                void *target = getGameValues();
                name = D_006C6A80;
                Variables_setNumber(target, &name, 1);
                WindowManager_close(m, D_0072F25C);
                CinemaState_setNext(cinema(), theater_listFilms);
                CinemaState_showScene(cinema(), 1);
                FilmList_loadMusic(D_006A5AAC, 0x63);
                FilmList_playMusic(D_006A5AAC);
            }
        }
    }
}
