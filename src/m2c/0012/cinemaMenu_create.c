#include "cinema_state.h"

typedef struct Board Board;

void CinemaState_setNext(CinemaState *, void (*)(void));
void cinemaMenu_open(void);
void CinemaMenu_construct(Board *);
void CinemaMenu_setUnlockLevel(Board *, int, int);
signed char *FilmList_getCurrentFilm(void *);

extern void *D_006A5AAC;
extern Board *D_0072F338;
extern Board *D_006A5BA0;
extern int D_0072F340;
extern int D_0072F334;

/* Second step of the studio's icon menu: builds the menu object and gives it the icons that the current film has
 * unlocked so far. */
void cinemaMenu_create(void)
{
    if (start(cinema())) {
        if (!D_0072F338) {
            Board *p = _Znwj(0x1A4);
            CinemaMenu_construct(p);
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
        signed char *p = FilmList_getCurrentFilm(D_006A5AAC);
        CinemaMenu_setUnlockLevel(D_0072F338, p[0x7B], 2);
        D_0072F334 = p[0x7B];
        CinemaState_setNext(cinema(), cinemaMenu_open);
    }
}
