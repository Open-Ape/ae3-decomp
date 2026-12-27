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
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void soundScreen_showFrame(int);
extern void _ZdlPv(void *);
extern void soundScreen_showSoundAdded(void);
extern void soundScreen_slideMenuIn(void);
extern void studioKeeper_setFrameSound(void *, int, int);
extern void WindowManager_setTextSize(MenuManager *, int, s128);

extern char menuKeys[];
extern void *D_006A5AA8;
extern CinemaName D_006CB780, D_006CB7A0, D_006CB7C0, D_006CB7E0, D_006CB800;
extern char D_006CB820[], D_006CB608[], D_006CB618[];
extern int D_00731124, D_0073112C;
extern u8 D_0073115C;
extern int D_00731160;
extern CinemaChoice *D_00731164;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Asks whether the chosen sound shall be used; yes puts it into the film at the chosen moment, no opens the list again. */
void soundScreen_askUseSound(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00731160 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006CB780, sizeof(*key));
        WindowManager_showMessage(m, D_00731160, D_006CB608, D_006CB820, key);
        WindowManager_setTextStays(m, D_00731160, 1);
        WindowManager_setTextSize(m, D_00731160, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00731164 = item;
        YesNoAnswers_load(item, 6, 1, 0);
        YesNoAnswers_setOffset(D_00731164, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00731164, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CB618, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_0073115C = 0;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == (void *)5) {
            D_0073115C = 1;
            WindowManager_close(m, D_00731160);
            if (YesNoAnswers_isYes(D_00731164)) {
                name = D_006CB7A0;
                sound_play(&name);
                studioKeeper_setFrameSound(D_006A5AA8, D_0073112C, D_00731124);
                CinemaState_setNext(cinema(), soundScreen_showSoundAdded);
            } else {
                CinemaState_setNext(cinema(), soundScreen_slideMenuIn);
            }
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_00731164, 1, 0.2f);
            name = D_006CB7C0;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_00731164, 0, 0.2f);
            name = D_006CB7E0;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_00731164, 1, 0.2f);
            name = D_006CB800;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00731164);
    }
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(D_0073112C);
        YesNoAnswers_update(D_00731164);
        if (D_0073115C) {
            CinemaChoice *item = D_00731164;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
