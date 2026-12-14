#include "cinema_state.h"

typedef struct Board Board;

void func_0013296C(CinemaState *, void (*)(void));
void func_0012EAAC(void);
void func_00151B38(Board *);
void func_001523A4(Board *, int, int);
signed char *func_0012FB3C(void *);

extern void *D_006A5AAC;
extern Board *D_0072F338;
extern Board *D_006A5BA0;
extern int D_0072F340;
extern int D_0072F334;

void func_0012E434(void)
{
    if (start(cinema())) {
        if (!D_0072F338) {
            Board *p = _Znwj(0x1A4);
            func_00151B38(p);
            D_0072F338 = p;
            if (p)
                D_006A5BA0 = p;
        }
        D_0072F340 = 0;
    }
    preserve_camera_register();
    release_state_register();
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3) && D_0072F340++ > 0) {
        signed char *p = func_0012FB3C(D_006A5AAC);
        func_001523A4(D_0072F338, p[0x7B], 2);
        D_0072F334 = p[0x7B];
        func_0013296C(cinema(), func_0012EAAC);
    }
}
