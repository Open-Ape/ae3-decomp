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

extern const float D_006C67C8[], D_006C67CC[];
void *func_00498A38(int);
void func_0038D0A8(void *, int, float, float, float, float);
int func_0012FAB8(void *);
void func_0012FAC0(void *, int);
void func_00129784(void);

void func_001294B0(void)
{
    if (start(cinema()))
        func_0026CCF0(scalar(D_006C67C8));
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 2)) {
        void *camera = func_00498A38(0);
        func_0038D0A8(camera, 0, 0, 0, 0, scalar(D_006C67CC));
    }
    if (in_phase(cinema(), 3) && !func_0026CC60()) {
        int slot = func_0012FAB8(D_006A5AAC);
        func_0012FAC0(D_006A5AAC, slot);
        func_0013296C(cinema(), func_00129784);
    }
}
