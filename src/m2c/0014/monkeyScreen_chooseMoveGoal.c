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
extern void castKeeper_resetWalkPace(void *);
extern void castKeeper_walkActor(void *, int, int, int);
extern void castKeeper_showActorFrame(void *, int, int);
extern int screenFade_isBusy(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_chooseMoveEnd(void);
extern void monkeyScreen_playMove(void);
extern void castKeeper_setActorPosition(void *, int, s128);
extern void ButtonHelp_drawFloorLine(void *, s128, s128);

extern char menuKeys[];
extern u8 D_00632748;
extern void *D_006A5AA4;
extern CinemaName D_006CA0F0, D_006CA110, D_006CA130, D_006CA150;
extern char D_006CA170[], D_006C9D40[], D_006C9D50[], D_006CA180[];
extern s32 D_006496FC;
extern int D_007307C4;
extern s128 D_007307E0, D_00730880, D_00730890;
extern int D_007308A0;
extern int D_007308AC;
extern u8 D_00730934;
#define ACCEPTED D_00730934
#define ACTIVE (*(&D_00730934 + 1))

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

/* Lets the player lead the monkey to the place where its walk ends; a line shows the way from the start. */
void monkeyScreen_chooseMoveGoal(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        void *cast = D_006A5AA4;
        ACTIVE = 1;
        ACCEPTED = 0;
        D_00730880 = D_007307E0 = castKeeper_getActorPosition(cast, D_007307C4);
        monkeyScreen_updateCamera(0);
        D_007308AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006CA0F0, sizeof(*key));
        WindowManager_showMessage(m, D_007308AC, D_006C9D40, D_006CA170, key);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (!(D_006496FC & 2)) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)) & ACTIVE) {
                name = D_006CA110;
                sound_play(&name);
                WindowManager_close(m, D_007308AC);
                D_007308AC = -1;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006CA180, 0, -2.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
                ACTIVE = 0;
            } else if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006CA130;
                sound_play(&name);
                ACCEPTED = 1;
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                name = D_006CA150;
                sound_play(&name);
                if (D_007308AC != -1) {
                    WindowManager_close(m, D_007308AC);
                }
                CinemaState_setNext(cinema(), monkeyScreen_chooseMoveEnd);
                {
                    void *cast = D_006A5AA4;
                    castKeeper_setActorPosition(cast, D_007307C4, D_00730880);
                }
            } else if (MenuKeys_get(pad, 0) == (void *)10) {
                ButtonHelp_toggleText(buttonHelp_getInstance(0));
            }
        }
        if (!ACTIVE) {
            castKeeper_walkActor(D_006A5AA4, D_007307C4, 1, 1);
            monkeyScreen_updateCamera(1);
        } else {
            castKeeper_resetWalkPace(D_006A5AA4);
        }
    }
    if (in_phase(cinema(), 2)) {
        s128 pos;
        void *cast;
        release_state_register();
        cast = D_006A5AA4;
        pos = castKeeper_getActorPosition(cast, D_007307C4);
        ButtonHelp_drawFloorLine(buttonHelp_getInstance(0), D_00730880, pos);
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        monkeyScreen_poseOthers(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        } else if (ACCEPTED) {
            s128 *dst = &D_00730890;
            *dst = castKeeper_getActorPosition(D_006A5AA4, D_007307C4);
            CinemaState_setNext(cinema(), monkeyScreen_playMove);
        }
    }
}
