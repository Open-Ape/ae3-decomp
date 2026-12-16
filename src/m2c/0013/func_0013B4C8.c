#include "cinema_state.h"

extern void *D_006A59F8, *D_006A5AB0;
extern f32 D_007306F0, D_007306F4;
extern void func_0013273C(void *, f32, f32, f32);
extern void func_0013B238(int);
extern void func_00116260(void *);
extern int D_007306A4;
extern s16 D_007306A8[2];
extern u8 D_007306EC;
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013BC54(void);
extern void func_0013B784(void);

void func_0013B4C8(void)
{
    if (start(cinema())) {
        D_007306F0 = 0;
        D_007306F4 = 0.08f;
    }
    /* matching device: split the state address lifetime */
    release_state_register();
    /* matching device: retain the saved camera register */
    preserve_camera_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_007306F0 >= 1.0f) {
            D_007306F0 = 1.0f;
        } else {
            D_007306F0 += D_007306F4;
            D_007306F4 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        /* matching device: end the previous state address lifetime at the loop boundary. */
        int zero = 0;
        do {
            release_state_register();
            func_0013273C(D_006A59F8, 0.0f, -((1.0f - D_007306F0) * 0.3f), 1.0f);
        } while (zero);
    }
    if (in_phase(cinema(), 3)) {
        func_0013B238(0);
        if (D_007306F0 >= 1.0f) {
            D_007306A4 = 0;
            D_007306A8[0] = 0;
            D_007306A8[1] = 0;
            if (D_007306EC) {
                func_00116260(D_006A5AB0);
                func_0013296C(cinema(), func_0013BC54);
            } else {
                func_0013296C(cinema(), func_0013B784);
            }
        }
    }
}
