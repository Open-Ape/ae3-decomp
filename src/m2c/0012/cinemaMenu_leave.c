#include "cinema_state.h"

extern void *D_0072F338, *D_006A5A9C;
extern int D_0072F33C;
extern void CinemaMenu_destruct(void *);
extern void _ZdlPv(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void theater_enter(void);
extern void cinemaTitle_update(void);
extern void CinemaFiles_closeStudio(void *);

/* Last step of the studio menu: frees the menu and its pack directory and goes to the title screen or to the theater. */
void cinemaMenu_leave(void)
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
            CinemaMenu_destruct(p);
            _ZdlPv(p);
        }
        switch (D_0072F33C) {
        case 1:
            CinemaState_setNext(cinema(), cinemaTitle_update);
            break;
        case 2:
            CinemaState_setNext(cinema(), theater_enter);
            break;
        default:
            return;
        }
        CinemaFiles_closeStudio(D_006A5A9C);
    }
}
