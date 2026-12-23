#include "cinema_state.h"

typedef struct { u8 pad[0xC]; signed char *info; } Save;

extern Save *D_006A5AAC;
extern void *D_006A5AA8;
extern _Bool D_0072F1D4;
void func_0013296C(CinemaState *, void (*)(void));
void func_00131870(void *, int);
int func_00131920(void *);
signed char *func_0012FB3C(void *);
long strlen(); /* unprototyped: keeps the call instead of the builtin *s == 0 test. The function
                  returns a 32-bit length; matching device: declared with 64 bits here. */
void func_00127134(void);
void func_0012C534(void);
void func_0012E2D0(void);

void func_00128D3C(void)
{
    if (start(cinema())) {
        if (D_0072F1D4)
            func_00131870(D_006A5AA8, 0);
        else
            func_00131870(D_006A5AA8, D_006A5AAC->info[0x70]);
    }
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 3) && func_00131920(D_006A5AA8)) {
        if (strlen((void *)func_0012FB3C(D_006A5AAC) + 4) == 0)
            func_0013296C(cinema(), func_00127134);
        else if (D_0072F1D4)
            func_0013296C(cinema(), func_0012C534);
        else
            func_0013296C(cinema(), func_0012E2D0);
    }
}
