#include "cinema_state.h"

extern int D_00730730;
extern s16 D_007306AA;
extern void *D_006A59F8;
extern const float D_006C9928[];

extern void *func_00497C90(int);
extern void func_00125E90(void *, int);
extern void func_0026CCF0(float);
extern void func_0013273C(void *, float, float, float);
extern void func_0013B238(int);
extern void func_0013B1BC(void);
extern void func_00288530(int);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0012EAAC(void);

void func_0013D600(void) {
    if (start(cinema())) {
        /* matching device: release s1 here so the later phase checks share the state address. */
        release_state_register();
        func_00125E90(func_00497C90(0), 8);
        /* matching device: form the full address in t7 before loading the float in the call slot. */
        register const float *value asm("t7") = D_006C9928;
        asm("" : "+r"(value));
        func_0026CCF0(*value);
        D_00730730 = 0;
    }
    if (in_phase(cinema(), 2)) {
        /* matching device: use a local to keep the constant load in the call slot. */
        unsigned one = 1;
        func_0013273C(D_006A59F8, 0.0f, 0.0f, one);
    }
    if (in_phase(cinema(), 3)) {
        func_0013B238(D_007306AA);
        if (D_00730730++ < 20) {
            return;
        }
        func_0013B1BC();
        func_00288530(15);
        func_0013296C(cinema(), func_0012EAAC);
    }
}
