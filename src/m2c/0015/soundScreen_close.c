#include "cinema_state.h"

void CinemaState_setNext(CinemaState *, void (*)(void));
void screenFade_toBlack(float);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

typedef struct Panel Panel;
extern int D_0073117C;
extern void *D_0073112C;
extern Panel *D_00731128;
extern const float D_006CB9B4[];
void *buttonHelp_getInstance(int);
void ButtonHelp_setKind(void *, int);
void CinemaClock_draw(void *, float, float, float);
void soundScreen_showFrame(void *);
void SoundMenu_destruct(Panel *);
void _ZdlPv(void *);
void soundScreen_unloadCast(void);
void spriteLayers_delete(int);
void cinemaMenu_open(void);

/* Last step of the sound screen: fades to black, frees the list and the monkeys after 20 frames and returns to the
 * studio menu. */
void soundScreen_close(void)
{
    if (start(cinema())) {
        preserve_camera_register();
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(scalar(D_006CB9B4));
        D_0073117C = 0;
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        soundScreen_showFrame(D_0073112C);
    }
    if (in_phase(cinema(), 3) && D_0073117C++ >= 20) {
        Panel *panel;
        release_state_register();
        panel = D_00731128;
        if (panel) {
            SoundMenu_destruct(panel);
            _ZdlPv(panel);
            D_00731128 = 0;
        }
        soundScreen_unloadCast();
        spriteLayers_delete(15);
        CinemaState_setNext(cinema(), cinemaMenu_open);
    }
}
