#include "cinema_state.h"

typedef struct { s128 words[2]; } CinemaName;

void CinemaState_setNext(CinemaState *, void (*)(void));
void *buttonHelp_getInstance(int);
void ButtonHelp_setText(void *, int, void *, int, float);
void ButtonHelp_setKind(void *, int);
void ButtonHelp_toggleText(void *);
int ButtonHelp_getLeftSpeed(void *);
int ButtonHelp_getRightSpeed(void *);
int MenuKeys_get(void *, int);
void CinemaClock_draw(void *, float, float, float);
s32 sound_play(const CinemaName *);
void soundScreen_showFrame(int);
void soundScreen_slideMenuIn(void);
void soundScreen_close(void);

extern char menuKeys[], D_006CB6D0[];
extern CinemaName D_006CB690, D_006CB6B0;
extern int D_0073112C, D_00731130;

/* Lets the player move through the film to the moment where the sound shall start, never before the last sound added. */
void soundScreen_chooseTime(void)
{
    CinemaName name;
    if (start(cinema())) {
        ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006CB6D0, 0, -2.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *input = menuKeys;
        void *pad = buttonHelp_getInstance(0);
        int back = ButtonHelp_getLeftSpeed(pad);
        int forward = ButtonHelp_getRightSpeed(buttonHelp_getInstance(0));
        if (MenuKeys_get(input, 0) == 5) {
            name = D_006CB690;
            sound_play(&name);
            CinemaState_setNext(cinema(), soundScreen_slideMenuIn);
        } else if (MenuKeys_get(input, 0) == 6) {
            name = D_006CB6B0;
            sound_play(&name);
            CinemaState_setNext(cinema(), soundScreen_close);
        } else if (MenuKeys_get(input, 0) == 10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (back > 0) {
            D_0073112C -= back;
            if (D_0073112C <= D_00731130)
                D_0073112C = D_00731130;
        } else if (forward > 0) {
            D_0073112C += forward;
            if (D_0073112C >= 0x383)
                D_0073112C = 0x383;
        }
    }
    if (in_phase(cinema(), 2))
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(D_0073112C);
        set_clock(D_0073112C);
    }
}
