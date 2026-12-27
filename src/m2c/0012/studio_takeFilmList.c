#include "cinema_state.h"

typedef struct { s128 name[2]; } CinemaName;

extern void *D_006A5AAC;
void CinemaState_setNext(CinemaState *, void (*)(void));
void screenFade_toBlack(float);
int screenFade_isBusy(void);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

extern const float D_006C65E0[], D_006C65E4[];
extern CinemaName D_006C65C0;
void *filmEffect_getInstance(int);
void FilmEffect_drawColor(void *, int, float, float, float, float);
int FilmList_getCount(void *);
void FilmList_setCount(void *, int);
void FilmList_resetFilm(void *, int);
void *getGameValues(void);
int Variables_getNumber(void *, CinemaName *);
void studio_chooseFilm(void);

/* Runs after the films were listed: fades to black, adds an entry for a new film and opens the list. */
void studio_takeFilmList(void)
{
    if (start(cinema()))
        screenFade_toBlack(scalar(D_006C65E0));
    release_state_register();
    if (in_phase(cinema(), 2)) {
        void *camera = filmEffect_getInstance(0);
        FilmEffect_drawColor(camera, 0, 0, 0, 0, scalar(D_006C65E4));
    }
    if (in_phase(cinema(), 3) && !screenFade_isBusy()) {
        int slot = FilmList_getCount(D_006A5AAC);
        void *text = getGameValues();
        CinemaName name = D_006C65C0;
        if (Variables_getNumber(text, &name) > 0) { __asm__ volatile(""); /* matching device: barrier */
            FilmList_resetFilm(D_006A5AAC, slot);
            FilmList_setCount(D_006A5AAC, slot + 1);
        }
        CinemaState_setNext(cinema(), studio_chooseFilm);
    }
}
