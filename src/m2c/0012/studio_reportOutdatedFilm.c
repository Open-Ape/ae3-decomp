#include "cinema_state.h"

void CinemaState_setNext(CinemaState *, void (*)(void));
void screenFade_toBlack(float);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

typedef struct Label Label;
extern int D_0072F1E8;
extern void *D_006A5A9C;
extern const float D_006C6794[];
extern char D_006C66F8[], D_006C6750[];
void CinemaFiles_closeSaveLoad(void *);
void *filmEffect_getInstance(int);
void FilmEffect_drawColor(void *, int, float, float, float, float);
Label *debugText_get(void);
void DebugText_moveTo(Label *, int, int);
void DebugText_print(Label *, char *);
void studio_enter(void);

/* Shows a debug message for 180 pictures when the loaded film has an old data format, then starts the studio again. */
void studio_reportOutdatedFilm(void)
{
    if (start(cinema())) {
        release_state_register();
        screenFade_toBlack(0.0f);
        CinemaFiles_closeSaveLoad(D_006A5A9C);
        D_0072F1E8 = 0;
    }
    if (in_phase(cinema(), 2)) {
        void *camera = filmEffect_getInstance(0);
        FilmEffect_drawColor(camera, 0, 0.0f, 0.0f, 0.0f, scalar(D_006C6794));
        DebugText_moveTo(debugText_get(), 0x20, 0x80);
        DebugText_print(debugText_get(), D_006C66F8);
        DebugText_moveTo(debugText_get(), 0x20, 0x90);
        DebugText_print(debugText_get(), D_006C6750);
    }
    if (in_phase(cinema(), 3) && D_0072F1E8++ >= 180)
        CinemaState_setNext(cinema(), studio_enter);
}
