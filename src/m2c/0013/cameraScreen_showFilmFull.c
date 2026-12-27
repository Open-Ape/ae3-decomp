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
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern int screenFade_isBusy(void);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern s8 *FilmList_getCurrentFilm(void *);

extern void cameraScreen_close(void);
extern void CinemaMenu_refreshCamera(void *);
extern void cameraScreen_poseCast(int);

extern char menuKeys[];
extern u8 D_006326B0;
extern void *D_006A5AAC;
extern void *D_006A5BA0;
extern CinemaName D_006C9470, D_006C9490;
extern char D_006C94B0[], D_006C8B78[];
extern int D_00730454;
extern int D_00730470;
extern int D_0073068C;
extern u8 D_00730690;
extern int D_00730694;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

typedef struct { s8 pad[0x6C]; s8 seen[0x16]; s8 done; } Save;
static inline u8 phase1(CinemaState *s) { return s->phase == 1; }

static inline u8 skipped(void) {
    if (D_006326B0) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Tells the player that this camera has filmed all 15 seconds, marks it as used in the film record and leaves the
 * camera screen after a button press. */
void cameraScreen_showFilmFull(void) {
    CinemaName name;
    register int s4v asm("s4"); /* matching device: s4 kept busy, retail saves it and never uses it */
    __asm__ ("" : "=r"(s4v) : "m"(windowManager)); /* matching device: s4 kept busy */
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00730690 = 0;
        D_0073068C = 0;
        D_00730694 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C9470, sizeof(*key));
        WindowManager_showMessage(m, D_00730694, D_006C8B78, D_006C94B0, key);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (phase1(cinema())) {
        if (D_006326B0) return;
        if (MenuKeys_get(menuKeys, 0) != (void *)9) {
            
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
                Save *save;
                name = D_006C9490;
                sound_play(&name);
                WindowManager_close(m, D_00730694);
                save = (Save *)FilmList_getCurrentFilm(D_006A5AAC);
                ((Save *)(D_00730470 + (int)save))->seen[0] = 1;
                CinemaMenu_refreshCamera(D_006A5BA0);
                CinemaState_setNext(cinema(), cameraScreen_close);
                save->done = 1;
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        cameraScreen_poseCast(D_00730454);
        __asm__ volatile ("" : : "r"(s4v)); /* matching device: s4 kept busy */
    }
}
