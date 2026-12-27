#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_close(MenuManager *, int);
extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setKind(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern int screenFade_isBusy(void);
extern void WindowManager_setTextSize(MenuManager *, int, s128);

extern void *D_006A5AAC;
extern u8 D_006326B0;
extern CinemaName D_006CB960, D_006CB980;
extern char D_006CB9A0[], D_006CB608[];
extern int D_00731178;
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern s8 *FilmList_getCurrentFilm(void *);
extern void soundScreen_close(void);

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u8 skipped(void) {
    if (D_006326B0) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Tells the player that the end of the film is reached and no more sounds fit, then leaves the screen. */
void soundScreen_showFilmFull(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00731178 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006CB960, sizeof(*key));
        WindowManager_showMessage(m, D_00731178, D_006CB608, D_006CB9A0, key);
        WindowManager_setTextSize(m, D_00731178, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
            name = D_006CB980;
            sound_play(&name);
            WindowManager_close(m, D_00731178);
            CinemaState_setNext(cinema(), soundScreen_close);
            FilmList_getCurrentFilm(D_006A5AAC)[0x84] = 1;
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
}
