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

extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void *func_0038AA78(void *, int);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void func_0013FFC8(int);
extern void func_0013FA78(u8);
extern void func_00499010(CinemaDial *, int);
extern void func_00499630(CinemaDial *, float);
extern void func_00499344(CinemaDial *);
extern int func_0026CC60(void);
extern void func_0013FEA0(void);
extern void func_00142918(void);
extern void func_00142038(void);

extern char D_00699D38[];
extern u8 D_00632748;
extern void *D_006A59F8;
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
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_0014245C(void) {
    if (start(cinema())) {
        func_00125E90(func_00497C90(0), 1);
        func_00125F60(func_00497C90(0), 0, D_006C9D50, 0, -1.0f);
        func_00499010(D_007308B0, 1);
    }
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9) {
            if (func_0038AA78(pad, 0) == (void *)5) {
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
                func_00499010(D_007308B0, 0);
                func_0013296C(cinema(), func_00142918);
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                D_007308B0->unk54 = 0;
                func_00499010(D_007308B0, 0);
                func_0013296C(cinema(), func_00142038);
                func_00125F60(func_00497C90(0), 1, D_006C9F80, 0, -2.0f);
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
