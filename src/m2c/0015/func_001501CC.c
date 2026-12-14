#include "cinema_state.h"

void func_0013296C(CinemaState *, void (*)(void));
void func_0026CCF0(float);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

typedef struct Panel Panel;
extern int D_0073117C;
extern void *D_006A59F8, *D_0073112C;
extern Panel *D_00731128;
extern const float D_006CB9B4[];
void *func_00497C90(int);
void func_00125E90(void *, int);
void func_0013273C(void *, float, float, float);
void func_0014D800(void *);
void func_00499B8C(Panel *);
void _ZdlPv(void *);
void func_0014D784(void);
void func_00288530(int);
void func_0012EAAC(void);

void func_001501CC(void)
{
    if (start(cinema())) {
        preserve_camera_register();
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(scalar(D_006CB9B4));
        D_0073117C = 0;
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0014D800(D_0073112C);
    }
    if (in_phase(cinema(), 3) && D_0073117C++ >= 20) {
        Panel *panel;
        release_state_register();
        panel = D_00731128;
        if (panel) {
            func_00499B8C(panel);
            _ZdlPv(panel);
            D_00731128 = 0;
        }
        func_0014D784();
        func_00288530(15);
        func_0013296C(cinema(), func_0012EAAC);
    }
}
