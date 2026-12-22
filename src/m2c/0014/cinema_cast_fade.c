#include "cinema_state.h"

typedef float v4sf __attribute__((vector_size(16)));

extern u8 D_00632748;
extern char D_00699D38[];
extern void *D_006A59F8;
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
extern s128 func_0011589C(void *);
extern s128 func_001158D0(void *);
extern s32 func_0011680C(void *, s32);
extern void func_001169DC(void *, s32, s32);
extern void func_0013273C(void *, f32, f32, f32);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013FA78(s32);
extern void func_0013FEA0(void);
extern void func_0013FFC8(s32);
extern void func_00140718(void);
extern void func_00141210(void);
extern s32 func_0026CC60(void);
extern s32 func_0038AA78(void *, s32);

static inline u8 skipped(void) {
    if (D_00632748) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

/* Cinema phase handler: fades a value in and then hands over to the next handler. */
void func_0014037C(void) {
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
        func_0013273C(D_006A59F8, 0.0f, -((1.0f - D_007308B4) * 0.3f), 1.0f);
        func_0013FFC8(0);
    }
    /* matching device: an empty loop makes the compiler form the state address again. */
    while (0) {
    }
    if (in_phase(cinema(), 1)) {
        func_0038AA78(D_00699D38, 0);
    }
    if (in_phase(cinema(), 3)) {
        if (!func_0011680C(D_006A5AA4, D_007307C4)) {
            func_001169DC(D_006A5AA4, D_007307C4, 0);
        }
        func_0013FA78(0);
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        }
        if (D_007308B4 >= 1.0f) {
            if (func_0011680C(D_006A5AA4, D_007307C4)) {
                D_00730820 = (v4sf)func_0011589C(D_006A5AA0);
                D_00730830 = (v4sf)func_001158D0(D_006A5AA0);
                func_0013296C(cinema(), func_00141210);
            } else {
                func_001169DC(D_006A5AA4, D_007307C4, 0);
                func_0013296C(cinema(), func_00140718);
            }
        }
    }
}
