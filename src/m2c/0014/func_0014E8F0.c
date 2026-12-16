#include "cinema_state.h"

extern u8 D_0073114C;
extern f32 D_00731150;
extern void *D_006A59F8, *D_00731128;
extern int D_0073112C;
extern void func_0013273C(void *, f32, f32, f32);
extern void func_0049A2FC(void *, f32);
extern void func_0014D800(int);
extern void func_00499C14(void *, int);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0014EB28(void);

void func_0014E8F0(void)
{
    if (start(cinema())) {
        D_00731150 = 1.0f;
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_00499C14(D_00731128, 0);
        D_0073114C = 0;
    }
    /* matching device: split the state address lifetime */
    release_state_register();
    /* matching device: retain the saved camera register */
    preserve_camera_register();
    if (in_phase(cinema(), 0)) {
        if (D_00731150 <= 0.001f) {
            D_00731150 = 0.0f;
            D_0073114C = 1;
        } else {
            D_00731150 *= 0.82f;
        }
    }
    if (in_phase(cinema(), 2)) {
        /* matching device: split the state address lifetime */
        release_state_register();
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0049A2FC(D_00731128, D_00731150);
        func_0014D800(D_0073112C);
        /* matching device: end this phase before the next state test. */
        int done = 0;
        do {} while (done);
    }
    if (in_phase(cinema(), 3)) {
        if (D_0073114C) {
            func_0013296C(cinema(), func_0014EB28);
        }
    }
}
