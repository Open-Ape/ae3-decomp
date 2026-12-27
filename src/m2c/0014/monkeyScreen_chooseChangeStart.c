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
extern void monkeyScreen_updateCamera(u8);
extern s128 castKeeper_getActorPosition(void *, int);
extern void castKeeper_showActorFrame(void *, int, int);
extern int screenFade_isBusy(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_close(void);
extern void monkeyScreen_choosePlace(void);
extern int ButtonHelp_getLeftSpeed(void *);
extern int ButtonHelp_getRightSpeed(void *);

extern char menuKeys[];
extern u8 D_00632748;
extern void *D_006A5AA4;
extern CinemaName D_006C9D60, D_006C9D80, D_006C9DA0, D_006C9DC0;
extern char D_006C9DE0[], D_006C9D40[], D_006C9D50[], D_006C9DF0[];
extern s32 D_006496FC;
extern int D_007307C4;
extern s128 D_007307E0;
extern int D_007308A0;
extern int D_007308AC;
extern u8 D_007308D0;
#define ACCEPTED D_007308D0
#define ACTIVE (*(&D_007308D0 + 1))
extern s8 D_007308C8;
extern int D_007308F0;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Lets the player wind the film to the frame from which the monkey's actions shall be recorded anew. */
void monkeyScreen_chooseChangeStart(void) {
    CinemaName name;
    MenuManager *m;
    if (!D_007308C8) {
        D_007308C8 = 1;
    }
    m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        void *cast = D_006A5AA4;
        ACTIVE = 1;
        ACCEPTED = 0;
        D_007308F0 = 0;
        castKeeper_showActorFrame(cast, D_007307C4, 0);
        monkeyScreen_updateCamera(0);
        D_007308AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C9D60, sizeof(*key));
        WindowManager_showMessage(m, D_007308AC, D_006C9D40, D_006C9DE0, key);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        u8 active;
        if (D_00632748) return;
        pad = menuKeys;
        if (!(D_006496FC & 2)) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)) & ACTIVE) {
                name = D_006C9D80;
                sound_play(&name);
                WindowManager_close(m, D_007308AC);
                D_007308AC = -1;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C9DF0, 0, -2.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
                ACTIVE = 0;
            } else if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006C9DA0;
                sound_play(&name);
                ACCEPTED = 1;
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                name = D_006C9DC0;
                sound_play(&name);
                CinemaState_setNext(cinema(), monkeyScreen_close);
            } else if (!(active = ACTIVE)) {
                int back = ButtonHelp_getLeftSpeed(buttonHelp_getInstance(0));
                int ahead = ButtonHelp_getRightSpeed(buttonHelp_getInstance(0));
                if (MenuKeys_get(pad, 0) == (void *)10) {
                    ButtonHelp_toggleText(buttonHelp_getInstance(0));
                } else if (back > 0) {
                    int frame = D_007308F0 - back;
                    frame = active < frame ? frame : 0;
                    D_007308F0 = frame;
                    set_clock(frame);
                } else if (ahead > 0) {
                    register CinemaClock *clock asm("t3"); /* matching device: register pin */
                    int frame = D_007308F0 + ahead;
                    int last;
                    clock = D_006A59F8;
                    last = clock->frames - 2;
                    frame = frame < last ? frame : last;
                    D_007308F0 = frame;
                    clock->frame = frame;
#ifndef VERSION_SCPS_15096
                    clock->position = frame;
#endif
                    clock->seconds = (frame + 1) * 0.016666666f;
                }
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        castKeeper_showActorFrame(D_006A5AA4, D_007307C4, D_007308F0);
        monkeyScreen_poseOthers(D_007308F0);
        D_007307E0 = castKeeper_getActorPosition(D_006A5AA4, D_007307C4);
        monkeyScreen_updateCamera(1);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        } else if (ACCEPTED) {
            D_007308A0 = D_007308F0;
            CinemaState_setNext(cinema(), monkeyScreen_choosePlace);
        }
    }
}
