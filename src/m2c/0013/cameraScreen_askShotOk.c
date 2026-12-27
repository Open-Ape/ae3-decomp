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
extern void _ZdlPv(void *);
extern void cameraScreen_aimViewfinder(void);
extern void cameraScreen_close(void);
extern void screenFade_toBlack(float);
extern int screenFade_isBusy(void);

extern char menuKeys[];
extern u8 D_006326B0;
extern CinemaName D_006C92D0, D_006C92F0, D_006C9310, D_006C9330, D_006C9350;
extern char D_006C8FC0[], D_006C8B78[], D_006C8B88[];
typedef struct { s128 a, b; int limit; int count; } CinemaView;
extern CinemaView D_00730430;
extern void cameraScreen_poseCast(int);
extern void cameraScreen_showFilmFull(void);
extern void cameraScreen_askNextShot(void);
extern int D_0073066C;
extern u8 D_00730670;
extern int D_00730674;
extern CinemaChoice *D_00730678;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u8 skipped(void) {
    if (D_006326B0) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Asks whether the shot is good: no records it again, yes goes on with the next part or finishes at the end of the film. */
void cameraScreen_askShotOk(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730670 = 0;
        D_0073066C = 0;
        D_00730674 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C92D0, sizeof(*key));
        WindowManager_showMessage(m, D_00730674, D_006C8B78, D_006C8FC0, key);
        WindowManager_setTextStays(m, D_00730674, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730678 = item;
        YesNoAnswers_load(item, 16, 1, 0);
        YesNoAnswers_setOffset(D_00730678, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730678, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *pad;
        if (D_006326B0) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006C92F0;
                sound_play(&name);
                WindowManager_close(m, D_00730674);
                if (YesNoAnswers_isYes(D_00730678)) {
                    if (D_00730430.count >= 899) {
                        CinemaState_setNext(cinema(), cameraScreen_showFilmFull);
                    } else {
                        D_00730430.limit = D_00730430.count;
                        CinemaState_setNext(cinema(), cameraScreen_askNextShot);
                    }
                } else {
                    WindowManager_close(m, D_00730674);
                    screenFade_toBlack(0.1f);
                    CinemaState_setNext(cinema(), cameraScreen_aimViewfinder);
                }
                D_00730670 = 1;
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                YesNoAnswers_choose(D_00730678, 1, 0.2f);
                name = D_006C9310;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)3) {
                YesNoAnswers_choose(D_00730678, 0, 0.2f);
                name = D_006C9330;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)4) {
                YesNoAnswers_choose(D_00730678, 1, 0.2f);
                name = D_006C9350;
                sound_play(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00730678);
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730430.count);
        YesNoAnswers_update(D_00730678);
        if (skipped()) {
            CinemaChoice *item = D_00730678;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (D_00730670) {
            CinemaChoice *item = D_00730678;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
