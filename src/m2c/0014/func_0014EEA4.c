#include "cinema_state.h"

extern u8 D_00731154;
extern f32 D_00731158;
extern void *D_006A59F8, *D_00731128;
extern int D_0073112C;
extern void func_0013273C(void *, f32, f32, f32);
extern void func_0049A2FC(void *, f32);
extern void func_0014D800(int);
extern void func_00499C14(void *, int);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0014F0D4(void);

void func_0014EEA4(void)
{
    if (start(cinema())) {
        D_00731154 = 0;
        D_00731158 = 0.004f;
    }
    /* matching device: separate state address lifetimes */
    release_state_register();
    /* matching device: separate state address lifetimes */
    preserve_camera_register();
    if (in_phase(cinema(), 0)) {
        if (D_00731158 >= 0.999f) {
            D_00731158 = 1.0f;
            D_00731154 = 1;
        } else {
            D_00731158 *= 1.18f;
        }
    }
    if (in_phase(cinema(), 2)) {
        u32 x = 0;
        func_0013273C(D_006A59F8, x, 0.0f, 1.0f);
        func_0049A2FC(D_00731128, D_00731158);
    }
    if (in_phase(cinema(), 3)) {
        func_0014D800(D_0073112C);
        if (D_00731154) {
            func_00499C14(D_00731128, 1);
            func_0013296C(cinema(), func_0014F0D4);
        }
    }
}
