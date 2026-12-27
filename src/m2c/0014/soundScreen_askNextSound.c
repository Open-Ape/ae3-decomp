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
extern void soundScreen_showTimePrompt(void);
extern void soundScreen_close(void);
extern s8 *FilmList_getCurrentFilm(void *);
extern void WindowManager_setTextSize(MenuManager *, int, s128);

extern char menuKeys[];
extern void *D_006A5AAC;
extern CinemaName D_006CB8A0, D_006CB8C0, D_006CB8E0, D_006CB900, D_006CB920;
extern char D_006CB940[], D_006CB608[], D_006CB618[];
extern int D_00731130, D_0073112C;
extern u8 D_0073116C;
extern int D_00731170;
extern CinemaChoice *D_00731174;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

/* Asks whether another sound effect shall follow; no marks the sounds of the film as done and leaves the screen. */
void soundScreen_askNextSound(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00731170 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006CB8A0, sizeof(*key));
        WindowManager_showMessage(m, D_00731170, D_006CB608, D_006CB940, key);
        WindowManager_setTextStays(m, D_00731170, 1);
        WindowManager_setTextSize(m, D_00731170, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00731174 = item;
        YesNoAnswers_load(item, 6, 1, 0);
        YesNoAnswers_setOffset(D_00731174, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00731174, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CB618, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_0073116C = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006CB8C0;
            sound_play(&name);
            D_0073116C = 1;
            if (YesNoAnswers_isYes(D_00731174)) {
                D_00731130 = D_0073112C;
                WindowManager_close(m, D_00731170);
                CinemaState_setNext(cinema(), soundScreen_showTimePrompt);
            } else {
                D_00731130 = D_0073112C;
                WindowManager_close(m, D_00731170);
                CinemaState_setNext(cinema(), soundScreen_close);
                FilmList_getCurrentFilm(D_006A5AAC)[0x84] = 1;
            }
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_00731174, 1, 0.2f);
            name = D_006CB8E0;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_00731174, 0, 0.2f);
            name = D_006CB900;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_00731174, 1, 0.2f);
            name = D_006CB920;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00731174);
    }
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(D_0073112C);
        YesNoAnswers_update(D_00731174);
        if (D_0073116C) {
            CinemaChoice *item = D_00731174;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
