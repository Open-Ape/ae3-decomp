#include "cinema_state.h"

typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    u8 pad0[0x30];
    int unk30;
    u8 pad34[0x20];
    int unk54;
    int unk58;
} CinemaDial;

extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void ButtonHelp_toggleText(void *);
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void monkeyScreen_poseOthers(int);
extern void monkeyScreen_updateCamera(u8);
extern void MotionMenu_draw(CinemaDial *, float);
extern void MotionMenu_update(CinemaDial *);
extern int screenFade_isBusy(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_slideMenuOut(void);
extern void monkeyScreen_chooseMotion(void);

extern char menuKeys[];
extern u8 D_00632748;
extern CinemaName D_006C9FA0, D_006C9FC0;
extern char D_006C9F80[];
extern int D_007308A0;
extern CinemaDial *D_007308B0;
extern _Bool D_00730904;

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Lets the player decide whether the monkey walks somewhere next or performs an action. */
void monkeyScreen_chooseMoveOrAction(void) {
    CinemaName name;
    if (start(cinema())) {
        if (D_007308A0 <= 0.0f) {
            ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
        } else {
            ButtonHelp_setKind(buttonHelp_getInstance(0), 6);
        }
        ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C9F80, 0, -2.0f);
        D_00730904 = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006C9FA0;
                sound_play(&name);
                if (!D_007308B0->unk30) {
                    CinemaState_setNext(cinema(), monkeyScreen_slideMenuOut);
                } else {
                    D_007308B0->unk54 = 1;
                    D_007308B0->unk58 = 1;
                    CinemaState_setNext(cinema(), monkeyScreen_chooseMotion);
                }
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                if (D_007308A0 <= 0.0f) {
                    name = D_006C9FC0;
                    sound_play(&name);
                    CinemaState_setNext(cinema(), monkeyScreen_slideMenuOut);
                    D_00730904 = 1;
                }
            } else if (MenuKeys_get(pad, 0) == (void *)10) {
                ButtonHelp_toggleText(buttonHelp_getInstance(0));
            } else {
                MotionMenu_update(D_007308B0);
            }
        }
        monkeyScreen_updateCamera(1);
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        MotionMenu_draw(D_007308B0, 0.0f);
        monkeyScreen_poseOthers(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
    }
}
