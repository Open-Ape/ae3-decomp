#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_close(MenuManager *, int);
extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void cameraScreen_close(void);
extern void screenFade_toBlack(float);
extern int screenFade_isBusy(void);
extern void WindowManager_setTextSize(MenuManager *, int, s128);

extern char menuKeys[];
extern u8 D_006326B0;
extern CinemaName D_006C9240, D_006C9260;
extern char D_006C9280[], D_006C8B78[], D_006C8B88[];
extern int D_00730454;
extern int D_00730654;
extern u8 D_00730658;
extern int D_0073065C;
extern void cameraScreen_poseCast(int);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void cameraScreen_replayShot(void);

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

/* Shows a message after the recording and waits for a button before the shot is played for checking. */
void cameraScreen_announceReplay(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00730658 = 0;
        D_00730654 = 0;
        D_0073065C = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C9240, sizeof(*key));
        WindowManager_showMessage(m, D_0073065C, D_006C8B78, D_006C9280, key);
        WindowManager_setTextSize(m, D_0073065C, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0) return;
        if (MenuKeys_get(menuKeys, 0) != (void *)9) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
                name = D_006C9260;
                sound_play(&name);
                D_00730658 = 1;
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730454);
        if (skipped()) {
            WindowManager_close(m, D_0073065C);
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (D_00730658) {
            screenFade_toBlack(0.1f);
            WindowManager_close(m, D_0073065C);
            CinemaState_setNext(cinema(), cameraScreen_replayShot);
        }
    }
}
