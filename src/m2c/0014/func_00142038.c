#include "cinema_state.h"

typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    u8 pad0[0x30];
    int unk30;
    u8 pad34[0x20];
    int unk54;
    int unk58;
} CinemaDial;

extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void func_00125EC8(void *);
extern void *func_0038AA78(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void func_0013FFC8(int);
extern void func_0013FA78(u8);
extern void func_00499630(CinemaDial *, float);
extern void func_00499344(CinemaDial *);
extern int func_0026CC60(void);
extern void func_0013FEA0(void);
extern void func_00142918(void);
extern void func_0014245C(void);

extern char D_00699D38[];
extern u8 D_00632748;
extern void *D_006A59F8;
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
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_00142038(void) {
    CinemaName name;
    if (start(cinema())) {
        if (D_007308A0 <= 0.0f) {
            func_00125E90(func_00497C90(0), 4);
        } else {
            func_00125E90(func_00497C90(0), 6);
        }
        func_00125F60(func_00497C90(0), 1, D_006C9F80, 0, -2.0f);
        D_00730904 = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9) {
            if (func_0038AA78(pad, 0) == (void *)5) {
                name = D_006C9FA0;
                func_00362178(&name);
                if (!D_007308B0->unk30) {
                    func_0013296C(cinema(), func_00142918);
                } else {
                    D_007308B0->unk54 = 1;
                    D_007308B0->unk58 = 1;
                    func_0013296C(cinema(), func_0014245C);
                }
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                if (D_007308A0 <= 0.0f) {
                    name = D_006C9FC0;
                    func_00362178(&name);
                    func_0013296C(cinema(), func_00142918);
                    D_00730904 = 1;
                }
            } else if (func_0038AA78(pad, 0) == (void *)10) {
                func_00125EC8(func_00497C90(0));
            } else {
                func_00499344(D_007308B0);
            }
        }
        func_0013FA78(1);
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_00499630(D_007308B0, 0.0f);
        func_0013FFC8(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        }
    }
}
