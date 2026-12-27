/* matching device: -fno-optimize-sibling-calls */
#include "cinema_state.h"

typedef float Vec4 __attribute__((vector_size(16)));

extern void *D_006A5AA0;
extern void cameraKeeper_setPosition(void *, s128);
extern void cameraKeeper_setTarget(void *, s128);
extern void cameraKeeper_setFieldOfView(void *, float);
extern void Layout_setFlags(void *, int);
extern void Layout_setOpacity(void *, float, u8);
extern void CinemaState_setNext(CinemaState *, void (*)(void));

static inline s128 interpolate(s128 a, s128 b, float t) {
    Vec4 from = (Vec4)a, to = (Vec4)b;
    Vec4 delta = __builtin_mips5900_vsub(15, to, from, to);
    Vec4 offset = __builtin_mips5900_vmulf(15, delta, t, delta);
    return (s128)__builtin_mips5900_vadd(15, from, offset, from);
}

extern void *D_00730374;
extern s128 D_00730380, D_00730390, D_007303A0, D_007303B0;
extern int D_007303C0;
extern float D_007303C8, D_007303CC;
extern void musicScreen_askUseMusic(void);

/* Moves the camera toward the stage and lets the picture appear, slower and slower, then asks the question. */
void musicScreen_moveCameraIn(void) {
    if (start(cinema())) {
        D_007303CC = 0.08f;
        D_007303C0 = 0;
        D_007303C8 = 0;
    }
    release_state_register();
    if (in_phase(cinema(), 0)) {
        cameraKeeper_setPosition(D_006A5AA0, interpolate(D_00730380, D_00730390, D_007303C8));
        preserve_camera_register();
        cameraKeeper_setTarget(D_006A5AA0, interpolate(D_007303A0, D_007303B0, D_007303C8));
        cameraKeeper_setFieldOfView(D_006A5AA0, 60.0f);
        if (D_007303C8 >= 1.0f)
            D_007303C8 = 1.0f;
        else {
            D_007303C8 += D_007303CC;
            D_007303CC *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_00730374, 8);
        Layout_setOpacity(D_00730374, D_007303C8, 0);
    }
    if (in_phase(cinema(), 3) && D_007303C8 >= 1.0f) {
        cameraKeeper_setPosition(D_006A5AA0, D_00730390);
        cameraKeeper_setTarget(D_006A5AA0, D_007303B0);
        CinemaState_setNext(cinema(), musicScreen_askUseMusic);
    }
}

extern void *D_00731184;
extern s128 D_00731190, D_007311A0, D_007311B0, D_007311C0;
extern int D_007311D0;
extern float D_007311E0, D_007311E4;
extern void setScreen_askUseSet(void);

/* Lets the camera glide towards the new set while the pictures fade in. */
void setScreen_moveCameraIn(void) {
    if (start(cinema())) {
        D_007311E4 = 0.08f;
        D_007311D0 = 0;
        D_007311E0 = 0;
    }
    release_state_register();
    if (in_phase(cinema(), 0)) {
        cameraKeeper_setPosition(D_006A5AA0, interpolate(D_00731190, D_007311A0, D_007311E0));
        preserve_camera_register();
        cameraKeeper_setTarget(D_006A5AA0, interpolate(D_007311B0, D_007311C0, D_007311E0));
        cameraKeeper_setFieldOfView(D_006A5AA0, 60.0f);
        if (D_007311E0 >= 1.0f)
            D_007311E0 = 1.0f;
        else {
            D_007311E0 += D_007311E4;
            D_007311E4 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_00731184, 8);
        Layout_setOpacity(D_00731184, D_007311E0, 0);
    }
    if (in_phase(cinema(), 3) && D_007311E0 >= 1.0f) {
        cameraKeeper_setPosition(D_006A5AA0, D_007311A0);
        cameraKeeper_setTarget(D_006A5AA0, D_007311C0);
        CinemaState_setNext(cinema(), setScreen_askUseSet);
    }
}
