/* matching device: -fno-optimize-sibling-calls */
#include "cinema_state.h"

typedef float Vec4 __attribute__((vector_size(16)));

extern void *D_006A5AA0;
extern void func_00115884(void *, s128);
extern void func_001158B8(void *, s128);
extern void func_001158EC(void *, float);
extern void func_0038D9CC(void *, int);
extern void func_0038DBF8(void *, int, float);
extern void func_0013296C(CinemaState *, void (*)(void));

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
extern void func_00132F4C(void);

void func_00132CB0(void) {
    if (start(cinema())) {
        D_007303CC = 0.08f;
        D_007303C0 = 0;
        D_007303C8 = 0;
    }
    release_state_register();
    if (in_phase(cinema(), 0)) {
        func_00115884(D_006A5AA0, interpolate(D_00730380, D_00730390, D_007303C8));
        preserve_camera_register();
        func_001158B8(D_006A5AA0, interpolate(D_007303A0, D_007303B0, D_007303C8));
        func_001158EC(D_006A5AA0, 60.0f);
        if (D_007303C8 >= 1.0f)
            D_007303C8 = 1.0f;
        else {
            D_007303C8 += D_007303CC;
            D_007303CC *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_00730374, 8);
        func_0038DBF8(D_00730374, 0, D_007303C8);
    }
    if (in_phase(cinema(), 3) && D_007303C8 >= 1.0f) {
        func_00115884(D_006A5AA0, D_00730390);
        func_001158B8(D_006A5AA0, D_007303B0);
        func_0013296C(cinema(), func_00132F4C);
    }
}

extern void *D_00731184;
extern s128 D_00731190, D_007311A0, D_007311B0, D_007311C0;
extern int D_007311D0;
extern float D_007311E0, D_007311E4;
extern void func_001508F0(void);

void func_00150654(void) {
    if (start(cinema())) {
        D_007311E4 = 0.08f;
        D_007311D0 = 0;
        D_007311E0 = 0;
    }
    release_state_register();
    if (in_phase(cinema(), 0)) {
        func_00115884(D_006A5AA0, interpolate(D_00731190, D_007311A0, D_007311E0));
        preserve_camera_register();
        func_001158B8(D_006A5AA0, interpolate(D_007311B0, D_007311C0, D_007311E0));
        func_001158EC(D_006A5AA0, 60.0f);
        if (D_007311E0 >= 1.0f)
            D_007311E0 = 1.0f;
        else {
            D_007311E0 += D_007311E4;
            D_007311E4 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_00731184, 8);
        func_0038DBF8(D_00731184, 0, D_007311E0);
    }
    if (in_phase(cinema(), 3) && D_007311E0 >= 1.0f) {
        func_00115884(D_006A5AA0, D_007311A0);
        func_001158B8(D_006A5AA0, D_007311C0);
        func_0013296C(cinema(), func_001508F0);
    }
}
