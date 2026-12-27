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
extern void wordScreen_showFrame(int);
extern void _ZdlPv(void *);
extern void wordScreen_chooseLineStart(void);
extern void wordScreen_close(void);
extern s8 *FilmList_getCurrentFilm(void *);
extern void WindowManager_setTextSize(MenuManager *, int, s128);

extern char menuKeys[];
extern void *D_006A5AAC;
extern CinemaName D_006C9810, D_006C9830, D_006C9850, D_006C9870, D_006C9890;
extern char D_006C98B0[], D_006C95B0[], D_006C95C0[];
typedef struct { s16 current, next; } CuePair;
extern CuePair D_007306A8;
extern u8 D_00730720;
extern int D_00730724;
extern CinemaChoice *D_00730728;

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

/* Asks whether another spoken line shall follow; the next one can begin only where the last one ended. */
void wordScreen_askNextLine(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730724 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006C9810, sizeof(*key));
        WindowManager_showMessage(m, D_00730724, D_006C95B0, D_006C98B0, key);
        WindowManager_setTextStays(m, D_00730724, 1);
        WindowManager_setTextSize(m, D_00730724, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730728 = item;
        YesNoAnswers_load(item, 6, 1, 0);
        YesNoAnswers_setOffset(D_00730728, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730728, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C95C0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_00730720 = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006C9830;
            sound_play(&name);
            D_00730720 = 1;
            if (YesNoAnswers_isYes(D_00730728)) {
                D_007306A8.current = D_007306A8.next;
                WindowManager_close(m, D_00730724);
                CinemaState_setNext(cinema(), wordScreen_chooseLineStart);
            } else {
                D_007306A8.current = D_007306A8.next;
                WindowManager_close(m, D_00730724);
                CinemaState_setNext(cinema(), wordScreen_close);
                FilmList_getCurrentFilm(D_006A5AAC)[0x85] = 1;
            }
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_00730728, 1, 0.2f);
            name = D_006C9850;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_00730728, 0, 0.2f);
            name = D_006C9870;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_00730728, 1, 0.2f);
            name = D_006C9890;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00730728);
    }
    if (in_phase(cinema(), 3)) {
        wordScreen_showFrame(D_007306A8.next);
        YesNoAnswers_update(D_00730728);
        if (D_00730720) {
            CinemaChoice *item = D_00730728;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
