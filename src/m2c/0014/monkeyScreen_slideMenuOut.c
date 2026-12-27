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
extern u8 D_00730904, D_00730905;
extern f32 D_00730908;
extern void monkeyScreen_choosePlace(void);
extern void monkeyScreen_chooseMoveEnd(void);
extern void monkeyScreen_chooseActionDirection(void);

/* Slides the menu out of the picture and goes on with what was chosen in it. */
void monkeyScreen_slideMenuOut(void)
{
    if (start(cinema())) {
        D_00730905 = 0;
        D_00730908 = 0.004f;
    }
    /* matching device: control the saved state address lifetime */
    preserve_camera_register();
    /* matching device: control the saved state address lifetime */
    release_state_register();
    if (in_phase(cinema(), 0)) {
        if (!D_00632748) {
            if (D_00730908 >= 0.999f) {
                D_00730908 = 1.0f;
                D_00730905 = 1;
            } else {
                D_00730908 *= 1.18f;
            }
        }
    }
    if (in_phase(cinema(), 1)) {
        if (D_00632748) return;
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        MotionMenu_draw(D_007308B0, D_00730908);
        monkeyScreen_poseOthers(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        } else if (D_00730905) {
            if (D_00730904) {
                CinemaState_setNext(cinema(), monkeyScreen_choosePlace);
            } else if (!D_007308B0->field30) {
                CinemaState_setNext(cinema(), monkeyScreen_chooseMoveEnd);
            } else {
                CinemaState_setNext(cinema(), monkeyScreen_chooseActionDirection);
            }
        }
    }
}
