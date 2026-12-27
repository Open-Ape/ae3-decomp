#include "cinema_state.h"

extern void *D_006A5AA8, *D_00731128;
extern int D_0073112C, D_00731130;
void studioKeeper_showAuditionRoom(void *, int);
void CinemaState_showScene(CinemaState *, int);
void screenFade_fromBlack(float);
void spriteLayers_create(int, int, int);
void soundScreen_loadCast(void);
void SoundMenu_construct(void *);
void soundScreen_showFrame(int);
void soundScreen_slideClockIn(void);
void CinemaState_setNext(CinemaState *, void (*)(void));

/* First step of adding sound effects to a film: resets the time, loads the monkeys and creates the list of sounds. */
void soundScreen_open(void) {
    if (start(cinema())) {
        void *p;
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        D_0073112C = D_00731130 = 0;
        screenFade_fromBlack(0.3f);
        spriteLayers_create(15, 16, 0);
        set_clock(0);
        soundScreen_loadCast();
        D_00731128 = 0;
        p = _Znwj(0x38);
        SoundMenu_construct(p);
        D_00731128 = p;
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(0);
        CinemaState_setNext(cinema(), soundScreen_slideClockIn);
    }
}
