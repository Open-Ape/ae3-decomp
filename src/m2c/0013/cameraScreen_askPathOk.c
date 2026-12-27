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
extern void cameraScreen_chooseEndPlace(void);
extern void cameraScreen_close(void);
extern void castKeeper_showActor(void *, int, int);
extern void screenFade_toBlack(float);
extern void ButtonHelp_drawFloorLine(void *, s128, s128);
extern int screenFade_isBusy(void);
extern void cameraScreen_poseCast(void *);
extern void WindowManager_setTextSize(MenuManager *, int, s128);

extern char menuKeys[];
extern u8 D_006326B0;
extern void *D_006A5AA4;
extern CinemaName D_006C8F20, D_006C8F40, D_006C8F60, D_006C8F80, D_006C8FA0;
extern char D_006C8FC0[], D_006C8B78[], D_006C8B88[];
extern s128 D_00730430, D_00730440;
extern void *D_00730454;
extern int D_00730474;
extern u8 D_0073058C[];
extern int D_00730590;
extern CinemaChoice *D_00730594;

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

/* Asks whether start and end place are right: yes goes to the viewfinder, no back to choosing the end place. */
void cameraScreen_askPathOk(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_0073058C[1] = 0;
        D_00730590 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C8F20, sizeof(*key));
        WindowManager_showMessage(m, D_00730590, D_006C8B78, D_006C8FC0, key);
        WindowManager_setTextStays(m, D_00730590, 1);
        WindowManager_setTextSize(m, D_00730590, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730594 = item;
        YesNoAnswers_load(item, 16, 1, 0);
        YesNoAnswers_setOffset(D_00730594, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730594, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
    }
    if (in_phase(cinema(), 1)) {
        char *pad;
        if (D_006326B0) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006C8F40;
                sound_play(&name);
                WindowManager_close(m, D_00730590);
                if (YesNoAnswers_isYes(D_00730594)) {
                    castKeeper_showActor(D_006A5AA4, D_00730474, 0);
                    screenFade_toBlack(0.1f);
                    CinemaState_setNext(cinema(), cameraScreen_aimViewfinder);
                } else {
                    CinemaState_setNext(cinema(), cameraScreen_chooseEndPlace);
                }
                D_0073058C[1] = 1;
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                YesNoAnswers_choose(D_00730594, 1, 0.2f);
                name = D_006C8F60;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)3) {
                YesNoAnswers_choose(D_00730594, 0, 0.2f);
                name = D_006C8F80;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)4) {
                YesNoAnswers_choose(D_00730594, 1, 0.2f);
                name = D_006C8FA0;
                sound_play(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        ButtonHelp_drawFloorLine(buttonHelp_getInstance(0), D_00730430, D_00730440);
        YesNoAnswers_draw(D_00730594);
    }
    if (in_phase(cinema(), 3)) {
        YesNoAnswers_update(D_00730594);
        cameraScreen_poseCast(D_00730454);
        if (skipped()) {
            CinemaChoice *item = D_00730594;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (D_0073058C[1]) {
            CinemaChoice *item = D_00730594;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
