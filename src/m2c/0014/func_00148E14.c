#include "cinema_state.h"

typedef struct UiGroup UiGroup;

extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0038D9CC(UiGroup *, int);
extern void func_0038DBF8(UiGroup *, float, u8);
extern void func_0038DAC8(UiGroup *, int, u32);
extern void func_0038F5D4(UiGroup *, int, float);
extern int func_00146F04(int);

extern UiGroup *D_007309B0;
extern f32 D_007309BC;
extern int D_007309C4;
extern int D_007309C8[], D_007309D0[];
extern int D_007309FC;
extern int D_00730D48;
extern signed char D_00633428[];

extern void *D_006A5AA4, *D_006A5AA8, *D_006A5BA0;
extern char D_006CAC08[];
extern s32 **func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void func_0026CCF0(float);
extern void func_001179A8(void *, int);
extern void func_0038D4FC(UiGroup *);
extern void _ZdlPv(void *);
extern void func_001329F4(CinemaState *, int);
extern void func_001317A4(void *, u8);
extern void func_0012EAAC(void);
extern void func_00154760(void *);
extern void func_00288530(int);

void func_00148E14(void)
{
    if (start(cinema())) {
        func_00125F60(func_00497C90(0), 0, D_006CAC08, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_00730D48 = 0;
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
        if (D_00730D48++ >= 20) {
            UiGroup *group;
            func_001179A8(D_006A5AA4, 0);
            group = D_007309B0;
            if (group) {
                func_0038D4FC(group);
                _ZdlPv(group);
            }
            func_001329F4(cinema(), 1);
            func_001317A4(D_006A5AA8, 0);
            func_0013296C(cinema(), func_0012EAAC);
            func_00154760(D_006A5BA0);
            func_00288530(16);
        }
    }
}
