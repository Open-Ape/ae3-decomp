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
extern void ButtonHelp_setText(void *, int, void *, int, float);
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
extern int D_00730964;
extern void *D_006A5AAC;
extern s32 FilmList_getCurrentFilm(void *);
extern s128 castKeeper_getActorDirection(void *, int);
extern void castKeeper_recordWalk(void *, int, int, int, s128, s128, s128);
extern void monkeyScreen_slideMenuIn(void);
extern void monkeyScreen_close(void);
extern void monkeyScreen_abort(void);

extern int screenFade_isBusy(void);

extern char menuKeys[];
extern u8 D_00632748;
extern CinemaName D_006CA490, D_006CA4B0, D_006CA4D0, D_006CA4F0, D_006CA510;
extern char D_006CA530[], D_006C9D40[], D_006C9D50[];

extern u8 D_00730968;
extern int D_007308AC;
extern CinemaChoice *D_0073096C;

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

/* Asks whether the monkey shall do something more; no lets it stand still for the rest of the film. */
void monkeyScreen_askContinue(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730968 = 0;
        D_00730964 = 0;
        D_007308AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006CA490, sizeof(*key));
        WindowManager_showMessage(m, D_007308AC, D_006C9D40, D_006CA530, key);
        WindowManager_setTextStays(m, D_007308AC, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_0073096C = item;
        YesNoAnswers_load(item, 16, 1, 0);
        YesNoAnswers_setOffset(D_0073096C, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_0073096C, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006CA4B0;
                sound_play(&name);
                D_00730968 = 1;
                WindowManager_close(m, D_007308AC);
                D_007308AC = -1;
                if (YesNoAnswers_isYes(D_0073096C)) {
                    CinemaState_setNext(cinema(), monkeyScreen_slideMenuIn);
                } else {
                    s128 pos;
                    ((u8 *)FilmList_getCurrentFilm(D_006A5AAC))[0x81] = 1;
                    pos = castKeeper_getActorDirection(D_006A5AA4, D_007307C4);
                    castKeeper_recordWalk(D_006A5AA4, D_007307C4, D_007308A0, 900, D_00730890, D_00730890, pos);
                    CinemaState_setNext(cinema(), monkeyScreen_close);
                }
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                YesNoAnswers_choose(D_0073096C, 1, 0.2f);
                name = D_006CA4D0;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)3) {
                YesNoAnswers_choose(D_0073096C, 0, 0.2f);
                name = D_006CA4F0;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)4) {
                YesNoAnswers_choose(D_0073096C, 1, 0.2f);
                name = D_006CA510;
                sound_play(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        monkeyScreen_poseOthers(D_007308A0);
        YesNoAnswers_draw(D_0073096C);
    }
    if (in_phase(cinema(), 3)) {
        YesNoAnswers_update(D_0073096C);
        if (D_00730968) {
            CinemaChoice *item = D_0073096C;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
        if (skipped()) {
            CinemaChoice *item = D_0073096C;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
    }
}
