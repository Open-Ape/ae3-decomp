#include "cinema_state.h"

extern u8 D_00632748;
extern void CinemaClock_draw(void *, float, float, float);
extern void monkeyScreen_poseOthers(int);
extern int screenFade_isBusy(void);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void monkeyScreen_abort(void);

static inline u8 skipped(void)
{
    if (D_00632748)
        return screenFade_isBusy() ^ 1;
    return 0;
}

typedef struct {
    u8 pad[0x30];
    int field30, field34, field38;
    u8 pad3C[0x18];
    int field54, field58, field5C, field60;
} CinemaDial;

extern CinemaDial *D_007308B0;
extern void MotionMenu_draw(CinemaDial *, float);
extern int D_007308A0;
extern u8 D_007308FC;
extern float D_00730900;
extern char D_006C9F80[];
extern s32 **buttonHelp_getInstance(int);
extern void ButtonHelp_setKind(void *, int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void MotionMenu_update(CinemaDial *);
extern void monkeyScreen_updateCamera(int);
extern void monkeyScreen_chooseMoveOrAction(void);

/* Resets the menu with the entries move and action and slides it into the picture. */
void monkeyScreen_slideMenuIn(void)
{
    if (start(cinema())) {
        CinemaDial *d = D_007308B0;
        D_007308FC = 0;
        d->field30 = 0;
        d->field54 = 0;
        d->field34 = 0;
        d->field58 = 0;
        d->field5C = 0;
        d->field60 = 0;
        d->field38 = 0;
        D_00730900 = 1.0f;
        if (D_007308A0 <= 0.0f) {
            ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
        } else {
            ButtonHelp_setKind(buttonHelp_getInstance(0), 6);
        }
        ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C9F80, 0, -2.0f);
    }
    /* matching device: control the saved state address lifetime */
    preserve_camera_register();
    /* matching device: control the saved state address lifetime */
    release_state_register();
    if (in_phase(cinema(), 0)) {
        if (!D_00632748) {
            if (D_00730900 <= 0.001f) {
                D_00730900 = 0.0f;
                D_007308FC = 1;
            } else {
                D_00730900 *= 0.82f;
            }
        }
    }
    if (in_phase(cinema(), 1)) {
        if (D_00632748) return;
        MotionMenu_update(D_007308B0);
        monkeyScreen_updateCamera(1);
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        MotionMenu_draw(D_007308B0, D_00730900);
        monkeyScreen_poseOthers(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        } else if (D_007308FC) {
            CinemaState_setNext(cinema(), monkeyScreen_chooseMoveOrAction);
        }
    }
}
