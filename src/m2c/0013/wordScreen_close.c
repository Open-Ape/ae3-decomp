#include "cinema_state.h"

extern int D_00730730;
extern s16 D_007306AA;
extern const float D_006C9928[];

extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setKind(void *, int);
extern void screenFade_toBlack(float);
extern void CinemaClock_draw(void *, float, float, float);
extern void wordScreen_showFrame(int);
extern void wordScreen_unloadCast(void);
extern void spriteLayers_delete(int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void cinemaMenu_open(void);

/* Last state of the screen for spoken lines: fades out, releases the actors and returns to the studio menu. */
void wordScreen_close(void) {
    if (start(cinema())) {
        /* matching device: release s1 here so the later phase checks share the state address. */
        release_state_register();
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        /* matching device: form the full address in t7 before loading the float in the call slot. */
        register const float *value asm("t7") = D_006C9928;
        asm("" : "+r"(value));
        screenFade_toBlack(*value);
        D_00730730 = 0;
    }
    if (in_phase(cinema(), 2)) {
        /* matching device: use a local to keep the constant load in the call slot. */
        unsigned one = 1;
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, one);
    }
    if (in_phase(cinema(), 3)) {
        wordScreen_showFrame(D_007306AA);
        if (D_00730730++ < 20) {
            return;
        }
        wordScreen_unloadCast();
        spriteLayers_delete(15);
        CinemaState_setNext(cinema(), cinemaMenu_open);
    }
}
