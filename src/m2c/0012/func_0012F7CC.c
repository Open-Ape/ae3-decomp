#include "cinema_state.h"

extern void *D_0072F338, *D_006A5A9C;
extern int D_0072F33C;
extern void func_001520E0(void *);
extern void _ZdlPv(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_00129148(void);
extern void func_0012C534(void);
extern void func_00118D84(void *);

void func_0012F7CC(void)
{
    CinemaState *state = cinema();
    /* matching device: clear the byte as a boolean to preserve the cached state address */
    if (state->pending)
        *(_Bool *)&state->pending = 0;
    /* The three earlier phases also acquire the lazy singleton. */
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        void *p = D_0072F338;
        if (p) {
            func_001520E0(p);
            _ZdlPv(p);
        }
        switch (D_0072F33C) {
        case 1:
            func_0013296C(cinema(), func_0012C534);
            break;
        case 2:
            func_0013296C(cinema(), func_00129148);
            break;
        default:
            return;
        }
        func_00118D84(D_006A5A9C);
    }
}
