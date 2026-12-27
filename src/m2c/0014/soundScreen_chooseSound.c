#include "cinema_state.h"

typedef struct Panel Panel;
typedef struct { s128 name[2]; } CinemaName;

void CinemaState_setNext(CinemaState *, void (*)(void));
void *buttonHelp_getInstance(int);
void ButtonHelp_setText(void *, int, void *, int, float);
void ButtonHelp_setKind(void *, int);
void ButtonHelp_toggleText(void *);
int MenuKeys_get(void *, int);
int SoundMenu_getSound(Panel *);
void SoundMenu_showPage(Panel *, int);
void SoundMenu_update(Panel *);
void SoundMenu_draw(Panel *, float);
void CinemaClock_draw(void *, float, float, float);
void sound_play(CinemaName *);
void soundScreen_showFrame(int);
void soundScreen_slideMenuOut(void);
void soundScreen_showTimePrompt(void);

extern char menuKeys[], D_006CB618[];
extern CinemaName D_006CB700, D_006CB720, D_006CB740;
extern Panel *D_00731128;
extern int D_00731124;
extern int D_0073112C;

/* Lets the player choose a sound effect from the list; a buzzer sounds if the entry is still locked. */
void soundScreen_chooseSound(void)
{
    CinemaName name;
    if (start(cinema())) {
        /* matching device: split both s1 lifetimes before starting the panel. */
        release_state_register();
        release_state_register();
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CB618, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 7);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (MenuKeys_get(menuKeys, 0) == 5) {
            int r = SoundMenu_getSound(D_00731128);
            D_00731124 = r;
            if (r) {
                name = D_006CB700;
                sound_play(&name);
                CinemaState_setNext(cinema(), soundScreen_slideMenuOut);
            } else {
                name = D_006CB720;
                sound_play(&name);
            }
        } else if (MenuKeys_get(menuKeys, 0) == 6) {
            name = D_006CB740;
            sound_play(&name);
            SoundMenu_showPage(D_00731128, 1);
            CinemaState_setNext(cinema(), soundScreen_showTimePrompt);
        } else if (MenuKeys_get(menuKeys, 0) == 10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else {
            SoundMenu_update(D_00731128);
        }

    }
    if (in_phase(cinema(), 2)) {
        f32 zero = 0.0f;
        CinemaClock_draw(D_006A59F8, zero, zero, 1.0f);
        if (D_00731128)
            SoundMenu_draw(D_00731128, zero);
    }

    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(D_0073112C);
        set_clock(D_0073112C);
    }
}
