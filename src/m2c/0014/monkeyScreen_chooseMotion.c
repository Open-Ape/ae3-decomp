#include "cinema_state.h"

typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    u8 pad0[0x20];
    int value;
} CinemaEntry;

typedef struct {
    u8 pad0[0x54];
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
} CinemaDial;

extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void *MenuKeys_get(void *, int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void monkeyScreen_poseOthers(int);
extern void monkeyScreen_updateCamera(u8);
extern void MotionMenu_showPage(CinemaDial *, int);
extern void MotionMenu_draw(CinemaDial *, float);
extern void MotionMenu_update(CinemaDial *);
extern int screenFade_isBusy(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_slideMenuOut(void);
extern void monkeyScreen_chooseMoveOrAction(void);

extern char menuKeys[];
extern u8 D_00632748;
extern char D_006C9D50[], D_006C9F80[];
extern int D_007308A0, D_007308A8;
extern CinemaDial *D_007308B0;
extern CinemaEntry D_00632750[], D_00632AF8[], D_00632D18[], D_00632E18[], D_00632FA8[], D_00633080[],
    D_00633308[];

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Lets the player pick one of the motions from the pages of the list; the choice is stored for the recording. */
void monkeyScreen_chooseMotion(void) {
    if (start(cinema())) {
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        MotionMenu_showPage(D_007308B0, 1);
    }
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                switch (D_007308B0->unk58) {
                case 1:
                    D_007308A8 = D_00632750[D_007308B0->unk5C + D_007308B0->unk60].value;
                    break;
                case 2:
                    D_007308A8 = D_00632AF8[D_007308B0->unk5C + D_007308B0->unk60].value;
                    break;
                case 3:
                    D_007308A8 = D_00632D18[D_007308B0->unk5C + D_007308B0->unk60].value;
                    break;
                case 4:
                    D_007308A8 = D_00632E18[D_007308B0->unk5C + D_007308B0->unk60].value;
                    break;
                case 5:
                    D_007308A8 = D_00632FA8[D_007308B0->unk5C + D_007308B0->unk60].value;
                    break;
                case 6:
                    D_007308A8 = D_00633080[D_007308B0->unk5C + D_007308B0->unk60].value;
                    break;
                case 7:
                    D_007308A8 = D_00633308[D_007308B0->unk5C + D_007308B0->unk60].value;
                    break;
                }
                MotionMenu_showPage(D_007308B0, 0);
                CinemaState_setNext(cinema(), monkeyScreen_slideMenuOut);
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                D_007308B0->unk54 = 0;
                MotionMenu_showPage(D_007308B0, 0);
                CinemaState_setNext(cinema(), monkeyScreen_chooseMoveOrAction);
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C9F80, 0, -2.0f);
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
