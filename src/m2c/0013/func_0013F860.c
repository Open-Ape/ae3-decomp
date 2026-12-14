#include "cinema_state.h"

void func_0013296C(CinemaState *, void (*)(void));
void func_001329F4(CinemaState *, int);
void func_0026CCF0(float);
void *func_00497C90(int);
void func_00125F60(void *, int, void *, int, float);
void func_00125E90(void *, int);
void func_0012FB34(void *, int);
int func_0012FB04(void *);
void func_0012FB0C(void *, int, int);
void func_0012FAC0(void *, int);
void func_001317A4(void *, int);
void func_00288530(int);
void func_00118EDC(void *);
void func_0012EAAC(void);

extern void *D_006A5A9C, *D_006A5AA8, *D_006A5AAC;
extern char D_006C9B30[];
extern int D_007307B4;

void func_0013F860(void)
{
    if (start(cinema())) {
        preserve_camera_register();
        release_state_register();
        func_00125F60(func_00497C90(0), 0, D_006C9B30, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_007307B4 = 0;
    }
    cinema();
    if (in_phase(cinema(), 3) && D_007307B4++ >= 20) {
        func_0012FB34(D_006A5AAC, 0);
        func_0012FB0C(D_006A5AAC, 0, func_0012FB04(D_006A5AAC));
        func_0012FAC0(D_006A5AAC, 1);
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_00288530(15);
        func_00118EDC(D_006A5A9C);
        func_0013296C(cinema(), func_0012EAAC);
    }
}
