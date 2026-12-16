#include "cinema_state.h"

extern void *D_006A59F8, *D_006A5AAC, *D_006A5AB4;
extern u8 D_00699D38[];
extern int D_00731110;
extern u8 D_00731114;

extern void *func_0038AA78(void *, int);
extern void func_0013273C(void *, float, float, float);
extern int func_00126F60(void *);
extern void func_0014C644(void);
extern int func_001306F0(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0014D100(void);

void func_0014D3F8(void)
{
    if (start(cinema())) {
        D_00731110 = -1;
        D_00731114 = 0;
    }
    /* matching device: saved register lifetime */
    preserve_camera_register();
    /* matching device: saved register lifetime */
    release_state_register();
    if (in_phase(cinema(), 1)) {
        if (func_0038AA78(D_00699D38, 0) == (void *)5)
            D_00731114 = !D_00731114;
        else if (func_0038AA78(D_00699D38, 0) == (void *)9)
            func_0013296C(cinema(), func_0014D100);
    }
    if (in_phase(cinema(), 2)) {
        if (D_00731114)
            func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        if (func_00126F60(D_006A5AB4))
            func_0014C644();
    }
    if (in_phase(cinema(), 3)) {
        if (D_00731110 == -1) {
            if (func_001306F0(D_006A5AAC))
                D_00731110 = 30;
        } else {
            func_001306F0(D_006A5AAC);
            if (D_00731110 == 0)
                func_0013296C(cinema(), func_0014D100);
            D_00731110--;
        }
    }
}
