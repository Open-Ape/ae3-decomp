#include "cinema_state.h"
#include "m2c_macros.h"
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
extern M2C_UNK **buttonHelp_getInstance(s32);
extern void ButtonHelp_setKind(void *, int);
extern void *MenuKeys_get(void *, int);
extern s32 sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void _ZdlPv(void *);
extern int D_007307C4, D_007308A0;
extern void *D_006A5AA4;
extern s128 D_00730890;
extern void monkeyScreen_poseOthers(int);
extern void monkeyScreen_abort(void);

extern int screenFade_isBusy(void);

extern s128 castKeeper_getActorPosition(void *, int);
extern void monkeyScreen_showFilmFull(void);
extern void monkeyScreen_askContinue(void);
extern void monkeyScreen_chooseActionDirection(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_poseOthers(int);
extern char menuKeys[];
extern u8 D_00632748;
extern void *D_006A5AA4;
extern CinemaName D_006CA380, D_006CA3A0, D_006CA3C0, D_006CA3E0, D_006CA400;
extern char D_006CA270[], D_006C9D40[];
extern int D_007307C4;
extern s128 D_00730880, D_00730890;
extern int D_007308A0;
extern int D_007308A4;
extern int D_007308AC;
extern u8 D_00730954;
extern CinemaChoice *D_00730958;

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

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

/* Asks whether the recorded action is right; yes makes its end the new start frame, no lets the player repeat it. */
void monkeyScreen_askActionOk(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_007308AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006CA380, sizeof(*key));
        WindowManager_showMessage(m, D_007308AC, D_006C9D40, D_006CA270, key);
        WindowManager_setTextStays(m, D_007308AC, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730958 = item;
        YesNoAnswers_load(item, 16, 1, 0);
        YesNoAnswers_setOffset(D_00730958, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730958, 1, 1.0f);
        D_00730954 = 0;
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                release_state_register();
                name = D_006CA3A0;
                sound_play(&name);
                WindowManager_close(m, D_007308AC);
                D_007308AC = -1;
                if (YesNoAnswers_isYes(D_00730958)) {
                    s128 pos;
                    void *cast = D_006A5AA4;
                    D_00730954 = 1;
                    pos = castKeeper_getActorPosition(cast, D_007307C4);
                    D_00730890 = pos;
                    D_00730880 = pos;
                    D_007308A0 = D_007308A4;
                    if (D_007308A4 >= D_006A59F8->frames - 1) {
                        CinemaState_setNext(cinema(), monkeyScreen_showFilmFull);
                    } else {
                        CinemaState_setNext(cinema(), monkeyScreen_askContinue);
                    }
                } else {
                    set_clock(D_007308A0);
                    CinemaState_setNext(cinema(), monkeyScreen_chooseActionDirection);
                }
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                YesNoAnswers_choose(D_00730958, 1, 0.2f);
                name = D_006CA3C0;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)3) {
                YesNoAnswers_choose(D_00730958, 0, 0.2f);
                name = D_006CA3E0;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)4) {
                YesNoAnswers_choose(D_00730958, 1, 0.2f);
                name = D_006CA400;
                sound_play(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00730958);
        monkeyScreen_poseOthers(D_007308A4);
    }
    if (in_phase(cinema(), 3)) {
        YesNoAnswers_update(D_00730958);
        if (D_00730954) {
            CinemaChoice *item = D_00730958;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
        if (skipped()) {
            CinemaChoice *item = D_00730958;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
    }
}
