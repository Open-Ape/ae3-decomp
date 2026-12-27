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
extern void castKeeper_showActorFrame(void *, int, int);
extern s128 castKeeper_getActorPosition(void *, int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void monkeyScreen_poseOthers(int);
extern void _ZdlPv(void *);
extern void monkeyScreen_chooseChangeStart(void);
extern void monkeyScreen_close(void);

extern char menuKeys[];
extern void *D_006A5AA4;
extern int D_007307C4;
extern s128 D_007307E0;
extern CinemaName D_006C9C90, D_006C9CB0, D_006C9CD0, D_006C9CF0, D_006C9D10;
extern char D_006C9D30[], D_006C9D40[], D_006C9D50[];
extern int D_007308BC;
extern u8 D_007308C0;
extern CinemaChoice *D_007308C4;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Asks whether the actions already recorded for this monkey shall be changed. */
void monkeyScreen_askChangeRecording(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_007308BC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C9C90, sizeof(*key));
        WindowManager_showMessage(m, D_007308BC, D_006C9D40, D_006C9D30, key);
        WindowManager_setTextStays(m, D_007308BC, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_007308C4 = item;
        YesNoAnswers_load(D_007308C4, 16, 1, 0);
        YesNoAnswers_setOffset(D_007308C4, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_007308C4, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_007308C0 = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9 && MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006C9CB0;
            sound_play(&name);
            WindowManager_close(m, D_007308BC);
            D_007308BC = -1;
            D_007308C0 = 1;
            if (YesNoAnswers_isYes(D_007308C4)) {
                CinemaState_setNext(cinema(), monkeyScreen_chooseChangeStart);
            } else {
                CinemaState_setNext(cinema(), monkeyScreen_close);
            }
        }
        if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_007308C4, 1, 0.2f);
            name = D_006C9CD0;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_007308C4, 0, 0.2f);
            name = D_006C9CF0;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_007308C4, 1, 0.2f);
            name = D_006C9D10;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_007308C4);
        castKeeper_showActorFrame(D_006A5AA4, D_007307C4, 0);
        monkeyScreen_poseOthers(0);
        D_007307E0 = castKeeper_getActorPosition(D_006A5AA4, D_007307C4);
    }
    if (in_phase(cinema(), 3)) {
        monkeyScreen_poseOthers(0);
        YesNoAnswers_update(D_007308C4);
        if (D_007308C0) {
            CinemaChoice *item = D_007308C4;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
