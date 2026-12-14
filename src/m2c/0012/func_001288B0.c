#include "cinema_state.h"

void func_0013296C(CinemaState *, void (*)(void));
void func_0026CCF0(float);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

typedef struct Label Label;
extern int D_0072F1E8;
extern void *D_006A5A9C;
extern const float D_006C6794[];
extern char D_006C66F8[], D_006C6750[];
void func_00118EDC(void *);
void *func_00498A38(int);
void func_0038D0A8(void *, int, float, float, float, float);
Label *func_0015DA88(void);
void func_0015DAD8(Label *, int, int);
void func_0015DAE8(Label *, char *);
void func_00127134(void);

void func_001288B0(void)
{
    if (start(cinema())) {
        release_state_register();
        func_0026CCF0(0.0f);
        func_00118EDC(D_006A5A9C);
        D_0072F1E8 = 0;
    }
    if (in_phase(cinema(), 2)) {
        void *camera = func_00498A38(0);
        func_0038D0A8(camera, 0, 0.0f, 0.0f, 0.0f, scalar(D_006C6794));
        func_0015DAD8(func_0015DA88(), 0x20, 0x80);
        func_0015DAE8(func_0015DA88(), D_006C66F8);
        func_0015DAD8(func_0015DA88(), 0x20, 0x90);
        func_0015DAE8(func_0015DA88(), D_006C6750);
    }
    if (in_phase(cinema(), 3) && D_0072F1E8++ >= 180)
        func_0013296C(cinema(), func_00127134);
}
