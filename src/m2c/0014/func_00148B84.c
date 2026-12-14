#include "cinema_state.h"

typedef struct UiGroup UiGroup;
typedef struct { s128 name[2]; } CinemaName;

extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0038D9CC(UiGroup *, int);
extern void func_0038DBF8(UiGroup *, float, u8);
extern void func_0038DAC8(UiGroup *, int, u32);
extern void func_0038F5D4(UiGroup *, int, float);
extern int func_00146F04(int);
extern void func_00148E14(void);

extern CinemaName D_006CABE0;
extern UiGroup *D_007309B0;
extern f32 D_007309BC;
extern int D_007309C4;
extern int D_007309C8[], D_007309D0[];
extern int D_007309FC;
extern int D_00730D44;
extern signed char D_00633428[];

void func_00148B84(void) {
    CinemaName name;
    if (start(cinema())) {
        D_00730D44 = 0;
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_007309B0, 8);
        if (D_007309FC > 20) {
            func_0038DAC8(D_007309B0, D_007309C4, 8);
        } else {
            func_0038F5D4(D_007309B0, D_007309C4, D_00633428[D_007309FC]);
        }
        if (D_007309FC == 0) {
            func_0038DAC8(D_007309B0, D_007309D0[0], 8);
            func_0038DAC8(D_007309B0, D_007309D0[1], 8);
        }
        if (func_00146F04(D_007309FC) == -1) {
            func_0038DAC8(D_007309B0, D_007309C8[0], 8);
            func_0038DAC8(D_007309B0, D_007309C8[1], 8);
        }
        func_0038DBF8(D_007309B0, D_007309BC, 0);
        if (D_007309BC <= 0.02f) {
            D_007309BC = 0;
        } else {
            D_007309BC -= 0.02f;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730D44 == 8) {
            name = D_006CABE0;
            func_00362178(&name);
        }
        if (D_00730D44++ >= 60) {
            func_0013296C(cinema(), func_00148E14);
        }
    }
}
