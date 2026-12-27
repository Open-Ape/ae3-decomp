#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_close(MenuManager *, int);
extern void WindowManager_setTextSize(MenuManager *, int, s128);
extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void soundScreen_showFrame(int);
extern void soundScreen_chooseTime(void);

extern CinemaName D_006CB630, D_006CB650;
extern char D_006CB670[], D_006CB608[], D_006CB618[];
extern int D_0073112C;
extern int D_00731148;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Shows a message before each sound effect, probably that a moment of the film has to be chosen, and waits for a button. */
void soundScreen_showTimePrompt(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00731148 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006CB630, sizeof(*key));
        WindowManager_showMessage(m, D_00731148, D_006CB608, D_006CB670, key);
        WindowManager_setTextSize(m, D_00731148, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CB618, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        set_clock(D_0073112C);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
            name = D_006CB650;
            sound_play(&name);
            WindowManager_close(m, D_00731148);
            CinemaState_setNext(cinema(), soundScreen_chooseTime);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        soundScreen_showFrame(D_0073112C);
        set_clock(D_0073112C);
    }
}
