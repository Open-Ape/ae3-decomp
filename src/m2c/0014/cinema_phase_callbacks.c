#include "cinema_state.h"

void func_0013296C(CinemaState *, void (*)(void));
void func_0014BB08(void);
void func_0014CBF4(void);

extern const float D_006CB508[];
extern void *D_006A5AAC, *D_006A5AB4;
void func_0026CCF0(float);
void func_001306F0(void *);
int func_0026CC60(void);
void func_001309FC(void *, int);
void func_00130BE8(void *);
void func_00130944(void *);
int func_00126F60(void *);
void func_0014CEC0(void);
void func_0012EAAC(void);
void func_00288530(int);

extern const float D_006CB500[], D_006CB50C[];
extern char *D_006A59F8;
signed char *func_0012FB3C(void *);
void func_001305AC(void *);
void func_0026CD6C(float);
void func_0014D288(void);
void func_0014D3F8(void);

void func_0014CACC(void)
{
    if (start(cinema())) {
        func_001309FC(D_006A5AAC, func_0012FB3C(D_006A5AAC)[0x71]);
        func_00130BE8(D_006A5AAC);
        func_001305AC(D_006A5AAC);
        func_001306F0(D_006A5AAC);
        register const float *ptr asm("t7") = D_006CB500;
        __asm__("" : "+r"(ptr));
        func_0026CD6C(*ptr);
    }
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0014D288);
}

void func_0014CBF4(void)
{
    if (start(cinema()))
        func_00130944(D_006A5AAC);
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0014CACC);
}

void func_0014CCE4(void)
{
    if (start(cinema()))
        func_0014BB08();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0014CBF4);
}

void func_0014CDD0(void)
{
    if (start(cinema()))
        func_00130944(D_006A5AAC);
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0014CCE4);
}

void func_0014D100(void)
{
    if (start(cinema())) {
        register const float *ptr asm("t7") = D_006CB508;
        __asm__("" : "+r"(ptr));
        func_0026CCF0(*ptr);
    }
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 3)) {
        func_001306F0(D_006A5AAC);
        if (func_0026CC60()) return;
        func_001309FC(D_006A5AAC, 99);
        func_00130BE8(D_006A5AAC);
        func_00130944(D_006A5AAC);
        if (func_00126F60(D_006A5AB4))
            func_0013296C(cinema(), func_0014CEC0);
        else
            func_0013296C(cinema(), func_0012EAAC);
        func_00288530(15);
    }
}

void func_0014D288(void)
{
    if (start(cinema())) {
        register const float *ptr asm("t6") = D_006CB50C;
        __asm__("" : "+r"(ptr));
        char *obj = D_006A59F8;
        *(int *)(obj + 0x10) = 0;
        *(float *)(obj + 4) = *ptr;
#ifndef VERSION_SCPS_15096
        *(int *)(obj + 0x18) = 0;
#endif
    }
    /* Each lazy lookup can initialize the shared state. */
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0014D3F8);
}

extern void *D_006A5AA8;
extern int D_00731124;
void func_00131BAC(void *, int);
void func_0014F1F0(void);

void func_0014F0D4(void)
{
    if (start(cinema()))
        func_00131BAC(D_006A5AA8, D_00731124);
    cinema();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0014F1F0);
}
