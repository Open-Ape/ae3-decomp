#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_setTextStays(MenuManager *, int, int);
extern void WindowManager_close(MenuManager *, int);
extern void YesNoAnswers_construct(CinemaChoice *);
extern void YesNoAnswers_destruct(CinemaChoice *);
extern void YesNoAnswers_load(CinemaChoice *, int, int, int);
extern void YesNoAnswers_setOffset(CinemaChoice *, s128);
extern void YesNoAnswers_choose(CinemaChoice *, int, float);
extern int YesNoAnswers_isYes(CinemaChoice *);
extern void YesNoAnswers_update(CinemaChoice *);
extern void YesNoAnswers_draw(CinemaChoice *);
extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void studioKeeper_clearSounds(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void soundScreen_showFrame(int);
extern void _ZdlPv(void *);
extern void soundScreen_showTimePrompt(void);
extern void soundScreen_close(void);

extern char menuKeys[];
extern void *D_006A5AA8;
extern CinemaName D_006CB550, D_006CB570, D_006CB590, D_006CB5B0, D_006CB5D0;
extern char D_006CB5F0[], D_006CB608[], D_006CB618[];
extern int D_0073113C;
extern u8 D_00731140;
extern CinemaChoice *D_00731144;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Asks whether the existing sound effects of the film may be thrown away; yes empties the track, no leaves the screen. */
void soundScreen_askClearSounds(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_0073113C = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006CB550, sizeof(*key));
        WindowManager_showMessage(m, D_0073113C, D_006CB608, D_006CB5F0, key);
        WindowManager_setTextStays(m, D_0073113C, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00731144 = item;
        YesNoAnswers_load(D_00731144, 15, 1, 0);
        YesNoAnswers_setOffset(D_00731144, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00731144, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CB618, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_00731140 = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9 && MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006CB570;
            sound_play(&name);
            WindowManager_close(m, D_0073113C);
            D_0073113C = -1;
            D_00731140 = 1;
            if (YesNoAnswers_isYes(D_00731144)) {
                studioKeeper_clearSounds(D_006A5AA8);
                CinemaState_setNext(cinema(), soundScreen_showTimePrompt);
            } else {
                CinemaState_setNext(cinema(), soundScreen_close);
            }
        }
        if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_00731144, 1, 0.2f);
            name = D_006CB590;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_00731144, 0, 0.2f);
            name = D_006CB5B0;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_00731144, 1, 0.2f);
            name = D_006CB5D0;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00731144);
    }
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(0);
        YesNoAnswers_update(D_00731144);
        if (D_00731140) {
            CinemaChoice *item = D_00731144;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
