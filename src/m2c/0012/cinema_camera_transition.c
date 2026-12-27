#include "cinema_state.h"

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

extern const float D_006C67C8[], D_006C67CC[];
void *filmEffect_getInstance(int);
void FilmEffect_drawColor(void *, int, float, float, float, float);
int FilmList_getCount(void *);
void FilmList_setCount(void *, int);
void theater_chooseFilm(void);

/* Runs after the films were listed: fades to black and opens the list of the theater. */
void theater_takeFilmList(void)
{
    if (start(cinema()))
        screenFade_toBlack(scalar(D_006C67C8));
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 2)) {
        void *camera = filmEffect_getInstance(0);
        FilmEffect_drawColor(camera, 0, 0, 0, 0, scalar(D_006C67CC));
    }
    if (in_phase(cinema(), 3) && !screenFade_isBusy()) {
        int slot = FilmList_getCount(D_006A5AAC);
        FilmList_setCount(D_006A5AAC, slot);
        CinemaState_setNext(cinema(), theater_chooseFilm);
    }
}
