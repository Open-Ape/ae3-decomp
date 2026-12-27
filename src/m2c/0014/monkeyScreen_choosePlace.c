#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_close(MenuManager *, int);
extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void ButtonHelp_toggleText(void *);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void monkeyScreen_poseOthers(int);
extern void monkeyScreen_updateCamera(int);
extern s128 castKeeper_getActorPosition(void *, int);
extern void castKeeper_resetWalkPace(void *);
extern void castKeeper_walkActor(void *, int, int, int);
extern void castKeeper_showActorFrame(void *, int, int);
extern int screenFade_isBusy(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_close(void);
extern void monkeyScreen_askPlaceOk(void);

extern char menuKeys[];
extern u8 D_00632748;
extern void *D_006A5AA4;
extern CinemaName D_006C9E10, D_006C9E30, D_006C9E50, D_006C9E70;
extern char D_006C9E90[], D_006C9D40[], D_006C9D50[], D_006C9EA0[];
extern int D_007307C4;
extern s128 D_007307E0;
extern int D_00730870;
extern int D_007308A0;
extern int D_007308AC;
extern u8 D_007308F4;
#define ACCEPTED D_007308F4
#define ACTIVE (*(&D_007308F4 + 1))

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

/* Lets the player walk the monkey with the stick to the place where it stands when its recording starts. */
void monkeyScreen_choosePlace(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        void *cast = D_006A5AA4;
        ACTIVE = 1;
        ACCEPTED = 0;
        D_007307E0 = castKeeper_getActorPosition(cast, D_007307C4);
        D_00730870 = 0;
        monkeyScreen_updateCamera(0);
        D_007308AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C9E10, sizeof(*key));
        WindowManager_showMessage(m, D_007308AC, D_006C9D40, D_006C9E90, key);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)) & ACTIVE) {
            name = D_006C9E30;
            sound_play(&name);
            WindowManager_close(m, D_007308AC);
            D_007308AC = -1;
            ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C9EA0, 0, -1.0f);
            ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
            ACTIVE = 0;
        } else if (MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006C9E50;
            sound_play(&name);
            ACCEPTED = 1;
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            name = D_006C9E70;
            sound_play(&name);
            CinemaState_setNext(cinema(), monkeyScreen_close);
        } else if (MenuKeys_get(pad, 0) != (void *)9) {
            if (!ACTIVE) {
                if (MenuKeys_get(pad, 0) == (void *)10) {
                    ButtonHelp_toggleText(buttonHelp_getInstance(0));
                } else {
                    castKeeper_walkActor(D_006A5AA4, D_007307C4, 1, 1);
                }
                monkeyScreen_updateCamera(1);
            } else {
                castKeeper_resetWalkPace(D_006A5AA4);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        monkeyScreen_poseOthers(D_007308A0);
        if (ACTIVE) {
            castKeeper_showActorFrame(D_006A5AA4, D_007307C4, D_007308A0);
        }
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
        if (ACCEPTED) {
            CinemaState_setNext(cinema(), monkeyScreen_askPlaceOk);
        }
    }
}
