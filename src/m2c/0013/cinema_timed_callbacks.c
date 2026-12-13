#include "cinema_state.h"

void func_0013296C(CinemaState *, void (*)(void));
void func_0026CCF0(float);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

extern int D_00730698;
extern unsigned char D_006326B0;
extern void *D_00730454, *D_006A5AA0, *D_006A5AA4;
extern int D_00730474;
extern const float D_006C94C8[], D_006C94CC[];
void *func_00497C90(int);
void func_00125E90(void *, int);
void func_00133D8C(void *);
void func_001158EC(void *, float);
void func_001179A8(void *, int);
void func_00133D10(void);
void func_00288530(int);
void func_0012E614(void);

void func_0013AEB0(void)
{
    if (start(cinema())) {
        preserve_camera_register();
        release_state_register();
        func_00125E90(func_00497C90(0), 8);
        if (!D_006326B0)
            func_0026CCF0(scalar(D_006C94C8));
        D_00730698 = 0;
    }
    if (in_phase(cinema(), 3)) {
        func_00133D8C(D_00730454);
        if (D_00730698++ < 20) return;
        func_001158EC(D_006A5AA0, scalar(D_006C94CC));
        func_001179A8(D_006A5AA4, D_00730474);
        func_00133D10();
        func_00288530(16);
        func_0013296C(cinema(), func_0012E614);
    }
}
