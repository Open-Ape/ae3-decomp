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
extern void cameraScreen_poseCast(void *);
extern void _ZdlPv(void *);
extern void cameraScreen_chooseStartTime(void);
extern void cameraScreen_close(void);

extern char menuKeys[];
extern CinemaName D_006C8AC0, D_006C8AE0, D_006C8B00, D_006C8B20, D_006C8B40;
extern char D_006C8B60[], D_006C8B78[], D_006C8B88[];
extern void *D_00730450;
extern int D_00730508;
extern u8 D_0073050C;
extern CinemaChoice *D_00730510;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Asks yes or no because this camera has a recording already: yes goes on to choosing a new start time, no closes the
 * screen. */
void cameraScreen_askExistingShot(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730508 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C8AC0, sizeof(*key));
        WindowManager_showMessage(m, D_00730508, D_006C8B78, D_006C8B60, key);
        WindowManager_setTextStays(m, D_00730508, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730510 = item;
        YesNoAnswers_load(D_00730510, 16, 1, 0);
        YesNoAnswers_setOffset(D_00730510, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730510, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_0073050C = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9 && MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006C8AE0;
            sound_play(&name);
            WindowManager_close(m, D_00730508);
            D_00730508 = -1;
            D_0073050C = 1;
            if (YesNoAnswers_isYes(D_00730510)) {
                CinemaState_setNext(cinema(), cameraScreen_chooseStartTime);
            } else {
                CinemaState_setNext(cinema(), cameraScreen_close);
            }
        }
        if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_00730510, 1, 0.2f);
            name = D_006C8B00;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_00730510, 0, 0.2f);
            name = D_006C8B20;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_00730510, 1, 0.2f);
            name = D_006C8B40;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00730510);
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730450);
        YesNoAnswers_update(D_00730510);
        if (D_0073050C) {
            CinemaChoice *item = D_00730510;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
