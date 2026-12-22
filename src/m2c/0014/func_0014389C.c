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
extern void func_0013FA78(int);
extern s128 func_00117AA0(void *, int);
extern void func_001171B4(void *, int, int, int, s128, s128, s128);
extern void func_001169DC(void *, int, int);
extern void func_0012576C(void *, s128, s128);
extern int func_0026CC60(void);
extern void func_0013FEA0(void);
extern void func_00143CA8(void);

extern char D_00699D38[];
extern u8 D_00632748;
extern s32 D_006496FC;
extern Camera *D_006A59F8;
extern void *D_006A5AA4;
extern CinemaName D_006CA1A0;
extern char D_006C9D50[];
extern int D_007307C4;
extern s128 D_00730880, D_00730890;
extern int D_007308A0, D_007308A4;
extern int D_00730938, D_0073093C;

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

/* matching device: the s0 counterpart of release_state_register() in cinema_state.h */
static inline void release_s0_register(void) {
    register int value asm("s0");
    __asm__ volatile ("" : "=r"(value));
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_0014389C(void) {
    CinemaName name;
    if (start(cinema())) {
        s128 pos;
        func_00125E90(func_00497C90(0), 8);
        D_00730938 = D_007308A0;
        D_0073093C = D_007308A4;
        pos = func_00117AA0(D_006A5AA4, D_007307C4);
        {
            int last = D_007308A4;

            /* matching device: the "m" operand is one more reference of %hi(D_006A5AA4), which gives it s0 */
            __asm__ ("" : "+r"(last) : "m"(D_006A5AA4));
            func_001171B4(D_006A5AA4, D_007307C4, D_007308A0, last, D_00730880, D_00730890, pos);
        }
        func_00125F60(func_00497C90(0), 0, D_006C9D50, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = D_00699D38;
        if (!(D_006496FC & 2)) {
            if (func_0038AA78(pad, 4) == (void *)5) {
                D_00730938++;
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                name = D_006CA1A0;
                func_00362178(&name);
                D_00730938 = D_0073093C;
                func_0013296C(cinema(), func_00143CA8);
            }
        }
        func_0013FA78(1);
    }
    if (in_phase(cinema(), 2)) {
        Camera *cam;
        int frame;
        if (D_00730938 >= D_0073093C) {
            D_00730938 = D_0073093C;
            func_0013296C(cinema(), func_00143CA8);
        }
        frame = D_00730938;
        cam = D_006A59F8;
        cam->frame = frame;
#ifndef VERSION_SCPS_15096
        cam->time = frame;
#endif
        cam->unk4 = (frame + 1) * 0.016666666f;
        func_0013273C(cam, 0.0f, 0.0f, 1.0f);
        release_s0_register();
        func_001169DC(D_006A5AA4, D_007307C4, D_00730938);
        if (!D_00632748) {
            D_00730938++;
        }
        func_0013FFC8(D_00730938);
        func_0012576C(func_00497C90(0), D_00730880, D_00730890);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        }
    }
}
