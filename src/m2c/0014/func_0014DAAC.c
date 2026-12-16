#include "cinema_state.h"

extern void *D_006A59F8, *D_006A5AA8;
extern f32 D_00731134, D_00731138;
extern void func_0013273C(void *, f32, f32, f32);
extern void func_0014D800(int);
extern int func_00131AB4(void *);
extern void func_00131A90(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0014E220(void);
extern void func_0014DD50(void);

void func_0014DAAC(void)
{
    if (start(cinema())) {
        D_00731134 = 0;
        D_00731138 = 0.08f;
    }
    /* matching device: retain the saved camera register */
    preserve_camera_register();
    /* matching device: split the state address lifetime */
    release_state_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_00731134 >= 1.0f) {
            D_00731134 = 1.0f;
        } else {
            D_00731134 += D_00731138;
            D_00731138 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0, -((1.0f - D_00731134) * 0.3f), 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        func_0014D800(0);
        if (D_00731134 >= 1.0f) {
            if (func_00131AB4(D_006A5AA8)) {
                func_00131A90(D_006A5AA8);
                func_0013296C(cinema(), func_0014E220);
            } else {
                func_0013296C(cinema(), func_0014DD50);
            }
        }
    }
}
