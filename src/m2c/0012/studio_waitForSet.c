#include "cinema_state.h"

typedef struct { u8 pad[0xC]; signed char *info; } Save;

extern Save *D_006A5AAC;
extern void *D_006A5AA8;
extern _Bool D_0072F1D4;
void CinemaState_setNext(CinemaState *, void (*)(void));
void studioKeeper_requestSet(void *, int);
int studioKeeper_applyLoadedSet(void *);
signed char *FilmList_getCurrentFilm(void *);
long strlen(); /* unprototyped: keeps the call instead of the builtin *s == 0 test. The function
                  returns a 32-bit length; matching device: declared with 64 bits here. */
void studio_enter(void);
void cinemaTitle_update(void);
void cinemaMenu_loadFiles(void);

/* Loads the set of the film and waits for it, then opens the studio menu, or the title screen after going back; an
 * empty title starts the studio again. */
void studio_waitForSet(void)
{
    if (start(cinema())) {
        if (D_0072F1D4)
            studioKeeper_requestSet(D_006A5AA8, 0);
        else
            studioKeeper_requestSet(D_006A5AA8, D_006A5AAC->info[0x70]);
    }
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 3) && studioKeeper_applyLoadedSet(D_006A5AA8)) {
        if (strlen((void *)FilmList_getCurrentFilm(D_006A5AAC) + 4) == 0)
            CinemaState_setNext(cinema(), studio_enter);
        else if (D_0072F1D4)
            CinemaState_setNext(cinema(), cinemaTitle_update);
        else
            CinemaState_setNext(cinema(), cinemaMenu_loadFiles);
    }
}
