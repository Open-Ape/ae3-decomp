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
extern void monkeyScreen_poseOthers(int);
extern void _ZdlPv(void *);
extern void monkeyScreen_showFilmFull(void);
extern void monkeyScreen_askContinue(void);
extern void monkeyScreen_chooseMoveGoal(void);
extern void monkeyScreen_abort(void);
extern f32 castKeeper_playMotion(void *, int, int, float);
extern void castKeeper_setActorPosition(void *, int, s128);
extern void ButtonHelp_drawFloorLine(void *, s128, s128);
extern int screenFade_isBusy(void);

extern char menuKeys[];
extern u8 D_00632748;
extern void *D_006A5AA4;
extern CinemaName D_006CA1D0, D_006CA1F0, D_006CA210, D_006CA230, D_006CA250;
extern char D_006CA270[], D_006C9D40[], D_006C9D50[];
extern int D_007307C4;
extern s128 D_00730880, D_00730890;
extern int D_007308A0, D_007308A4;
extern int D_007308AC;
extern u8 D_00730940;
extern CinemaChoice *D_00730944;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Asks whether the recorded walk is right; yes makes its end the new start frame, no lets the player choose the goal
 * again. */
void monkeyScreen_askMoveOk(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        castKeeper_playMotion(D_006A5AA4, D_007307C4, 1, 1.0f);
        D_007308AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006CA1D0, sizeof(*key));
        WindowManager_showMessage(m, D_007308AC, D_006C9D40, D_006CA270, key);
        WindowManager_setTextStays(m, D_007308AC, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730944 = item;
        YesNoAnswers_load(item, 16, 1, 0);
        YesNoAnswers_setOffset(D_00730944, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730944, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_00730940 = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9 && MenuKeys_get(pad, 0) == (void *)5) {
            release_state_register();
            name = D_006CA1F0;
            sound_play(&name);
            WindowManager_close(m, D_007308AC);
            D_007308AC = -1;
            D_00730940 = 1;
            if (YesNoAnswers_isYes(D_00730944)) {
                D_007308A0 = D_007308A4;
                if (D_007308A4 >= D_006A59F8->frames - 1) {
                    CinemaState_setNext(cinema(), monkeyScreen_showFilmFull);
                } else {
                    CinemaState_setNext(cinema(), monkeyScreen_askContinue);
                }
            } else {
                void *cast = D_006A5AA4;
                castKeeper_setActorPosition(cast, D_007307C4, D_00730880);
                set_clock(D_007308A0);
                CinemaState_setNext(cinema(), monkeyScreen_chooseMoveGoal);
            }
        }
        if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_00730944, 1, 0.2f);
            name = D_006CA210;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_00730944, 0, 0.2f);
            name = D_006CA230;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_00730944, 1, 0.2f);
            name = D_006CA250;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        ButtonHelp_drawFloorLine(buttonHelp_getInstance(0), D_00730880, D_00730890);
        monkeyScreen_poseOthers(D_007308A4);
        YesNoAnswers_draw(D_00730944);
    }
    if (in_phase(cinema(), 3)) {
        YesNoAnswers_update(D_00730944);
        if (skipped()) {
            CinemaChoice *item = D_00730944;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
        if (D_00730940) {
            CinemaChoice *item = D_00730944;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
