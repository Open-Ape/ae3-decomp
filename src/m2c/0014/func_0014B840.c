#include "cinema_state.h"

typedef struct UiGroup UiGroup;

extern void *func_00497C90(int);
extern void func_00125E90(void *, int);
extern void func_0026CCF0(f32);
extern void func_0038D9CC(UiGroup *, int);
extern void func_0038DBF8(UiGroup *, float, u8);
extern void func_00118674();
extern void func_001179A8(void *, int);
extern void func_0038D4FC(UiGroup *);
extern void _ZdlPv(void *);
extern void func_001329F4(CinemaState *, int);
extern void func_001317A4(void *, u8);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0012EAAC(void);
extern void func_00154760(void *);
extern void func_00288530(s32);

extern UiGroup *D_00730DE0;
extern f32 D_00730DE8;
extern int D_00730E34;
extern void *D_006A5AA4;
extern void *D_006A5AA8;
extern void *D_006A5BA0;

void func_0014B840(void) {
    if (start(cinema())) {
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_00730E34 = 0;
    }
    if (in_phase(cinema(), 2)) {
    release_state_register();
    preserve_camera_register();
        func_0038D9CC(D_00730DE0, 8);
        func_0038DBF8(D_00730DE0, D_00730DE8, 0);
        if (D_00730DE8 <= 0.02f) {
            D_00730DE8 = 0;
        } else {
            D_00730DE8 -= 0.02f;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730E34++ >= 20) {
            UiGroup *group;
            func_00118674(D_006A5AA4, 0);
            func_001179A8(D_006A5AA4, 0);
            group = D_00730DE0;
            if (group) {
                func_0038D4FC(group);
                _ZdlPv(group);
            }
            func_001329F4(cinema(), 1);
            func_001317A4(D_006A5AA8, 0);
            func_0013296C(cinema(), func_0012EAAC);
            func_00154760(D_006A5BA0);
            func_00288530(0x10);
        }
    }
}
