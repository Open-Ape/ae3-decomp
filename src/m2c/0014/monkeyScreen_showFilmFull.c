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
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void monkeyScreen_poseOthers(int);
extern void monkeyScreen_close(void);
extern void monkeyScreen_abort(void);
extern int screenFade_isBusy(void);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern s8 *FilmList_getCurrentFilm(void *);

extern char menuKeys[];
extern u8 D_00632748;
extern void *D_006A5AAC;
extern CinemaName D_006CA430, D_006CA450;
extern char D_006CA470[], D_006C9D40[], D_006C9D50[];
extern int D_007308A4;
extern int D_007308AC;
extern int D_0073095C;
extern u8 D_00730960;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Tells the player that the monkey's recording has reached the end of the film and leaves the screen. */
void monkeyScreen_showFilmFull(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00730960 = 0;
        D_0073095C = 0;
        D_007308AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006CA430, sizeof(*key));
        WindowManager_showMessage(m, D_007308AC, D_006C9D40, D_006CA470, key);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    if (in_phase(cinema(), 1)) {
        if (D_00632748) return;
        if (MenuKeys_get(menuKeys, 0) != (void *)9) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
                name = D_006CA450;
                sound_play(&name);
                WindowManager_close(m, D_007308AC);
                D_007308AC = -1;
                CinemaState_setNext(cinema(), monkeyScreen_close);
                FilmList_getCurrentFilm(D_006A5AAC)[0x81] = 1;
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        monkeyScreen_poseOthers(D_007308A4);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
    }
}
