#include "cinema_state.h"

typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    int unk0;
    float unk4;
    int unk8;
    int count;
    int frame;
    int unk14;
    float time;
} Camera;

extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void *func_0038AA78(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void func_0013FFC8(int);
extern s32 func_00117568(void *, s32, s32, s32);
extern f32 func_00117B04(void *, int, int, float);
extern void func_001169DC(void *, int, int);
extern int func_0026CC60(void);
extern void func_0013FEA0(void);
extern void func_00145234(void);

extern char D_00699D38[];
extern u8 D_00632748;
extern Camera *D_006A59F8;
extern void *D_006A5AA4;
extern CinemaName D_006CA350;
extern char D_006C9D50[];
extern int D_007307C4;
extern int D_007308A0, D_007308A4, D_007308A8;
extern int D_0073094C, D_00730950;

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_00144DF0(void) {
    CinemaName name;
    register int keep asm("s1");
    if (start(cinema())) {
        void *cast = D_006A5AA4;
        s32 end = func_00117568(cast, D_007307C4, D_007308A8, D_007308A0);
        D_0073094C = D_007308A0;
        D_007308A4 = end;
        D_00730950 = end;
        func_00125F60(func_00497C90(0), 0, D_006C9D50, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9) {
            if (func_0038AA78(pad, 0) == (void *)5) {
                D_0073094C++;
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                name = D_006CA350;
                func_00362178(&name);
                D_0073094C = D_00730950 - 1;
                func_0013296C(cinema(), func_00145234);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        Camera *cam;
        int frame;
        release_state_register();
        frame = D_0073094C;
        cam = D_006A59F8;
        cam->frame = frame;
#ifndef VERSION_SCPS_15096
        cam->time = frame;
#endif
        cam->unk4 = (frame + 1) * 0.016666666f;
        func_0013273C(cam, 0.0f, 0.0f, 1.0f);
        func_001169DC(D_006A5AA4, D_007307C4, D_0073094C);
        func_0013FFC8(D_0073094C);
    }
    __asm__ ("" : "=r"(keep)); /* matching device: s1 live into phase 3 */
    if (in_phase(cinema(), 3)) {
        if (D_0073094C >= D_00730950 - 1) {
            s32 one = 1;
            __asm__ ("" : "+r"(one) : "r"(keep)); /* matching device: s1 live into phase 3 */
            func_00117B04(D_006A5AA4, D_007307C4, one, 1.0f);
            func_0013296C(cinema(), func_00145234);
        }
        if (!D_00632748) {
            D_0073094C++;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        }
    }
}
