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

extern const float D_006C9A48[];
void *filmSave_getInstance(int);
void FilmSave_watchCard(void *);
signed char *FilmList_getCurrentFilm(void *);
void saveMessages_refuseBrokenSlot(void);
void saveMessages_askSave(void);

/* Fades out the list of places and goes on to the question about saving, or to a refusal if the chosen file is broken. */
void saveMessages_leaveSlotList(void)
{
    if (start(cinema()))
        screenFade_toBlack(scalar(D_006C9A48));
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 3)) {
        FilmSave_watchCard(filmSave_getInstance(0));
        if (screenFade_isBusy()) return;
        if (FilmList_getCurrentFilm(D_006A5AAC)[0x6F] == 4)
            CinemaState_setNext(cinema(), saveMessages_refuseBrokenSlot);
        else
            CinemaState_setNext(cinema(), saveMessages_askSave);
    }
}
