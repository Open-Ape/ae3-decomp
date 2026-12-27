#include "cinema_state.h"

typedef float v4sf __attribute__((vector_size(16)));

extern u8 D_00632748;
extern char menuKeys[];
extern void *D_006A5AA0;
/* matching device: weak linkage keeps this load out of a branch delay slot. */
extern void *D_006A5AA4 __attribute__((weak));
extern s32 D_007307C4;
/* matching device: a float vector type keeps these stores before the next pointer load. */
extern v4sf D_00730820;
extern v4sf D_00730830;
extern f32 D_007308B4;
extern f32 D_007308B8;

/* matching device: the pointer types are inferred here; the definitions spell some of these arguments as integers. */
extern s128 cameraKeeper_getPosition(void *);
extern s128 cameraKeeper_getTarget(void *);
extern s32 castKeeper_isTrackEmpty(void *, s32);
extern void castKeeper_showActorFrame(void *, s32, s32);
extern void CinemaClock_draw(void *, f32, f32, f32);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void monkeyScreen_updateCamera(s32);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_poseOthers(s32);
extern void monkeyScreen_askChangeRecording(void);
extern void monkeyScreen_choosePlace(void);
extern s32 screenFade_isBusy(void);
extern s32 MenuKeys_get(void *, s32);

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Cinema phase handler: fades a value in and then hands over to the next handler. */
void monkeyScreen_slideClockIn(void) {
    if (start(cinema())) {
        D_007308B4 = 0.0f;
        D_007308B8 = 0.08f;
    }
    if (in_phase(cinema(), 0)) {
        if (!D_00632748) {
            if (D_007308B4 >= 1.0f) {
                D_007308B4 = 1.0f;
            } else {
                D_007308B4 += D_007308B8;
                D_007308B8 *= 0.93f;
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, -((1.0f - D_007308B4) * 0.3f), 1.0f);
        monkeyScreen_poseOthers(0);
    }
    /* matching device: an empty loop makes the compiler form the state address again. */
    while (0) {
    }
    if (in_phase(cinema(), 1)) {
        MenuKeys_get(menuKeys, 0);
    }
    if (in_phase(cinema(), 3)) {
        if (!castKeeper_isTrackEmpty(D_006A5AA4, D_007307C4)) {
            castKeeper_showActorFrame(D_006A5AA4, D_007307C4, 0);
        }
        monkeyScreen_updateCamera(0);
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
        if (D_007308B4 >= 1.0f) {
            if (castKeeper_isTrackEmpty(D_006A5AA4, D_007307C4)) {
                D_00730820 = (v4sf)cameraKeeper_getPosition(D_006A5AA0);
                D_00730830 = (v4sf)cameraKeeper_getTarget(D_006A5AA0);
                CinemaState_setNext(cinema(), monkeyScreen_choosePlace);
            } else {
                castKeeper_showActorFrame(D_006A5AA4, D_007307C4, 0);
                CinemaState_setNext(cinema(), monkeyScreen_askChangeRecording);
            }
        }
    }
}
