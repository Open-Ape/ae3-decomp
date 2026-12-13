#include "cinema_state.h"

extern void *D_006A5AAC;
void func_0013296C(CinemaState *, void (*)(void));
void func_0026CCF0(float);
int func_0026CC60(void);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

extern const float D_006C9A48[];
void *func_00498AB8(int);
void func_001238A4(void *);
signed char *func_0012FB3C(void *);
void func_0013EEF0(void);
void func_0013E960(void);

void func_0013E7F4(void)
{
    if (start(cinema()))
        func_0026CCF0(scalar(D_006C9A48));
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 3)) {
        func_001238A4(func_00498AB8(0));
        if (func_0026CC60()) return;
        if (func_0012FB3C(D_006A5AAC)[0x6F] == 4)
            func_0013296C(cinema(), func_0013EEF0);
        else
            func_0013296C(cinema(), func_0013E960);
    }
}
