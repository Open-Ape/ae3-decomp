#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct UiGroup UiGroup;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern void func_0038B048(MenuManager *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0038D9CC(UiGroup *, int);
extern void func_0038DBF8(UiGroup *, float, u8);
extern void func_0038DAC8(UiGroup *, int, u32);
extern void func_0014B840(void);

extern CinemaName D_006CB110;
extern UiGroup *D_00730DE0;
extern f32 D_00730DE8;
extern int D_00730DEC, D_00730DF0;
extern int D_00730DF8[], D_00730E00[];
extern int D_00730E0C, D_00730E10, D_00730E14;
extern u8 D_00730E18;
extern int D_00730E30;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0014B59C(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        func_0038B048(m, D_00730E0C);
        func_0038B048(m, D_00730E10);
        func_0038B048(m, D_00730E14);
        D_00730E30 = 0;
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_00730DE0, 8);
        func_0038DBF8(D_00730DE0, D_00730DE8, 0);
        func_0038DAC8(D_00730DE0, D_00730DEC, 8);
        func_0038DAC8(D_00730DE0, D_00730DF0, 8);
        func_0038DAC8(D_00730DE0, D_00730DF8[0], 8);
        func_0038DAC8(D_00730DE0, D_00730DF8[1], 8);
        func_0038DAC8(D_00730DE0, D_00730E00[0], 8);
        func_0038DAC8(D_00730DE0, D_00730E00[1], 8);
        if (D_00730DE8 <= 0.02f) {
            D_00730DE8 = 0;
        } else {
            D_00730DE8 -= 0.02f;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730E30 == 10) {
            if (D_00730E18) {
                name = D_006CB110;
                func_00362178(&name);
            }
        }
        if (D_00730E30++ >= 60) {
            func_0013296C(cinema(), func_0014B840);
        }
    }
}
