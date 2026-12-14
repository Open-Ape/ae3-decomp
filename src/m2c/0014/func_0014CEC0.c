#include "cinema_state.h"

void func_0013296C(CinemaState *, void (*)(void));
void func_001329F4(CinemaState *, int);
void func_00288498(int, int, int);
void func_001317A4(void *, int);
signed char *func_0012FB3C(void *);
void func_001309FC(void *, int);
void func_00130BE8(void *);
void func_001305AC(void *);
void func_001306F0(void *);
void func_0026CD6C(float);
void func_0026CCF0(float);
int func_00126F60(void *);
void func_0014CDD0(void);
void func_0014D288(void);

extern void *D_006A5AA8, *D_006A5AAC, *D_006A5AB4;

void func_0014CEC0(void)
{
    if (start(cinema())) {
        func_00288498(15, 16, 0);
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_001309FC(D_006A5AAC, func_0012FB3C(D_006A5AAC)[0x71]);
        func_00130BE8(D_006A5AAC);
        func_001305AC(D_006A5AAC);
        func_001306F0(D_006A5AAC);
        func_0026CD6C(0.3f);
    }
    preserve_camera_register();
    release_state_register();
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        if (func_00126F60(D_006A5AB4)) {
            func_0026CCF0(0.0f);
            func_0013296C(cinema(), func_0014CDD0);
        } else {
            func_0013296C(cinema(), func_0014D288);
        }
    }
}
