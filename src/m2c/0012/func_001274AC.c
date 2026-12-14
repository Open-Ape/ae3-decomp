#include "cinema_state.h"

typedef struct { s128 name[2]; } CinemaName;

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

extern const float D_006C65E0[], D_006C65E4[];
extern CinemaName D_006C65C0;
void *func_00498A38(int);
void func_0038D0A8(void *, int, float, float, float, float);
int func_0012FAB8(void *);
void func_0012FAC0(void *, int);
void func_0012FB50(void *, int);
void *func_002716BC(void);
int func_003713F8(void *, CinemaName *);
void func_001277A8(void);

void func_001274AC(void)
{
    if (start(cinema()))
        func_0026CCF0(scalar(D_006C65E0));
    release_state_register();
    if (in_phase(cinema(), 2)) {
        void *camera = func_00498A38(0);
        func_0038D0A8(camera, 0, 0, 0, 0, scalar(D_006C65E4));
    }
    if (in_phase(cinema(), 3) && !func_0026CC60()) {
        int slot = func_0012FAB8(D_006A5AAC);
        void *text = func_002716BC();
        CinemaName name = D_006C65C0;
        if (func_003713F8(text, &name) > 0) { __asm__ volatile(""); /* matching device: barrier */
            func_0012FB50(D_006A5AAC, slot);
            func_0012FAC0(D_006A5AAC, slot + 1);
        }
        func_0013296C(cinema(), func_001277A8);
    }
}
